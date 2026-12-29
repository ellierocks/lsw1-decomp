#!/usr/bin/env python3
"""Fast compile-and-score for one function: the inner loop of agent search.

Compiles a single C file straight to a temporary object (no configure, no
ninja, no ledger) and scores one function with the strict verifier. Use it
for many cheap attempts; use `hillclimb.py try` to record a candidate worth
keeping and `verify_fn.py --build --strict-symbols` for acceptance.

    python3 tools/score_fn.py NuVecScale src/numath/nuvec.c
    python3 tools/score_fn.py fn_80181374 scratch.c --compiled-symbol GXInitTexObj --compiler sdk \\
        -I ../dolsdk2004/include
    python3 tools/score_fn.py NuVecScale scratch.c --compile-only -o out.o   # permuter compile step

Output is one line: verdict, score (lower is better, same order as
hillclimb.py), exact instructions and the first difference. `--diff` adds the
bounded TARGET/MINE hunks (`!!` marks differences, `--full-diff` shows every row). `--diff-json`
prints that same first `!!` row, then a compact summary of
`objdiff-cli diff --format json` (mismatch ranges, a kind for each difference,
and the first differing block). If objdiff-cli is missing or fails,
`--diff-json` prints that fact and the `--diff` listing. Neither flag is
acceptance; `verify_fn.py --strict-symbols` is.
`--body FILE`
scores FILE in place of NAME's definition without editing SOURCE (`--apply`
writes it back on a strict MATCH), so one unit source can host many trials.
Repeat `--body` to compare candidates, e.g. `--body a.c --body b.c --diff`.
The first lowest score wins the diff and exit code (2 if all fail).
When SOURCE has no definition of NAME yet, the body is appended instead, so a
new function never needs a placeholder or a cleanup pass after a plateau. Top-level
`extern` declarations and `struct NAME { ... };` definitions in the body that SOURCE already
declares are dropped (SOURCE's version wins), so a draft that carries m2c's guessed prototypes
does not fail on a conflicting redeclaration:

    python3 tools/score_fn.py fn_X src/auto/u.c --body /tmp/try.c --diff --apply

During a timed sprint (`work/sprint_timing.json` active) the result line ends
with the measured active seconds (idle gaps over 15 min are not counted). With a sprint
baseline, any scored function is added to the saved queue if absent, unless
`--no-queue` is passed for an automatic scan. A mismatch at 95% exact or better also prints
NEAR MISS with a pointer to common near-miss causes.

`--json` prints
the full verifier report with the score added. Exit codes follow verify_fn.py:
0 match, 1 mismatch, 2 error, 3 code match with unverified references.

Compilers:
    prodg  ProDG 3.9.3 with configure.py's cflags_prodg (game code, default)
    sn     ProDG 3.9.3 with configure.py's cflags_sn_libc (SN runtime, src/sn; the default
           for sources under src/sn/)
    sdk    MWCC GC/1.2.5n with dolsdk2004 release flags (Dolphin SDK units)
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import subprocess
import sys
import tempfile
import time
from dataclasses import dataclass, field
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import prodg_cc  # noqa: E402
import verify_fn as vf  # noqa: E402
from hillclimb import score  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / "build"
PRODG_VERSION = "ProDG/3.9.3"
PRODG_FLAGS = ["-O2", "-I", "src", "-I", "include", "-I", "build/GL5E4F/include",
               "-DBUILD_VERSION=0", "-DVERSION_GL5E4F", "-DNDEBUG=1"]
SDK_FLAGS = ["-nodefaults", "-proc", "gekko", "-fp", "hard", "-Cpp_exceptions", "off",
             "-enum", "int", "-char", "unsigned", "-warn", "pragmas", "-requireprotos",
             "-pragma", "cats off", "-O4,p", "-inline", "auto", "-D__GEKKO__",
             "-DSDK_REVISION=1", "-DRELEASE"]

# configure.py's cflags_sn_libc (newlib/libgcc under src/sn): -fno-common, -G 1024 and the
# ngccc target defines change code generation, and the game include dirs would shadow
# newlib's headers. tests/test_score_fn_sn.py keeps this in step with configure.py.
SN_FLAGS = ["-O2", "-mfast-cast", "-fno-common", "-G", "8", "-I", "src/sn/include", "-DNDEBUG=1", "-DMB_CAPABLE",
            "-D__GNUC__=2", "-D__GNUC_MINOR__=95", "-DPPC", "-D__PPC__", "-D__PPC",
            "-D__CHAR_UNSIGNED__", "-D_BIG_ENDIAN", "-D__BIG_ENDIAN__", "-D__PTRDIFF_TYPE__=int",
            "-D__SIZE_TYPE__=unsigned", "-D_CALL_SYSV", "-D__SN__", "-DSN_TARGET_NGC",
            "-D__NOASMPP__", "-D_LANGUAGE_C", "-D__LANGUAGE_C", "-DLANGUAGE_C"]
SN_SOURCE_DIR = ROOT / "src" / "sn"
SN_UNIT_FLAGS: list[str] | None = None  # main(): the scored unit's build.ninja cflags


def default_compiler(source: Path) -> str:
    """`sn` for a source under src/sn/, else `prodg`."""
    return "sn" if source.resolve().is_relative_to(SN_SOURCE_DIR) else "prodg"


MW_VERSION = "1.2.5n"
MW_FLAGS = SDK_FLAGS


def missing_toolchain(compiler: str) -> list[Path]:
    needed = [BUILD / "tools" / "wibo", BUILD / "tools" / "dtk_patched"]
    if compiler in ("prodg", "sn"):
        needed += [BUILD / "compilers" / PRODG_VERSION / "cc1.exe", BUILD / "binutils" / "powerpc-eabi-as"]
    else:
        needed += [BUILD / "compilers" / "GC" / MW_VERSION / "mwcceppc.exe"]
    return [p for p in needed if not p.exists()]


def unit_prodg_flags(source: Path, ninja: Path | None = None) -> list[str] | None:
    """cflags of SOURCE's ProDG build edge in build.ninja, or None.

    SN runtime units add per-library flags to cflags_sn_libc (libsn's `-G 0`, libm's
    `-msafe-sda`), and `-G` alone moves every global between sda21 and lis/addi
    addressing, so `--compiler sn` scores with the unit's own flags when it has an edge.
    """
    import shlex
    ninja = ninja or ROOT / "build.ninja"
    try:
        rel = source.resolve().relative_to(ROOT).as_posix()
        lines = ninja.read_text().replace("$\n", "").splitlines()
    except (OSError, ValueError):
        return None
    for i, line in enumerate(lines):
        if not (line.startswith("build ") and ": prodg " in line and f" {rel} " in line + " "):
            continue
        for var in lines[i + 1:]:
            if not var.startswith("  "):
                break
            key, _, value = var.strip().partition(" = ")
            if key == "cflags":
                return shlex.split(value)
    return None


def unit_mw_settings(source: Path, ninja: Path | None = None) -> tuple[str, list[str]] | None:
    """(GC version, cflags) of SOURCE's mwcc build edge in build.ninja, or None.

    A unit can pin its own compiler (configure.py's per-object `mw_version`, e.g. HVQM4 on
    GC/1.2.5), and its cflags carry the include dirs and `-lang=c`, so scoring an SDK unit
    source with these settings reproduces the build instead of the generic SDK defaults.
    """
    import shlex
    ninja = ninja or ROOT / "build.ninja"
    try:
        rel = source.resolve().relative_to(ROOT).as_posix()
        lines = ninja.read_text().replace("$\n", "").splitlines()
    except (OSError, ValueError):
        return None
    for i, line in enumerate(lines):
        if not (line.startswith("build ") and ": mwcc " in line and f" {rel} " in line + " "):
            continue
        version = flags = None
        for var in lines[i + 1:]:
            if not var.startswith("  "):
                break
            key, _, value = var.strip().partition(" = ")
            if key == "mw_version":
                version = value.strip().removeprefix("GC/")
            elif key == "cflags":
                flags = shlex.split(value)
        if version and flags:
            return version, flags
    return None


STAGE_TIMEOUT: float | None = None  # seconds per SDK stage; sweep.py's workers set it


def run(cmd: list[str]) -> str:
    r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, timeout=STAGE_TIMEOUT)
    if r.returncode == 0:
        return ""
    return error_tail((r.stdout + r.stderr).strip())


# The random temporary directory in compiler paths (`Z:/tmp/score_fn_x1y2/u.c:5:`).
TMP_DIR = re.compile(r"(?:\b[A-Za-z]:)?[^\s:'\"`]*?score_fn_[A-Za-z0-9_]+[/\\]")


ERROR_TAIL = 1500


def error_lines(out: str) -> str:
    # A unit's warnings can bury the error past the tail kept here; report errors first.
    # The temporary directory goes before the cut, which could otherwise split its name.
    out = TMP_DIR.sub("", out)
    errors = [ln for ln in out.splitlines() if ": warning:" not in ln and "In function" not in ln]
    return "\n".join(errors) or out


def known_error(reducer) -> str:
    """A reduced compile's diagnostics when they read as the full unit's would. The full text
    can add an "At top level" line, so one near the cut in error_tail is left to it."""
    text = error_lines(reducer.error.strip()) if reducer and reducer.error else ""
    return text if len(text) < ERROR_TAIL - 100 else ""


def same_errors(reduced: str, full: str) -> bool:
    """The same diagnostics; warnings elsewhere in the unit decide the "At top level" lines."""
    a, b = ([ln for ln in text.splitlines() if "At top level" not in ln] for text in (reduced, full))
    return a == b


def error_tail(out: str) -> str:
    text = error_lines(out)
    tail = text[-ERROR_TAIL:]
    if len(text) > ERROR_TAIL and "\n" in tail:  # whole lines only: no `cn.c:374` fragments
        tail = tail[tail.index("\n") + 1:]
    return tail or "failed"


def compile_source(source: Path, out: Path, compiler: str, extra: list[str],
                   diagnostics: Path | None = None, cc1_native: Path | None = None) -> str:
    if compiler in ("prodg", "sn"):
        diagnostic_args = ["--diagnostics-dir", str(diagnostics)] if diagnostics else []
        if cc1_native:
            diagnostic_args += ["--cc1-native", str(cc1_native)]
        try:  # in-process: one interpreter start less per score (prodg_cc is thread-safe)
            prodg_cc.compile_c([
                "--compiler", str(BUILD / "compilers" / PRODG_VERSION),
                "--as-bin", str(BUILD / "binutils" / "powerpc-eabi-as"),
                "--dtk", str(BUILD / "tools" / "dtk_patched"),
                "--wibo", str(BUILD / "tools" / "wibo"),
                *diagnostic_args, *(SN_UNIT_FLAGS or SN_FLAGS if compiler == "sn" else PRODG_FLAGS), *extra, "-c", str(source), "-o", str(out)], cwd=ROOT)
        except prodg_cc.CompileError as e:
            return error_tail(str(e).strip())
        return ""
    raw = out.with_suffix(".raw.o")
    inc = []
    for f in extra:
        inc.append("-i" if f == "-I" else f.replace("-I", "-i", 1) if f.startswith("-I") else f)
    err = run([str(BUILD / "tools" / "wibo"), str(BUILD / "compilers" / "GC" / MW_VERSION / "mwcceppc.exe"),
               *MW_FLAGS, *([] if "-I-" in MW_FLAGS else ["-I-"]), *inc, "-c", str(source), "-o", str(raw)])
    return err or run([str(BUILD / "tools" / "dtk_patched"), "elf", "fixup", str(raw), str(out)])


def reduced_compile(reducer, text: str, symbol: str, source: Path, obj: Path, extra: list[str]) -> str | None:
    """fast_unit.Reducer.compile with this tool's ProDG toolchain and flags."""
    wibo, version = str(BUILD / "tools" / "wibo"), BUILD / "compilers" / PRODG_VERSION
    tools = prodg_cc.Toolchain([wibo, str(version / "CPP.exe")], [wibo, str(version / "cc1.exe")],
                               BUILD / "binutils" / "powerpc-eabi-as", BUILD / "tools" / "dtk_patched", ROOT)
    return reducer.compile(text, symbol, [*PRODG_FLAGS, *extra], source, obj, tools)


def reports_agree(reduced: tuple | None, full: tuple | None) -> bool:
    """Whether a reduced compile's (exit code, report, codegen hash) stands for the full unit's.

    A full match can rest on whole-unit proof a reduced object cannot give, so when both have
    every instruction right only the code must agree; those are always scored in full."""
    if not reduced or not full:
        return False
    if reduced[2] is None or reduced[2] != full[2]:
        return False
    if reduced[0] != vf.EXIT_MISMATCH and full[0] != vf.EXIT_MISMATCH:
        return True
    return reduced[0] == full[0] and reduced[1]["verdict"] == full[1]["verdict"] and score(reduced[1]) == score(full[1])


def timer_suffix(timing: Path = ROOT / "work" / "sprint_timing.json") -> str:
    """Measured active seconds of a running sprint timer, or nothing when none is running.

    A score run is an activity event: the gap since the previous event counts toward active
    time only up to the idle cap (15 min; $LSW1_IDLE_CAP or `sprint_finish.py --idle-cap`).
    """
    from sprint_metrics import active_seconds, record_activity
    state = record_activity(timing)
    if state is None:
        return ""
    return f"  [active {active_seconds(state):.0f}s]"


def note_queue(name: str, baseline: Path = ROOT / "work" / "sprint_baseline.json") -> None:
    """Append a scored function to the saved sprint queue (no-op without a sprint baseline)."""
    from sprint_metrics import queue_add
    if queue_add(baseline, [name]):
        print(f"queue: added {name} to the sprint queue", file=sys.stderr)


_STRUCT_DEF = re.compile(r"^struct\s+(\w+)\s*\{(?:[^{}]|\{[^{}]*\})*\};[ \t]*\n?", re.M)
# `extern T (*name)(...)` names a function pointer; otherwise the first identifier followed by
# `[`, `;` or a parameter list (not `(*`) is the declared name.
_EXTERN = re.compile(r"^extern\b[^;{]*?(?:\(\s*\*\s*(\w+)\s*\)[^;{]*;|\b(\w+)\s*(?:;|(?:\[|\((?!\s*\*))[^;{]*;))"
                     r"[ \t]*\n?", re.M)


def _declares(text: str, ident: str) -> bool:
    """True when an unindented line of `text` declares or defines `ident` at file scope."""
    pat = re.compile(rf"^(?![ \t#/*]).*\b{re.escape(ident)}\s*[\[(;)]", re.M)
    return bool(pat.search(text))


def drop_redeclared(context: str, body: str) -> tuple[str, list[str]]:
    """Remove body-level externs and struct definitions that `context` already declares."""
    dropped: list[str] = []

    def struct(m):
        if re.search(rf"^struct\s+{m.group(1)}\s*\{{", context, re.M):
            dropped.append(f"struct {m.group(1)}")
            return ""
        return m.group(0)

    def extern(m):
        ident = m.group(1) or m.group(2)
        if _declares(context, ident):
            dropped.append(ident)
            return ""
        return m.group(0)

    body = _STRUCT_DEF.sub(struct, body)
    return _EXTERN.sub(extern, body), dropped


BENCH_SOURCE_ENV = "LSW1_BENCH_SOURCE"


def codegen_hash(obj: Path, symbol: str) -> str | None:
    """Short hash of SYMBOL's compiled bytes in OBJ (relocations unresolved), or None.

    Two source edits with the same hash are the same hypothesis as far as the oracle can
    tell, so tools/workflow_metrics.py counts distinct hashes, not raw attempts."""
    try:
        elf = vf.Elf(obj)
        sym = elf.find_function(symbol)
        if sym is None:
            return None
        data = elf.section_bytes(elf.sections[sym.shndx])
        return hashlib.sha1(data[sym.value:sym.value + elf.symbol_extent(sym)]).hexdigest()[:12]
    except (vf.ToolError, OSError, IndexError, ValueError):
        return None


def plateau_notice(name: str) -> None:
    """Say when this run's distinct candidates for NAME stopped raising its best score. Hand
    scores only: a search tool's scores are its own loop and stay quiet."""
    if os.environ.get(BENCH_SOURCE_ENV):
        return
    try:
        import sprint_bench
        from sprint_metrics import plateau
        p = plateau(sprint_bench.load(), name)
    except (OSError, ValueError, ImportError):
        return
    if p:
        print(f"PLATEAU: {p['distinct']} distinct candidates; best {p['best']}/{p['target']} unchanged for the "
              f"last {p['since']}. Park it (sprint_finish.py --parked) or try a new hypothesis class "
              "(docs/sprint_workflow.md#matching-brief), and move to the next function.")


def error_class(text: str) -> str:
    """The first compiler error of TEXT with its location and quoted names removed, so bench
    ERROR events group by kind ("`X' undeclared ...") rather than by symbol (gap 25)."""
    lines = [line.strip() for line in text.splitlines() if line.strip()]
    line = next((x for x in lines if re.search(r"\berror\b", x, re.I)), lines[-1] if lines else "")
    line = re.sub(r"^\S*?:\d+:(?:\d+:)?\s*(?:error:\s*)?", "", line)
    line = re.sub(r"[`'\"‘][^`'\"’]*['\"’]", "X", line)
    return re.sub(r"\b0x[0-9a-fA-F]+\b|\b\d+\b", "N", line)[:120]


BENCH_CONTEXT_ENV = {  # lineage a search or replay tool passes to each scored attempt
    "parent": "LSW1_BENCH_PARENT",        # source hash of the candidate this one was derived from
    "seed": "LSW1_BENCH_SEED",            # source hash (or path) of the seed the search started from
    "transform": "LSW1_BENCH_TRANSFORM",  # the rule or edit that produced this candidate
    "origin": "LSW1_BENCH_ORIGIN",        # where the seed came from (ledger row, farm output, draft)
    "rule_class": "LSW1_BENCH_RULE_CLASS",  # the mismatch class the transform was chosen for
}


def source_hash(text: str) -> str:
    """First 16 hex digits of the SHA-256 of the exact text compiled. hillclimb ledgers and
    replay reports store the full digest of the same text, so logs reconcile by prefix."""
    return hashlib.sha256(text.encode()).hexdigest()[:16]


def bench_note(name: str, verdict: str, exact: int = 0, target: int = 0,
               seconds: float | None = None, codegen: str | None = None, error: str | None = None,
               **fields) -> None:
    """Record one scored attempt for tools/sprint_bench.py (no-op without a started run).

    `source` says who scored it: `manual` unless a search tool set $LSW1_BENCH_SOURCE
    (variant_search, order_search, replay_candidates, sweep, permuter, hillclimb), so
    compile-error rates and hypothesis counts can be split between hand edits and
    mechanical searches. Every event carries a unique `id`, so a log merged from copies
    or written by concurrent workers counts each attempt once. FIELDS adds the source hash
    (`src`), compiler, phase seconds and the queue flag; lineage comes from BENCH_CONTEXT_ENV."""
    import uuid
    extra = {"source": os.environ.get(BENCH_SOURCE_ENV) or "manual", "id": uuid.uuid4().hex[:12]}
    if seconds is not None:
        extra["seconds"] = round(seconds, 2)
    if codegen:
        extra["codegen"] = codegen
    if error:
        extra["error"] = error
    for key, env in BENCH_CONTEXT_ENV.items():
        if os.environ.get(env):
            extra[key] = os.environ[env]
    extra.update({k: v for k, v in fields.items() if v is not None})
    try:
        import sprint_bench
        sprint_bench.append("score", name=name, verdict=verdict, exact=exact, target=target, **extra)
    except (OSError, ValueError):
        pass


def classify_note(report, target, mine) -> str | None:
    """The first divergence's mismatch class for the bench event, or None when the
    classifier is unavailable or abstains. Diagnosis only; never acceptance."""
    try:
        import mismatch_classify
    except ImportError:
        return None
    try:
        result = mismatch_classify.classify_functions(report, target, mine)
    except Exception:  # a classifier bug must not cost the attempt its score
        return None
    return None if result.get("abstain") else result.get("class")


def function_extern(text: str, name: str, body: str) -> str:
    """Turn SOURCE's data-style `extern T name[];` into a declaration of the function `body` defines.

    Units reference callbacks they have not decompiled yet (parse tables, function-pointer
    arguments) as `extern s32 fn_X[];`; defining fn_X then fails as "redeclared as different
    kind of symbol". Either form takes the same `@ha/@l` address, so the codegen is unchanged.
    """
    decl = re.compile(rf"^extern\b[^;(){{}}=]*\b{re.escape(name)}\s*\[\s*\]\s*;", re.M)
    if not decl.search(text):
        return text
    sig = re.search(rf"^([^\n;{{}}#]*?\b{re.escape(name)})\s*\(([^;{{}}]*)\)\s*\{{", body, re.M)
    if not sig:
        return text
    head, params = sig.group(1).strip(), " ".join(sig.group(2).split())
    # A struct tag first named in a parameter list would get prototype scope; leave those
    # unprototyped (still compatible with the later definition).
    proto = f"{head}({params});" if not re.search(r"\b(struct|union|enum)\b", params) else f"{head}();"
    return decl.sub(lambda m: proto, text, count=1)


_STATIC_FN = re.compile(r"^static\b[^;{}=]*?\b(\w+)\s*\([^;{}]*\)\s*\{", re.M)


def _static_definitions(text: str) -> dict[str, tuple[int, int]]:
    """File-scope `static` function definitions in TEXT: name -> (start, end) span, end past
    the closing brace and its newline."""
    spans: dict[str, tuple[int, int]] = {}
    for m in _STATIC_FN.finditer(text):
        depth, i = 0, m.end() - 1
        while i < len(text):
            if text[i] == "{":
                depth += 1
            elif text[i] == "}":
                depth -= 1
                if depth == 0:
                    break
            i += 1
        end = i + 1
        if end < len(text) and text[end] == "\n":
            end += 1
        spans.setdefault(m.group(1), (m.start(), end))
    return spans


def merge_static_helpers(text: str, body: str) -> tuple[str, str, list[str]]:
    """Move BODY's `static` helpers (inline allocators, lookups) over TEXT's same-named ones.

    A body rescored after its draft was appended to the unit carries the helper twice, and
    cc1 rejects the redefinition. The body's copy is the hypothesis, so it replaces the unit's
    definition in place (callers above it keep compiling) and leaves the body."""
    have = _static_definitions(text)
    moved: list[str] = []
    for name, (b0, b1) in sorted(_static_definitions(body).items(), key=lambda kv: -kv[1][0]):
        if name not in have:
            continue
        t0, t1 = have[name]
        helper = body[b0:b1]
        if not helper.endswith("\n"):
            helper += "\n"
        text = text[:t0] + helper + text[t1:]
        # Later spans in TEXT shift; recompute before the next replacement.
        have = _static_definitions(text)
        body = body[:b0] + body[b1:]
        moved.append(name)
    return text, body, moved


@dataclass
class _BodyNotes:
    declarations: set[str] = field(default_factory=set)
    helpers: set[str] = field(default_factory=set)

    def show(self, full=False):
        parts = []
        for label, names in (("reused SOURCE declarations", self.declarations),
                             ("replaced static helpers", self.helpers)):
            if names:
                detail = ", ".join(sorted(names)) if full else str(len(names))
                parts.append(f"{label}: {detail}")
        if parts:
            hint = "" if full else " (score_fn.py --full-diff lists names)"
            print("note: " + ", ".join(parts) + hint, file=sys.stderr)


def splice_body(text: str, name: str, body: str, *, full=False, notes: _BodyNotes | None = None) -> str:
    from variant_search import VariantError, find_function
    body = body.strip("\n")
    text = function_extern(text, name, body)
    text, body, moved = merge_static_helpers(text, body)
    # Keep offsets intact while hiding definitions in literal disabled branches.
    # A parked draft under #if 0 must not swallow the replacement candidate.
    lines = text.splitlines(keepends=True)
    visible = []
    branches: list[tuple[bool, bool]] = []
    for line in lines:
        directive = re.match(r"^[ \t]*#\s*(if|ifdef|ifndef|else|elif|endif)\b(.*)", line)
        if directive:
            op, value = directive.groups()
            if op == "if":
                branches.append((value.strip() == "0", value.strip() == "1"))
            elif op in ("ifdef", "ifndef"):
                branches.append((False, False))
            elif op in ("else", "elif") and branches:
                _, taken = branches[-1]
                condition = value.strip()
                disabled = taken or (op == "elif" and condition == "0")
                branches[-1] = (disabled, taken or op == "else" or condition == "1")
            elif op == "endif" and branches:
                branches.pop()
        visible.append("".join("\n" if c == "\n" else " " for c in line)
                       if any(disabled for disabled, _ in branches) else line)
    masked = "".join(visible)
    try:
        fn = find_function(masked, name)
        start = len(fn.before)
        end = len(masked) - len(fn.tail)
        context = masked[:start] + masked[end + 1:]
    except VariantError:
        fn, context = None, masked
    forwards = []
    if fn is not None:
        # A declaration below the replaced definition cannot type its new calls.
        # Retain SOURCE's type, rather than the draft's guessed extern, before use.
        later = {m.group(1) or m.group(2): text[m.start():m.end()]
                 for m in _EXTERN.finditer(masked) if m.start() > end}
        for m in _EXTERN.finditer(body):
            ident = m.group(1) or m.group(2)
            if ident in later and not _declares(masked[:start], ident):
                forwards.append(later.pop(ident).rstrip())
    body, dropped = drop_redeclared(context, body)
    if notes is None:
        _BodyNotes(set(dropped), set(moved)).show(full)
    else:
        notes.declarations.update(dropped)
        notes.helpers.update(moved)
    body = body.strip("\n")
    if forwards:
        body = "\n".join(forwards) + "\n\n" + body
    if fn is not None:
        return text[:start] + body + text[end + 1:]
    return text.rstrip("\n") + "\n\n" + body + "\n"


DIFF_BYTES = 3072


def _verifier_listing(report, target, mine, target_path: Path, obj: Path, full=False) -> list[str]:
    """Use the strict alignment. Offsets are function-relative, like dtk's loc_X labels."""
    notes: list[str] = []
    tdis = vf.disassemble(target_path, target, notes, "target")
    mdis = vf.disassemble(obj, mine, notes, "mine")

    def labels(dis):
        return {int(label, 16) for asm in dis or () for label in re.findall(r"\bloc_([0-9A-F]+)\b", asm)}

    tlabels, mlabels = labels(tdis), labels(mdis)

    def cell(func, dis, i, destinations):
        if i is None:
            return "-"
        asm = dis[i] if dis is not None else f"{func.insns[i].word:08X}"
        offset = 4 * i
        address = f"loc_{offset:X}:" if offset in destinations else f"{offset:04X}"
        return f"{address} {asm}"

    rows = report.rows
    changes = {i for i, row in enumerate(rows) if row[2] not in ("ok", "mapped")}
    lines = [f"   {'TARGET':<32} MINE"]
    size = len(lines[0]) + 1
    shown = mismatches = 0
    previous = -1
    for i, (ti, mi, kind, _) in enumerate(rows):
        if not full and not any(j in changes for j in (i - 1, i, i + 1)):
            continue
        left, right = cell(target, tdis, ti, tlabels), cell(mine, mdis, mi, mlabels)
        mark = {"ok": "  ", "mapped": "~ "}.get(kind, "!!")
        line = f"{mark} {left:<32} {right}"
        if i in changes:
            line += f" [{kind}]"
        gap = i > previous + 1
        size += len(line.encode()) + 1 + (4 if gap else 0)
        if not full and size > DIFF_BYTES - 96:
            break
        if gap:
            lines.append("...")
        lines.append(line)
        previous = i
        shown += 1
        mismatches += i in changes
    if shown < len(rows):
        lines.append(f"... omitted {len(rows) - shown} rows ({len(changes) - mismatches} mismatches)"
                     " · --full-diff shows all")
    return lines


def _compact_diff(name: str, compiled_symbol: str | None, target: Path,
                  obj: Path) -> tuple[str | None, str | None]:
    """Return the summary or the reason for falling back to the verifier listing."""
    import importlib
    compact = importlib.import_module("objdiff_compact")
    payload, err = compact.load_diff(target, obj)
    if err:
        return None, err
    try:
        summary = compact.summarize(payload, name, mine_name=compiled_symbol or name)
    except compact.CompactError as exc:
        return None, str(exc)
    return compact.format_summary(summary), None


def main(argv=None, *, load_symbols=None, reducer=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("name", help="retail function name in symbols.txt")
    ap.add_argument("source", type=Path, help="C file to compile")
    ap.add_argument("--compiled-symbol", help="symbol emitted by the source if it differs")
    ap.add_argument("--compiler", choices=("prodg", "sn", "sdk"),
                    help="default: sdk when SOURCE has an mwcc edge in build.ninja (an SDK or "
                         "middleware unit, e.g. HVQM4), sn for a source under src/sn/, else prodg")
    ap.add_argument("-I", dest="includes", action="append", default=[], help="extra include dir")
    ap.add_argument("-D", dest="defines", action="append", default=[], help="extra define")
    ap.add_argument("--mw-version", metavar="VER",
                    help="with --compiler sdk: directory under build/compilers/GC (default: the unit's "
                         "build.ninja mw_version, else 1.2.5n)")
    ap.add_argument("--mw-flags", metavar="FLAGS",
                    help="with --compiler sdk: replace the flags (default: the unit's build.ninja cflags, "
                         "else the dolsdk2004 release flags; shell-quoted string)")
    ap.add_argument("--compile-only", action="store_true", help="only compile (needs -o)")
    ap.add_argument("-o", type=Path, help="keep the object here")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--no-queue", action="store_true",
                    help="score an automatic scan without adding to the selected sprint queue; the attempt "
                         "is still logged to an open bench run (tagged by $LSW1_BENCH_SOURCE)")
    ap.add_argument("--no-bench", action="store_true",
                    help="do not log this attempt to the open bench run (tests and replays of old logs)")
    ap.add_argument("--body", type=Path, metavar="FILE", action="append", default=[],
                    help="score FILE (a full definition of NAME, plus any new externs above it) in place of "
                         "NAME's definition in SOURCE; repeat for best-of-many scoring")
    ap.add_argument("--apply", action="store_true",
                    help="with --body: write the replacement into SOURCE when the result is a strict MATCH")
    ap.add_argument("--diff", action="store_true",
                    help="also print the verifier's side-by-side listing (mismatched rows plus context)")
    ap.add_argument("--full-diff", action="store_true",
                    help="show every aligned row and list reused declarations")
    ap.add_argument("--diff-json", action="store_true",
                    help="print a compact objdiff JSON summary instead of the --diff listing; "
                         "fall back to that listing if objdiff-cli is unavailable")
    ap.add_argument("--diagnostics-dir", type=Path, help="new directory for ProDG RTL dumps and logs")
    ap.add_argument("--cc1-native", type=Path,
                    help="evaluate a source-built cc1 (tools/sn-gcc/build.sh); with GDBG=1/LADBG=1 and "
                         "a diagnostics build its allocation trace lands in compiler.log")
    args = ap.parse_args(argv)
    global MW_VERSION, MW_FLAGS, SN_UNIT_FLAGS
    import shlex
    unit = unit_mw_settings(args.source) if args.compiler in (None, "sdk") else None
    if args.compiler is None:  # sweep.py and other callers pass no --compiler for SDK units
        args.compiler = "sdk" if unit else default_compiler(args.source)
    MW_VERSION = args.mw_version or (unit[0] if unit else "1.2.5n")
    MW_FLAGS = shlex.split(args.mw_flags) if args.mw_flags else (unit[1] if unit else SDK_FLAGS)
    SN_UNIT_FLAGS = unit_prodg_flags(args.source) if args.compiler == "sn" else None
    extra = [x for d in args.includes for x in ("-I", d)] + [f"-D{d}" for d in args.defines]
    if args.compile_only and not args.o:
        ap.error("--compile-only needs -o")
    if (args.diagnostics_dir or args.cc1_native) and args.compiler == "sdk":
        ap.error("--diagnostics-dir and --cc1-native require --compiler prodg or sn")
    if args.apply and not args.body:
        ap.error("--apply needs --body")
    if args.full_diff:
        args.diff = True
        if args.diff_json:
            ap.error("--full-diff and --diff-json are alternatives")
    bodies = args.body
    for body in bodies:
        if not body.is_file():
            ap.error(f"--body file not found: {body}")
    if len(bodies) > 1 and (args.apply or args.json or args.o or args.diagnostics_dir):
        ap.error("multiple bodies cannot be combined with --apply, --json, -o or --diagnostics-dir")
    missing = missing_toolchain(args.compiler)
    if missing:
        names = ", ".join(str(p) for p in missing)
        print(f"error: toolchain not bootstrapped (missing {names}).\n"
              "Run: bash tools/bootstrap.sh", file=sys.stderr)
        return vf.EXIT_ERROR
    if len(bodies) <= 1:
        args.body = bodies[0] if bodies else None
        return _score_one(args, extra, load_symbols, reducer)

    with tempfile.TemporaryDirectory(prefix="score_batch_") as tmp:
        best = None
        notes = _BodyNotes()
        for body in bodies:
            args.body = body
            # Keep the incumbent object for disassembly only after all scores are in.
            args.o = Path(tmp) / "trial.o"
            trial = _score_one(args, extra, load_symbols, None, notes)
            if trial is None:
                continue
            if best is None or trial.score < best.score:
                best = trial
                if args.diff or args.diff_json:
                    args.o.replace(Path(tmp) / "best.o")
        notes.show(args.full_diff)
        if best is None:
            return vf.EXIT_ERROR
        print(f"best: {best.body}{best.first}")
        if best.code and (args.diff or args.diff_json):
            print(_listing(args, *best.comparison, Path(tmp) / "best.o"))
        return best.code


@dataclass
class _Trial:
    body: Path
    score: list
    code: int
    first: str
    comparison: tuple


def _first_difference(rep):
    if not rep["differences"]:
        return ""
    first = rep["differences"][0]
    where = ""
    if first.get("index_t") is not None:
        where = f" @{first['index_t']}"
    elif first.get("index_m") is not None:
        where = f" @mine {first['index_m']}"
    return f"  first: {first['kind']}{where}: {first.get('detail', '')}"


def _listing(args, report, target, mine, target_path, obj):
    rows = _verifier_listing(report, target, mine, target_path, obj, args.full_diff)
    listing = "\n".join(rows)
    if args.diff_json:
        text, err = _compact_diff(args.name, args.compiled_symbol, target_path, obj)
        if text:
            first = next((row for row in rows if row.startswith("!!")), None)
            strict = "first mismatch: " + first if first else "first mismatch: no strict instruction row"
            return strict + "\n" + text
        return ("note: objdiff compact diff unavailable "
                f"({err}); showing score_fn.py --diff\n{listing}")
    return listing


def _score_one(args, extra, load_symbols, reducer, notes=None):
    batch = notes is not None
    started = time.monotonic()
    log = not args.no_bench and not args.compile_only
    phases: dict[str, float] = {}
    with tempfile.TemporaryDirectory(prefix="score_fn_") as tmp:
        obj = args.o.resolve() if args.o else Path(tmp) / "candidate.o"
        source = args.source.resolve()
        replaced = None
        if args.body:
            replaced = splice_body(source.read_text(), args.compiled_symbol or args.name,
                                   args.body.read_text(), full=args.full_diff, notes=notes)
            source = Path(tmp) / source.name
            source.write_text(replaced)
        try:
            src_hash = source_hash(replaced if replaced is not None else source.read_text())
        except (OSError, UnicodeDecodeError):
            src_hash = None
        attempt = {"src": src_hash, "compiler": args.compiler, "queue": not args.no_queue,
                   "phases": phases}
        text = replaced
        if reducer and args.compiler == "prodg" and not (args.o or args.apply or args.diagnostics_dir
                                                         or args.cc1_native or args.diff or args.diff_json):
            text = text if text is not None else source.read_text()
        else:
            reducer = None
        symbol = args.compiled_symbol or args.name

        def verified(path: Path):
            """(exit code, JSON report, codegen hash, report, target, mine, target path) for PATH."""
            t_verify = time.monotonic()
            try:
                report, target, mine, _, _, target_path, _, _ = vf.verify(argparse.Namespace(
                    name=args.name, compiled_symbol=args.compiled_symbol, object=path,
                    unit=None, target_object=reducer.targets.get(args.name) if reducer else None,
                    no_dol=False, dol=None, quiet=True), load_symbols=load_symbols)
                if reducer:
                    reducer.targets[args.name] = target_path
            finally:
                phases["verify"] = round(phases.get("verify", 0) + time.monotonic() - t_verify, 3)
            return (vf.verification_exit_code(report, strict_symbols=True), vf.report_data(report),
                    codegen_hash(path, symbol) if log or reducer else None, report, target, mine, target_path)

        result = reduced = key = same = None
        t_compile = time.monotonic()
        if reducer:
            small = Path(tmp) / "reduced.o"
            key = reduced_compile(reducer, text, symbol, source, small, extra)
            phases["compile"] = round(time.monotonic() - t_compile, 3)
            if key:
                try:
                    reduced = verified(small)
                except vf.VERIFY_ERRORS:
                    reduced = None
                # Only a plain mismatch may skip the full unit: a match needs its proof.
                if reduced and reducer.agrees(key):
                    same = (key, hashlib.sha256(small.read_bytes()).digest())
                    result = reduced if reduced[0] == vf.EXIT_MISMATCH else reducer.full.get(same)
                if result:
                    attempt["unit"] = "reduced"
        if result is None:
            t_compile = time.monotonic()
            known = known_error(reducer)
            err = known if known and reducer.errors.get(reducer.error_key) else compile_source(
                source, obj, args.compiler, extra, args.diagnostics_dir.resolve() if args.diagnostics_dir else None,
                args.cc1_native.resolve() if args.cc1_native else None)
            if known and reducer.errors.get(reducer.error_key) is None:
                reducer.errors[reducer.error_key] = same_errors(known, err)
            phases["compile"] = round(phases.get("compile", 0) + time.monotonic() - t_compile, 3)
            if err:
                if key and reduced:  # the reduced unit compiled what the full one rejects
                    reducer.record(key, False)
                if batch:
                    print(f"{args.body}: ERROR {err.splitlines()[-1]} (rerun alone for full diagnostics)")
                else:
                    print(f"error: compile failed\n{err}", file=sys.stderr)
                if args.apply:
                    print(f"not applied to {args.source}: the candidate does not compile", file=sys.stderr)
                if log:
                    bench_note(args.name, "ERROR", seconds=time.monotonic() - started, error=error_class(err),
                               stage="compile", **attempt)
                return None if batch else vf.EXIT_ERROR
            if args.compile_only:
                return 0
            try:
                result = verified(obj)
            except vf.VERIFY_ERRORS as exc:
                if batch:
                    print(f"{args.body}: ERROR {' '.join(str(exc).splitlines())}")
                else:
                    print(f"error: {exc}", file=sys.stderr)
                if args.apply:
                    print(f"not applied to {args.source}: the verifier returned ERROR", file=sys.stderr)
                if log:
                    bench_note(args.name, "ERROR", seconds=time.monotonic() - started,
                               codegen=codegen_hash(obj, symbol),
                               error=error_class("verify: " + str(exc)), stage="verify", **attempt)
                return None if batch else vf.EXIT_ERROR
            if key and reducer.agrees(key) is not False:
                reducer.record(key, reports_agree(reduced, result))
            if same and result[0] == vf.EXIT_UNVERIFIED:
                # The same reduced object is the same code and data: no need to prove it again.
                reducer.full[same] = result
        code, rep, codegen, report, target, mine, target_path = result
        mismatch_class = classify_note(report, target, mine) if log and report.diffs else None
        listing = ""
        if not batch and not args.json and code != 0 and (args.diff or args.diff_json):
            listing = _listing(args, report, target, mine, target_path, obj)
    rep["score"] = score(rep)
    if attempt.get("unit"):
        rep["reduced_unit"] = True
    if not args.no_queue:
        note_queue(args.name)
    if log:
        bench_note(args.name, rep.get("verdict", ""), rep.get("exact_insns", 0), rep.get("target_insns", 0),
                   seconds=time.monotonic() - started, codegen=codegen, exit=code,
                   score=(list(rep["score"]) if isinstance(rep["score"], (list, tuple)) else rep["score"]),
                   mismatch_class=mismatch_class, **attempt)
    if batch:
        print(f"{args.body}: {rep['verdict']} score={rep['score']} exact={rep['exact_insns']}/{rep['target_insns']}")
        return _Trial(args.body, rep["score"], code, _first_difference(rep), (report, target, mine, target_path))
    if args.json:
        print(json.dumps(rep, indent=2))
        return apply_result(args, replaced, code, rep, sys.stderr)
    detail = _first_difference(rep)
    print(f"{rep['verdict']}  score={rep['score']}  exact={rep['exact_insns']}/{rep['target_insns']}"
          f"  mine_insns={rep['mine_insns']}{detail}{timer_suffix()}")
    from sprint_metrics import near_miss
    if near_miss(rep["exact_insns"], rep["target_insns"]):
        print("NEAR MISS: common causes and search tools in "
              "docs/sprint_workflow.md#per-function-search")
    if not args.no_queue and rep["verdict"] != "MATCH":
        plateau_notice(args.name)
    if listing and code != 0:
        print(listing)
    return apply_result(args, replaced, code, rep, sys.stdout)


def commit_verified_match(source: Path, name: str, root: Path | None = None,
                          before: str | None = None) -> str | None:
    """Commit SOURCE after a strict `--apply`. A sprint baseline (or `LSW1_COMMIT_MATCHES`)
    is what makes this a hillclimb run: a wrap-up keeps committed matches and drops the rest.
    Returns the subject, or None when nothing was committed. A failed commit does not fail
    the match. `LSW1_NO_COMMIT` leaves the write for the caller to commit."""
    root = root or ROOT
    if os.environ.get("LSW1_NO_COMMIT"):
        return None
    if not (root / "work" / "sprint_baseline.json").is_file() and not os.environ.get("LSW1_COMMIT_MATCHES"):
        return None
    git_dir = root / ".git"
    if (git_dir / "rebase-merge").exists() or (git_dir / "rebase-apply").exists():
        print(f"not committed: a rebase is in progress; commit {name} once it finishes", file=sys.stderr)
        return None
    path = source if source.is_absolute() else root / source
    if before is not None:  # `--only` commits the whole file: never sweep in another unverified draft
        rel = path.resolve().relative_to(root.resolve()).as_posix()
        committed = subprocess.run(["git", "-C", str(root), "show", f"HEAD:{rel}"],
                                   capture_output=True, text=True)
        if committed.returncode == 0 and committed.stdout != before:
            print(f"not committed: {rel} had other uncommitted edits; commit {name} once they verify",
                  file=sys.stderr)
            return None
    subject = f"feat(match): verify {name}"
    proc = subprocess.run(
        ["git", "-C", str(root), "commit", "--only", "-m", subject, "--", str(path)],
        capture_output=True, text=True)
    if proc.returncode != 0:
        detail = (proc.stderr or proc.stdout).strip().splitlines()
        print(f"not committed: {detail[-1] if detail else 'git commit failed'}", file=sys.stderr)
        return None
    print(f"committed {subject}")
    return subject


def apply_result(args, replaced: str | None, code: int, rep: dict, out) -> int:
    """--apply: write a strict MATCH into SOURCE, else say why nothing was written (gap 24)."""
    if not args.apply:
        return code
    if code == 0 and rep.get("verdict") == "MATCH":
        before = args.source.read_text()
        args.source.write_text(replaced)
        print(f"applied to {args.source}", file=out)
        commit_verified_match(args.source, args.name, before=before)
    else:
        print(f"not applied to {args.source}: verdict {rep.get('verdict')}, score={rep.get('score')}, "
              f"exact={rep.get('exact_insns')}/{rep.get('target_insns')}; --apply writes only a strict MATCH",
              file=out)
    return code


if __name__ == "__main__":
    sys.exit(main())
