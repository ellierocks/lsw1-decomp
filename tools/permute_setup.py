#!/usr/bin/env python3
"""Write a decomp-permuter directory for one function, scored by the strict verifier.

    python3 tools/permute_setup.py fn_8000A64C --body work/fn_8000A64C/try.c --run
    python3 tools/permute_setup.py fn_8000A64C            # setup only (work/permute/fn_8000A64C/)

One command sets up and runs: passing `--run` with `--body` or `--source` refreshes the
work directory automatically and runs the permuter with `--stop-on-zero --best-only
--better-only`, a 180 s time limit (`--timeout`), and a 60 s stall cutoff (`--stall`).
Raw permuter progress goes to `work/permute/NAME/permuter.log`; stdout gets a short
summary (base/best score, improvements, iterations, error rate, stop reason, strict
verdict and a short diff of the best candidate). Pass `--stream` (used by
`permute_long.sh`) to stream raw permuter output instead.

The directory holds:

    base.c         the current best candidate, preprocessed with ProDG's CPP: the newest
                   best hillclimb ledger snapshot of the unit source, else the unit
                   source itself (`--source` overrides)
    target.o       the retail DTK split object that defines the function
    compile.sh     cc1 -> as -> dtk fixup on the preprocessed input (about 3x faster than
                   score_fn.py --compile-only, which it falls back to when the objects
                   for base.c differ)
    settings.toml  func_name, compiler_type, objdump_command and [weight_overrides]
    permute.json   function, unit and provenance for permute_objdump.py

`--run` compiles and scores inside the permuter's workers (tools/permuter_shim) instead of
starting compile.sh and permute_objdump.py for every candidate. The permuter itself already
cuts every other non-inline function down to its prototype.

The permuter's own objdump scorer compares relocation symbol names and every
function in the object, so it cannot agree with verify_fn. `objdump_command`
therefore runs `permute_objdump.py`, which renders rows the strict verifier
accepted with the target's text and adds a sentinel line unless the verdict is a
strict MATCH: score 0 means `score_fn.py` reports MATCH. Permuter output is still
only a candidate. Port it into the unit source and accept it with
`verify_fn.py NAME --build --strict-symbols`.

Focus the search. Random whole-function mutation rarely lands the one-slot
schedule fixes a near miss needs. Markers already in the candidate (`--source`,
a copy of the unit source, or a `--body FILE` draft spliced in as
`score_fn.py --body` does) are kept:

    /* permute: begin */ ... /* permute: end */      only randomize these lines
    /* permute: lineswap */ ... /* permute: end */   only permute these lines' order

With none, setup compiles the candidate twice (plain, then `cc1 -gstabs`, which
does not change the instruction words) and wraps the innermost compound
statement that contains the first `score_fn.py --diff` disagreement. The line
comes from that instruction's stabs record. When the line is only the function
body, or the map does not line up, the region stays the whole function.

The markers become PERM_RANDOMIZE(...) and PERM_LINESWAP(...) in base.c; keep
each lineswap line a complete statement. `compile.sh` strips those macros when
they are still in the file, so `farm_suggest.py` can compile base.c. The
permuter expands them itself before it calls `compile.sh`. For pure statement
order inside one block, `order_search.py --climb` is faster than the permuter.

`settings.toml` sets `[weight_overrides] perm_temp_for_expr` below the GCC
default of 100 (see PERM_TEMP_FOR_EXPR). At 100 that pass is about half of
successful mutations and spends the farm's budget on junk temporaries.

Setup warns when the base differs structurally (instruction count or under 90%
exact), which the permuter seldom fixes, and when the function still carries
m2c names (temp_r3, var_f31), which waste its budget on noise.

`bash tools/bootstrap.sh` (or tools/fetch_permuter.sh) fetches the pinned
permuter into the shared cache; DECOMP_PERMUTER overrides the checkout.
"""

from __future__ import annotations

import argparse
import contextlib
import hashlib
import io
import itertools
import json
import os
import re
import shlex
import shutil
import signal
import subprocess
import sys
import tempfile
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import jobs as shared_jobs  # noqa: E402
import permute_review  # noqa: E402
import prodg_cc  # noqa: E402
import score_fn  # noqa: E402
import shared_work  # noqa: E402
import verify_fn as vf  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
SHIM = ROOT / "tools" / "permuter_shim"
FOCUS = re.compile(r"/\*\s*permute:\s*(begin|lineswap|end)\s*\*/")
M2C_NAME = re.compile(r"\b(?:temp|var)_[rf]\d+\b")
FOCUS_MACRO = {"begin": "PERM_RANDOMIZE(", "lineswap": "PERM_LINESWAP(", "end": ")"}
PERM_CALL = re.compile(r"\bPERM_(?:RANDOMIZE|LINESWAP)\s*\(")
# GCC's default perm_temp_for_expr is 100 of 273 total weight. On the pinned
# permuter (8556c81) that pass almost always succeeds, so the retry loop made it
# 0.49–0.55 of successful mutations (250 trials each on the farm bases
# fn_800A1EE8, fn_80006398 and NuPPLoadBuffer). Weight 5 brought that share down
# to 0.05–0.08 on the same bases, the largest of 8, 6 and 5 that stays near 5%.
PERM_TEMP_FOR_EXPR = 5
DEFAULT_TIMEOUT = 180.0
DEFAULT_STALL = 60.0
DEFAULT_DIFF_LINES = 30
_LOG_BASE = re.compile(rb"base score = (\d+)")
_LOG_ITER = re.compile(rb"iteration (\d+), (\d+) errors,(?: (\d+) permuter failures,)?\s*score = (\d+|inf)")
_LOG_NEW_BEST = re.compile(rb"found new best score! \((\d+) vs (\d+)\)")
_LOG_FOUND_ZERO = re.compile(rb"Found zero score!")


def permuter_checkout() -> Path:
    if os.environ.get("DECOMP_PERMUTER"):
        return Path(os.environ["DECOMP_PERMUTER"])
    cache = Path(os.environ.get("LSW1_CACHE", Path.home() / ".cache" / "lsw1"))
    return cache / "decomp-permuter"


def ledger_best(name: str, unit: str, compiled_symbol: str | None, source_rel: str,
                ledger: Path) -> tuple[str, str] | None:
    """(text, provenance) of the best scored attempt that snapshotted the unit source."""
    identity = {"function": name, "unit": unit, "compiled_symbol": compiled_symbol}
    key = hashlib.sha256(json.dumps(identity, sort_keys=True).encode()).hexdigest()[:20]
    best = None
    for path in sorted((ledger / key).glob("[0-9]*.json")):
        rec = json.loads(path.read_text())
        snap = rec.get("sources", {}).get(source_rel)
        if rec.get("score") is None or snap is None:
            continue
        if best is None or rec["score"] < best[0]:
            where = path.relative_to(ROOT) if path.is_relative_to(ROOT) else path
            best = (rec["score"], snap["text"], f"{where} (score {rec['score']})")
    return (best[1], best[2]) if best else None


def preprocess(source: Path, out: Path, include_dir: Path) -> str:
    """ProDG CPP with the pinned flags; '' on success, else the error text."""
    build = ROOT / "build"
    cpp = [str(build / "tools" / "wibo"), str(build / "compilers" / score_fn.PRODG_VERSION / "CPP.exe"), "-P"]
    flags = [f for f in score_fn.PRODG_FLAGS if not f.startswith("-O")]
    return score_fn.run(cpp + flags + ["-I", str(include_dir), str(source), str(out)])


def focus(text: str, keep: bool) -> tuple[str, int]:
    """Turn permute focus markers into PERM macros (keep) or drop them; returns (text, regions)."""
    depth = regions = 0
    for m in FOCUS.finditer(text):
        if m.group(1) == "end":
            depth -= 1
            if depth < 0:
                raise vf.ToolError("/* permute: end */ without begin or lineswap")
        else:
            depth += 1
            regions += 1
    if depth:
        raise vf.ToolError("unclosed /* permute: begin|lineswap */ marker")
    return FOCUS.sub(lambda m: FOCUS_MACRO[m.group(1)] if keep else "", text), regions


def m2c_names(text: str, symbol: str) -> list[str]:
    """m2c temporaries (temp_r3, var_f31) still left in SYMBOL's definition."""
    from variant_search import VariantError, find_function
    try:
        fn = find_function(text, symbol)
    except VariantError:
        return []
    return sorted(set(M2C_NAME.findall(fn.body)))


def strip_perm_macros(text: str) -> str:
    """Drop PERM_RANDOMIZE(...) and PERM_LINESWAP(...) wrappers, keeping their bodies.

    `farm_suggest.py` compiles base.c with compile.sh. The permuter expands these
    macros before that call; a focused base.c still has them. Parens are counted
    the same way the permuter's macro parser counts them.
    """
    while True:
        match = PERM_CALL.search(text)
        if not match:
            return text
        depth = 0
        for i in range(match.end() - 1, len(text)):
            if text[i] == "(":
                depth += 1
            elif text[i] == ")":
                depth -= 1
                if depth == 0:
                    text = text[:match.start()] + text[match.end():i] + text[i + 1:]
                    break
        else:
            return text


def _strip_perm_bash() -> str:
    """Bash that points `$src` at a macro-free copy when the input still has PERM wrappers."""
    py = ("import pathlib,sys; sys.path[:0]=[" + repr(str(ROOT / "tools")) + "]; "
          "from permute_setup import strip_perm_macros; "
          "pathlib.Path(sys.argv[2]).write_text(strip_perm_macros(pathlib.Path(sys.argv[1]).read_text()))")
    return ('src="$1"\n'
            'if grep -q -e PERM_RANDOMIZE -e PERM_LINESWAP -- "$src"; then\n'
            f"  python3 -c {shlex.quote(py)} \"$src\" \"$tmp/plain.c\"\n"
            '  src="$tmp/plain.c"\n'
            "fi\n")


def score_compile_script(name: str) -> str:
    score = shlex.quote(str(ROOT / "tools" / "score_fn.py"))
    return ("#!/usr/bin/env bash\n"
            "# decomp-permuter compile step: compile.sh IN.c -o OUT.o\n"
            "set -e\n"
            "tmp=$(mktemp -d); trap 'rm -rf \"$tmp\"' EXIT\n"
            + _strip_perm_bash()
            + f'exec python3 {score} {shlex.quote(name)} "$src" --compile-only -o "$3"\n')


def compile_script(name: str) -> str:
    """Direct cc1 -> as -> dtk fixup on already-preprocessed input (base.c is CPP output)."""
    build = ROOT / "build"
    cc1 = [build / "tools" / "wibo", build / "compilers" / score_fn.PRODG_VERSION / "cc1.exe"]
    opt = [f for f in score_fn.PRODG_FLAGS if f.startswith("-O")]
    q = lambda parts: " ".join(shlex.quote(str(x)) for x in parts)  # noqa: E731
    return ("#!/usr/bin/env bash\n"
            f"# decomp-permuter compile step for {name}: compile.sh IN.c -o OUT.o\n"
            "# Same stages as tools/prodg_cc.py minus CPP (the input is preprocessed).\n"
            "# PERM_* wrappers are stripped only when present, so a focused base.c still\n"
            "# compiles for farm_suggest.py. The permuter expands them before this script.\n"
            "set -e\n"
            "tmp=$(mktemp -d); trap 'rm -rf \"$tmp\"' EXIT\n"
            + _strip_perm_bash()
            + f"cd {shlex.quote(str(ROOT))}\n"
            f'{q(cc1)} -quiet {q(opt)} "$src" -o "$tmp/c.s"\n'
            f'{q([build / "binutils" / "powerpc-eabi-as", "-mgekko"])} -o "$3" "$tmp/c.s"\n'
            f'{q([build / "tools" / "dtk_patched", "elf", "fixup"])} "$3" "$3"\n')


def fast_compile_agrees(out: Path, source: Path) -> bool:
    """True when compile.sh and score_fn.py --compile-only give identical objects for SOURCE."""
    with tempfile.TemporaryDirectory(prefix="permute_cmp_") as tmp:
        a, b = Path(tmp) / "fast.o", Path(tmp) / "score.o"
        fast = subprocess.run(["bash", str(out / "compile.sh"), str(source), "-o", str(a)],
                              capture_output=True, text=True)
        err = score_fn.compile_source(source, b, "prodg", [])
        return fast.returncode == 0 and not err and a.read_bytes() == b.read_bytes()


def compile_in_process(source: Path, obj: Path) -> None:
    """compile.sh's stages on preprocessed SOURCE; raises prodg_cc.CompileError."""
    build = ROOT / "build"
    opt = [f for f in score_fn.PRODG_FLAGS if f.startswith("-O")]
    prodg_cc.compile_preprocessed(
        source, obj.with_suffix(".s"), obj,
        [str(build / "tools" / "wibo"), str(build / "compilers" / score_fn.PRODG_VERSION / "cc1.exe")],
        build / "binutils" / "powerpc-eabi-as", build / "tools" / "dtk_patched", opt, ["-mgekko"], base_dir=ROOT)


def in_process_agrees(source: Path) -> bool:
    """True when compile_in_process and score_fn.py give identical objects for SOURCE."""
    with tempfile.TemporaryDirectory(prefix="permute_cmp_") as tmp:
        a, b = Path(tmp) / "direct.o", Path(tmp) / "score.o"
        try:
            compile_in_process(source, a)
        except prodg_cc.CompileError:
            return False
        return not score_fn.compile_source(source, b, "prodg", []) and a.read_bytes() == b.read_bytes()


def settings_toml(func_name: str, directory: Path) -> str:
    dumper = f"python3 {ROOT / 'tools' / 'permute_objdump.py'} --dir {directory}"
    return (f'func_name = "{func_name}"\n'
            'compiler_type = "gcc"\n'
            f"objdump_command = {json.dumps(dumper)}\n"
            "\n"
            "[weight_overrides]\n"
            f"perm_temp_for_expr = {PERM_TEMP_FOR_EXPR}\n")


def _code_chars(text: str):
    """(index, char) of TEXT, skipping comments and string or character literals."""
    i, n = 0, len(text)
    while i < n:
        c = text[i]
        if c == "/" and i + 1 < n and text[i + 1] == "/":
            i = text.find("\n", i)
            if i < 0:
                return
            continue
        if c == "/" and i + 1 < n and text[i + 1] == "*":
            j = text.find("*/", i + 2)
            i = n if j < 0 else j + 2
            continue
        if c in "\"'":
            quote = c
            i += 1
            while i < n and text[i] != quote:
                i += 2 if text[i] == "\\" else 1
            i += 1
            continue
        yield i, c
        i += 1


def _line_span(text: str, line: int) -> tuple[int, int] | None:
    """Half-open byte range of 1-based LINE, or None when LINE is outside TEXT."""
    if line < 1:
        return None
    start, n = 0, 1
    while n < line:
        nl = text.find("\n", start)
        if nl < 0:
            return None
        start = nl + 1
        n += 1
    if start > len(text):
        return None
    nl = text.find("\n", start)
    return start, len(text) if nl < 0 else nl + 1


def innermost_block(text: str, symbol: str, line: int | None) -> tuple[int, int] | None:
    """Interior of the innermost compound statement containing LINE, excluding the function body.

    The range is ready for focus markers. None means the disagreement is the whole
    function, or LINE could not be placed inside SYMBOL: the caller randomizes
    the whole function.
    """
    if line is None:
        return None
    from variant_search import VariantError, find_function
    try:
        fn = find_function(text, symbol)
    except VariantError:
        return None
    span = _line_span(text, line)
    if span is None:
        return None
    body_open = len(fn.before) + len(fn.head) - 1
    if text[body_open:body_open + 1] != "{":
        return None
    best = None
    stack: list[int] = []
    for i, c in _code_chars(text):
        if c == "{":
            stack.append(i)
        elif c == "}" and stack:
            open_i = stack.pop()
            interior = (open_i + 1, i)
            if open_i == body_open or interior[0] >= interior[1]:
                continue
            if interior[1] < span[0] or interior[0] >= span[1]:
                continue
            if best is None or interior[0] >= best[0]:
                best = interior
    if best is None:
        return None
    start, end = best
    if text[start:start + 1] == "\n":
        start += 1
    while end > start and text[end - 1] in " \t":
        end -= 1
    if start >= end:
        return None
    return start, end


def insert_focus_markers(text: str, start: int, end: int) -> str:
    """Put permute begin/end markers on their own lines around TEXT[start:end]."""
    return (text[:start] + "/* permute: begin */\n" + text[start:end]
            + "/* permute: end */\n" + text[end:])


def _function_words(obj: Path, symbol: str) -> tuple[int, ...] | None:
    try:
        func = vf.extract_function(vf.Elf(obj), symbol)
    except (vf.ToolError, OSError, ValueError):
        return None
    return tuple(insn.word for insn in func.insns)


def _mismatch_mine_index(rows) -> int | None:
    """Candidate instruction of the first row `score_fn.py --diff` would mark `!!`."""
    previous = None
    for target_i, mine_i, kind, _detail in rows:
        if kind not in ("ok", "mapped"):
            return mine_i if mine_i is not None else previous
        if mine_i is not None:
            previous = mine_i
    return None


def first_diff_line(text: str, name: str, compiled_symbol: str | None, include_dir: Path,
                    target: Path) -> int | None:
    """1-based source line of the first score_fn.py --diff disagreement, or None.

    The line map is cc1 -gstabs. It is used only when those instruction words match
    the plain -O2 compile the permuter will score; otherwise the block is not located.
    """
    symbol = compiled_symbol or name
    from pattern_library import stabs_lines
    with tempfile.TemporaryDirectory(prefix="permute_focus_") as tmp:
        tmp = Path(tmp)
        src = tmp / "candidate.c"
        src.write_text(text)
        plain, gstabs = tmp / "plain.o", tmp / "gstabs.o"
        extra = ["-I", str(include_dir)]
        if score_fn.compile_source(src, plain, "prodg", extra):
            return None
        if score_fn.compile_source(src, gstabs, "prodg", [*extra, "-gstabs"]):
            return None
        if _function_words(plain, symbol) != _function_words(gstabs, symbol):
            return None
        asm = tmp / "gstabs.prodg.s"
        if not asm.is_file():
            return None
        try:
            rep, _target, mine, *_rest = vf.verify(argparse.Namespace(
                name=name, unit=None, object=str(plain), compiled_symbol=compiled_symbol,
                target_object=str(target), build=False, allow_stale=True, dol=None,
                no_dol=True, quiet=True))
        except (vf.ToolError, OSError, ValueError):
            return None
        index = _mismatch_mine_index(rep.rows)
        records = stabs_lines(asm.read_text(errors="replace")).get(symbol)
        if index is None or not records or index >= len(records) or len(records) != len(mine.insns):
            return None
        for rec in (records[index], *[records[i] for i in range(index - 1, -1, -1)]):
            if not rec:
                continue
            filename, line = rec
            if Path(filename.replace("\\", "/")).name == src.name and line:
                return line
        return None


def auto_focus(text: str, name: str, compiled_symbol: str | None, include_dir: Path,
               target: Path) -> tuple[str, str]:
    """(text, kind). kind is markers, block, or function (the whole-function fallback)."""
    if FOCUS.search(text):
        return text, "markers"
    try:
        line = first_diff_line(text, name, compiled_symbol, include_dir, target)
        span = innermost_block(text, compiled_symbol or name, line)
        if not span:
            return text, "function"
        updated = insert_focus_markers(text, *span)
        focus(updated, keep=True)
    except (vf.ToolError, OSError, ValueError):
        return text, "function"
    return updated, "block"


def setup(name: str, out: Path, source: Path | None, compiled_symbol: str | None,
          ledger: Path, force: bool, body: Path | None = None) -> dict:
    symbols = vf.SymbolTable()
    entry = symbols.function(name)
    unit = vf.lookup_unit(entry.addr)
    if not unit:
        raise vf.ToolError(f"no split unit covers 0x{entry.addr:08X}")
    target = vf.find_target_object(name, entry.addr, entry.size, unit)
    unit_source = vf.source_for_unit(unit)
    if source is None and (unit_source is None or unit_source.suffix != ".c"):
        raise vf.ToolError(f"unit {unit} has no C source; pass --source")
    if out.exists() and any(out.iterdir()) and not force:
        raise vf.ToolError(f"{out} already exists; pass --force to replace it")
    provenance = None
    text = None
    if source is not None:
        source = source.resolve()
        provenance = str(source.relative_to(ROOT) if source.is_relative_to(ROOT) else source)
    elif body is not None:
        source = unit_source
        provenance = str(unit_source.relative_to(ROOT))
    else:
        source = unit_source
        best = ledger_best(name, unit, compiled_symbol, str(unit_source.relative_to(ROOT)), ledger)
        if best:
            text, provenance = best
        else:
            provenance = str(unit_source.relative_to(ROOT))
    if out.exists():
        shutil.rmtree(out)
    out.mkdir(parents=True)
    if text is None:
        text = source.read_text()
    if body is not None:
        with contextlib.redirect_stderr(io.StringIO()):
            text = score_fn.splice_body(text, compiled_symbol or name, body.read_text())
        rel_body = body.resolve()
        provenance += f" + --body {rel_body.relative_to(ROOT) if rel_body.is_relative_to(ROOT) else rel_body}"
    text, focus_kind = auto_focus(text, name, compiled_symbol, source.parent, target)
    marked, regions = focus(text, keep=True)
    with tempfile.TemporaryDirectory(prefix="permute_setup_") as tmp:
        src = Path(tmp) / source.name
        src.write_text(marked)
        err = preprocess(src, out / "base.c", source.parent)
        if not err and regions:
            # base.c with PERM macros does not compile; score and check against a plain copy.
            src.write_text(focus(text, keep=False)[0])
            err = preprocess(src, out / "base_plain.c", source.parent)
    if err:
        raise vf.ToolError(f"preprocessing {provenance} failed:\n{err}")
    shutil.copyfile(target, out / "target.o")
    (out / "compile.sh").write_text(compile_script(name))
    (out / "compile.sh").chmod(0o755)
    plain = out / ("base_plain.c" if regions else "base.c")
    fast = fast_compile_agrees(out, plain)
    if not fast:
        (out / "compile.sh").write_text(score_compile_script(name))
    (out / "settings.toml").write_text(settings_toml(compiled_symbol or name, out.resolve()))
    meta = {"name": name, "compiled_symbol": compiled_symbol, "unit": unit,
            "target_object": str(target.relative_to(ROOT)), "base_source": provenance,
            "focus_regions": regions, "focus": focus_kind, "fast_compile": fast,
            "in_process": in_process_agrees(plain),
            "m2c_names": m2c_names(text, compiled_symbol or name)}
    (out / "permute.json").write_text(json.dumps(meta, indent=2) + "\n")
    return meta


def base_score(out: Path) -> dict:
    """Compile the base and score it the way the permuter will (sanity check)."""
    base = out / "base_plain.c" if (out / "base_plain.c").is_file() else out / "base.c"
    with tempfile.TemporaryDirectory(prefix="permute_base_") as tmp:
        obj = Path(tmp) / "base.o"
        r = subprocess.run(["bash", str(out / "compile.sh"), str(base), "-o", str(obj)],
                           capture_output=True, text=True)
    if r.returncode:
        raise vf.ToolError(f"{base.name} does not compile:\n{(r.stdout + r.stderr)[-1500:]}")
    meta = json.loads((out / "permute.json").read_text())
    args = [meta["name"], str(base), "--json", "--no-queue"]
    if meta.get("compiled_symbol"):
        args += ["--compiled-symbol", meta["compiled_symbol"]]
    r = subprocess.run([sys.executable, str(ROOT / "tools" / "score_fn.py"), *args],
                       cwd=ROOT, capture_output=True, text=True,
                       env=dict(os.environ, LSW1_BENCH_SOURCE="permuter"))
    try:
        return json.loads(r.stdout)
    except json.JSONDecodeError:
        raise vf.ToolError(f"scoring {base.name} failed:\n{(r.stderr or r.stdout).strip()[-1500:]}")


def warnings(rep: dict, meta: dict) -> list[str]:
    """Reasons a permuter run on this base is likely to waste its budget."""
    out = []
    target, mine, exact = rep.get("target_insns", 0), rep.get("mine_insns", 0), rep.get("exact_insns", 0)
    if rep.get("verdict") != "MATCH" and target and (mine != target or exact / target < 0.9):
        out.append(f"structural diff ({exact}/{target} exact, {mine} vs {target} instructions): the "
                   "permuter seldom fixes frame size, instruction count or missing code; fix the C first")
    if meta.get("m2c_names"):
        names = ", ".join(meta["m2c_names"][:6])
        out.append(f"m2c names remain ({names}): rename/fold temporaries and drop redundant casts "
                   "before permuting so mutations act on real structure")
    if not meta.get("focus_regions") and rep.get("verdict") != "MATCH":
        out.append("no /* permute: begin|lineswap */ focus: whole-function randomization; mark the "
                   "differing region to narrow the search")
    if not meta.get("fast_compile", True) and not meta.get("in_process"):
        out.append("fast compile.sh disagreed with score_fn.py on the base; using the slower score_fn wrapper")
    return out


def _rel(path: Path) -> str:
    try:
        return str(path.resolve().relative_to(ROOT))
    except ValueError:
        return str(path)


def _output_dirs(out: Path) -> list[tuple[tuple[int, int], Path]]:
    found = []
    for p in out.glob("output-*"):
        if not p.is_dir() or not (p / "source.c").is_file():
            continue
        score = permute_review.output_score(p)
        if score is not None:
            found.append((score, p))
    found.sort(key=lambda item: item[0])
    return found


def keep_outputs(name: str, out: Path) -> Path | None:
    """Move an earlier run's outputs aside before setup replaces OUT; only --force discards them."""
    outputs = [p for _, p in _output_dirs(out)]
    if not outputs:
        return None
    base = out.parent.parent / "permute-previous" / name
    kept = next(d for d in (base / str(i) for i in itertools.count(1)) if not d.exists())
    kept.mkdir(parents=True)
    for p in outputs:
        shutil.move(str(p), kept / p.name)
    for p in out.glob("base*.c"):
        shutil.copy2(p, kept / p.name)
    return kept


def parse_permuter_log(raw: bytes) -> dict:
    """Extract summary fields from raw permuter stdout/stderr bytes."""
    base_m = _LOG_BASE.search(raw)
    base = int(base_m.group(1)) if base_m else None
    iters = errors = internal_errors = None
    for m in _LOG_ITER.finditer(raw):
        iters = int(m.group(1))
        errors = int(m.group(2))
        internal_errors = int(m.group(3)) if m.group(3) else 0
    improvements: list[int] = []
    for m in _LOG_NEW_BEST.finditer(raw):
        val = int(m.group(1))
        if not improvements or val < improvements[-1]:
            improvements.append(val)
    found_zero = bool(_LOG_FOUND_ZERO.search(raw))
    # Clean non-progress tail lines for error reporting.
    text = raw.decode("utf-8", errors="replace").replace("\r", "\n")
    tail = []
    for line in text.splitlines():
        clean = re.sub(r"\x08+", "", line).strip()
        if not clean or clean.startswith("iteration ") or clean == "Exiting.":
            continue
        tail.append(clean)
    return {"base_score": base, "iterations": iters, "errors": errors or 0,
            "internal_errors": internal_errors or 0, "improvements": improvements,
            "found_zero": found_zero, "tail": tail[-12:]}


def _has_jobs_flag(extra: list[str]) -> bool:
    return any(a in ("-j", "-J") or a.startswith("-j") for a in extra)


def build_permuter_args(extra: list[str], jobs: int | None, *, stream: bool) -> list[str]:
    """Assemble permuter.py arguments, filling sensible defaults for quiet agent runs."""
    args = list(extra)
    if stream:
        if jobs is not None and not _has_jobs_flag(args):
            args += ["-j", str(jobs)]
        return args
    if not _has_jobs_flag(args):
        args += ["-j", str(jobs if jobs is not None else shared_jobs.default_jobs())]
    if "--stop-on-zero" not in args:
        args.append("--stop-on-zero")
    if "--best-only" not in args and "--better-only" not in args:
        args += ["--best-only", "--better-only"]
    return args


def _terminate_group(proc: subprocess.Popen, *, sigint_grace: float = 5.0,
                     sigterm_grace: float = 3.0) -> None:
    """Stop a permuter process group cleanly (SIGINT first avoids semaphore leaks)."""
    for sig, grace in ((signal.SIGINT, sigint_grace), (signal.SIGTERM, sigterm_grace), (signal.SIGKILL, None)):
        if proc.poll() is not None:
            return
        try:
            os.killpg(proc.pid, sig)
        except OSError:
            return
        try:
            proc.wait(timeout=grace)
            return
        except subprocess.TimeoutExpired:
            continue


def strict_score_candidate(out: Path, source: Path) -> tuple[dict | None, str | None]:
    """Score a candidate source.c strictly with score_fn.py --json --no-queue."""
    try:
        meta = json.loads((out / "permute.json").read_text())
    except (OSError, ValueError) as exc:
        return None, f"cannot read permute.json: {exc}"
    args = [meta["name"], str(source), "--json", "--no-queue"]
    if meta.get("compiled_symbol"):
        args += ["--compiled-symbol", meta["compiled_symbol"]]
    r = subprocess.run([sys.executable, str(ROOT / "tools" / "score_fn.py"), *args],
                       cwd=ROOT, capture_output=True, text=True,
                       env=dict(os.environ, LSW1_BENCH_SOURCE="permuter"))
    try:
        rep = json.loads(r.stdout)
    except json.JSONDecodeError:
        return None, (r.stderr or r.stdout).strip()[-400:] or f"score_fn exited {r.returncode}"
    rep["returncode"] = r.returncode
    return rep, None


def run_permuter(out: Path, extra: list[str], *, jobs: int | None = None,
                 timeout: float = DEFAULT_TIMEOUT, stall: float = DEFAULT_STALL,
                 stream: bool = False, diff_lines: int = DEFAULT_DIFF_LINES,
                 poll_interval: float = 0.5) -> int:
    checkout = permuter_checkout()
    if not (checkout / "permuter.py").is_file():
        print(f"error: decomp-permuter not found at {checkout}; run bash tools/fetch_permuter.sh",
              file=sys.stderr)
        return 2
    env = dict(os.environ)
    env["PYTHONPATH"] = os.pathsep.join(filter(None, [str(SHIM), env.get("PYTHONPATH")]))
    perm_args = build_permuter_args(extra, jobs, stream=stream)
    cmd = [sys.executable, str(checkout / "permuter.py"), str(out), *perm_args]
    if stream:
        return subprocess.call(cmd, env=env)

    env["PYTHONUNBUFFERED"] = "1"
    before = {p.name for _, p in _output_dirs(out)}
    log_path = out / "permuter.log"
    started = time.monotonic()
    last_progress = started
    saw_base = False
    best_run_score: int | None = None
    stop_reason: str | None = None
    with log_path.open("wb") as log_file:
        proc = subprocess.Popen(cmd, env=env, stdout=log_file, stderr=subprocess.STDOUT,
                                stdin=subprocess.DEVNULL, start_new_session=True)
        try:
            while proc.poll() is None:
                now = time.monotonic()
                if not saw_base:
                    try:
                        with log_path.open("rb") as f:
                            head = f.read(8192)
                        m = _LOG_BASE.search(head)
                        if m:
                            saw_base = True
                            base_seen = int(m.group(1))
                            best_run_score = base_seen if best_run_score is None else min(best_run_score, base_seen)
                            last_progress = now
                    except OSError:
                        pass
                for (score, _), p in _output_dirs(out):
                    if p.name in before:
                        continue
                    if best_run_score is None or score < best_run_score:
                        best_run_score = score
                        last_progress = now
                if timeout > 0 and (now - started) >= timeout:
                    stop_reason = f"timeout ({timeout:g}s)"
                    _terminate_group(proc)
                    break
                if stall > 0 and (now - last_progress) >= stall:
                    stop_reason = f"stalled ({stall:g}s without improvement)"
                    _terminate_group(proc)
                    break
                time.sleep(poll_interval)
        except KeyboardInterrupt:
            stop_reason = "interrupted"
            _terminate_group(proc)
        proc.wait()

    elapsed = time.monotonic() - started
    parsed = parse_permuter_log(log_path.read_bytes() if log_path.is_file() else b"")
    all_outs = _output_dirs(out)
    new_outs = [(s, p) for s, p in all_outs if p.name not in before]
    best_new = new_outs[0] if new_outs else None
    base_val = parsed["base_score"]
    # Improvement trajectory from log and any new strictly-better outputs.
    improvements = list(parsed["improvements"])
    if best_new and (base_val is None or best_new[0][0] < base_val):
        if not improvements or best_new[0][0] < improvements[-1]:
            improvements.append(best_new[0][0])
    if best_new:
        best_val = best_new[0][0] if base_val is None else min(base_val, best_new[0][0])
    else:
        best_val = base_val

    matched_zero = parsed["found_zero"] or (best_new is not None and best_new[0][0] == 0)
    if matched_zero:
        stop_reason = "matched (score 0)"
        rc = 0
    elif stop_reason == "interrupted":
        rc = 130
    elif stop_reason is not None:
        rc = 0
    elif proc.returncode == 0:
        stop_reason = "finished (exhausted)"
        rc = 0
    else:
        stop_reason = f"permuter error (exit {proc.returncode})"
        rc = proc.returncode or 2

    iters = parsed["iterations"]
    errors = parsed["errors"]
    if iters is None:
        iter_s = "n/a"
        err_s = "n/a"
    else:
        iter_s = f"{iters:,}"
        pct = (100.0 * errors / iters) if iters else 0.0
        err_s = f"{errors:,} ({pct:.1f}%)"
    imp_s = f"{len(improvements)} ({' -> '.join(str(x) for x in improvements)})" if improvements else "0"
    print(f"permuter: base={base_val if base_val is not None else '?'}  "
          f"best={best_val if best_val is not None else '?'}  "
          f"improvements={imp_s}  iters={iter_s}  errors={err_s}  "
          f"elapsed={elapsed:.1f}s  stopped={stop_reason}")
    print(f"log: {_rel(log_path)}")

    if rc not in (0, 130):
        if parsed["tail"]:
            print("\n".join(parsed["tail"]), file=sys.stderr)
        return rc

    if best_new and (base_val is None or best_new[0][0] < base_val or best_new[0][0] == 0):
        cand_dir = best_new[1]
        cand_src = cand_dir / "source.c"
        print(f"output: {_rel(cand_src)}")
        rep, err = strict_score_candidate(out, cand_src)
        if rep is not None:
            print(f"strict: {rep['verdict']}  score={rep.get('score')}  "
                  f"exact={rep.get('exact_insns')}/{rep.get('target_insns')}  mine_insns={rep.get('mine_insns')}")
        else:
            print(f"strict: ERROR ({err})")
        if diff_lines > 0:
            try:
                meta = json.loads((out / "permute.json").read_text())
                sym = meta.get("compiled_symbol") or meta["name"]
                meta_name = meta["name"]
                base_file = out / "base_plain.c" if (out / "base_plain.c").is_file() else out / "base.c"
                lines = permute_review.short_review(
                    sym, base_file.read_text(errors="replace"), cand_src.read_text(errors="replace"),
                    max_diff_lines=diff_lines,
                    cmd_hint=f"python3 tools/permute_review.py {meta_name} {cand_dir.name}")
                for ln in lines:
                    print(ln)
            except (OSError, ValueError, KeyError):
                pass
        if rep is not None and rep.get("verdict") == "MATCH" and rep.get("returncode") == 0:
            try:
                meta_name = json.loads((out / "permute.json").read_text())["name"]
            except (OSError, ValueError, KeyError):
                meta_name = out.name
            print(f"next: port {_rel(cand_src)} into the unit source, then verify_fn.py {meta_name} "
                  "--build --strict-symbols")
    elif best_new:
        print(f"output: {_rel(best_new[1] / 'source.c')} (tied base score {base_val})")
    elif all_outs:
        prior_score, prior_dir = all_outs[0]
        print(f"output: none new (prior best: score {prior_score[0]} at {_rel(prior_dir / 'source.c')})")
    else:
        print("output: none")
    return rc


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("name", help="retail function name in symbols.txt")
    ap.add_argument("--source", type=Path, help="candidate C file (default: best ledger snapshot or unit source)")
    ap.add_argument("--body", type=Path, metavar="FILE",
                    help="splice this draft definition into the source (as score_fn.py --body does); "
                         "focus markers may sit in it")
    ap.add_argument("--compiled-symbol", help="symbol emitted by the source if it differs")
    ap.add_argument("--out", type=Path, help="directory (default work/permute/NAME)")
    ap.add_argument("--ledger", type=Path, default=shared_work.ledger_dir())
    ap.add_argument("--force", action="store_true", help="replace an existing directory")
    ap.add_argument("--run", action="store_true", help="start the permuter; arguments after -- pass through")
    ap.add_argument("-j", "--jobs", type=int,
                    help="permuter workers for --run (default: shared jobs.default_jobs())")
    ap.add_argument("--timeout", type=float, default=DEFAULT_TIMEOUT,
                    help=f"wall-clock limit in seconds for --run (default {DEFAULT_TIMEOUT:g}; 0: no limit)")
    ap.add_argument("--stall", type=float, default=DEFAULT_STALL,
                    help=f"stop --run after this many seconds without improvement (default {DEFAULT_STALL:g}; 0: never)")
    ap.add_argument("--stream", action="store_true",
                    help="stream raw permuter output directly instead of logging to permuter.log")
    ap.add_argument("--diff-lines", type=int, default=DEFAULT_DIFF_LINES,
                    help=f"max body diff lines printed after --run (default {DEFAULT_DIFF_LINES}; 0: skip)")
    args, extra = ap.parse_known_args(argv)
    if extra and extra[0] == "--":
        extra = extra[1:]
    if extra and not args.run:
        ap.error(f"unrecognized arguments: {' '.join(extra)}")
    out = (args.out or ROOT / "work" / "permute" / args.name).resolve()
    missing = score_fn.missing_toolchain("prodg")
    if missing:
        print("error: toolchain not bootstrapped; run bash tools/bootstrap.sh", file=sys.stderr)
        return 2
    rel = _rel(out)
    fresh_input = bool(args.force or args.body or args.source)
    reuse = args.run and not fresh_input and (out / "settings.toml").is_file()
    rep = None
    if not reuse:
        if args.run and fresh_input and not args.force:
            kept = keep_outputs(args.name, out)
            if kept:
                print(f"kept the previous run's outputs in {_rel(kept)}")
        try:
            meta = setup(args.name, out, args.source, args.compiled_symbol, args.ledger.resolve(),
                         force=bool(args.force or (args.run and fresh_input)), body=args.body)
            rep = base_score(out)
        except (vf.ToolError, ValueError, OSError) as e:
            print(f"error: {e}", file=sys.stderr)
            return 2
        if meta.get("focus") == "block":
            focus_note = f", focus on the first differing block ({meta['focus_regions']} region)"
        elif meta["focus_regions"]:
            focus_note = f", {meta['focus_regions']} focus region(s)"
        else:
            focus_note = ", whole-function focus"
        print(f"wrote {rel} (base from {meta['base_source']}, target {meta['target_object']}{focus_note})")
        print(f"base: {rep['verdict']}  score={rep.get('score')}  "
              f"exact={rep.get('exact_insns')}/{rep.get('target_insns')}  mine_insns={rep.get('mine_insns')}")
        for w in warnings(rep, meta):
            print(f"warning: {w}")
    if args.run:
        if rep is not None and rep.get("verdict") == "MATCH" and not args.stream:
            print("base is already a strict MATCH; skipping permuter.")
            return 0
        return run_permuter(out, extra, jobs=args.jobs, timeout=args.timeout, stall=args.stall,
                            stream=args.stream, diff_lines=args.diff_lines)
    print(f"next: python3 tools/permute_setup.py {args.name} --run")
    return 0


if __name__ == "__main__":
    sys.exit(main())
