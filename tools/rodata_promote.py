#!/usr/bin/env python3
"""Count strict-only functions: TU boundary check, retail-order definitions and the gate.

A strict-only function (strict verify passes, objdiff below 100%) is counted once its
unit's literals sit at the retail `.rodata` offsets. The steps, in the order that has paid
best (docs/strict_only_promotion.md):

    python3 tools/rodata_promote.py boundaries [--json]
        Ranged units whose `.rodata` start is not a TU start. A ProDG TU's `.rodata` is
        8-aligned and, when it includes VuMath.h, opens with the header copy. A start 4 mod 8
        with a copy 0x4C before it is one copy late (gcutscn); a start 4 mod 8 with the
        first copy inside the range means the head belongs to the previous TU (nuportal_gen,
        whose head is Nuanimbuffer.c's tail). Proposals are leads: apply them only with the
        gate below.

    python3 tools/rodata_promote.py order UNIT [--inline FN ...] [--write]
        Rewrite the unit's definitions in retail `.text` order. Placeholder and comment chunks
        stay attached to the definition after them. `--inline` marks functions `inline` so
        ProDG GCC defers them (strings at the definition, code and float pool at the end of
        file, output in prototype order) and lists the ordering rules they break.

    python3 tools/rodata_promote.py gate UNIT --base OLD_REPORT [--markdown]
        After `bash build.sh`: the whole DOL is byte-identical, no function's objdiff score
        fell against OLD_REPORT, every source function of UNIT strict-verifies, and the newly
        counted functions with their bytes. `--markdown` prints the PR evidence block. Exit
        status 1 on any failed gate.

    python3 tools/rodata_promote.py place UNIT [FN ...] [--write] [--rounds N]
        Apply literal-placement edits from retail evidence until the functions (default:
        every strict-passing function below 100%) reach 100%: split an `unk_*` placeholder
        at a function's retail pool and move the function (with its declarations) there,
        define a `.rodata` label over its stub or placeholder, add a dead initializer so
        the float pool follows retail's order, force <=8-byte constants out of `.sdata2`,
        and merge an interior label nobody spells into its outer symbol. An interior label
        that sources do spell (alias-blocked) gets per-use spellings: base offset, pointer
        local, separate extern, overlay, rebase; one is kept only if the function still
        strict-verifies. A candidate is kept only if no function's score falls. Exit 0 when every target reaches 100%.
        Run the gate afterwards (tools/rodata_place.py).

    python3 tools/rodata_promote.py promote UNIT [UNIT ...] [--dry-run] [--markdown] [--continue]
        One command for layout (order/literals/asm-pools/place including .rodata completion),
        build, full gate (DOL, regress, strict verify, verify_unit --sections .rodata) and
        automatic rollback on failure. Stops at the first real blocker with a short reason.

    python3 tools/rodata_promote.py words UNIT [LO HI] [--runs]
        Retail and built `.rodata` words side by side (offsets in hex), or `--runs` for the
        differing word runs.

    python3 tools/rodata_promote.py objdiff UNIT [FN]
        The unit's functions below 100%, or one function's compact objdiff.
"""
from __future__ import annotations

import argparse
import json
import re
from collections import defaultdict
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import rodata_anchors as ra  # noqa: E402
import rodata_layout as rl  # noqa: E402

HEADER_COPY = 0x4C  # "../nu2api.legogc/numath/ngc/VuMath.h" + "VuMtxInitRot NOT fully implemented!"


# --------------------------------------------------------------------------- boundaries

def boundary_issues(units: list[tuple[str, tuple[int, int] | None]], data: bytes, base: int) -> list[dict]:
    """Units whose `.rodata` start retail bytes place elsewhere. `units` is in link order."""
    def headers(lo, hi):
        return [a for a, _ in ra._strings(data, base, lo, hi, rl.HEADER_RE)]

    def paths(lo, hi):
        return [p for _, p in ra._strings(data, base, lo, hi, rl.PATH_RE)]

    ranged = [(u, r) for u, r in units if r]
    rows = []
    for i, (unit, (start, end)) in enumerate(ranged):
        if start % 8 == 0:
            continue
        prev = ranged[i - 1] if i else None
        row = {"unit": unit, "rodata": [start, end], "previous": prev[0] if prev else None}
        before = headers(start - HEADER_COPY - 8, start)
        inside = headers(start, end)
        if before and start - before[-1] <= HEADER_COPY + 4:
            row.update(kind="one header copy late", proposed_start=before[-1],
                       evidence=f"VuMath.h copy at 0x{before[-1]:08X}, 0x{start - before[-1]:X} "
                                f"before the 4-mod-8 start")
        elif inside:
            row.update(kind="head belongs to the previous TU", proposed_start=inside[0],
                       evidence=f"no VuMath.h copy at the 4-mod-8 start; first copy at 0x{inside[0]:08X}")
            if prev:
                row["previous_paths"] = paths(*prev[1])
        else:
            row.update(kind="start not 8-aligned", proposed_start=None,
                       evidence="no VuMath.h copy nearby; check the previous unit's tail by hand")
        rows.append(row)
    return rows


def boundary_rows() -> list[dict]:
    """boundary_issues() over splits.txt and the retail DOL."""
    import dol_compare
    units = ra.unit_order()
    ranges = [r for _, r in units if r]
    lo, hi = min(r[0] for r in ranges) - 0x100, max(r[1] for r in ranges)
    data = dol_compare.parse_dol(ra.DOL_PATH.read_bytes()).read(lo, hi - lo)
    return boundary_issues(units, data, lo)


def head_functions(unit: str, cut: int) -> list[str]:
    """Functions of UNIT whose `.rodata` references all fall before CUT (absolute)."""
    import verify_fn as vf
    target = rl.BUILD / "obj" / f"{unit}.o"
    if not target.is_file():
        return []
    start = rl.split_ranges(unit)[".rodata"][0]
    refs, _ = rl.object_refs(target, start, rl._symbol_sections())
    order = [s.name for s in sorted(vf.Elf(target).function_symbols(), key=lambda s: s.value)]
    late = next((n for n in order if any(a >= cut for a, _ in refs.get(n, []))), None)
    return order[:order.index(late)] if late else order


def _print_boundaries(rows: list[dict]) -> None:
    if not rows:
        print("every ranged unit starts 8-aligned")
        return
    for r in rows:
        prop = f"0x{r['proposed_start']:08X}" if r["proposed_start"] else "-"
        stake = r.get("strict_only_bytes", 0)
        print(f"{stake:7,}  {r['unit']:40} 0x{r['rodata'][0]:08X} -> {prop}  {r['kind']}")
        print(f"           {r['evidence']}")
        if r.get("head_functions"):
            print(f"    head functions (move to {r['previous']}; one without .rodata references "
                  f"may sit on either side): {' '.join(r['head_functions'])}")
        if r.get("previous_paths"):
            print(f"    __FILE__ strings in {r['previous']}: {', '.join(r['previous_paths'])}")


# --------------------------------------------------------------------------- order

def split_chunks(src: str) -> list[str]:
    """Top-level chunks: each ends at a depth-0 line ending in `;` or `}`, a directive or a blank.

    A directive continued with a trailing backslash stays one chunk, and braces inside it do
    not count (a multi-line `#define` holding a statement block)."""
    chunks, cur, depth, directive, comment = [], [], 0, False, False
    for line in src.split("\n"):
        cur.append(line)
        had_comment = comment or "/*" in line
        if comment:  # inside a block comment: nothing ends a chunk until it closes
            if "*/" not in line:
                continue
            comment = False
            line = line[line.index("*/") + 2:]
        line = re.sub(r"/\*.*?\*/", "", line)
        if "/*" in line and "//" not in line[:line.index("/*")]:
            comment = True
            line = line[:line.index("/*")]
        st = line.strip()
        if had_comment and not st:
            continue  # a comment-only line stays with what follows, as before
        if comment:
            depth += line.count("{") - line.count("}")
            continue
        if directive or (depth == 0 and st.startswith("#")):
            directive = st.endswith("\\")
            if not directive and depth == 0:
                chunks.append("\n".join(cur))
                cur = []
            continue
        code = re.sub(r"//.*|\"(?:\\.|[^\"\\])*\"|'(?:\\.|[^'\\])*'", "", line)
        depth += code.count("{") - code.count("}")
        if depth == 0 and (st.endswith(";") or st.endswith("}") or st == ""):
            chunks.append("\n".join(cur))
            cur = []
    if cur:
        chunks.append("\n".join(cur))
    return chunks


def definition_name(chunk: str) -> str | None:
    body = re.sub(r"/\*.*?\*/", "", chunk, flags=re.S).strip()
    if not body.endswith("}") or "{" not in body or body.startswith("#"):
        return None  # a continued `#define` can hold a block; it is no definition
    head = body[:body.index("{")]
    if re.match(r"\s*typedef\b", head) or "=" in head:
        return None
    if re.match(r"\s*(struct|union|enum)\b", head) and "(" not in head:
        return None  # a tag body; `struct s *f(...)` is a function returning a pointer
    m = re.search(r"(\w+)\s*\([^()]*(\([^()]*\)[^()]*)*\)\s*$", head.strip())
    return m.group(1) if m else None


def reorder(src: str, order: list[str], inline: set[str] = frozenset()) -> tuple[str, list[str]]:
    """SRC with the definitions named in ORDER in that order; returns (text, names moved).

    Chunks between definitions (placeholders, comments, file-scope strings) travel with the
    definition after them; the run before the first definition stays in place. Definitions
    not in ORDER (static inline helpers) stay attached like any other chunk.
    """
    defined = {definition_name(c) for c in split_chunks(src)} & set(order)
    if defined:
        # shared declarations after the first body go above it, so moved bodies see them
        src = split_source(src, {n: 0 for n in defined}, 1)[0][0]
    chunks = split_chunks(src)
    names = [n if (n := definition_name(c)) in order else None for c in chunks]
    if not any(names):
        return src, []
    first = next(i for i, n in enumerate(names) if n)
    k = first
    while k > 0 and not names[k - 1] and (chunks[k - 1].strip() == ""
                                          or chunks[k - 1].lstrip().startswith(("static const", "/*"))):
        k -= 1
    groups, seq, pend = {}, [], []
    for c, n in zip(chunks[k:], names[k:]):
        pend.append(c)
        if n:
            groups[n] = pend
            seq.append(n)
            pend = []
    wanted = [n for n in order if n in groups]
    body = []
    for n in wanted:
        g = groups[n]
        if n in inline and not re.match(r"\s*(/\*.*?\*/\s*)?inline\b", g[-1], re.S):
            g = g[:-1] + [re.sub(r"^(\s*(?:/\*.*?\*/\s*)?)", lambda m: m.group(1) + "inline ",
                                 g[-1].lstrip("\n"), count=1, flags=re.S)]
        body += g
    body += pend
    # only uses the move created: one the original already made before the body compiled as is
    before = set(forward_prototypes(chunks[:k], chunks[k:], set(wanted)).split("\n"))
    protos = "\n".join(p for p in forward_prototypes(chunks[:k], body, set(wanted) - set(inline))
                        .split("\n") if p not in before)
    out = list(chunks[:k]) + ([protos + "\n"] if protos.strip() else []) + body
    return "\n".join(out), [n for a, n in zip(seq, wanted) if a != n]


def forward_prototypes(head: list[str], body: list[str], names: set[str]) -> str:
    """Prototypes for NAMES that BODY uses before their definition and HEAD does not declare.

    A function referenced only by name (a callback pointer) before its definition does not
    compile once `order` moves the definition down; a call would become an implicit int one.
    """
    declared = "\n".join(head)
    out, seen = [], ""
    for chunk in body:
        name = definition_name(chunk)
        if name in names and re.search(rf"\b{name}\b", seen) and not re.search(
                rf"^(?![ \t])[^\n#{{}}=]*\b{name}\s*\([^;{{}}]*\)\s*;", declared + seen, re.M):
            text = re.sub(r"/\*.*?\*/|//[^\n]*", "", chunk, flags=re.S).strip()
            out.append(" ".join(text[:text.index("{")].split()) + ";")
        seen += chunk
    return "\n".join(out) + "\n" if out else ""


def macro_problems(src: str) -> list[str]:
    """Macros SRC `#undef`s before it `#define`s them (a moved body carried the #undef)."""
    out, defined = [], set()
    for m in re.finditer(r"^\s*#\s*(define|undef)\s+(\w+)", src, re.M):
        if m[1] == "define":
            defined.add(m[2])
        elif m[2] not in defined:
            out.append(f"#undef {m[2]} now comes before its #define: move the pair by hand")
    return out


def inline_problems(src: str, inline: set[str]) -> list[str]:
    """Deferred-inline rules SRC breaks: a caller defined after the callee, prototype order."""
    chunks = split_chunks(src)
    defs = [(definition_name(c), c) for c in chunks]
    pos = {n: i for i, (n, _) in enumerate(defs) if n}
    out = []
    for i, (name, body) in enumerate(defs):
        if not name:
            continue
        inner = body[body.index("{"):]
        for callee in inline:
            if callee != name and callee in pos and pos[callee] < i and re.search(rf"\b{callee}\s*\(", inner):
                out.append(f"{name} calls deferred {callee} but is defined after it: GCC inlines the call")
    proto = [m[1] for m in re.finditer(r"^[^\n#{}]*?\b(\w+)\s*\([^;{]*\)\s*;", src, re.M) if m[1] in inline]
    seen = list(dict.fromkeys(proto))
    retail = [n for n, _ in defs if n in inline]
    if seen and seen != [n for n in retail if n in seen]:
        out.append("deferred functions are output in first-declaration order: declare their "
                   "prototypes in retail .text order")
    return out


def retail_order(unit: str) -> list[str]:
    import verify_fn as vf
    target = rl.BUILD / "obj" / f"{unit}.o"
    return [s.name for s in sorted(vf.Elf(target).function_symbols(), key=lambda s: s.value)]


def source_path(unit: str) -> Path:
    for ext in (".c", ".cpp"):
        p = rl.ROOT / "src" / f"{unit}{ext}"
        if p.is_file():
            return p
    raise SystemExit(f"error: no source for {unit}")


# --------------------------------------------------------------------------- split

DATA_SECTIONS = (".data", ".bss", ".sdata", ".sbss", ".sdata2")


def _function_addresses(unit: str) -> list[tuple[int, str]]:
    """(absolute address, name) of every function in UNIT's retail object, in .text order."""
    import verify_fn as vf
    start = rl.split_ranges(unit)[".text"][0]
    target = rl.BUILD / "obj" / f"{unit}.o"
    return sorted((start + s.value, s.name) for s in vf.Elf(target).function_symbols())


def _data_refs(unit: str, symbols: dict[str, tuple[str, int]]) -> dict[str, list[tuple[str, int]]]:
    """Function -> [(section, absolute address)] of the named data symbols it relocates against."""
    import verify_fn as vf
    elf = vf.Elf(rl.BUILD / "obj" / f"{unit}.o")
    fns = sorted((s.value, s.value + (s.size or 4), s.name, s.shndx) for s in elf.function_symbols())
    out: dict[str, list[tuple[str, int]]] = {}
    for shndx, rels in elf.relocs.items():
        sec = elf.sections[shndx] if shndx < len(elf.sections) else None
        if sec is None or not sec.is_code:
            continue
        for r in rels:
            if r.sym >= len(elf.symbols):
                continue
            sym = symbols.get(elf.symbols[r.sym].name)
            if not sym or sym[0] not in DATA_SECTIONS:
                continue
            owner = next((n for a, e, n, ix in fns if ix == shndx and a <= r.offset < e), None)
            if owner:
                out.setdefault(owner, []).append((sym[0], sym[1] + r.addend))
    return out


def stale_target_check(target: Path, text_size: int) -> None:
    """Refuse a target object cut from other splits (a split rerun before the rebuild)."""
    import verify_fn as vf
    got = sum(sec.size for sec in vf.Elf(target).sections if sec.name == ".text")
    if got != text_size:
        raise SystemExit(f"error: {target.relative_to(rl.ROOT)} has 0x{got:X} bytes of .text but "
                         f"splits.txt gives 0x{text_size:X}: the target objects come from other "
                         "splits; run tools/build-quiet first")


def split_plan(unit: str) -> dict:
    """Cut UNIT at its `.rodata` header copies: one piece per retail TU with its `.text` range.

    Each function goes to the piece its `.rodata` references fall in. A run of functions with
    no `.rodata` reference between two pieces is placed by its data-section references (a TU's
    `.data`/`.bss`/`.sdata`/`.sbss` are contiguous too); what stays undecided goes to the
    earlier piece and is listed as ambiguous. A piece without functions (all its pools
    stripped) stays at the end of the piece before it. A first piece without a header copy at
    a 4-mod-8 start is the previous TU's tail (`boundaries`): it merges into that unit.
    """
    layout = rl.unit_layout(unit)
    if "segments" not in layout:
        raise SystemExit(f"error: {layout.get('error', 'no layout')}")
    rstart, rend = layout["rodata"]
    tstart, tend = rl.split_ranges(unit)[".text"]
    segs = [dict(s) for s in layout["segments"]]
    # a TU starts at its header copy: alignment zeros before it end the previous TU, and a
    # TU without doubles starts 4 mod 8 right after the previous one
    heads = sorted(it["offset"] for it in layout["retail"] if it["kind"] == "header")
    for a, b in zip(segs, segs[1:]):
        h = next((o for o in heads if o >= b["start"]), None)
        if b["header"] and h is not None and h < b["end"]:
            a["end"] = b["start"] = h
    symbols = rl._symbol_sections()
    target = rl.BUILD / "obj" / f"{unit}.o"
    stale_target_check(target, tend - tstart)
    refs, _ = rl.object_refs(target, rstart, symbols)
    order = _function_addresses(unit)
    seg_of = lambda addr: next(i for i, s in enumerate(segs) if rstart + s["start"] <= addr < rstart + s["end"])
    piece: dict[str, int | None] = {}
    conflicts = []
    for _, name in order:
        hit = sorted({seg_of(a) for a, _ in refs.get(name, []) if rstart <= a < rend})
        if len(hit) > 1:
            conflicts.append(f"{name} references pieces {hit}")
        piece[name] = hit[0] if hit else None
    # pieces with no function of their own stay with the piece before them
    owned = {p for p in piece.values() if p is not None}
    keep = [i for i in range(len(segs)) if i in owned or i == 0]
    remap = {}
    for i in range(len(segs)):
        remap[i] = max(k for k in keep if k <= i)
    merged = []
    for k in keep:
        last = max(i for i in range(len(segs)) if remap[i] == k)
        # a folded piece's `__FILE__` names its own (function-less) TU, not this one
        merged.append({"start": segs[k]["start"], "end": segs[last]["end"], "header": segs[k]["header"],
                       "paths": segs[k]["paths"],
                       "folded": sum((segs[i]["paths"] for i in range(k + 1, last + 1)), [])})
    idx = {k: n for n, k in enumerate(keep)}
    piece = {f: (idx[remap[p]] if p is not None else None) for f, p in piece.items()}
    # monotone check on known pieces
    known = [(a, f, piece[f]) for a, f in order if piece[f] is not None]
    for (a1, f1, p1), (a2, f2, p2) in zip(known, known[1:]):
        if p2 < p1:
            conflicts.append(f"{f2} (piece {p2}) follows {f1} (piece {p1}) in .text")
    # undecided runs: data-section evidence, else the earlier piece
    drefs = _data_refs(unit, symbols)
    span: dict[int, dict[str, list[int]]] = {}
    for f, p in piece.items():
        if p is None:
            continue
        for sec, addr in drefs.get(f, []):
            span.setdefault(p, {}).setdefault(sec, []).append(addr)
    ambiguous, decided = [], {}
    names = [f for _, f in order]
    for i, f in enumerate(names):
        if piece[f] is not None:
            continue
        before = next((piece[g] for g in reversed(names[:i]) if piece[g] is not None), 0)
        after = next((piece[g] for g in names[i + 1:] if piece[g] is not None), before)
        if before == after:
            piece[f] = before
            continue
        votes = set()
        for sec, addr in drefs.get(f, []):
            if any(addr < x for x in span.get(before, {}).get(sec, [])):
                votes.add(before)
            if any(addr > x for x in span.get(after, {}).get(sec, [])):
                votes.add(after)
        if len(votes) == 1:
            decided[f] = votes.pop()
        else:
            ambiguous.append(f)
    # fill: decided functions anchor the cut; undecided ones before the last decided-earlier
    # function go earlier, the rest of the run goes earlier too (listed as ambiguous)
    for i, f in enumerate(names):
        if piece[f] is None:
            piece[f] = decided.get(f)
    for i, f in enumerate(names):
        if piece[f] is None:
            later = next((piece[g] for g in names[i + 1:] if piece[g] is not None and g in decided), None)
            before = next(piece[g] for g in reversed(names[:i]) if piece[g] is not None) if i else 0
            piece[f] = before if later is None or later == before else before
    for (a1, f1), (a2, f2) in zip(order, order[1:]):
        if piece[f2] < piece[f1]:
            conflicts.append(f"{f2} (piece {piece[f2]}) follows {f1} (piece {piece[f1]}) after placement")
    pieces = []
    for n, m in enumerate(merged):
        fs = [(a, f) for a, f in order if piece[f] == n]
        nxt = next((a for a, f in order if piece[f] > n), tend)
        pieces.append({"rodata": [rstart + m["start"], rstart + m["end"]],
                       "text": [fs[0][0] if fs else None, nxt], "functions": [f for _, f in fs],
                       "header": m["header"], "paths": m["paths"], "folded": m["folded"]})
    for n, p in enumerate(pieces):
        p["text"][0] = tstart if n == 0 else pieces[n - 1]["text"][1]
    head_to_previous = bool(pieces) and not pieces[0]["header"] and rstart % 8 != 0 and len(pieces) > 1
    return {"unit": unit, "pieces": pieces, "ambiguous": ambiguous, "decided_by_data": decided,
            "conflicts": conflicts, "head_to_previous": head_to_previous}


def join_pieces(plan: dict, joins: list[int]) -> dict:
    """PLAN with each piece in JOINS kept in the piece before it (one file, as before the split).

    For a cut the retail `.rodata` supports but the code cannot take yet: ProDG carries
    loop-optimizer state from one function to the next, so a TU whose first surviving function
    followed a dead-stripped one can compile differently on its own (`fn_80105194`).
    """
    pieces = [dict(p) for p in plan["pieces"]]
    for n in sorted(set(joins), reverse=True):
        if not 0 < n < len(pieces):
            raise SystemExit(f"error: --join {n}: no piece {n} after piece 0")
        a, b = pieces[n - 1], pieces.pop(n)
        a["rodata"] = [a["rodata"][0], b["rodata"][1]]
        a["text"] = [a["text"][0], b["text"][1]]
        a["functions"] = a["functions"] + b["functions"]
        a["folded"] = a.get("folded", []) + b["paths"] + b.get("folded", [])
    return {**plan, "pieces": pieces}


def _piece_names(unit: str, pieces: list[dict], head_to_previous: bool, previous: str | None) -> list[str]:
    """The original name stays on the piece whose `__FILE__` matches it, else on the first own piece."""
    stem = unit.rsplit("/", 1)[-1]
    first = 1 if head_to_previous else 0
    home = next((i for i in range(first, len(pieces))
                 if any(Path(p).stem == stem for p in pieces[i]["paths"])), first)
    existing = {u for u, _ in ra.unit_order()}
    names, n = [], 2
    for i in range(len(pieces)):
        if head_to_previous and i == 0:
            names.append(previous)
            continue
        if i == home:
            names.append(unit)
            continue
        path_stem = next((Path(p).stem for p in pieces[i]["paths"]), None)
        cand = f"{unit.rsplit('/', 1)[0]}/{path_stem}" if path_stem else None
        if not cand or cand in existing or cand in names:
            while f"{unit}_{n}" in existing or f"{unit}_{n}" in names:
                n += 1
            cand = f"{unit}_{n}"
            n += 1
        names.append(cand)
    return names


def has_definition(text: str, fn_names: set[str]) -> bool:
    """Whether TEXT defines a function or emits data (an object with neither has no sections)."""
    return any(_chunk_kind(c, fn_names) in ("def", "def?", "data") for c in split_chunks(text))


def _chunk_kind(chunk: str, fn_names: set[str]) -> str:
    """'def' (a retail function), 'data' (emits storage), 'shared' (declarations), 'lead'."""
    body = re.sub(r"/\*.*?\*/|//[^\n]*", "", chunk, flags=re.S).strip()
    if not body:
        return "lead"
    name = definition_name(chunk)
    if name:
        if name in fn_names:
            return "def"
        # `static __inline__` helpers travel too: `\binline\b` misses the GNU spelling
        return "shared" if re.search(r"\b(?:__)?inline(?:__)?\b", body[:body.index("{")]) else "def?"
    if body.startswith("#") or body.startswith("extern") or body.startswith("typedef"):
        return "shared"
    if re.match(r"(struct|union|enum)\s+\w+\s*;$", body):  # forward tag declaration
        return "shared"
    if re.match(r"(struct|union|enum)\b[^=]*\{.*\}\s*;$", body, re.S):
        return "shared"
    if "(" in body and "=" not in body and body.endswith(");") and (
            "(*" not in body or re.search(r"\(\*\s*\w+\s*\(", body)):
        return "shared"  # a prototype, including one returning a function pointer
    return "data"


_WORDS = re.compile(r"(?P<head>static const u32 unk_)(?P<addr>[0-9A-Fa-f]{8})\[(?P<n>\d+)\]"
                    r"(?P<attr>[^=]*)= \{(?P<body>[^}]*)\};")


def cut_placeholders(src: str, cuts: list[int], headers: set[int]) -> str:
    """Word placeholders (`static const u32 unk_ADDR[N] = {...};`) that run across a cut
    become one placeholder per piece. At a cut in HEADERS (the next piece opens with a
    `VuMath.h` copy and the source includes it) the copy is dropped: the include emits it."""
    def piece(addr: int, words: list[str], attr: str) -> str:
        rows = [", ".join(words[i:i + 8]) for i in range(0, len(words), 8)]
        return (f"static const u32 unk_{addr:08X}[{len(words)}]{attr}= {{\n    "
                + ",\n    ".join(rows) + ",\n};")

    def rewrite(m: re.Match) -> str:
        addr = int(m["addr"], 16)
        words = [w.strip() for w in m["body"].split(",") if w.strip()]
        end = addr + 4 * len(words)
        inside = [c for c in cuts if addr < c < end]
        if len(words) != int(m["n"]) or not inside:
            return m[0]
        out, start = [], addr
        for c in inside + [end]:
            if c - start > 0:
                out.append(piece(start, words[(start - addr) // 4:(c - addr) // 4], m["attr"]))
            start = c + (HEADER_COPY if c in headers else 0)
        return "\n\n".join(out)
    return _WORDS.sub(rewrite, src)


_PLACEHOLDER = re.compile(r"\b(?:unk|lbl)_([0-9A-Fa-f]{8})\s*(?:\[[^\]]*\]\s*)?(?:__attribute__\s*\(\(.*?\)\)\s*)?=")


def split_source(src: str, assign: dict[str, int], count: int,
                 ranges: list[tuple[int, int]] | None = None) -> tuple[list[str], list[str]]:
    """SRC cut into COUNT texts: shared declarations in each, definitions in their piece.

    A data chunk (placeholder, file-scope string or variable) and leading comments travel
    with the definition after them; a definition the retail object does not list goes with
    the definition after it too, and is reported. A placeholder named for its address
    (`unk_801A2BE8`, `lbl_...`) or a filler stub (`static inline ... unk_801A1AC4_stub`)
    inside one of RANGES (each piece's `.rodata`) goes to that piece instead, with the
    comments before it.
    """
    chunks = split_chunks(src)
    names = set(assign)
    kinds = [_chunk_kind(c, names) for c in chunks]
    # a filler stub emits its string where it stands: data, never a hoisted declaration
    stub = re.compile(r"unk_([0-9A-Fa-f]{8})_stub")
    kinds = ["data" if k == "shared" and stub.fullmatch(definition_name(c) or "") else k
             for c, k in zip(chunks, kinds)]
    owner: list[int | None] = [None] * len(chunks)
    notes = []
    pend: list[int] = []
    for i, (c, k) in enumerate(zip(chunks, kinds)):
        if k == "def":
            p = assign[definition_name(c)]
            owner[i] = p
            for j in pend:
                owner[j] = p
            pend = []
        elif k == "data" and ranges and (m := _PLACEHOLDER.search(c) or stub.fullmatch(
                definition_name(c) or "")) \
                and any(lo <= int(m[1], 16) < hi for lo, hi in ranges):
            p = next(n for n, (lo, hi) in enumerate(ranges) if lo <= int(m[1], 16) < hi)
            owner[i] = p
            for j in pend:
                if kinds[j] == "lead":
                    owner[j] = p
            pend = [j for j in pend if kinds[j] != "lead"]
        elif k in ("data", "def?", "lead"):
            pend.append(i)
            if k == "def?":
                notes.append(f"{definition_name(c)}: not in the retail object; kept with the next definition")
        elif k == "shared":
            for j in pend:  # a comment run before a declaration stays with every copy
                if kinds[j] == "lead":
                    owner[j] = -1
            pend = [j for j in pend if kinds[j] != "lead"]
            owner[i] = -1
    last = max(assign.values()) if assign else 0
    for j in pend:
        owner[j] = last if kinds[j] != "lead" else -1
    # shared declarations after the first body are hoisted above it, so `order` can move
    # bodies freely; directives (#define/#undef) stay in place between the bodies
    first = next((i for i, k in enumerate(kinds) if k in ("def", "data", "def?")), len(chunks))
    macro_uses: dict[str, int] = {}
    for c in chunks:
        for m in re.finditer(r"^\s*#\s*(?:define|undef)\s+(\w+)", c, re.M):
            macro_uses[m[1]] = macro_uses.get(m[1], 0) + 1

    # a function declared in different forms (`s32 f();` then `s32 f(s32);`) gives calls
    # before the prototype the unprototyped convention (`crclr cr1eq`): those stay in place
    _decl = re.compile(r"^(?![ \t])[^\n#{}=;]*?\b(\w+)\s*\(([^;{}]*)\)\s*;", re.M)
    forms: dict[str, set[str]] = {}
    for c in chunks:
        if "{" not in c:
            for m in _decl.finditer(c):
                forms.setdefault(m[1], set()).add(" ".join(m[2].split()))

    def hoistable(c: str) -> bool:
        st = c.lstrip()
        if any(len(forms.get(m[1], ())) > 1 for m in _decl.finditer(c)):
            return False
        if not st.startswith("#"):
            return True
        if st.startswith("#include"):
            return True
        m = re.match(r"#\s*define\s+(\w+)", st)
        return bool(m) and macro_uses.get(m[1], 0) == 1  # a macro never redefined or #undef'd
    hoist = [i for i in range(first, len(chunks)) if owner[i] == -1 and kinds[i] == "shared"
             and hoistable(chunks[i])]
    seq = list(range(first)) + hoist + [i for i in range(first, len(chunks)) if i not in set(hoist)]
    heads = {}  # function -> (piece, prototype)
    for i, c in enumerate(chunks):
        if kinds[i] == "def" and owner[i] is not None and owner[i] >= 0:
            text = re.sub(r"/\*.*?\*/|//[^\n]*", "", c, flags=re.S).strip()
            heads[definition_name(c)] = (owner[i], " ".join(text[:text.index("{")].split()) + ";")
    outs = []
    for p in range(count):
        mine = [i for i in seq if owner[i] == -1 or owner[i] == p]
        text = "\n".join(chunks[i] for i in mine)
        # a function another piece now defines needs its prototype here: without one a use
        # compiles as an implicit `int` call (a `u32` return turns into signed conversions)
        protos = []
        for name, (q, proto) in heads.items():
            if q == p or not re.search(rf"\b{name}\b", text) or re.search(
                    rf"^(?![ \t])[^\n#{{}}=]*\b{name}\s*\([^;{{}}]*\)\s*;", text, re.M):
                continue
            if re.match(r"static\b", proto):
                notes.append(f"{name}: static, but piece {p} uses it")
                continue
            protos.append(proto)
        if protos:
            at = next((n for n, i in enumerate(mine) if owner[i] == p), len(mine))
            text = "\n".join([chunks[i] for i in mine[:at]] + ["\n".join(protos) + "\n"]
                              + [chunks[i] for i in mine[at:]])
        outs.append(text)
    return outs, notes


def _rewrite_splits(text: str, unit: str, entries: list[tuple[str, tuple[int, int], tuple[int, int]]],
                    previous: str | None) -> str:
    """Replace UNIT's block (and extend PREVIOUS) with ENTRIES: (name, .text, .rodata)."""
    def block(name, t, r):
        return (f"{name}.c:\n\t.text       start:0x{t[0]:08X} end:0x{t[1]:08X}\n"
                f"\t.rodata     start:0x{r[0]:08X} end:0x{r[1]:08X}\n")
    lines = text.split("\n")
    out, i = [], 0
    while i < len(lines):
        line = lines[i]
        hdr = line.rstrip(":").rsplit(".", 1)[0] if line and not line[0].isspace() and line.endswith(":") else None
        if hdr == unit or (hdr == previous and previous):
            j = i + 1
            while j < len(lines) and lines[j].strip():
                j += 1
            body = lines[i:j]
            mine = [e for e in entries if e[0] == hdr]
            if hdr == previous and previous != unit:
                # extend previous: its .text/.rodata end move to the merged head's ends
                e = mine[0]
                new = []
                for ln in body:
                    m = re.match(r"(\s*)(\.text|\.rodata)(\s+start:0x)([0-9A-Fa-f]+)( end:0x)([0-9A-Fa-f]+)(.*)", ln)
                    if m:
                        rng = e[1] if m[2] == ".text" else e[2]
                        ln = f"{m[1]}{m[2]}{m[3]}{m[4]}{m[5]}{rng[1]:08X}{m[7]}"
                    new.append(ln)
                out += new
            else:
                others = [b for b in body[1:] if not re.match(r"\s*(\.text|\.rodata)\s", b)]
                own = [e for e in entries if e[0] != previous]
                for n, e in enumerate(own):
                    blk = block(*e).rstrip("\n").split("\n")
                    if e[0] == unit:
                        blk += others
                    out += blk
                    if n < len(own) - 1:
                        out.append("")
            i = j
            continue
        out.append(line)
        i += 1
    return "\n".join(out)


def _rewrite_configure(text: str, unit: str, names: list[str]) -> str:
    """Give UNIT's configure line one sibling per new name, in NAMES' (address) order.

    NAMES lists the pieces in address order and includes UNIT; a new unit before it (a head
    split off on its own) goes before its line, so configure keeps link order.
    """
    line = next(ln for ln in text.splitlines() if f'"{unit}.c"' in ln)
    new = lambda u: line.replace(f'"{unit}.c"', f'"{u}.c"').replace("Object(Matching,", "Object(NonMatching,")
    if unit not in names:
        names = [unit, *names]
    return text.replace(line, "\n".join(line if u == unit else new(u) for u in names), 1)


def declared_names(chunk: str) -> set[str]:
    """Identifiers a shared chunk declares (typedef, tag, extern, prototype, macro, helper)."""
    body = re.sub(r"/\*.*?\*/|//[^\n]*", "", chunk, flags=re.S).strip()
    out = set()
    if m := re.match(r"#\s*define\s+(\w+)", body):
        out.add(m[1])
    if body.startswith("#include"):
        out.add(body)
    if name := definition_name(chunk):
        out.add(name)
        return out
    for m in re.finditer(r"\b(?:struct|union|enum)\s+(\w+)\s*\{", body):
        out.add(m[1])
    flat = re.sub(r"\{.*\}", "{}", body, flags=re.S)
    if m := re.search(r"\(\s*\*\s*(\w+)\s*\)\s*\(", flat):
        out.add(m[1])
    elif m := re.search(r"(\w+)\s*\((?:[^()]|\([^()]*\))*\)\s*;\s*$", flat):
        out.add(m[1])
    elif m := re.search(r"(\w+)\s*(?:\[[^\]]*\]\s*)*;\s*$", flat):
        out.add(m[1])
    for m in re.finditer(r"\b(\w+)\s*(?:=[^,;]*)?,", re.sub(r"\(.*?\)", "", flat)):
        if body.startswith("enum") or "enum" in flat.split("{")[0]:
            out.add(m[1])
    return out


def needed_declarations(shared: list[str], moved: str, receiver: str) -> list[str]:
    """SHARED chunks (in order) that MOVED code needs and RECEIVER does not declare yet."""
    have = set(re.findall(r"\w+", receiver))
    words = set(re.findall(r"\w+", moved))
    keep: set[int] = set()
    changed = True
    while changed:
        changed = False
        for i, c in enumerate(shared):
            if i in keep:
                continue
            names = declared_names(c)
            if c.strip().startswith("#include"):
                if c.strip() not in receiver:
                    keep.add(i)
                    changed = True
                continue
            if any(n in words and n not in have for n in names):
                keep.add(i)
                words |= set(re.findall(r"\w+", c))
                changed = True
    return [c for i, c in enumerate(shared) if i in keep]


def head_unit_name(previous: str, taken: set[str]) -> str:
    """The first free `PREVIOUS_N` (N >= 2) for a head split off into its own unit."""
    n = 2
    while f"{previous}_{n}" in taken:
        n += 1
    return f"{previous}_{n}"


def apply_split(plan: dict, write: bool, head_unit: bool = False, names_out: list | None = None) -> int:
    unit = plan["unit"]
    pieces = plan["pieces"]
    units = ra.unit_order()
    pos = [u for u, _ in units].index(unit)
    previous = units[pos - 1][0] if plan["head_to_previous"] and pos else None
    if previous and head_unit:
        # the head is still the previous TU's tail, but as a unit of its own its source keeps
        # the declarations it was written with
        names = [None, *_piece_names(unit, pieces[1:], False, None)]
        names[0] = head_unit_name(previous, {u for u, _ in units} | set(names[1:]))
        if pieces[0]["rodata"][0] % 8:
            print(f"  warning: the head's .rodata starts 4 mod 8 (0x{pieces[0]['rodata'][0]:08X}); as an "
                  "object of its own its doubles land 4 bytes off retail. Append it to "
                  f"{previous} (drop --head-unit) when its sources allow (ps2dma -> ngcapi)")
        plan = dict(plan, head_to_previous=False)
        previous = None
    else:
        names = _piece_names(unit, pieces, plan["head_to_previous"], previous)
    for n, (p, name) in enumerate(zip(pieces, names)):
        hdr = "header" if p["header"] else "no header"
        print(f"piece {n}  {name:40} .text 0x{p['text'][0]:08X}..0x{p['text'][1]:08X}  "
              f".rodata 0x{p['rodata'][0]:08X}..0x{p['rodata'][1]:08X}  {hdr}  "
              f"{len(p['functions'])} fn  {', '.join(p['paths'])}")
        print(f"         {' '.join(p['functions'][:8])}{' ...' if len(p['functions']) > 8 else ''}")
        if p.get("folded"):
            print(f"         folded in, no functions: {', '.join(p['folded'])}")
    for f, p in plan["decided_by_data"].items():
        print(f"  placed by data references: {f} -> piece {p}")
    if plan["ambiguous"]:
        print(f"  ambiguous (no .rodata or data evidence; kept with the earlier piece): "
              f"{' '.join(plan['ambiguous'])}")
    for c in plan["conflicts"]:
        print(f"  CONFLICT: {c}")
    if plan["conflicts"]:
        print("refusing to write: conflicting evidence")
        return 1
    cuts = [p["rodata"][0] for p in pieces[1:]]
    sym_lines = rl.SYMBOLS.read_text().split("\n")
    for i, line in enumerate(sym_lines):
        m = re.match(r"^(\S+) = \.rodata:0x([0-9A-Fa-f]+);.*size:0x([0-9A-Fa-f]+)", line)
        if m:
            a, s = int(m[2], 16), int(m[3], 16)
            for c in cuts:
                if a < c < a + s:
                    print(f"  symbol {m[1]} (0x{a:08X}, size 0x{s:X}) crosses the cut at 0x{c:08X}: "
                          f"{'shrunk' if write else 'shrink it'} to 0x{c - a:X}")
                    sym_lines[i] = line.replace(f"size:0x{m[3]}", f"size:0x{c - a:X}", 1)
                    break
    if not write:
        return 0
    assign = {f: n for n, p in enumerate(pieces) for f in p["functions"]}
    path = source_path(unit)
    text = path.read_text()
    text = cut_placeholders(text, cuts, {p["rodata"][0] for p in pieces[1:] if p["header"]}
                            if "numath/VuMath.h" in text else set())
    texts, notes = split_source(text, assign, len(pieces),
                                [tuple(p["rodata"]) for p in pieces])
    for note in notes:
        print(f"  source: {note}")
    for n, name in enumerate(names):
        dest = rl.ROOT / "src" / f"{name}{path.suffix}"
        if plan["head_to_previous"] and n == 0:
            prev_src = source_path(name)
            chunks0 = split_chunks(texts[0])
            kinds0 = [_chunk_kind(c, set(assign)) for c in chunks0]
            # keep each moved definition's own leading data chunks and the shared ones in order
            moved_text = "\n".join(c for c, k in zip(chunks0, kinds0) if k in ("def", "data", "def?"))
            receiver = prev_src.read_text()
            decls = needed_declarations([c for c, k in zip(chunks0, kinds0) if k == "shared"],
                                        moved_text, receiver)
            keep = {id(c) for c in decls}
            body = [c for c, k in zip(chunks0, kinds0)
                    if k in ("def", "data", "def?") or id(c) in keep]
            if moved_text:
                prev_src.write_text(receiver.rstrip("\n") + "\n\n/* tail of this TU, moved from "
                                    f"{unit} (retail .rodata has no header copy before it) */\n"
                                    + "\n".join(body).strip("\n") + "\n")
                print(f"  appended {len(body) - len(decls)} chunks and {len(decls)} declarations to "
                      f"{prev_src.relative_to(rl.ROOT)}")
            continue
        if dest.exists() and name != unit:
            raise SystemExit(f"error: {dest} exists")
        if name != unit and not has_definition(texts[n], set(assign)):
            # an empty object fails `dtk elf fixup`; a unit without source links the retail bytes
            print(f"  {name}: no C definitions, left without a source file")
            continue
        dest.write_text(texts[n].rstrip("\n") + "\n")
        print(f"  wrote {dest.relative_to(rl.ROOT)}")
    if names_out is not None:
        names_out.extend(n for n in names if n != previous and (rl.ROOT / "src" / f"{n}{path.suffix}").exists())
    entries = []
    for n, (p, name) in enumerate(zip(pieces, names)):
        entries.append((name, tuple(p["text"]), tuple(p["rodata"])))
    rl.SYMBOLS.write_text("\n".join(sym_lines))
    rl.SPLITS.write_text(_rewrite_splits(rl.SPLITS.read_text(), unit, entries, previous))
    cfg = rl.ROOT / "configure.py"
    new_units = [n for n in names if n not in (unit, previous)]
    cfg.write_text(_rewrite_configure(cfg.read_text(), unit, [n for n in names if n != previous]))
    print(f"  wrote splits.txt and configure.py ({len(new_units)} new units)")
    return 0


# --------------------------------------------------------------------------- literals

_EXTERN = re.compile(r"^[ \t]*extern[ \t]+(?:const[ \t]+)?(f32|float|f64|double|char|u8|s8|s32|u32)"
                     r"[ \t]+((?:lbl_([0-9A-Fa-f]{8}))|\w+)[ \t]*\[[ \t]*\w*[ \t]*\][ \t]*;[ \t]*\n", re.M)
_EXTERN_LIST = re.compile(r"^([ \t]*extern[ \t]+(?:const[ \t]+)?(?:char|u8|s8|s32|u32|f32|float|f64|double)[ \t]+)"
                          r"(\w+[ \t]*\[[ \t]*\][ \t]*(?:,[ \t]*\w+[ \t]*\[[ \t]*\][ \t]*)+);[ \t]*\n", re.M)


def _split_extern_lists(src: str) -> str:
    """`extern char a[], b[];` as one declaration per line, so each label can go on its own."""
    def one(m):
        names = [n.strip() for n in m[2].split(",")]
        return "".join(f"{m[1]}{n};\n" for n in names)
    return _EXTERN_LIST.sub(one, src)
_FLOATS = {"f32": ">f", "float": ">f", "f64": ">d", "double": ">d"}


def float_literal(raw: bytes) -> str | None:
    """Shortest C literal that parses back to RAW (4 bytes: float, 8: double); None for NaN/inf."""
    import math
    import struct
    fmt = ">f" if len(raw) == 4 else ">d"
    v = struct.unpack(fmt, raw)[0]
    if math.isnan(v) or math.isinf(v):
        return None
    for digits in range(1, 18):
        text = f"{v:.{digits}g}"
        try:
            if struct.pack(fmt, float(text)) == raw:
                break
        except OverflowError:  # FLT_MAX rounded to fewer digits overflows f32
            continue
    if "e" not in text and "." not in text:
        text += ".0"
    elif "e" in text and "." not in text.split("e")[0]:
        mant, exp = text.split("e")
        text = f"{mant}.0e{exp}"
    return text + ("f" if len(raw) == 4 else "")


def _short_string(data: bytes, off: int, tagged: bool) -> int:
    """Length of a 1-3 character string at OFF when symbols.txt tags the label `data:string`."""
    end = off
    while tagged and end < len(data) and 0x20 <= data[end] < 0x7F:
        end += 1
    return end - off if tagged and 0 < end - off < 4 and end < len(data) and data[end] == 0 else 0


def literal_rewrites(src: str, data: bytes, base: int,
                     strings: frozenset[str] = frozenset(),
                     addresses: dict[str, int] | None = None) -> tuple[str, list[str]]:
    """SRC with `extern` pool labels inside DATA (retail `.rodata` at BASE) replaced by literals.

    `lbl[0]` or `*lbl` of a float or double label becomes its value; a bare string label becomes the
    string (shorter than four characters only for a label in STRINGS, the `data:string` symbols).
    A declaration goes once nothing else names the label. Other uses stay and are
    reported, as is a label that holds neither a value nor a NUL-terminated string.
    A label not named `lbl_ADDR` (`str_...`) is rewritten when ADDRESSES (symbols.txt
    `.rodata` names) gives its address; `extern char a[], b[];` lists are split first.
    """
    notes = []
    addresses = addresses or {}
    split = _split_extern_lists(src)
    if split != src and any(m[2] in addresses or m[3] for m in _EXTERN.finditer(split)):
        src = split
    for m in list(_EXTERN.finditer(src)):
        if m[3]:
            addr = int(m[3], 16)
        elif m[2] in addresses:
            addr = addresses[m[2]]
        else:
            continue
        ctype, name = m[1], m[2]
        off = addr - base
        if not 0 <= off < len(data):
            continue
        if ctype in _FLOATS:
            size = 4 if _FLOATS[ctype] == ">f" else 8
            lit = float_literal(data[off:off + size]) if off + size <= len(data) else None
            if lit is None:
                notes.append(f"{name}: no literal for {data[off:off + size].hex()}")
                continue
            src = re.sub(rf"\b{name}\s*\[\s*0\s*\]|\*\s*{name}\b(?!\s*\[)", lit, src)
        else:
            n = rl._string_at(data, off) or _short_string(data, off, name in strings)
            if not n:
                notes.append(f"{name}: not a string at +0x{off:X}")
                continue
            lit = rl._c_string(data[off:off + n])
            if ctype not in ("char", "u8", "s8"):
                lit = f"({ctype} *){lit}"
            decl = m[0]
            parts = src.split(decl)
            parts = [re.sub(rf"\b{name}\b(?!\s*\[)", lambda _: lit, p) for p in parts]
            src = decl.join(parts)
        uses = len(re.findall(rf"\b{name}\b", src)) - src.count(m[0])
        if uses:
            notes.append(f"{name}: {uses} other uses kept")
        else:
            src = src.replace(m[0], "")
    return src, notes


# --------------------------------------------------------------------------- gate

_SYMBOL_LINE = re.compile(r"^(\w+) = \.rodata:0x([0-9A-Fa-f]+);", re.M)


def extern_rodata_offsets(src: str, base: int, size: int, symbols: str | None = None) -> set[int]:
    """Offsets of retail `.rodata` symbols that SRC reads through an extern declaration.

    Covers `lbl_ADDR` labels and named ones (`extern s32 str_Podrace_Go[];`), looked up in
    symbols.txt (SYMBOLS overrides its text). No definition emits such an item.
    """
    if symbols is None:
        symbols = (Path(__file__).resolve().parent.parent / "config/GL5E4F/symbols.txt").read_text()
    names = set(re.findall(r"\bextern\b[^;(]*?\b(\w+)\s*(?:\[[^\]]*\])*\s*;", src))
    names |= {f"lbl_{a}" for a in re.findall(r"\blbl_([0-9A-F]{8})\b", src)}
    out = set()
    for name, addr in _SYMBOL_LINE.findall(symbols):
        off = int(addr, 16) - base
        if name in names and 0 <= off < size:
            out.add(off)
    return out


def asm_pool_runs(retail: list[dict], defined: set[str], extern_offsets: set[int] = frozenset()) -> list[dict]:
    """Retail `.rodata` runs that only functions without a C definition refer to.

    `retail` is `unit_layout(...)["retail"]`. A run spans the items of asm-only functions
    and the unreferenced bytes between them; it stops at the first item a defined function
    refers to, which names the definition the placeholder goes before (`before`, None at
    the end of the section). Header copies are skipped; trailing unreferenced bytes are left
    to the next object's alignment. An item at one of EXTERN_OFFSETS is read through its
    retail label (`extern ... lbl_ADDR[]`), so no definition emits it: it joins the run.
    """
    runs: list[dict] = []
    cur: dict | None = None
    pending_end = None
    for it in sorted(retail, key=lambda i: i["offset"]):
        if it["kind"] == "header":
            continue
        refs = set(it.get("refs") or [])
        end = it["offset"] + it["size"]
        if not refs:
            if cur is not None:
                pending_end = end
            continue
        if refs & defined and it["offset"] not in extern_offsets:
            if cur is not None:
                cur["before"] = min(refs & defined)
                runs.append(cur)
                cur = None
            continue
        if cur is None:
            cur = {"start": it["offset"], "end": end, "owners": [], "before": None}
        cur["end"] = end
        pending_end = None
        for r in sorted(refs):
            if r not in cur["owners"]:
                cur["owners"].append(r)
    if cur is not None:
        runs.append(cur)
    for r in runs:
        r["end"] = (r["end"] + 3) & ~3
    return runs


def place_asm_pools(src: str, runs: list[dict], decls: list[list[str]], base: int) -> tuple[str, list[str]]:
    """Insert each run's placeholder declarations before its `before` definition.

    A run is skipped when the source already names an `unk_` placeholder inside it.
    Returns the new source and one note per run.
    """
    have = {int(m, 16) for m in re.findall(r"\bunk_([0-9A-Fa-f]{8})\b", src)}
    chunks = split_chunks(src)
    index = {definition_name(c): i for i, c in enumerate(chunks) if definition_name(c)}
    inserts: dict[int | None, list[str]] = defaultdict(list)
    notes = []
    for run, lines in zip(runs, decls):
        lo, hi = base + run["start"], base + run["end"]
        label = f"0x{lo:08X}..0x{hi:08X} ({', '.join(run['owners'])})"
        if any(lo <= a < hi for a in have):
            notes.append(f"{label}: already has a placeholder")
            continue
        at = index.get(run["before"]) if run["before"] else None
        if run["before"] and at is None:
            notes.append(f"{label}: {run['before']} has no definition here; skipped")
            continue
        text = (f"/* Pool of asm-only {', '.join(run['owners'])} "
                f"(retail .rodata 0x{lo:08X}..0x{hi:08X}). */\n" + "\n".join(lines) + "\n")
        inserts[at].append(text)
        notes.append(f"{label}: before {run['before'] or 'end of file'}")
    out = []
    for i, c in enumerate(chunks):
        if inserts.get(i) and out:
            # never between a `#define ... \` and its continuation: go before the directive
            lines = out[-1].split("\n")
            k = len(lines)
            while k and lines[k - 1].rstrip().endswith("\\"):
                k -= 1
            if k < len(lines):
                out[-1] = "\n".join(lines[:k])
                c = "\n".join(lines[k:]) + "\n" + c
            elif re.match(r"\s*#\s*define\b[^\n]*\\\n", out[-1]):
                c = out.pop() + "\n" + c  # a continued `#define` chunk: go before it too
        for t in inserts.get(i, []):
            out.append(t)
        out.append(c)
    text = "\n".join(out)
    for t in inserts.get(None, []):
        text = text.rstrip("\n") + "\n\n" + t
    return text, notes


def newly_counted(old: dict, new: dict) -> list[tuple[str, int]]:
    def scores(report):
        return {f["name"]: (f.get("fuzzy_match_percent", 0.0), int(f.get("size", 0)))
                for u in report.get("units", []) for f in u.get("functions", [])}
    a, b = scores(old), scores(new)
    return sorted((n, size) for n, (pct, size) in b.items()
                  if pct >= 100.0 and a.get(n, (0.0, 0))[0] < 100.0)


def matched_code(report: dict) -> int:
    return int(report.get("measures", {}).get("matched_code", 0))


def dol_identical() -> tuple[bool, str]:
    built = rl.BUILD / "main.dol"
    if not built.is_file():
        return False, "no build/GL5E4F/main.dol; run bash build.sh"
    out = subprocess.run([sys.executable, str(rl.ROOT / "tools" / "dol_compare.py"), str(built),
                          str(ra.DOL_PATH), "--linked-units"], capture_output=True, text=True).stdout
    line = next((ln for ln in out.splitlines() if ln.startswith("whole image:")), "whole image: ?")
    return line.startswith("whole image: 0 differing"), line


def strict_results(unit: str, names: list[str]) -> dict[str, str]:
    import contextlib
    import io
    import verify_fn as vf
    out = {}
    for n in names:
        buf, err_buf = io.StringIO(), io.StringIO()
        rc = 0
        try:
            with contextlib.redirect_stdout(buf), contextlib.redirect_stderr(err_buf):
                rc = vf.main(["--quiet", "--strict-symbols", "--unit", unit, n])
        except SystemExit as exc:
            rc = exc.code if isinstance(exc.code, int) else 1
        lines = (buf.getvalue() + err_buf.getvalue()).splitlines()
        line = next((ln for ln in lines if ln.startswith("RESULT:")), None)
        if line is None:
            err = next((ln for ln in lines if ln.lower().startswith("error")), f"exit {rc}")
            if "stale" in err or "not built" in err:
                raise SystemExit(f"{err}\nrun bash build.sh before the gate")
            line = "RESULT: " + err
        out[n] = line.removeprefix("RESULT: ").strip()
    return out


def function_scores(report: dict) -> dict[str, float]:
    """Function name -> objdiff fuzzy match percent (0 when objdiff has no score)."""
    return {f["name"]: f.get("fuzzy_match_percent") or 0.0
            for u in report.get("units", []) for f in u.get("functions", [])}


def gate(unit: str, base: Path, markdown: bool) -> int:
    old, new = json.loads(base.read_text()), json.loads(rl.REPORT.read_text())
    ok_dol, dol_line = dol_identical()
    fell = ra.regress(old, new)
    src = source_path(unit).read_text()
    names = [n for n in retail_order(unit) if n in {definition_name(c) for c in split_chunks(src)}]
    strict = strict_results(unit, names)
    bad = {n: r for n, r in strict.items() if r != "MATCH"}
    # A function that scored below 100% before the change and still does is a known code
    # mismatch, not a layout result: objdiff does not count it, so it cannot inflate the
    # gain. Report it, but block only on functions this change could have made count.
    old_scores, new_scores = function_scores(old), function_scores(new)
    known = {n for n in bad if old_scores.get(n, 0) < 100 and new_scores.get(n, 0) < 100}
    gained = newly_counted(old, new)
    before, after = matched_code(old), matched_code(new)
    layout = rl.unit_layout(unit)
    aligned = sum(1 for f in layout.get("functions", []) if f["aligned"])
    total = len(layout.get("functions", []))
    order_ok = layout.get("text_order", {}).get("same")
    ok = ok_dol and not fell and not set(bad) - known
    if markdown:
        print("## Matching evidence")
        print(f"- `bash build.sh`: {dol_line}.")
        print(f"- `rodata_anchors.py regress` against `{base.name}`: {len(fell)} functions fell.")
        print(f"- `verify_fn.py --quiet --strict-symbols --unit {unit}`: "
              + (f"MATCH for all {len(names)} source functions." if not bad else
                 f"{len(bad)} of {len(names)} not MATCH: " + ", ".join(
                     f"`{n}` ({r}{', below 100% before and after: not counted' if n in known else ''})"
                     for n, r in bad.items())))
        print(f"- Newly at 100% ({len(gained)} functions, {sum(s for _, s in gained):,} B): "
              + ", ".join(f"`{n}`" for n, _ in gained) + ".")
        print(f"- Matched code {before:,} → {after:,} B ({after - before:+,}).")
        print(f"- `rodata_layout.py diff {unit}`: {aligned}/{total} functions with literals at retail "
              f"offsets; text order {'matches retail' if order_ok else 'differs from retail'}.")
    else:
        print(f"dol      {'ok ' if ok_dol else 'BAD'} {dol_line}")
        print(f"regress  {'ok ' if not fell else 'BAD'} {len(fell)} fell")
        for u, f, a, b in fell:
            print(f"           {u} {f}: {a:.2f} -> {b:.2f}")
        print(f"strict   {'ok ' if not set(bad) - known else 'BAD'} {len(names) - len(bad)}/{len(names)} MATCH")
        for n, r in bad.items():
            print(f"           {n}: {r}" + (" (below 100% before and after: known, not counted)" if n in known else ""))
        print(f"counted  +{len(gained)} functions, {sum(s for _, s in gained):+,} B; matched code "
              f"{before:,} -> {after:,} ({after - before:+,})")
        for n, s in gained:
            print(f"           {n} {s}")
        print(f"layout   {aligned}/{total} at retail offsets; text order "
              f"{'ok' if order_ok else 'differs'}")
    return 0 if ok else 1


# --------------------------------------------------------------------------- main

def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("boundaries", help="units whose .rodata start retail places elsewhere")
    p.add_argument("--json", action="store_true")
    p = sub.add_parser("order", help="rewrite definitions in retail .text order")
    p.add_argument("unit")
    p.add_argument("--inline", nargs="*", default=[], help="functions retail defers (mark inline)")
    p.add_argument("--write", action="store_true")
    p = sub.add_parser("split", help="cut a multi-TU unit at its .rodata header copies")
    p.add_argument("unit")
    p.add_argument("--write", action="store_true", help="rewrite splits.txt, configure.py and the source")
    p.add_argument("--join", type=int, action="append", default=[], metavar="N",
                   help="keep piece N in the piece before it (repeatable)")
    p.add_argument("--promote", action="store_true",
                   help="write the split, then per piece drop the old placeholders and run literals, "
                        "asm-pools and place; build, gate every piece and roll everything back "
                        "unless the DOL stays identical and every gate passes")
    p.add_argument("--head-unit", action="store_true",
                   help="give a head without a header copy its own unit (PREVIOUS_N) instead of "
                        "appending it to the previous unit's source, whose types may clash")
    p = sub.add_parser("literals", help="replace extern .rodata pool labels with literals")
    p.add_argument("unit")
    p.add_argument("--write", action="store_true")
    p = sub.add_parser("asm-pools", help="placeholders for the pools of functions without C definitions")
    p.add_argument("unit")
    p.add_argument("--write", action="store_true")
    p = sub.add_parser("gate", help="DOL, regress, strict verify and counted bytes after a build")
    p.add_argument("unit")
    p.add_argument("--base", type=Path, required=True, help="report.json saved before the change")
    p.add_argument("--markdown", action="store_true")
    p = sub.add_parser("place", help="loop literal-placement repairs until the functions count")
    p.add_argument("unit")
    p.add_argument("functions", nargs="*", help="targets (default: the unit's strict-only functions)")
    p.add_argument("--write", action="store_true", help="keep the repairs (default: report, then restore)")
    p.add_argument("--rounds", type=int, default=12)
    p = sub.add_parser("promote", help="layout, build, gate and rollback for one or more units")
    p.add_argument("units", nargs="+", metavar="UNIT")
    p.add_argument("--write", action="store_true", help="keep gated promotions (default; accepted for parity)")
    p.add_argument("--dry-run", action="store_true", help="preview layout changes without building or keeping edits")
    p.add_argument("--rounds", type=int, default=12)
    p.add_argument("--timeout", type=float, default=120.0,
                   help="per-unit layout time budget in seconds (default: 120)")
    p.add_argument("--markdown", action="store_true", help="print PR evidence block for each kept unit")
    p.add_argument("--continue", dest="cont", action="store_true",
                   help="keep going through remaining units after a blocker instead of stopping")
    p = sub.add_parser("words", help="retail vs built .rodata word by word, with referencing functions")
    p.add_argument("unit")
    p.add_argument("lo", nargs="?", type=lambda x: int(x, 16), help="section offset (hex)")
    p.add_argument("hi", nargs="?", type=lambda x: int(x, 16))
    p.add_argument("--runs", action="store_true", help="only the differing runs (word-level diff)")
    p = sub.add_parser("objdiff", help="the unit's functions below 100%%, or one function's compact diff")
    p.add_argument("unit")
    p.add_argument("function", nargs="?")
    args = ap.parse_args(argv)

    if args.cmd in ("place", "promote", "words", "objdiff"):
        import rodata_place as rpl
        if args.cmd == "place":
            return rpl.place(args.unit, args.functions, args.write, args.rounds)
        if args.cmd == "promote":
            return rpl.promote_units(args.units, dry_run=args.dry_run, rounds=args.rounds,
                                     markdown=args.markdown, stop_on_blocker=not args.cont,
                                     timeout_s=args.timeout)
        rows = (rpl.objdiff_rows(args.unit, args.function) if args.cmd == "objdiff" else
                rpl.word_runs(args.unit) if args.runs else rpl.word_rows(args.unit, args.lo, args.hi))
        print("\n".join(rows))
        return 0

    if args.cmd == "boundaries":
        rows = boundary_rows()
        stakes = {u["unit"]: u["bytes"] for u in rl.group(rl.gap_rows())} if rl.REPORT.is_file() else {}
        for r in rows:
            r["strict_only_bytes"] = stakes.get(r["unit"], 0)
        rows.sort(key=lambda r: -r["strict_only_bytes"])
        for r in rows:
            if r["kind"] == "head belongs to the previous TU":
                r["head_functions"] = head_functions(r["unit"], r["proposed_start"])
        if args.json:
            print(json.dumps(rows, indent=2))
        else:
            _print_boundaries(rows)
        return 0
    if args.cmd == "order":
        path = source_path(args.unit)
        src = path.read_text()
        text, moved = reorder(src, retail_order(args.unit), set(args.inline))
        problems = inline_problems(text, set(args.inline)) if args.inline else []
        print(f"{len(moved)} definitions out of retail .text order" if moved else "definitions already in retail .text order")
        for p in problems:
            print(f"  inline: {p}")
        for p in [p for p in macro_problems(text) if p not in macro_problems(src)]:
            print(f"  macro: {p}")
        if args.write and text != src:
            path.write_text(text)
            print(f"wrote {path.relative_to(rl.ROOT)}")
        return 0
    if args.cmd == "split" and args.promote:
        import rodata_place as rpl
        return rpl.promote_split(args.unit, args.join, args.head_unit)
    if args.cmd == "split":
        return apply_split(join_pieces(split_plan(args.unit), args.join), args.write, args.head_unit)
    if args.cmd == "asm-pools":
        import verify_fn as vf
        lay = rl.unit_layout(args.unit)
        if lay.get("error"):
            print(f"error: {lay['error']}", file=sys.stderr)
            return 1
        base = lay["rodata"][0]
        elf = vf.Elf(rl.BUILD / "obj" / f"{args.unit}.o")
        data = elf.section_bytes(next(x for x in elf.sections if x.name == ".rodata"))
        path = source_path(args.unit)
        src = path.read_text()
        defined = {definition_name(c) for c in split_chunks(src)} - {None}
        named = extern_rodata_offsets(src, base, lay["rodata"][1] - base)
        runs = asm_pool_runs(lay["retail"], defined, named)
        decls = []
        for r in runs:
            try:
                decls.append(rl.placeholder_decls(data, base, r["start"], r["end"]))
            except ValueError as e:
                decls.append([f"/* FIXME: {e} */"])
        text, notes = place_asm_pools(src, runs, decls, base)
        for n in notes:
            print(n)
        if args.write and text != src:
            path.write_text(text)
            print(f"wrote {path.relative_to(rl.ROOT)}")
        return 0
    if args.cmd == "literals":
        import verify_fn as vf
        start, end = rl.split_ranges(args.unit)[".rodata"][:2]
        elf = vf.Elf(rl.BUILD / "obj" / f"{args.unit}.o")
        data = elf.section_bytes(next(s for s in elf.sections if s.name == ".rodata"))
        if len(data) != end - start:
            print(f"error: the split object's .rodata is 0x{len(data):X} B but splits.txt says "
                  f"0x{end - start:X} B; run `bash build.sh` after a boundary move", file=sys.stderr)
            return 1
        path = source_path(args.unit)
        src = path.read_text()
        tagged = frozenset(re.findall(r"^(\w+) = \.rodata:.*\bdata:string\b", rl.SYMBOLS.read_text(), re.M))
        addresses = {m[1]: int(m[2], 16) for m in re.finditer(
            r"^(\w+) = \.rodata:0x([0-9A-Fa-f]+);", rl.SYMBOLS.read_text(), re.M)}
        text, notes = literal_rewrites(src, data, start, tagged, addresses)
        for n in notes:
            print(f"  {n}")
        print(f"{len(_EXTERN.findall(src)) - len(_EXTERN.findall(text))} extern labels replaced")
        if args.write and text != src:
            path.write_text(text)
            print(f"wrote {path.relative_to(rl.ROOT)}")
        return 0
    return gate(args.unit, args.base, args.markdown)


if __name__ == "__main__":
    sys.exit(main())
