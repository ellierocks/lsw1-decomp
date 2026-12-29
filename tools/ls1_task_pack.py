#!/usr/bin/env python3
"""Generate a task folder and compact target brief for decompiling one function.

Running `python3 tools/ls1_task_pack.py NAME` ensures `work/NAME/` exists (without
overwriting hand-written files) and prints a bounded brief answering what matching
agents otherwise read across many files:
  - Target metadata, callers/callees, plan/donor leads, and pack file paths
  - Types, externs, and callee prototypes this function actually touches
  - Annotated assembly (compact offsets, inline float/string/global values, no padding/dups)
  - Existing unit body (if any) and top sibling functions touching the same fields/globals/callees
  - Best existing draft (unit, hillclimb, local, or sweep) and its first difference

Output files (`work/<FunctionName>/` by default; ignored by git):
  prompt.md          — LLM task description
  context.md         — Struct definitions, signatures, types
  donor_evidence.md  — Pinned OpenSaga leads, the Japanese PC x86 pair, limits and review instructions
  jp_x86.s           — Annotated Japanese PC x86 body of the paired function (with --x86 or pc_gc_body.py)
  jp_ghidra.c        — 32-bit MSVC x86 decompile when the pair's audit is supported (cache; no Ghidra here)
  asm.s              — Extracted assembly for the function (current build units only)
  asm.stamp          — Written by tools/pack_asm.py, which refreshes asm.s after a rebuild
  related_symbols.md — Callers, callees, Mac hints, data refs
  verify.sh          — Strict rebuild and verification command
  status.md          — Status: TODO / IN_PROGRESS / VERIFIED / PROMOTED / PARKED / BLOCKED

Usage:
    python3 tools/ls1_task_pack.py NuAnimKeyLerp
    python3 tools/ls1_task_pack.py fn_8001E76C --brief-only
    python3 tools/ls1_task_pack.py 0x8001E76C --json
    python3 tools/ls1_task_pack.py nuanim --top 3
    python3 tools/ls1_task_pack.py --out-dir work NuAnimKeyLerp
"""
import argparse
import bisect
import csv
import hashlib
import json
import math
import os
import re
import struct
import subprocess
import sys
import threading
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ASM_FILE = ROOT / "build/GL5E4F/asm/auto_01_800034A0_text.s"
SYMTAB = ROOT / "config/GL5E4F/symbols.txt"
SPLITS = ROOT / "config/GL5E4F/splits.txt"
CALLGRAPH = ROOT / "docs/symbol_donors/call_graph.tsv"
MAC_TSVS = [
    ROOT / "docs/symbol_donors/mac_lsw1_demo_symbols.tsv",
    ROOT / "docs/symbol_donors/mac_lsw2_symbols.tsv",
]

# Lazy donor module accessors (keep module import fast when only asm/brief helpers are needed).
def _mod(name: str):
    if __package__:
        import importlib
        return importlib.import_module(f".{name}", __package__)
    here = str(Path(__file__).resolve().parent)
    if here not in sys.path:
        sys.path.insert(0, here)
    import importlib
    return importlib.import_module(name)


class _LazyMod:
    def __init__(self, name: str):
        self._name = name
        self._loaded = None

    def _get(self):
        if self._loaded is None:
            self._loaded = _mod(self._name)
        return self._loaded

    def __getattr__(self, item):
        return getattr(self._get(), item)


opensaga = _LazyMod("opensaga")
pc_decomp_cache = _LazyMod("pc_decomp_cache")
pc_gc_anchors = _LazyMod("pc_gc_anchors")
pc_gc_body = _LazyMod("pc_gc_body")

TEXT_START = 0x800034A0

# Module → header mapping
MODULE_HEADERS = {
    "nufile":       ("nucore/nufile.h",),
    "numem":        ("nucore/numem.h",),
    "error":        ("nucore/numem.h",),
    "numath":       ("numath/numath.h",),
    "nuanim":       ("nu3dx/nuanim.h", "nu3dx/nu3dx.h"),
    "render":       ("nu3dx/nu3dx.h",),
    "scene":        ("nu3dx/nu3dx.h",),
    "nusound":      ("nusound/nusound.h",),
    "gamelib":      ("nu.h",),
    "gamecode":     ("nu.h",),
}

MODULES = {
    "nufile":  (0x800034A0, 0x80006000),
    "numem":   (0x80006F74, 0x80007468),
    "error":   (0x80007468, 0x80008000),
    "numath":  (0x80008000, 0x80012000),
    "nuanim":  (0x80016A00, 0x80024000),
    "render":  (0x80024000, 0x8005C000),
    "scene":   (0x8005C000, 0x80090000),
    "nusound": (0x80090000, 0x800B0000),
    "gamelib": (0x800B0000, 0x80100000),
    "gamecode":(0x80100000, 0x8018CB00),
}

NU2_PREFIXES = ("Nu", "Action_", "Condition_")


# ── helpers ──────────────────────────────────────────────────────────

_SYM_LINE_RE = re.compile(
    r"^(\S+)\s*=\s*\.([^:;\s]+):0x([0-9A-Fa-f]+);(?:[^\n]*?size:0x([0-9A-Fa-f]+))?",
    re.M,
)
_SYMTAB_CACHE: dict[tuple, tuple[list, dict, dict, dict]] = {}
_SYMTAB_LOCK = threading.Lock()


def _symtab_data():
    """Cached parsed symbols.txt: (funcs_list, by_name, by_addr, all_by_name)."""
    try:
        st = SYMTAB.stat()
        key = (SYMTAB, st.st_mtime_ns, st.st_size)
    except OSError:
        return [], {}, {}, {}
    with _SYMTAB_LOCK:
        hit = _SYMTAB_CACHE.get(key)
        if hit is not None:
            return hit
        funcs = []
        by_name = {}
        by_addr = {}
        all_by_name = {}
        text = SYMTAB.read_text(errors="replace")
        for m in _SYM_LINE_RE.finditer(text):
            name = m.group(1)
            sec = m.group(2)
            addr = int(m.group(3), 16)
            size = int(m.group(4), 16) if m.group(4) else 0
            rec = (addr, name, size, sec)
            funcs.append(rec)
            all_by_name.setdefault(name, rec)
            if name not in by_name:
                by_name[name] = rec
            if addr not in by_addr:
                by_addr[addr] = rec
        funcs.sort()
        _SYMTAB_CACHE.clear()
        val = (funcs, by_name, by_addr, all_by_name)
        _SYMTAB_CACHE[key] = val
        return val


def load_symtab():
    return list(_symtab_data()[0])


def resolve_target(raw: str):
    """Return (name, addr, size, section) or None."""
    _, by_name, by_addr, _ = _symtab_data()
    if raw.startswith(("0x", "0X")):
        try:
            addr = int(raw, 16)
        except ValueError:
            return None
        rec = by_addr.get(addr)
        return (rec[1], rec[0], rec[2], rec[3]) if rec else None
    rec = by_name.get(raw)
    if rec:
        return (rec[1], rec[0], rec[2], rec[3])
    return None


_SPLITS_CACHE: dict[tuple, tuple[list, list]] = {}
_SPLITS_LOCK = threading.Lock()


def _splits_data():
    """Cached splits.txt: (sorted_starts, list of (start, end, section, unit))."""
    try:
        st = SPLITS.stat()
        key = (SPLITS, st.st_mtime_ns, st.st_size)
    except OSError:
        return [], []
    with _SPLITS_LOCK:
        hit = _SPLITS_CACHE.get(key)
        if hit is not None:
            return hit
        units = []
        unit = None
        for line in SPLITS.read_text(errors="replace").splitlines():
            if line and not line[0].isspace() and line.endswith(":") and line != "Sections:":
                unit = line[:-1]
                continue
            m = re.match(r"\s+(\.\w+)\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)", line)
            if m and unit:
                units.append((int(m.group(2), 16), int(m.group(3), 16), m.group(1), unit))
        units.sort()
        starts = [u[0] for u in units]
        _SPLITS_CACHE.clear()
        _SPLITS_CACHE[key] = (starts, units)
        return starts, units


def unit_for_addr(addr: int) -> tuple[str, str]:
    """Return (section, split_unit) containing ADDR, or ('', '')."""
    starts, units = _splits_data()
    i = bisect.bisect_right(starts, addr) - 1
    if i >= 0:
        lo, hi, sec, unit = units[i]
        if lo <= addr < hi:
            return sec, unit
    return "", ""


def unit_source_path(unit: str) -> Path | None:
    """Resolve a split unit name like 'auto/game/levels_3.c' to an existing Path under src/."""
    if not unit:
        return None
    p = ROOT / "src" / unit
    if p.is_file():
        return p
    for ext in (".c", ".cpp", ".cp"):
        alt = (ROOT / "src" / unit).with_suffix(ext)
        if alt.is_file():
            return alt
    return None


_UNIT_ASM: dict[tuple, list[Path]] = {}


def build_asm_files():
    """The .s files of the current build, in search order.

    dtk leaves the asm of earlier splits behind (the old monolithic ASM_FILE among them), and
    those copies predate later relocation and symbol fixes. When build/GL5E4F/config.json
    exists, only the asm of the units it lists is searched; otherwise every .s under the asm
    directory, ASM_FILE first."""
    asm_dir = ASM_FILE.parent
    config = asm_dir.parent / "config.json"
    try:
        st = config.stat()
        key = (config, st.st_mtime_ns, st.st_size)
        if key not in _UNIT_ASM:
            data = json.loads(config.read_text())
            units = [u for c in [data, *data.get("modules", [])] for u in c.get("units", [])]
            _UNIT_ASM.clear()
            _UNIT_ASM[key] = sorted({asm_dir / Path(u["object"].split("/obj/", 1)[1]).with_suffix(".s")
                                     for u in units if "/obj/" in u.get("object", "")})
        current = [p for p in _UNIT_ASM[key] if p.is_file()]
        if current:
            return current
    except (OSError, ValueError, AttributeError, TypeError):
        pass
    paths = [ASM_FILE] + sorted(asm_dir.rglob("*.s")) if asm_dir.is_dir() else [ASM_FILE]
    return [p for p in dict.fromkeys(paths) if p.is_file()]


FN_LINE = re.compile(r"^[ \t]*\.fn[ \t]+([^\s,]+)", re.M)
_ASM_INDEX: dict[tuple, dict[str, Path]] = {}
_ASM_INDEX_LOCK = threading.Lock()


def asm_index():
    """{function name: first build asm file defining it}, rebuilt when any of the files change."""
    paths = build_asm_files()
    key = tuple((p, st.st_mtime_ns, st.st_size) for p in paths for st in [p.stat()])
    with _ASM_INDEX_LOCK:
        if key not in _ASM_INDEX:
            index: dict[str, Path] = {}
            for path in paths:
                for name in FN_LINE.findall(path.read_text()):
                    index.setdefault(name, path)
            _ASM_INDEX.clear()
            _ASM_INDEX[key] = index
        return _ASM_INDEX[key]


def _line_start(text, pattern, pos=0):
    """Offset of the first line from POS whose first non-blank text matches PATTERN, or -1."""
    for m in re.finditer(pattern, text[pos:] if pos else text):
        begin = text.rfind("\n", 0, pos + m.start()) + 1
        if not text[begin:pos + m.start()].strip(" \t"):
            return begin
    return -1


def fn_block(text, name):
    """The `.fn NAME` ... `.endfn NAME` lines of TEXT, or None."""
    start = _line_start(text, r"\.fn\s+" + re.escape(name) + r"(?:,|\s|$)")
    end = _line_start(text, r"\.endfn\s+" + re.escape(name) + r"(?:\s|$)", start) if start >= 0 else -1
    if end < 0:
        return None
    eol = text.find("\n", end)
    return "\n".join(text[start:eol if eol >= 0 else len(text)].splitlines()) + "\n"


def _direct_asm_candidates(addr: int) -> list[Path]:
    """Predict the single build .s file holding ADDR via splits.txt (O(1), no full asm scan)."""
    _, unit = unit_for_addr(addr)
    if not unit:
        return []
    asm_dir = ASM_FILE.parent
    guess = asm_dir / Path(unit).with_suffix(".s")
    if not guess.is_file():
        return []
    # Respect config.json so leftover split files are never returned.
    config = asm_dir.parent / "config.json"
    if config.is_file():
        allowed = set(build_asm_files())
        if guess not in allowed:
            return []
    return [guess]


def locate_asm(addr, size, known_name=None):
    """(assembly, build asm file) for the function at ADDR, or (None, None)."""
    candidates = [f"fn_{addr:08X}"]
    if known_name and known_name != candidates[0]:
        candidates.insert(0, known_name)
    # Fast path: jump straight to the split unit's .s file instead of reading all 370+ .s files.
    for path in _direct_asm_candidates(addr):
        raw = path.read_text(errors="replace")
        for candidate in candidates:
            if candidate in raw:
                text = fn_block(raw, candidate)
                if text is not None:
                    return text, path
    index = asm_index()
    for candidate in candidates:
        path = index.get(candidate)
        if path is not None:
            text = fn_block(path.read_text(errors="replace"), candidate)
            if text is not None:
                return text, path
    return None, None


def extract_asm(addr, size, known_name=None):
    """Extract assembly for the function at addr from the current build asm."""
    return locate_asm(addr, size, known_name)[0]


def callers_of(addr):
    """Return list of (caller_name, caller_addr) that call addr."""
    if not CALLGRAPH.is_file():
        return []
    needle_lo = f"{addr:08x}"
    needle_hi = f"{addr:08X}"
    results = []
    with open(CALLGRAPH) as f:
        for line in f:
            if (needle_lo not in line and needle_hi not in line) or line.startswith("#"):
                continue
            parts = line.rstrip("\n").split("\t")
            if len(parts) < 4:
                continue
            try:
                if int(parts[2].strip(), 16) == addr:
                    results.append((parts[0].strip(), parts[1].strip()))
            except ValueError:
                continue
    return results


def callees_of(addr):
    """Return list of (callee_name, callee_addr) called by addr."""
    if not CALLGRAPH.is_file():
        return []
    raw_name = f"fn_{addr:08X}"
    prefix = raw_name + "\t"
    results = []
    with open(CALLGRAPH) as f:
        for line in f:
            if not line.startswith(prefix):
                continue
            parts = line.rstrip("\n").split("\t")
            if len(parts) >= 4:
                results.append((parts[3].strip(), parts[2].strip()))
    return results


def find_mac_hits(query):
    """Return list of (source, name, demangled) from Mac TSVs."""
    if not query:
        return []
    results = []
    for tsv in MAC_TSVS:
        if not tsv.exists():
            continue
        source = tsv.stem.replace("mac_", "").replace("_symbols", "")
        with open(tsv, errors="replace") as f:
            for line in f:
                if query not in line:
                    continue
                row = line.rstrip("\r\n").split("\t")
                if len(row) < 8:
                    continue
                if row[4].strip() != "text":
                    continue
                clean = row[7].strip()
                if clean.endswith(".eh"):
                    continue
                if query in clean:
                    results.append((source, clean, row[8].strip() if len(row) > 8 else ""))
    return results


def extract_struct_defs(name, addr, mac_hits=None):
    """Return struct definitions relevant to this function."""
    module = None
    for mod, (lo, hi) in MODULES.items():
        if lo <= addr < hi:
            module = mod
            break

    header_files = MODULE_HEADERS.get(module, [])
    common_headers = ["types.h"]
    all_headers = common_headers + list(header_files)

    defs = []
    for hdr in all_headers:
        path = ROOT / "src" / hdr
        if not path.exists():
            continue
        content = path.read_text()
        defs.append(f"// From {hdr}\n{content.strip()}\n")

    return "\n".join(defs), module


def find_data_refs(asm_text):
    """Find data references (rodata/data/sdata globals) in the asm."""
    refs = set()
    for m in re.finditer(r'lbl_([0-9A-Fa-f]+)', asm_text):
        refs.add(f"0x{m.group(1)}")
    for m in re.finditer(r'fn_([0-9A-Fa-f]+)', asm_text):
        refs.add(f"fn_0x{m.group(1)}")
    return sorted(refs)


# ── object-neighborhood helpers ──────────────────────────────────────

def find_neighbors(name, addr, context=2):
    """Return list of (addr, name, size, sec) for functions around addr.

    Includes `context` entries before and after in address-sorted order.
    """
    funcs = load_symtab()
    idx = None
    for i, (a, n, _, _) in enumerate(funcs):
        if a == addr and n == name:
            idx = i
            break
    if idx is None:
        return None
    start = max(0, idx - context)
    end = min(len(funcs), idx + context + 1)
    return funcs[start:end]


def extract_asm_for_cluster(cluster):
    """Extract combined ASM for all functions in the cluster."""
    parts = []
    for addr, name, size, _ in cluster:
        asm = extract_asm(addr, size, name)
        if asm:
            parts.append(f"// {name} @ 0x{addr:08X}\n{asm}")
    return "\n\n".join(parts)


# ── priority scoring ─────────────────────────────────────────────────

def priority_score(name, addr, size, mac_hits, callee_list, asm_text):
    """Return a score (higher = better / easier to match first)."""
    score = 0

    # size — smaller is easier
    if size <= 0x100:
        score += 3
    elif size <= 0x400:
        score += 2
    else:
        score += 1

    # named — known name means we've already done symbol recovery
    if not name.startswith("fn_"):
        score += 2

    # Nu2 engine prefix — likely a well-structured engine function
    if any(name.startswith(p) for p in NU2_PREFIXES):
        score += 1

    # struct hints from Mac signatures
    if mac_hits:
        has_struct = False
        for _, clean, dem in mac_hits:
            if re.search(r'[a-z]+_s', clean + dem):
                has_struct = True
                break
        if has_struct:
            score += 2
        else:
            score += 1  # has Mac evidence even without structs

    # few callees — leaf-ish functions are easier
    n_callees = len(callee_list)
    if n_callees == 0:
        score += 3
    elif n_callees <= 2:
        score += 2
    elif n_callees <= 5:
        score += 1

    # control flow complexity — flag switch/jump tables
    if asm_text:
        # bctr = jump table / switch, blr only = leaf
        has_bctr = "bctr" in asm_text
        has_blr = "blr" in asm_text
        branch_count = len(re.findall(r'\bb\s', asm_text))
        inst_count = max(len(asm_text.splitlines()), 1)
        branch_ratio = branch_count / inst_count
        # No jump table = easier
        if not has_bctr:
            score += 2
        # Mostly straight-line = easier
        if branch_ratio < 0.1:
            score += 1
        # Leaf function (only blr at end) = easier
        if has_blr and branch_count <= 1:
            score += 1

    return score


def priority_label(score):
    if score >= 12:
        return "★ easy"
    elif score >= 9:
        return "◎ medium"
    elif score >= 6:
        return "◆ hard"
    return "▲ complex"


# ── file generators ──────────────────────────────────────────────────

def gen_prompt(name, addr, size, sec, module, mac_hits, struct_defs):
    mac_line = f"  - Mac evidence: {mac_hits[0][1]}" if mac_hits else ""
    dem_line = f"    Demangled: {mac_hits[0][2]}" if mac_hits and mac_hits[0][2] else ""
    struct_types = set()
    for _, clean, dem in mac_hits:
        for s in re.findall(r'(nu[a-z]+_s|NU[A-Z]+_s)', clean + dem):
            struct_types.add(s)

    struct_lines = ""
    if struct_types:
        struct_lines = "\n".join(f"  - `{s}`" for s in sorted(struct_types))
        struct_lines = f"\n### Known struct types\n{struct_lines}\n"

    return f"""# Decompile {name}

## Task

Write a matching C function for `{name}` in the LEGO Star Wars: The Video Game
(GameCube) decompilation project.

- **Symbol:** `{name}`
- **Address:** `0x{addr:08X}`
- **Size:** `0x{size:X}` ({size} bytes)
- **Section:** `{sec}`
- **Source module:** `{module or "unknown"}`

## Experiment loop

Read `docs/code_matching_workflow.md`. Establish a compiled baseline, then change one
source-level hypothesis per attempt. Record each with `tools/hillclimb.py try`
using `--unit`, `--source` and `--hypothesis`. Read the mismatch with
`python3 tools/score_fn.py {name} src/UNIT.c --diff-json`: the first line is the
same `!!` row as `--diff`, then the shorter objdiff ranges. `--diff` remains for a
listing of only a few instructions. Accept a candidate only with
`verify_fn.py --strict-symbols` (an objdiff percent is not a match). Park the
target at the experiment budget.
A strict function match is VERIFIED; only linked retail-range checks make it
PROMOTED. Screenshots and mnemonic similarity are not acceptance evidence.
Read `donor_evidence.md` before drafting game/Nu2 code. Inspect the listed donor
source and relevant callees/keywords against GC. Record accepted semantics,
rejected transfers or the no-hit/unavailable limit with `--donor-note` on the
first `hillclimb.py try`; retain that review in the PR or plateau handoff.
Donor names and generated caller labels are hypotheses; check current evidence
and rejected renames before using them as semantic facts.

## Reference decompiles

`tools/draft_fn.py {name}` writes `draft_m2c.c` and, when the Ghidra project exists,
`ghidra.c`. Read both before drafting: m2c keeps the register and offset shape, while Ghidra
shows named globals, loops and switches. Neither is matching source.
- Before adding a struct field or naming a global, run
  `python3 tools/ghidra_decompile.py xrefs <global>` and check the other READ/WRITE sites.
- For callers, strings or data tables, run the `rea` CLI on the ELF that
  `tools/ghidra_decompile.py status` prints ([Ghidra and REA](docs/research.md#ghidra-and-rea)).
- Paired-single code (`psq_l`, `ps_*`) decompiles to `halt_baddata`; read the assembly.
- `jp_x86.s` (present when the function has a Japanese PC pair) is the same function built
  by MSVC. Read it for branch-heavy code, switches, call-order doubts, unknown globals or
  constants and suspected inlines; skip it for straight-line leaves. Its offsets, registers
  and frame never transfer. An inferred pair is flagged at the top; check it first.
- `jp_ghidra.c` is present only when that pair's audit is `supported`. It is 32-bit MSVC
  x86. Struct offsets, calling convention and register use do not transfer; only control
  flow, constants and strings are evidence. Target assembly decides. A large body is a
  path to the shared cache, not a guess. Weak, partial, unchecked and missing pairs have
  no PC decompile.

## Constraints

- Match the original SN Systems ProDG for GameCube (Gekko) compiler output exactly.
- Use the provided struct definitions from `context.md`.
- Name all called functions exactly as given (keep `fn_ADDR` if unnamed).
- The stack frame and prologue/epilogue must match exactly.
- Preserve instruction selection; use the ProDG flags in configure.py.
- Register assignment in the original binary was determined by the
  PPC EABI calling convention (r3–r10 for parameters, r3 for return,
  r13–r31 are callee-saved).
- Use `f32` for `float`, `s32` for `int` / `signed int`, `u32` for
  `unsigned int`, `s16` for `short`, `u16` for `unsigned short`, `s8`
  for `char` (signed), `u8` for `unsigned char`.
- Do **not** add comments explaining what the code does.
- Match control flow exactly — every branch, every loop.

## Near misses

When the instruction stream is one to three instructions off, try the two fixes that
converted the 2026-12-03 near misses before register tuning or the permuter:
- **Embedded struct.** When the target forms `addi rX, rBASE, 0xN` once and then reads
  `0x0(rX)`, `0x4(rX)`, ..., type the region at `+0xN` as an embedded struct and read
  its fields through a pointer to it (`vis = &scene->vis;`), not as `0xN(rBASE)`
  (#402, fn_8000F488).
- **Float barrier.** When a float value is recomputed, folded into a later expression
  or moved into another register, keep it with `asm("" : "+f"(x));` right after its
  assignment (#403, fn_800AC8C8: two barriers took it from 130/140 to 140/140).
The sweep tries both (`tools/sweep_repairs/near_misses.py`); its row flags which one
it kept.
{struct_lines}
{mac_line}
{dem_line}
"""  # noqa: E501


def gen_context(name, addr, struct_defs_text, module):
    return f"""# Context for {name}

## Module
`{module or "unknown"}`

## Types
{struct_defs_text}

## Compilation
- Compiler: SN Systems ProDG 3.9.3 (tools/prodg_cc.py)
- CPU: Gekko
- Calling convention: PPC EABI (r3–r10 params, r3 return,
  r13–r31 callee-saved, match the target stack frame)
- ABI: No full IEEE denormals; `frsqrte` for reciprocal sqrt
"""


def gen_related_symbols(name, addr, callers, callees, mac_hits, data_refs):
    lines = [f"# Related symbols for {name}\n"]

    if callers:
        lines.append(f"## Callers ({len(callers)})\n")
        for cn, ca in sorted(callers, key=lambda x: x[1]):
            lines.append(f"- `{cn}` @ 0x{int(ca, 16):08X}")
        lines.append("")

    if callees:
        lines.append(f"## Callees ({len(callees)})\n")
        for cn, ca in sorted(callees, key=lambda x: x[1]):
            lines.append(f"- `{cn}` @ 0x{int(ca, 16):08X}")
        lines.append("")

    if mac_hits:
        lines.append(f"## Mac symbol hits ({len(mac_hits)})\n")
        seen = set()
        for src, clean, dem in mac_hits:
            if clean in seen: continue
            seen.add(clean)
            line = f"- [{src}] `{clean}`"
            if dem:
                line += f"\n  → `{dem}`"
            lines.append(line)
        lines.append("")

    if data_refs:
        lines.append(f"## Data references\n")
        for ref in data_refs:
            lines.append(f"- `{ref}`")
        lines.append("")

    return "\n".join(lines)


def gen_verify(name, addr, size, module):
    return f"""#!/usr/bin/env bash
# Strict verification for {name} (0x{addr:08X}). Run from repository root.
# Configure the candidate as NonMatching with compiler="prodg" first.
# Usage: bash work/{name}/verify.sh <unit> [compiled-symbol]
set -euo pipefail
unit=${{1:?Pass the configured comparison unit, e.g. numath/nuvec}}
extra=()
if [[ $# -ge 2 ]]; then extra+=(--compiled-symbol "$2"); fi
exec python3 tools/verify_fn.py {name} --unit "$unit" --build --strict-symbols "${{extra[@]}}"
"""


def gen_status(name, status="TODO"):
    return f"""# Status: {status}

Update this file as you work through the task.

Valid statuses:
  - TODO        — not started
  - IN_PROGRESS — actively working
  - VERIFIED    — strict function match; not yet linked
  - PROMOTED    — linked retail ranges verified
  - PARKED      — budget exhausted; record next hypothesis
  - BLOCKED     — blocked on a dependency or question

## Notes
"""
# ── object-neighborhood generators ────────────────────────────────────

def gen_candidate_c(cluster):
    """Generate a candidate.c template with stubs for all functions in the cluster."""
    lines = [
        '#include "types.h"',
        '// Add other required includes as needed',
        '',
        f'// Object-neighborhood matching cluster — {len(cluster)} functions',
        '// Fill in these stubs and compile them together as a single .o file',
        '// for more reliable register-allocation matching.',
        '',
    ]
    for addr, name, size, _ in cluster:
        if not name.startswith("fn_") and any(name.startswith(p) for p in NU2_PREFIXES):
            known = True
        else:
            known = False
        if known:
            lines.append(f'// {name} @ 0x{addr:08X} (0x{size:X} bytes, known name)')
            lines.append(f's32 {name}(void) {{')
            lines.append(f'    // TODO: implement')
            lines.append(f'    return 0;')
            lines.append(f'}}')
        else:
            lines.append(f'// TODO: {name} @ 0x{addr:08X} (0x{size:X} bytes)')
            lines.append(f's32 {name}(void) {{')
            lines.append(f'    // TODO: implement')
            lines.append(f'    return 0;')
            lines.append(f'}}')
        lines.append('')
    return '\n'.join(lines)


def gen_object_context(name, addr, cluster, module, struct_defs_text):
    mac_hits = find_mac_hits(name)
    if not mac_hits:
        mac_hits = find_mac_hits(f"fn_{addr:08X}")
    mac_lines = ""
    if mac_hits:
        seen = set()
        items = []
        for src, clean, dem in mac_hits:
            if clean in seen:
                continue
            seen.add(clean)
            items.append(f"  - [{src}] `{clean}`" + (f"\n    → `{dem}`" if dem else ""))
        mac_lines = "\n" + "\n".join(items)

    lines = [
        f'# Object-Neighborhood Context for {name}',
        '',
        '## Approach',
        '',
        'In object-neighborhood matching, a group of adjacent functions is',
        'compiled together as a single compilation unit (.c → .o). This',
        'gives the compiler more freedom for register allocation and produces',
        'output that closely matches the original binary, where these functions',
        'were likely part of the same source file.',
        '',
        f'## Cluster ({len(cluster)} functions)',
        '',
    ]
    for i, (a, n, s, sec) in enumerate(cluster):
        marker = ' ← **target**' if n == name and a == addr else ''
        lines.append(f'{i+1}. `{n}` @ `0x{a:08X}` (0x{s:X} bytes){marker}')
    lines.append('')
    lines.append(f'**Module:** `{module or "unknown"}`')
    lines.append('')
    if mac_lines:
        lines.append(f'**Mac evidence for target:**{mac_lines}')
        lines.append('')
    lines.append('## Types')
    lines.append('')
    lines.append(struct_defs_text)
    return '\n'.join(lines)


def gen_combined_related_symbols(cluster):
    """Generate cross-references for the entire cluster."""
    all_callers = {}
    all_callees = {}
    all_mac = {}
    all_data_refs = set()
    for addr, name, size, _ in cluster:
        for cn, ca in callers_of(addr):
            all_callers.setdefault(ca, []).append((cn, ca))
        for cn, ca in callees_of(addr):
            all_callees.setdefault(ca, []).append((cn, ca))
        mh = find_mac_hits(name)
        if not mh:
            mh = find_mac_hits(f"fn_{addr:08X}")
        for src, clean, dem in mh:
            all_mac[clean] = (src, clean, dem)
        asm_text = extract_asm(addr, size, name)
        if asm_text:
            all_data_refs.update(find_data_refs(asm_text))

    lines = [f'# Related Symbols for Cluster\n']

    if all_callers:
        lines.append(f'## Callers ({sum(len(v) for v in all_callers.values())})\n')
        for ca, items in sorted(all_callers.items()):
            names = [cn for cn, _ in items]
            lines.append(f"- 0x{int(ca, 16):08X}: {', '.join(sorted(names))}")
        lines.append('')

    if all_callees:
        lines.append(f'## Callees ({sum(len(v) for v in all_callees.values())})\n')
        for ca, items in sorted(all_callees.items()):
            names = [cn for cn, _ in items]
            lines.append(f"- 0x{int(ca, 16):08X}: {', '.join(sorted(names))}")
        lines.append('')

    if all_mac:
        lines.append(f'## Mac symbol hits ({len(all_mac)})\n')
        for clean in sorted(all_mac):
            src, _, dem = all_mac[clean]
            line = f"- [{src}] `{clean}`"
            if dem:
                line += f"\n  → `{dem}`"
            lines.append(line)
        lines.append('')

    if all_data_refs:
        lines.append(f'## Data references\n')
        for ref in sorted(all_data_refs):
            lines.append(f"- `{ref}`")
        lines.append('')

    return '\n'.join(lines)


def gen_object_verify(name, addr, cluster):
    commands = "\n".join(
        f'python3 tools/verify_fn.py {symbol} --unit "$unit" --build --strict-symbols'
        for _, symbol, _, _ in cluster)
    return f"""#!/usr/bin/env bash
# Verify every function in the configured NonMatching ProDG cluster.
# Read docs/code_matching_workflow.md before promotion.
set -euo pipefail
unit=${{1:?Pass the configured comparison unit}}
{commands}
"""


# ── task index ───────────────────────────────────────────────────────

def gen_index(tasks, out_root):
    """Write tasks/index.md with a sorted table of all task packs."""
    if not tasks:
        task_dirs = sorted(out_root.iterdir()) if out_root.exists() else []
    else:
        task_dirs = tasks

    rows = []
    for td in task_dirs:
        if not td.is_dir():
            continue
        # Read status
        status_file = td / "status.md"
        if status_file.exists():
            m = re.search(r'^# Status:\s*(\S+)', status_file.read_text(), re.M)
            status = m.group(1) if m else "TODO"
        else:
            status = "TODO"

        # Read prompt for metadata
        prompt_file = td / "prompt.md"
        size_str = ""
        module = ""
        addr = ""
        if prompt_file.exists():
            text = prompt_file.read_text()
            m = re.search(r'\*\*Size:\*\*\s*`(0x[0-9A-Fa-f]+)`', text)
            if m: size_str = m.group(1)
            m = re.search(r'\*\*Source module:\*\*\s*`([^`]+)`', text)
            if m: module = m.group(1)
            m = re.search(r'\*\*Address:\*\*\s*`([^`]+)`', text)
            if m: addr = m.group(1)

        name = td.name
        # Score from asm analysis
        asm_file = td / "asm.s"
        if asm_file.exists():
            asm_text = asm_file.read_text()
            has_bctr = "bctr" in asm_text
            n_callees = asm_text.count("bl ")
            inst_count = len(asm_text.splitlines())
            branch_count = len(re.findall(r'\bb\s', asm_text))
        else:
            has_bctr = False
            n_callees = 0
            inst_count = 0
            branch_count = 0

        # Recompute a rough score from the files on disk
        score = 0
        if not name.startswith("fn_"):
            score += 2
        if any(name.startswith(p) for p in NU2_PREFIXES):
            score += 1
        if not has_bctr:
            score += 2

        # Read mac hits from related_symbols.md
        rs_file = td / "related_symbols.md"
        has_struct_mac = False
        if rs_file.exists():
            if re.search(r'nudathdr_s|nuanimkey_s|nuvec_s', rs_file.read_text()):
                has_struct_mac = True

        if has_struct_mac:
            score += 2

        if n_callees <= 2:
            score += 2
        elif n_callees <= 5:
            score += 1
        if inst_count > 0 and branch_count / inst_count < 0.1:
            score += 1
        if size_str:
            try:
                sz = int(size_str, 16)
                if sz <= 0x100: score += 3
                elif sz <= 0x400: score += 2
                else: score += 1
            except ValueError:
                pass

        label = priority_label(score)
        rows.append((score, name, module, size_str or "?", status, label))

    rows.sort(key=lambda x: (-x[0], x[1]))

    lines = [
        "# Task Index",
        "",
        "Priority scores: higher = easier to match first.",
        "",
        "| Score | Label | Task | Module | Size | Status |",
        "|-------|-------|------|--------|------|--------|",
    ]
    for score, name, module, size, status, label in rows:
        lines.append(f"| {score} | {label} | `{name}` | {module} | {size} | {status} |")
    lines.append("")

    return "\n".join(lines)


# ── brief engine (DOL constants, annotated asm, touched C/headers, siblings, best draft) ──

_INSN_LINE_RE = re.compile(
    r"^/\*\s*([0-9A-Fa-f]{8})\s+[0-9A-Fa-f]{8}\s+((?:[0-9A-Fa-f]{2}\s*){4})\s*\*/\s*(.*)$"
)
_RELOC_OP_RE = re.compile(r"\b([A-Za-z_][\w$]*)@(ha|h|l|sda21|sda2)\b")
_BRANCH_TARGET_RE = re.compile(r"(?<![A-Za-z0-9_])(\.L_[0-9A-Fa-f]+)\b")
_BL_TARGET_RE = re.compile(r"^(?:bl|b)\s+([A-Za-z_][\w$]*)\s*$")
_OFFSET_MEM_RE = re.compile(r"\b(-?0x[0-9A-Fa-f]+|-?\d+)\((r\d+)\)")
_DIRECTIVE_PREFIXES = (".fn ", ".endfn", ".global ", ".globl ", ".hidden ", ".sym ", ".balign", ".skip", ".align", ".size ")
_C_PRIMITIVES = {
    "void", "char", "short", "int", "long", "float", "double", "signed", "unsigned",
    "const", "volatile", "static", "extern", "inline", "register", "struct", "union", "enum",
    "u8", "s8", "u16", "s16", "u32", "s32", "u64", "s64", "f32", "f64", "BOOL", "bool",
    "size_t", "ptrdiff_t", "intptr_t", "uintptr_t", "M2C_UNK", "M2C_UNK8", "M2C_UNK16", "M2C_UNK32",
}
_COMMON_CALLEES = {
    "memset", "memcpy", "memmove", "strcpy", "strncpy", "strcmp", "strlen", "sprintf",
    "NuMemAlloc", "NuMemFree", "__ashldi3", "__lshrdi3", "__ashrdi3", "__divdi3", "__moddi3",
    "__fixsfsi", "__fixdfsi", "__floatdisf", "__floatdidf", "sin", "cos", "sinf", "cosf", "sqrt", "sqrtf",
}
_INCLUDE_RE = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.M)

_DOL_CACHE: dict[Path, "_DolReader | None"] = {}
_REPORT_CACHE: dict[tuple, dict] = {}
_JP_ANCHORS_CACHE: dict[tuple, dict[int, tuple[int, str, str]]] = {}
_SWEEP_RESULTS_CACHE: dict[tuple, dict[str, dict]] = {}
_C_FILE_CACHE: dict[tuple, dict] = {}


class _DolReader:
    """Fast read-only reader for GameCube DOL sections (constants and strings)."""

    def __init__(self, path: Path):
        self.path = path
        self.sections: list[tuple[int, int, int]] = []  # (vma_start, vma_end, file_off)
        with path.open("rb") as f:
            hdr = f.read(0xE4)
        if len(hdr) < 0xD8:
            return
        offs = struct.unpack_from(">18I", hdr, 0x00)
        addrs = struct.unpack_from(">18I", hdr, 0x48)
        sizes = struct.unpack_from(">18I", hdr, 0x90)
        for off, addr, size in zip(offs, addrs, sizes):
            if size and addr:
                self.sections.append((addr, addr + size, off))
        self.sections.sort()
        self._data: bytes | None = None

    def read_bytes(self, addr: int, n: int) -> bytes | None:
        for lo, hi, off in self.sections:
            if lo <= addr < hi:
                avail = min(n, hi - addr)
                if self._data is None:
                    try:
                        self._data = self.path.read_bytes()
                    except OSError:
                        return None
                pos = off + (addr - lo)
                return self._data[pos:pos + avail]
        return None


def _get_dol() -> _DolReader | None:
    for rel in ("orig/GL5E4F/sys/main.dol", "build/GL5E4F/main.dol"):
        p = ROOT / rel
        if p.is_file():
            if p not in _DOL_CACHE:
                try:
                    _DOL_CACHE[p] = _DolReader(p)
                except OSError:
                    _DOL_CACHE[p] = None
            return _DOL_CACHE[p]
    return None


def _format_f32(val: float) -> str:
    if math.isnan(val):
        return "NaNf"
    if math.isinf(val):
        return "-Inff" if val < 0 else "Inff"
    s = f"{val:.7g}"
    if "." not in s and "e" not in s and "E" not in s:
        s += ".0"
    return s + "f"


def _format_f64(val: float) -> str:
    if math.isnan(val):
        return "NaN"
    if math.isinf(val):
        return "-Inf" if val < 0 else "Inf"
    s = f"{val:.12g}"
    if "." not in s and "e" not in s and "E" not in s:
        s += ".0"
    return s


def _try_cstring(raw: bytes | None) -> str | None:
    if not raw:
        return None
    nul = raw.find(b"\x00")
    if nul < 2:
        return None
    chunk = raw[:nul]
    # Printable ASCII (plus tab/newline/CR)
    if all(0x20 <= b <= 0x7E or b in (9, 10, 13) for b in chunk):
        txt = chunk.decode("ascii").replace("\\", "\\\\").replace("\n", "\\n").replace("\r", "\\r").replace("\t", "\\t").replace('"', '\\"')
        if len(txt) > 44:
            txt = txt[:41] + "..."
        return f'"{txt}"'
    return None


def _annotate_symbol(sym: str, mnem: str, dol: _DolReader | None, all_syms: dict) -> str:
    rec = all_syms.get(sym)
    if rec is None:
        return ""
    addr, _, size, sec = rec
    sec_dot = f".{sec}" if sec and not sec.startswith(".") else sec
    if dol is not None and sec_dot in (".rodata", ".sdata2", ".data", ".sdata"):
        if mnem in ("lfs", "lfsu", "lfsx"):
            raw = dol.read_bytes(addr, 4)
            if raw and len(raw) == 4:
                return _format_f32(struct.unpack(">f", raw)[0])
        if mnem in ("lfd", "lfdu", "lfdx"):
            raw = dol.read_bytes(addr, 8)
            if raw and len(raw) == 8:
                return _format_f64(struct.unpack(">d", raw)[0])
        if mnem in ("addi", "lis") and sec_dot in (".rodata", ".data"):
            s = _try_cstring(dol.read_bytes(addr, 64))
            if s is not None:
                return s
        if mnem in ("lwz", "lhz", "lha", "lbz") and sec_dot in (".rodata", ".sdata2", ".sdata"):
            n = 4 if mnem == "lwz" else (2 if mnem in ("lhz", "lha") else 1)
            raw = dol.read_bytes(addr, n)
            if raw and len(raw) == n:
                v = int.from_bytes(raw, "big", signed=(mnem == "lha"))
                if sec_dot in (".rodata", ".sdata2"):
                    return f"0x{v:x}" if v >= 16 or v < 0 else str(v)
                return f"{sec_dot} {size}B = 0x{v:x}" if size else f"{sec_dot} = 0x{v:x}"
    if sec_dot:
        return f"{sec_dot} {size}B" if size else sec_dot
    return ""


def _jp_anchors_map() -> dict[int, tuple[int, str, str]]:
    """Fast map: gc_addr -> (pc_addr, evidence, audit_verdict) from gc_pc_anchors.tsv."""
    candidates = [ROOT / "build/pc_analysis/gc_pc_anchors.tsv"]
    try:
        sw = _mod("shared_work").shared_work()
        candidates.append(sw.parent / "build/pc_analysis/gc_pc_anchors.tsv")
    except Exception:
        pass
    path = next((p for p in candidates if p.is_file()), None)
    if path is None:
        return {}
    try:
        st = path.stat()
        key = (path, st.st_mtime_ns, st.st_size)
    except OSError:
        return {}
    hit = _JP_ANCHORS_CACHE.get(key)
    if hit is not None:
        return hit
    table: dict[int, tuple[int, str, str]] = {}
    for line in path.read_text(errors="replace").splitlines():
        cols = line.split("\t")
        if len(cols) < 4 or not cols[0].startswith("0x") or not cols[2].startswith("0x"):
            continue
        try:
            gc_a = int(cols[0], 16)
            pc_a = int(cols[2], 16)
        except ValueError:
            continue
        ev = cols[3].strip()
        audit = cols[4].split(":", 1)[0].strip() if len(cols) > 4 and cols[4].strip() else "unchecked"
        table[gc_a] = (pc_a, ev, audit)
    _JP_ANCHORS_CACHE.clear()
    _JP_ANCHORS_CACHE[key] = table
    return table


def _report_for(name: str) -> tuple[str, float | None] | None:
    path = ROOT / "build/GL5E4F/report.json"
    if not path.is_file():
        return None
    try:
        st = path.stat()
        key = (path, st.st_mtime_ns, st.st_size)
    except OSError:
        return None
    table = _REPORT_CACHE.get(key)
    if table is None:
        table = {}
        try:
            data = json.loads(path.read_text())
            for unit in data.get("units", []):
                uname = unit.get("name", "")
                for fn in unit.get("functions") or []:
                    pct = fn.get("fuzzy_match_percent")
                    table[fn["name"]] = (uname, round(float(pct), 2) if pct is not None else None)
        except (OSError, ValueError):
            table = {}
        _REPORT_CACHE.clear()
        _REPORT_CACHE[key] = table
    return table.get(name)


def _park_for(name: str) -> str | None:
    plan_path = ROOT / "config/plan.toml"
    if not plan_path.is_file():
        return None
    text = plan_path.read_text(errors="replace")
    if name not in text:
        return None
    m = re.search(rf'["\']?{re.escape(name)}["\']?\s*=\s*"([^"]+)"', text)
    return m.group(1) if m else None


def _sweep_result_for(name: str) -> dict | None:
    candidates = [ROOT / "work/sweep/results.json"]
    try:
        sw = _mod("shared_work").shared_work()
        candidates.append(sw / "sweep/results.json")
    except Exception:
        pass
    for path in candidates:
        if not path.is_file():
            continue
        try:
            st = path.stat()
            key = (path, st.st_mtime_ns, st.st_size)
        except OSError:
            continue
        table = _SWEEP_RESULTS_CACHE.get(key)
        if table is None:
            table = {}
            try:
                rows = json.loads(path.read_text())
                if isinstance(rows, list):
                    for r in rows:
                        if isinstance(r, dict) and r.get("name"):
                            table[r["name"]] = r
                elif isinstance(rows, dict):
                    for k, r in rows.items():
                        if isinstance(r, dict):
                            table[k] = r
            except (OSError, ValueError):
                table = {}
            _SWEEP_RESULTS_CACHE[key] = table
        if name in table:
            return table[name]
    return None


def _parse_and_annotate_asm(asm_text: str, base_addr: int, name: str,
                            max_asm: int = 120, asm_path_label: str = "") -> dict:
    """Parse raw dtk asm, remove padding/duplicate labels, annotate constants/globals."""
    _, _, _, all_syms = _symtab_data()
    dol = _get_dol()
    raw_items: list[tuple[str, object]] = []  # ('label', lbl) or ('insn', (addr, word, text))
    referenced_labels: set[str] = set()

    for line in asm_text.splitlines():
        s = line.strip()
        if not s or any(s.startswith(p) for p in _DIRECTIVE_PREFIXES):
            continue
        m = _INSN_LINE_RE.match(line)
        if m:
            iaddr = int(m.group(1), 16)
            word = m.group(2).replace(" ", "").upper()
            text = m.group(3).split("/*", 1)[0].strip()
            if not text:
                continue
            raw_items.append(("insn", (iaddr, word, text)))
            for lm in _BRANCH_TARGET_RE.findall(text):
                referenced_labels.add(lm)
            continue
        if s.endswith(":") and not s.startswith("/*"):
            lbl = s[:-1].strip()
            raw_items.append(("label", lbl))

    # Drop trailing padding (.4byte 0x00000000 or trailing nop after final blr).
    while raw_items:
        kind, payload = raw_items[-1]
        if kind == "label":
            raw_items.pop()
            continue
        _, word, text = payload
        if word == "00000000" or text.startswith(".4byte 0x00000000"):
            raw_items.pop()
            continue
        break
    # Also drop trailing alignment nops after a final blr.
    last_blr = max((i for i, (k, p) in enumerate(raw_items) if k == "insn" and p[2] == "blr"), default=-1)
    if last_blr >= 0 and last_blr < len(raw_items) - 1:
        tail = raw_items[last_blr + 1:]
        if all(k == "label" or (k == "insn" and p[2] == "nop") for k, p in tail):
            raw_items = raw_items[:last_blr + 1]

    # Collect structured data, deduplicate consecutive labels, drop unreferenced labels.
    insns: list[tuple[int, int, str, str]] = []  # (addr, rel_off, text, word)
    callees: list[str] = []
    callees_seen: set[str] = set()
    data_refs: dict[str, set[str]] = {}
    reg_offsets: set[int] = set()
    rendered_entries: list[tuple[int, str]] = []  # (insn_index or -1 for label, line)
    pending_label: str | None = None
    seen_data_note: set[str] = set()

    for kind, payload in raw_items:
        if kind == "label":
            if payload in referenced_labels and pending_label is None:
                pending_label = payload
            continue
        iaddr, word, text = payload
        rel = iaddr - base_addr
        idx = len(insns)
        insns.append((iaddr, rel, text, word))
        if pending_label is not None:
            rendered_entries.append((-1, f"{pending_label}:"))
            pending_label = None

        parts = text.split(None, 1)
        mnem = parts[0]
        ops = parts[1] if len(parts) > 1 else ""
        note = ""

        bm = _BL_TARGET_RE.match(text)
        if bm:
            target_sym = bm.group(1)
            if target_sym != name and not target_sym.startswith(".L_") and target_sym not in callees_seen:
                callees_seen.add(target_sym)
                callees.append(target_sym)
        else:
            for sym, mode in _RELOC_OP_RE.findall(ops):
                rec = all_syms.get(sym)
                is_fn = rec is not None and rec[3] in ("text", "init")
                if is_fn:
                    if sym != name and sym not in callees_seen:
                        callees_seen.add(sym)
                        callees.append(sym)
                else:
                    data_refs.setdefault(sym, set()).add("sda21" if mode in ("sda21", "sda2") else "ha_l")
                    if mode in ("l", "sda21", "sda2"):
                        cand = _annotate_symbol(sym, mnem, dol, all_syms)
                        if cand:
                            # Always show float/string literals inline; show non-literal globals on first use.
                            if cand.startswith('"') or cand.endswith("f") or mnem in ("lfs", "lfd") or sym not in seen_data_note:
                                note = cand
                                seen_data_note.add(sym)
            for off_s, reg in _OFFSET_MEM_RE.findall(ops):
                if reg not in ("r0", "r1", "r2", "r13"):
                    try:
                        ov = int(off_s, 0)
                        if 0 <= ov <= 0x2000:
                            reg_offsets.add(ov)
                    except ValueError:
                        pass

        line_str = f"+{rel:03x}  {text}"
        if note:
            line_str = f"{line_str:<42} # {note}"
        rendered_entries.append((idx, line_str))

    # Bound rendered assembly while preserving prologue + epilogue.
    total_insns = len(insns)
    truncated = False
    if max_asm > 0 and total_insns > max_asm:
        truncated = True
        tail_keep = min(16, max(4, max_asm // 5))
        head_keep = max(1, max_asm - tail_keep)
        out_lines = []
        omitted_start = head_keep
        omitted_end = total_insns - tail_keep
        omitted_emitted = False
        for iidx, ln in rendered_entries:
            if iidx == -1:
                # Attach label to the region it precedes
                if not omitted_emitted:
                    out_lines.append(ln)
                elif len(out_lines) and not out_lines[-1].startswith("; ..."):
                    out_lines.append(ln)
                continue
            if iidx < omitted_start:
                out_lines.append(ln)
            elif iidx >= omitted_end:
                if not omitted_emitted:
                    loc = f"; full: {asm_path_label}" if asm_path_label else ""
                    out_lines.append(f"; ... (+{omitted_end - omitted_start} insns omitted{loc}) ...")
                    omitted_emitted = True
                out_lines.append(ln)
            else:
                if not omitted_emitted:
                    loc = f"; full: {asm_path_label}" if asm_path_label else ""
                    out_lines.append(f"; ... (+{omitted_end - omitted_start} insns omitted{loc}) ...")
                    omitted_emitted = True
        # Drop any dangling label right before the omission marker
        cleaned = []
        for ln in out_lines:
            if ln.startswith("; ...") and cleaned and cleaned[-1].endswith(":"):
                cleaned.pop()
            cleaned.append(ln)
        asm_rendered = "\n".join(cleaned)
    else:
        asm_rendered = "\n".join(ln for _, ln in rendered_entries)

    return {
        "insns": insns,
        "callees": callees,
        "data_refs": data_refs,
        "reg_offsets": sorted(reg_offsets),
        "text": asm_rendered,
        "total_insns": total_insns,
        "truncated": truncated,
    }


# ── C / header parsing for touched types, prototypes, externs & siblings ──

_C_STRIP_RE = re.compile(
    r'//[^\n]*|/\*[\s\S]*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'',
)


def _strip_c_comments_and_strings(text: str) -> str:
    """Replace comments and string/char literal bodies with spaces, preserving newlines and length."""
    def repl(m: re.Match) -> str:
        s = m.group(0)
        if s[0] in ('"', "'"):
            return s[0] + re.sub(r"[^\n]", " ", s[1:-1]) + s[-1]
        if "\n" not in s:
            return " " * len(s)
        return re.sub(r"[^\n]", " ", s)
    return _C_STRIP_RE.sub(repl, text)


def parse_c_file(path: Path) -> dict:
    """Parse top-level structs, typedefs, externs, prototypes and function definitions from PATH."""
    try:
        st = path.stat()
        key = (path.resolve(), st.st_mtime_ns, st.st_size)
    except OSError:
        return {"includes": [], "structs": {}, "externs": {}, "protos": {}, "funcs": {}}
    hit = _C_FILE_CACHE.get(key)
    if hit is not None:
        return hit

    raw = path.read_text(errors="replace")
    clean = _strip_c_comments_and_strings(raw)
    try:
        rel = str(path.resolve().relative_to(ROOT))
    except ValueError:
        rel = str(path)

    includes = _INCLUDE_RE.findall(raw)
    structs: dict[str, tuple[str, int, int, str]] = {}
    externs: dict[str, tuple[str, int, str]] = {}
    protos: dict[str, tuple[str, int, str]] = {}
    funcs: dict[str, tuple[str, int, int, str, str]] = {}

    # Line number table (byte offset -> 1-based line number via bisect)
    nl_offs = [0]
    pos = -1
    while True:
        pos = raw.find("\n", pos + 1)
        if pos < 0:
            break
        nl_offs.append(pos + 1)

    def line_of(offset: int) -> int:
        return bisect.bisect_right(nl_offs, offset)

    # Walk top-level statements separated by ';' or top-level '{ ... }' blocks.
    n = len(clean)
    i = 0
    while i < n:
        # Skip whitespace and preprocessor lines
        while i < n and clean[i] in " \t\r\n;":
            i += 1
        if i >= n:
            break
        if clean[i] == "#":
            # Skip logical preprocessor line (handling backslash continuation)
            while i < n:
                j = clean.find("\n", i)
                if j < 0:
                    i = n
                    break
                if j > 0 and raw[j - 1] == "\\":
                    i = j + 1
                    continue
                i = j + 1
                break
            continue

        stmt_start = i
        depth = 0
        saw_brace = False
        brace_open = -1
        brace_close = -1
        stmt_end = n
        while i < n:
            ch = clean[i]
            if ch == "{":
                if depth == 0:
                    brace_open = i
                    saw_brace = True
                depth += 1
            elif ch == "}":
                depth -= 1
                if depth == 0:
                    brace_close = i
                    # Could be function body (ends here) OR struct/typedef/array init (continues to ';')
                    head_clean = clean[stmt_start:brace_open].strip()
                    if not (head_clean.startswith(("struct", "union", "enum", "typedef"))
                            or "=" in head_clean or head_clean.endswith("=")):
                        stmt_end = i + 1
                        i += 1
                        break
            elif ch == ";" and depth == 0:
                stmt_end = i + 1
                i += 1
                break
            i += 1

        chunk_clean = clean[stmt_start:stmt_end].strip()
        chunk_raw = raw[stmt_start:stmt_end].strip()
        if not chunk_clean:
            continue
        start_ln = line_of(stmt_start)
        end_ln = line_of(max(stmt_start, stmt_end - 1))

        # 1. struct / union / enum / typedef block
        if saw_brace and brace_close >= 0 and chunk_clean.endswith(";"):
            head = clean[stmt_start:brace_open].strip()
            tail = clean[brace_close + 1:stmt_end - 1].strip()
            if re.match(r"^(?:typedef\s+)?(?:struct|union|enum)\b", head):
                names = set()
                m_tag = re.search(r"\b(?:struct|union|enum)\s+([A-Za-z_]\w*)", head)
                if m_tag:
                    names.add(m_tag.group(1))
                if head.startswith("typedef") and tail:
                    for part in tail.split(","):
                        m_al = re.search(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*$", part.strip())
                        if m_al:
                            names.add(m_al.group(1))
                for nm in names:
                    structs.setdefault(nm, (rel, start_ln, end_ln, chunk_raw))
                # Also record nested named struct tags inside the body
                for m_in in re.finditer(r"\b(?:struct|union)\s+([A-Za-z_]\w*)\s*\{", clean[brace_open + 1:brace_close]):
                    inner_nm = m_in.group(1)
                    structs.setdefault(inner_nm, (rel, start_ln, end_ln, chunk_raw))
                continue

        # 2. simple typedef (no braces)
        if not saw_brace and chunk_clean.startswith("typedef "):
            m_al = re.search(r"([A-Za-z_]\w*)\s*(?:\([^)]*\))?\s*(?:\[[^\]]*\])?\s*;$", chunk_clean)
            if m_al:
                structs.setdefault(m_al.group(1), (rel, start_ln, end_ln, chunk_raw))
            continue

        # 3. Function definition (has top-level '{ ... }' and '(' before '{')
        if saw_brace and brace_open >= 0 and not chunk_clean.endswith(";"):
            sig_clean = clean[stmt_start:brace_open].strip()
            sig_raw = " ".join(raw[stmt_start:brace_open].strip().split())
            if "(" in sig_clean and "=" not in sig_clean.split("(", 1)[0]:
                # Extract function name immediately before the outermost parameter '('
                p_idx = sig_clean.find("(")
                # Handle function-pointer return or normal return: grab last ident before '('
                m_fn = re.search(r"([A-Za-z_]\w*)\s*$", sig_clean[:p_idx])
                if m_fn:
                    fn_name = m_fn.group(1)
                    if fn_name not in ("if", "for", "while", "switch", "return"):
                        funcs.setdefault(fn_name, (rel, start_ln, end_ln, sig_raw, chunk_raw))
                        protos.setdefault(fn_name, (rel, start_ln, sig_raw + ";"))
            continue

        # 4. Top-level declaration ending with ';' (prototype or extern/global variable)
        if not saw_brace and chunk_clean.endswith(";"):
            one_line = " ".join(chunk_raw.split())
            if "(" in chunk_clean and not re.search(r"\(\s*\*", chunk_clean.split("=", 1)[0]) and "=" not in chunk_clean:
                p_idx = chunk_clean.find("(")
                m_fn = re.search(r"([A-Za-z_]\w*)\s*$", chunk_clean[:p_idx])
                if m_fn:
                    fn_name = m_fn.group(1)
                    if fn_name not in _C_PRIMITIVES:
                        protos.setdefault(fn_name, (rel, start_ln, one_line))
                continue
            # Variable / extern declaration
            lhs = chunk_clean.split("=", 1)[0].rstrip(";").strip()
            # Handle `extern T a, b;` or `extern T sym[N];` or `__attribute__(...)`
            lhs_no_attr = re.sub(r"__attribute__\s*\(\([^)]*\)\)", "", lhs)
            for m_var in re.finditer(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*(?:,|$)", lhs_no_attr):
                vname = m_var.group(1)
                if vname not in _C_PRIMITIVES:
                    externs.setdefault(vname, (rel, start_ln, one_line))
        elif saw_brace and "=" in clean[stmt_start:brace_open]:
            # Initialized global struct/array definition `T sym[...] = { ... };`
            lhs = clean[stmt_start:brace_open].split("=", 1)[0].strip()
            lhs_no_attr = re.sub(r"__attribute__\s*\(\([^)]*\)\)", "", lhs)
            m_var = re.search(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*$", lhs_no_attr)
            if m_var and m_var.group(1) not in _C_PRIMITIVES:
                sig_line = " ".join(raw[stmt_start:brace_open].split()) + " ...;"
                externs.setdefault(m_var.group(1), (rel, start_ln, sig_line))

    parsed = {
        "includes": includes,
        "structs": structs,
        "externs": externs,
        "protos": protos,
        "funcs": funcs,
    }
    _C_FILE_CACHE[key] = parsed
    return parsed


def _resolve_include(inc: str, current_dir: Path) -> Path | None:
    for base in (current_dir, ROOT / "src", ROOT / "include", ROOT / "build/GL5E4F/include"):
        cand = base / inc
        if cand.is_file():
            return cand
    return None


def _collect_unit_headers(unit_path: Path, max_depth: int = 4) -> list[Path]:
    """Recursively collect project-local headers included by UNIT_PATH."""
    seen: set[Path] = set()
    ordered: list[Path] = []

    def walk(p: Path, depth: int):
        if depth > max_depth:
            return
        parsed = parse_c_file(p)
        for inc in parsed["includes"]:
            if inc in ("types.h", "dolphin.h") or inc.startswith(("dolphin/", "sys/", "std")):
                continue
            resolved = _resolve_include(inc, p.parent)
            if resolved is None:
                continue
            rp = resolved.resolve()
            if rp in seen:
                continue
            seen.add(rp)
            ordered.append(resolved)
            walk(resolved, depth + 1)

    walk(unit_path, 0)
    return ordered


def _extract_type_names(text: str) -> set[str]:
    """Extract struct/union/enum tags and probable typedef names from C declarations/code."""
    names: set[str] = set()
    for m in re.finditer(r"\b(?:struct|union|enum)\s+([A-Za-z_]\w*)", text):
        names.add(m.group(1))
    # Also pick up uppercase/suffixed typedefs (e.g. NUFORCEOBJECT, Vec, Mtx, GameMenu_s, etc.)
    for m in re.finditer(r"\b([A-Za-z_]\w*_s|[A-Z][A-Z0-9_]{3,}|Nu[A-Z]\w*)\b", text):
        tok = m.group(1)
        if tok not in _C_PRIMITIVES and not tok.startswith(("lbl_", "fn_", "M2C_")):
            names.add(tok)
    return names


def _bound_struct_text(text: str, rel: str, start_ln: int, end_ln: int,
                       reg_offsets: list[int], max_lines: int = 32) -> str:
    lines = text.splitlines()
    if len(lines) <= max_lines:
        return f"// {rel}:{start_ln}-{end_ln}\n{text}"
    # Keep header + lines mentioning accessed hex offsets + closing brace
    off_tokens = {f"{o:x}" for o in reg_offsets} | {f"{o:X}" for o in reg_offsets}
    kept_idx = {0, len(lines) - 1}
    for i, ln in enumerate(lines[1:-1], 1):
        if any(f"0x{tok}" in ln.lower() or f"unk{tok}" in ln.lower() or f"pad{tok}" in ln.lower()
               or f"f{tok}" in ln.lower() or f"h{tok}" in ln.lower() for tok in off_tokens):
            kept_idx.update(range(max(1, i - 1), min(len(lines) - 1, i + 2)))
    if len(kept_idx) < 12:
        kept_idx.update(range(1, min(len(lines) - 1, 24)))
    if len(kept_idx) > max_lines:
        # Truncate middle while keeping head & close
        ordered = sorted(kept_idx)
        kept_idx = set(ordered[:max_lines - 1] + [len(lines) - 1])
    out = [f"// {rel}:{start_ln}-{end_ln} ({len(lines)} lines; excerpt)"]
    prev = -1
    for i in sorted(kept_idx):
        if prev >= 0 and i > prev + 1:
            out.append(f"    /* ... ({i - prev - 1} lines omitted; full: {rel}:{start_ln}-{end_ln}) */")
        out.append(lines[i])
        prev = i
    return "\n".join(out)


def _extract_touched_context(name: str, unit_path: Path | None, callees: list[str],
                             data_refs: dict[str, set[str]], reg_offsets: list[int],
                             draft_text: str, mac_hits: list) -> dict:
    """Extract only the prototypes, externs, and structs this function actually touches."""
    _, by_name, _, all_syms = _symtab_data()
    dol = _get_dol()

    unit_parsed = parse_c_file(unit_path) if unit_path else {"includes": [], "structs": {}, "externs": {}, "protos": {}, "funcs": {}}
    hdr_paths = _collect_unit_headers(unit_path) if unit_path else []
    hdr_parsed = [parse_c_file(p) for p in hdr_paths]

    # Merge lookup tables (unit first, then included headers)
    all_structs: dict[str, tuple[str, int, int, str]] = {}
    all_externs: dict[str, tuple[str, int, str]] = {}
    all_protos: dict[str, tuple[str, int, str]] = {}
    for src_d in [unit_parsed, *hdr_parsed]:
        for k, v in src_d["structs"].items():
            all_structs.setdefault(k, v)
        for k, v in src_d["externs"].items():
            all_externs.setdefault(k, v)
        for k, v in src_d["protos"].items():
            all_protos.setdefault(k, v)

    # Extra units touched via callee/extern definitions (for transitive struct lookups)
    extra_parsed: list[dict] = []
    extra_seen: set[Path] = set()

    def parse_symbol_owner(sym: str) -> dict | None:
        rec = all_syms.get(sym)
        if not rec:
            return None
        _, owner_unit = unit_for_addr(rec[0])
        owner_path = unit_source_path(owner_unit)
        if not owner_path or (unit_path and owner_path.resolve() == unit_path.resolve()):
            return None
        rp = owner_path.resolve()
        d = parse_c_file(owner_path)
        if rp not in extra_seen:
            extra_seen.add(rp)
            extra_parsed.append(d)
            for k, v in d["structs"].items():
                all_structs.setdefault(k, v)
            for hp in _collect_unit_headers(owner_path, max_depth=2):
                hd = parse_c_file(hp)
                for k, v in hd["structs"].items():
                    all_structs.setdefault(k, v)
        return d

    # 1. Callee prototypes
    proto_rows: list[str] = []
    seed_texts: list[str] = []
    if name in unit_parsed["funcs"]:
        seed_texts.append(unit_parsed["funcs"][name][3])
        seed_texts.append(unit_parsed["funcs"][name][4])
    if name in all_protos:
        seed_texts.append(all_protos[name][2])

    for callee in callees:
        if callee in unit_parsed["protos"]:
            rel, ln, decl = unit_parsed["protos"][callee]
            proto_rows.append(f"{decl}  // {rel}:{ln}")
            seed_texts.append(decl)
            continue
        found = None
        for hd in hdr_parsed:
            if callee in hd["protos"]:
                found = hd["protos"][callee]
                break
        if found:
            rel, ln, decl = found
            proto_rows.append(f"{decl}  // {rel}:{ln}")
            seed_texts.append(decl)
            continue
        owner_d = parse_symbol_owner(callee)
        if owner_d and callee in owner_d["protos"]:
            rel, ln, decl = owner_d["protos"][callee]
            proto_rows.append(f"{decl}  // {rel}:{ln} [not in unit]")
            seed_texts.append(decl)
            continue
        rec = by_name.get(callee)
        if rec:
            proto_rows.append(f"// {callee} @ 0x{rec[0]:08X} ({rec[2]}B) — undeclared")
        else:
            proto_rows.append(f"// {callee} — undeclared")

    # 2. Touched externs / globals (skip pure undeclared .rodata float/string constants already inline in asm)
    extern_rows: list[str] = []
    non_rodata_globals: list[str] = []
    for sym, modes in data_refs.items():
        rec = all_syms.get(sym)
        sec = rec[3] if rec else ""
        addr = rec[0] if rec else 0
        size = rec[2] if rec else 0
        mode_str = "/".join(sorted(modes))
        is_rodata = sec in ("rodata", "sdata2")
        if not is_rodata:
            non_rodata_globals.append(sym)
        if sym in all_externs:
            rel, ln, decl = all_externs[sym]
            extern_rows.append(f"{decl}  // {rel}:{ln} ({mode_str})")
            seed_texts.append(decl)
            continue
        if is_rodata:
            # Float/string literals in .rodata/.sdata2 are already annotated inline in the asm.
            continue
        owner_d = parse_symbol_owner(sym)
        if owner_d and sym in owner_d["externs"]:
            rel, ln, decl = owner_d["externs"][sym]
            hint = "use [] for @ha/@l" if "ha_l" in modes and "[" not in decl else mode_str
            extern_rows.append(f"{decl}  // {rel}:{ln} [not in unit; {hint}]")
            seed_texts.append(decl)
            continue
        prodg_hint = "scalar (@sda21)" if modes == {"sda21"} else "array [] (@ha/@l)"
        val_note = _annotate_symbol(sym, "lwz", dol, all_syms) if sec in ("sdata", "data") else ""
        extra = f", {val_note}" if val_note else ""
        extern_rows.append(f"// {sym}: .{sec or '?'} 0x{addr:08X} ({size}B, {prodg_hint}{extra}) — undeclared in unit")

    # 3. Structs / typedefs touched (seed + 1-hop field types)
    if draft_text:
        seed_texts.append(draft_text)
    for _, clean_mac, dem in mac_hits:
        seed_texts.append(clean_mac)
        seed_texts.append(dem)

    wanted_types: set[str] = set()
    for st in seed_texts:
        wanted_types.update(_extract_type_names(st))

    resolved_structs: dict[str, tuple[str, int, int, str]] = {}
    queue = sorted(wanted_types)
    seen_defs: set[tuple[str, int]] = set()
    hop1: set[str] = set()
    for tname in queue:
        entry = all_structs.get(tname)
        if entry and (entry[0], entry[1]) not in seen_defs:
            seen_defs.add((entry[0], entry[1]))
            resolved_structs[tname] = entry
            # Expand 1-hop field types only for focused structs (skip giant omnibus structs like lbl_80409410_s).
            if entry[2] - entry[1] <= 24:
                hop1.update(_extract_type_names(entry[3]))
    for tname in sorted(hop1 - wanted_types):
        entry = all_structs.get(tname)
        if entry and (entry[0], entry[1]) not in seen_defs and len(resolved_structs) < 8:
            seen_defs.add((entry[0], entry[1]))
            resolved_structs[tname] = entry

    struct_blocks = [
        _bound_struct_text(text, rel, sln, eln, reg_offsets)
        for _, (rel, sln, eln, text) in sorted(resolved_structs.items(), key=lambda kv: (kv[1][0], kv[1][1]))
    ]

    return {
        "protos": proto_rows,
        "externs": extern_rows,
        "structs": struct_blocks,
        "touched_struct_names": sorted(resolved_structs.keys()),
        "non_rodata_globals": non_rodata_globals,
        "unit_parsed": unit_parsed,
        "existing_body": unit_parsed["funcs"].get(name),
    }


def _excerpt_sibling(rel: str, start_ln: int, end_ln: int, sig: str, body: str,
                     match_tokens: list[str], max_lines: int = 22) -> str:
    lines = body.splitlines()
    if len(lines) <= max_lines:
        return body
    hit_idx: set[int] = set()
    for i, ln in enumerate(lines):
        if any(tok in ln for tok in match_tokens):
            hit_idx.update(range(max(0, i - 2), min(len(lines), i + 3)))
    if not hit_idx:
        return "\n".join(lines[:max_lines]) + f"\n    /* ... (+{len(lines) - max_lines} lines; full: {rel}:{start_ln}-{end_ln}) */"
    # Always keep the signature line(s)
    hit_idx.add(0)
    ordered = sorted(hit_idx)
    if len(ordered) > max_lines:
        ordered = ordered[:max_lines]
    out = []
    prev = -1
    for i in ordered:
        if prev >= 0 and i > prev + 1:
            out.append("    /* ... */")
        out.append(lines[i])
        prev = i
    if ordered[-1] < len(lines) - 1:
        out.append(f"    /* ... (full: {rel}:{start_ln}-{end_ln}) */")
    return "\n".join(out)


def _find_siblings(name: str, unit_path: Path | None, unit_parsed: dict,
                   touched_structs: list[str], non_rodata_globals: list[str],
                   callees: list[str], reg_offsets: list[int], callers: list[tuple[str, str]],
                   max_siblings: int = 3) -> list[dict]:
    """Find matched/existing sibling functions using the same structs, globals, or callees."""
    rare_callees = [c for c in callees if c not in _COMMON_CALLEES]
    struct_set = set(touched_structs)
    global_set = set(non_rodata_globals)
    callee_set = set(rare_callees)
    off_strs = [f"0x{o:x}" for o in reg_offsets if o >= 0x10]

    candidate_sources: list[tuple[Path, dict]] = []
    seen_paths: set[Path] = set()
    if unit_path and unit_path.is_file():
        seen_paths.add(unit_path.resolve())
        candidate_sources.append((unit_path, unit_parsed))

    # Also check up to 3 neighboring units where callers live or rare callees are called.
    _, by_name, _, _ = _symtab_data()
    extra_fn_names: list[str] = [cn for cn, _ in callers[:6]]
    for rc in rare_callees[:3]:
        rec = by_name.get(rc)
        if rec:
            for cn, _ in callers_of(rec[0])[:6]:
                if cn != name:
                    extra_fn_names.append(cn)
    for other_fn in extra_fn_names:
        if len(candidate_sources) >= 4:
            break
        rec = by_name.get(other_fn)
        if not rec:
            continue
        _, other_unit = unit_for_addr(rec[0])
        op = unit_source_path(other_unit)
        if op and op.resolve() not in seen_paths:
            seen_paths.add(op.resolve())
            candidate_sources.append((op, parse_c_file(op)))

    scored = []
    for src_path, parsed in candidate_sources:
        same_unit = unit_path is not None and src_path.resolve() == unit_path.resolve()
        for fn_name, (rel, sln, eln, sig, body) in parsed["funcs"].items():
            if fn_name == name:
                continue
            shared_structs = [s for s in struct_set if s in body]
            shared_globals = [g for g in global_set if g in body]
            shared_callees = [c for c in callee_set if f"{c}(" in body]
            shared_offs = [o for o in off_strs if o in body.lower()][:4]
            pts = (len(shared_structs) * 3 + len(shared_globals) * 2
                   + len(shared_callees) * 2 + len(shared_offs) + (1 if same_unit else 0))
            if pts < 2:
                continue
            rep = _report_for(fn_name)
            matched = bool(rep and rep[1] is not None and rep[1] >= 100.0)
            if matched:
                pts += 1
            tokens = shared_globals + shared_callees + shared_structs
            excerpt = _excerpt_sibling(rel, sln, eln, sig, body, tokens)
            scored.append((
                -pts,
                0 if same_unit else 1,
                len(body),
                {
                    "name": fn_name,
                    "location": f"{rel}:{sln}-{eln}",
                    "matched": matched,
                    "shares": (shared_structs[:3] + shared_globals[:4] + shared_callees[:3])[:6],
                    "excerpt": excerpt,
                },
            ))

    scored.sort(key=lambda x: (x[0], x[1], x[2]))
    return [row[3] for row in scored[:max_siblings]]


def _hillclimb_best(name: str, unit: str) -> dict | None:
    """O(1) lookup of the best recorded hillclimb attempt for (name, unit)."""
    try:
        ld = _mod("shared_work").ledger_dir()
    except Exception:
        ld = ROOT / "work/hillclimb"
    if not ld.is_dir():
        return None
    unit_candidates = []
    if unit:
        stem = str(Path(unit).with_suffix(""))
        unit_candidates.extend([stem, unit])
    bucket = None
    for u in dict.fromkeys(unit_candidates):
        ident = {"function": name, "unit": u, "compiled_symbol": None}
        key = hashlib.sha256(json.dumps(ident, sort_keys=True).encode()).hexdigest()[:20]
        cand = ld / key
        if cand.is_dir():
            bucket = cand
            break
    if bucket is None:
        return None

    best = None
    best_path = None
    for rec_path in sorted(bucket.glob("[0-9]*.json")):
        try:
            data = json.loads(rec_path.read_text())
        except (OSError, ValueError):
            continue
        sc = data.get("score")
        if sc is None:
            continue
        if best is None or sc < best.get("score"):
            best = data
            best_path = rec_path
    if best is None:
        return None

    # Extract just this function's body from the recorded unit snapshot if present.
    body_text = ""
    sources = best.get("sources") or {}
    for _, entry in sources.items():
        src_text = entry.get("text", "") if isinstance(entry, dict) else ""
        if not src_text:
            continue
        m = re.search(rf"^[A-Za-z_][^\n;{{}}]*\b{re.escape(name)}\s*\([^;{{}}]*\)\s*\{{", src_text, re.M)
        if m:
            # Brace-match to end of function
            depth = 0
            i = m.end() - 1
            n = len(src_text)
            while i < n:
                ch = src_text[i]
                if ch == "{":
                    depth += 1
                elif ch == "}":
                    depth -= 1
                    if depth == 0:
                        body_text = src_text[m.start():i + 1]
                        break
                i += 1
            if body_text:
                break

    return {
        "source": "hillclimb",
        "path": str(best_path),
        "attempt": best.get("attempt"),
        "hypothesis": best.get("hypothesis", ""),
        "score": best.get("score"),
        "report": best.get("report") or {},
        "body": body_text,
    }


def _format_first_diff_from_report(report: dict, asm_insns: list[tuple[int, int, str, str]]) -> str:
    verdict = report.get("verdict", "?")
    exact = report.get("exact_insns")
    target = report.get("target_insns")
    mine = report.get("mine_insns")
    sc = report.get("score")
    header = f"{verdict}  score={sc}  exact={exact}/{target}  mine_insns={mine}"
    diffs = report.get("differences") or []
    if not diffs:
        return header

    def fmt_diff(d: dict) -> str:
        kind = d.get("kind", "?")
        it = d.get("index_t")
        im = d.get("index_m")
        detail = d.get("detail", "")
        insn_hint = ""
        if isinstance(it, int) and 0 <= it < len(asm_insns):
            _, rel, text, _ = asm_insns[it]
            insn_hint = f" (+{rel:03x}: {text})"
        return f"{kind} at target#{it}{insn_hint} vs mine#{im} [{detail}]"

    lines = [header, f"first diff ({len(diffs)} total): {fmt_diff(diffs[0])}"]
    # If the first diff is an operand/branch-offset ripple, also highlight the first opcode/length diff.
    if diffs[0].get("kind") == "operand":
        first_struct = next((d for d in diffs[1:] if d.get("kind") in ("opcode", "length")), None)
        if first_struct is not None:
            lines.append(f"first structural diff: {fmt_diff(first_struct)}")
    return "\n".join(lines)


def _run_score_summary(name: str, unit_path: Path, body_path: Path | None) -> str:
    """Run score_fn.py --diff-json --no-queue and return compact score + first diff lines."""
    cmd = [sys.executable, str(ROOT / "tools/score_fn.py"), name, str(unit_path), "--diff-json", "--no-queue"]
    if body_path is not None:
        cmd += ["--body", str(body_path)]
    try:
        p = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, timeout=15)
    except (OSError, subprocess.SubprocessError) as exc:
        return f"(score_fn failed: {exc})"
    out = (p.stdout or "").strip()
    err = (p.stderr or "").strip()
    if out:
        lines = out.splitlines()
        return "\n".join(lines[:14])
    if err:
        return "\n".join(err.splitlines()[:8])
    return f"(score_fn exited {p.returncode})"


def _find_best_draft(name: str, unit: str, unit_path: Path | None, out_root: Path,
                     asm_insns: list[tuple[int, int, str, str]],
                     existing_body: tuple | None, report_pct: float | None,
                     run_score: bool = True, write_files: bool = False) -> dict:
    """Locate the best available draft (unit, hillclimb, local, sweep) and its first difference."""
    task_dir = out_root / name
    refs: dict[str, str] = {}
    for ref_name in ("ghidra.c", "jp_ghidra.c", "jp_x86.s"):
        rp = task_dir / ref_name
        if rp.is_file():
            try:
                shown = str(rp.relative_to(ROOT))
            except ValueError:
                shown = str(rp)
            refs[ref_name] = f"{shown} ({len(rp.read_text(errors='replace').splitlines())} lines)"

    # 1. Already 100% matched in unit
    if existing_body is not None and report_pct is not None and report_pct >= 100.0:
        rel, sln, eln, _, body = existing_body
        return {
            "source": "unit (matched)",
            "path": f"{rel}:{sln}-{eln}",
            "body": body,
            "score_text": f"MATCH (objdiff {report_pct:.1f}% in report.json; run verify_fn.py --strict-symbols to verify)",
            "refs": refs,
        }

    # Gather candidates
    candidates: list[dict] = []
    hc = _hillclimb_best(name, unit)
    if hc and hc["body"]:
        candidates.append(hc)

    # Local work drafts
    for fname, prio in (("best.c", 1), ("try.c", 2), ("draft_m2c.c", 3)):
        p = task_dir / fname
        if p.is_file() and p.stat().st_size > 0:
            try:
                shown = str(p.relative_to(ROOT))
            except ValueError:
                shown = str(p)
            candidates.append({
                "source": f"work/{fname}",
                "path": shown,
                "file_path": p,
                "prio": prio,
                "body": p.read_text(errors="replace"),
            })

    # Sweep drafts (local first, then shared_work)
    sweep_roots = [ROOT / "work/sweep"]
    try:
        sw = _mod("shared_work").shared_work()
        if (sw / "sweep") != sweep_roots[0]:
            sweep_roots.append(sw / "sweep")
    except Exception:
        pass
    sweep_row = _sweep_result_for(name)
    for sr in sweep_roots:
        for fname, is_err in (("sweep_draft.c", False), ("sweep_error.c", True)):
            p = sr / name / fname
            if p.is_file() and p.stat().st_size > 0:
                try:
                    shown = str(p.relative_to(ROOT))
                except ValueError:
                    shown = str(p)
                candidates.append({
                    "source": "sweep_error" if is_err else "sweep_draft",
                    "path": shown,
                    "file_path": p,
                    "is_error": is_err,
                    "sweep_row": sweep_row,
                    "body": p.read_text(errors="replace"),
                })
                break
        if any(c["source"] in ("sweep_draft", "sweep_error") for c in candidates):
            break

    if existing_body is not None:
        rel, sln, eln, _, body = existing_body
        candidates.append({
            "source": "unit (unmatched)",
            "path": f"{rel}:{sln}-{eln}",
            "body": body,
        })

    if not candidates:
        return {
            "source": "none",
            "path": "",
            "body": "",
            "score_text": f"No draft yet. Generate one: `python3 tools/draft_fn.py {name} --no-ghidra`",
            "refs": refs,
        }

    # Choose best candidate: hillclimb > local best/try > compiling sweep_draft > draft_m2c > unmatched unit > sweep_error
    order = {
        "hillclimb": 0,
        "work/best.c": 1,
        "work/try.c": 2,
        "sweep_draft": 3,
        "work/draft_m2c.c": 4,
        "unit (unmatched)": 5,
        "sweep_error": 6,
    }
    candidates.sort(key=lambda c: order.get(c["source"], 9))
    chosen = candidates[0]

    # Save hillclimb extracted body to work/NAME/best_hillclimb.c for easy --body iteration
    if chosen["source"] == "hillclimb":
        if write_files and chosen["body"]:
            out_c = task_dir / "best_hillclimb.c"
            if not out_c.exists():
                task_dir.mkdir(parents=True, exist_ok=True)
                out_c.write_text(chosen["body"].rstrip() + "\n")
                try:
                    chosen["saved_body"] = str(out_c.relative_to(ROOT))
                except ValueError:
                    chosen["saved_body"] = str(out_c)
        score_text = _format_first_diff_from_report(chosen["report"], asm_insns)
        if chosen.get("hypothesis"):
            score_text += f"\nlast hypothesis: {chosen['hypothesis']}"
    elif chosen.get("is_error"):
        err_lines = [ln for ln in chosen["body"].splitlines()[:6] if ln.strip().startswith(("//", "/*"))]
        if run_score and unit_path and chosen.get("file_path"):
            score_text = _run_score_summary(name, unit_path, chosen["file_path"])
        elif err_lines:
            score_text = "COMPILE ERROR (sweep_error.c): " + " ".join(err_lines[:3])
        else:
            score_text = "COMPILE ERROR (sweep_error.c); fix prototypes/types before scoring."
    else:
        row = chosen.get("sweep_row")
        if run_score and unit_path is not None:
            body_arg = chosen.get("file_path") if chosen["source"] != "unit (unmatched)" else None
            score_text = _run_score_summary(name, unit_path, body_arg)
        elif row:
            score_text = (f"{row.get('verdict', '?')}  exact={row.get('exact')}/{row.get('target')} "
                          f"(sweep/results.json; run score_fn.py for live diff)")
        else:
            score_text = "(scoring skipped; run score_fn.py --diff-json)"

    other_drafts = [f"{c['source']}: `{c['path']}`" for c in candidates[1:4]]
    return {
        "source": chosen["source"],
        "path": chosen.get("saved_body") or chosen["path"],
        "body": chosen["body"],
        "score_text": score_text,
        "other_drafts": other_drafts,
        "refs": refs,
    }


def _opensaga_summary(name: str, task_dir: Path) -> str:
    """Fast OpenSaga lead line (reuses existing donor_evidence.md if present)."""
    de = task_dir / "donor_evidence.md"
    if de.is_file():
        txt = de.read_text(errors="replace")
        m_res = re.search(r"Lookup:\s*\*\*([^*]+)\*\*", txt)
        m_src = re.search(r"^- `([^`]+)`: `([^`]+)`; donor similarity ([^.]+)\.", txt, re.M)
        if m_src:
            return f"OpenSaga `{m_src.group(1)}` ({m_src.group(3)})"
        if m_res:
            return f"OpenSaga `{m_res.group(1)}`"
    try:
        ev = opensaga.lookup(name)
        if ev.get("matches"):
            m0 = ev["matches"][0]
            return f"OpenSaga `{m0['source']}` ({m0.get('donor_match_percent')}%)"
        return f"OpenSaga `{ev.get('result', 'unavailable')}`"
    except Exception:
        return "OpenSaga `unavailable`"


def build_brief(name: str, addr: int, size: int, sec: str, asm: str, asm_source: Path | None,
                out_root: Path, *, max_asm: int = 120, max_draft_lines: int = 90,
                max_bytes: int = 14000, run_score: bool = True, write_files: bool = False,
                mac_hits: list | None = None, callers: list | None = None) -> dict:
    """Build structured brief data and bounded Markdown text for one function."""
    _, unit = unit_for_addr(addr)
    unit_path = unit_source_path(unit)
    task_dir = out_root / name
    try:
        asm_label = str((task_dir / "asm.s").relative_to(ROOT))
    except ValueError:
        asm_label = str(task_dir / "asm.s")

    asm_info = _parse_and_annotate_asm(asm, addr, name, max_asm=max_asm, asm_path_label=asm_label)
    if mac_hits is None:
        mac_hits = find_mac_hits(name)
        if not mac_hits and not name.startswith("fn_"):
            mac_hits = find_mac_hits(f"fn_{addr:08X}")
    if callers is None:
        callers = callers_of(addr)

    rep = _report_for(name)
    report_pct = rep[1] if rep else None
    park_reason = _park_for(name)
    jp_pair = _jp_anchors_map().get(addr)
    opensaga_note = _opensaga_summary(name, task_dir)

    unit_parsed_initial = parse_c_file(unit_path) if unit_path else {"funcs": {}}
    existing_body = unit_parsed_initial["funcs"].get(name)

    draft_info = _find_best_draft(
        name, unit, unit_path, out_root, asm_info["insns"],
        existing_body, report_pct, run_score=run_score, write_files=write_files,
    )

    touched = _extract_touched_context(
        name, unit_path, asm_info["callees"], asm_info["data_refs"],
        asm_info["reg_offsets"], draft_info["body"], mac_hits,
    )

    siblings = _find_siblings(
        name, unit_path, touched["unit_parsed"], touched["touched_struct_names"],
        touched["non_rodata_globals"], asm_info["callees"], asm_info["reg_offsets"], callers,
    )

    # ── Render sections ──
    try:
        unit_disp = str(unit_path.relative_to(ROOT)) if unit_path else (f"src/{unit}" if unit else "unknown")
    except ValueError:
        unit_disp = str(unit_path)
    try:
        pack_disp = str(task_dir.relative_to(ROOT))
    except ValueError:
        pack_disp = str(task_dir)

    status_bits = []
    if report_pct is not None:
        status_bits.append(f"objdiff {report_pct:.1f}%")
    else:
        status_bits.append("unmatched")
    if existing_body:
        status_bits.append(f"defined at `{existing_body[0]}:{existing_body[1]}-{existing_body[2]}`")
    else:
        status_bits.append("not defined in unit")

    hdr_lines = [
        f"# {name} @ 0x{addr:08X} (0x{size:X} / {size} B, {asm_info['total_insns']} insns)",
        f"- Unit: `{unit_disp}` ({'; '.join(status_bits)})",
    ]
    if park_reason:
        hdr_lines.append(f"- Plan: PARKED — {park_reason}")
    if callers:
        shown_c = ", ".join(f"`{cn}`" for cn, _ in callers[:8])
        more = f" (+{len(callers) - 8} more)" if len(callers) > 8 else ""
        hdr_lines.append(f"- Callers ({len(callers)}): {shown_c}{more}")
    else:
        hdr_lines.append("- Callers: none in call_graph.tsv")
    if asm_info["callees"]:
        shown_cal = ", ".join(f"`{c}`" for c in asm_info["callees"][:12])
        more = f" (+{len(asm_info['callees']) - 12} more)" if len(asm_info["callees"]) > 12 else ""
        hdr_lines.append(f"- Callees ({len(asm_info['callees'])}): {shown_cal}{more}")
    if mac_hits:
        m0 = mac_hits[0]
        hdr_lines.append(f"- Mac hit: `{m0[2] or m0[1]}` [{m0[0]}]")
    if jp_pair:
        pc_a, ev, audit = jp_pair
        jp_extra = f", `jp_ghidra.c` in `{pack_disp}/`" if (task_dir / "jp_ghidra.c").is_file() else ""
        x86_extra = f", `jp_x86.s` present" if (task_dir / "jp_x86.s").is_file() else f", x86: `tools/pc_gc_body.py {name}`"
        jp_note = f"JP PC `0x{pc_a:08X}` ({ev}, audit: {audit}{jp_extra}{x86_extra})"
    else:
        jp_note = "JP PC: none"
    hdr_lines.append(f"- Donors: {opensaga_note} | {jp_note}")
    pack_files = sorted(p.name for p in task_dir.iterdir() if p.is_file()) if task_dir.is_dir() else []
    if pack_files:
        hdr_lines.append(f"- Pack (`{pack_disp}/`): " + ", ".join(f"`{f}`" for f in pack_files))
    header_sec = "\n".join(hdr_lines)

    # Section: Types, externs & prototypes
    ctx_parts = []
    if touched["protos"]:
        ctx_parts.append("### Callee prototypes\n```c\n" + "\n".join(touched["protos"]) + "\n```")
    if touched["externs"]:
        ctx_parts.append("### Externs / globals\n```c\n" + "\n".join(touched["externs"]) + "\n```")
    if touched["structs"]:
        ctx_parts.append("### Structs touched\n```c\n" + "\n\n".join(touched["structs"]) + "\n```")
    context_sec = ("## Types, Externs & Prototypes\n" + "\n".join(ctx_parts)) if ctx_parts else ""

    # Section: Annotated assembly
    asm_hdr = f"## Annotated Assembly ({asm_info['total_insns']} insns; full: `{asm_label}`)"
    asm_sec = f"{asm_hdr}\n```asm\n{asm_info['text']}\n```"

    # Section: Best draft & first difference
    draft_lines = [f"## Best Draft ({draft_info['source']}" + (f": `{draft_info['path']}`" if draft_info["path"] else "") + ")"]
    draft_lines.append("```text\n" + draft_info["score_text"] + "\n```")
    if draft_info.get("other_drafts"):
        draft_lines.append("Other drafts: " + ", ".join(draft_info["other_drafts"]))
    if draft_info.get("refs"):
        draft_lines.append("Reference decompiles: " + ", ".join(f"{k}: `{v}`" for k, v in draft_info["refs"].items()))
    if draft_info["body"]:
        blines = draft_info["body"].splitlines()
        if max_draft_lines > 0 and len(blines) > max_draft_lines:
            shown_body = "\n".join(blines[:max_draft_lines]) + f"\n/* ... (+{len(blines) - max_draft_lines} lines; full: {draft_info['path']}) */"
        else:
            shown_body = draft_info["body"].rstrip()
        draft_lines.append("```c\n" + shown_body + "\n```")
    draft_sec = "\n".join(draft_lines)

    # Section: Siblings
    sib_sec = ""
    if siblings:
        s_lines = ["## Sibling Functions Sharing Fields / Globals / Callees"]
        for sib in siblings:
            tag = "matched" if sib["matched"] else "unit"
            shares = ", ".join(sib["shares"])
            s_lines.append(f"### `{sib['name']}` (`{sib['location']}`, {tag}; shares: {shares})")
            s_lines.append("```c\n" + sib["excerpt"].rstrip() + "\n```")
        sib_sec = "\n".join(s_lines)

    # ── Assemble within max_bytes budget ──
    def trim_section(text: str, budget: int, full_hint: str) -> str:
        if not text or len(text) <= budget:
            return text
        if budget < 180:
            return f"_(omitted to fit {max_bytes} B budget; see {full_hint})_"
        cut = text[:budget - 90].rsplit("\n", 1)[0]
        if cut.count("```") % 2 == 1:
            cut += "\n```"
        return cut + f"\n_(truncated to fit {max_bytes} B budget; full: {full_hint})_"

    sections = [
        ("header", header_sec, f"`{pack_disp}/`"),
        ("context", context_sec, f"`{unit_disp}`"),
        ("draft", draft_sec, f"`{draft_info['path'] or pack_disp}`"),
        ("asm", asm_sec, f"`{asm_label}`"),
        ("siblings", sib_sec, f"`{unit_disp}`"),
    ]
    non_empty = [(k, txt, hint) for k, txt, hint in sections if txt]
    raw_combined = "\n\n".join(txt for _, txt, _ in non_empty) + "\n"
    was_trimmed = False

    if max_bytes > 0 and len(raw_combined) > max_bytes:
        was_trimmed = True
        # Allocate budget proportionally with minimum floor for header
        rem = max_bytes - len(header_sec) - 80
        weights = {"context": 0.25, "draft": 0.30, "asm": 0.32, "siblings": 0.13}
        parts = [header_sec]
        # Give smaller sections what they need first so leftover flows to larger ones
        rest = [(k, txt, hint) for k, txt, hint in non_empty if k != "header"]
        alloc = {}
        leftover = rem
        need_trim = []
        for k, txt, hint in rest:
            share = int(rem * weights.get(k, 0.2))
            if len(txt) <= share:
                alloc[k] = len(txt)
                leftover -= len(txt)
            else:
                need_trim.append((k, txt, hint))
        wsum = sum(weights.get(k, 0.2) for k, _, _ in need_trim) or 1.0
        for k, txt, hint in need_trim:
            alloc[k] = max(120, int(leftover * weights.get(k, 0.2) / wsum))
        for k, txt, hint in rest:
            parts.append(trim_section(txt, alloc[k], hint))
        rendered = "\n\n".join(parts) + "\n"
        # Hard cap safeguard
        if len(rendered) > max_bytes:
            rendered = rendered[:max_bytes - 60].rsplit("\n", 1)[0]
            if rendered.count("```") % 2 == 1:
                rendered += "\n```"
            rendered += f"\n_(hard-capped at {max_bytes} B; full files in `{pack_disp}/`)_\n"
    else:
        rendered = raw_combined

    return {
        "name": name,
        "address": f"0x{addr:08X}",
        "size": size,
        "unit": unit_disp,
        "instructions": asm_info["total_insns"],
        "objdiff_percent": report_pct,
        "parked": park_reason,
        "callers": [cn for cn, _ in callers],
        "callees": asm_info["callees"],
        "protos": touched["protos"],
        "externs": touched["externs"],
        "structs": touched["touched_struct_names"],
        "siblings": [{"name": s["name"], "location": s["location"], "shares": s["shares"]} for s in siblings],
        "draft": {"source": draft_info["source"], "path": draft_info["path"], "score": draft_info["score_text"]},
        "truncated": was_trimmed or asm_info["truncated"],
        "bytes": len(rendered),
        "brief": rendered,
    }


# ── main ─────────────────────────────────────────────────────────────

def write_donor_evidence(name, addr, task_dir, *, write_x86=False):
    """donor_evidence.md, jp_ghidra.c for a supported audit, and jp_x86.s when requested."""
    jp_pair = _jp_anchors_map().get(addr)
    x86_path = task_dir / "jp_x86.s"
    if x86_path.is_file():
        body = (x86_path, "existing jp_x86.s")
    elif write_x86 and jp_pair is not None:
        body = pc_gc_body.write_task_body(name, task_dir)
    elif jp_pair is not None:
        body = (None, f"run `python3 tools/pc_gc_body.py {name}` (or pass `--x86`) for jp_x86.s")
    else:
        body = (None, f"no x86 body: {name} has no JP PC pair in build/pc_analysis/gc_pc_anchors.tsv")

    (task_dir / "donor_evidence.md").write_text(
        opensaga.markdown(name) + pc_gc_anchors.donor_markdown(addr, body))
    anchors = _jp_anchors_map()
    if (not anchors) or (jp_pair is not None and jp_pair[2] == "supported"):
        pc_decomp_cache.install(name, task_dir, addr)


def generate_object_pack(name, addr, size, out_root, mac_hits, callee_list, asm,
                          status="TODO", sec="text", context=2):
    """Generate an object-neighborhood task pack (cluster-based matching).

    Instead of generating a task for a single function, this generates
    a pack for the function plus its N nearest address neighbors, so
    they can be compiled together as a single .o for correct register
    allocation.
    """
    if asm is None:
        asm = extract_asm(addr, size, name)
    if asm is None:
        print("SKIP (asm not found)")
        return

    cluster = find_neighbors(name, addr, context)
    if cluster is None:
        print("SKIP (could not find position in symbol table)")
        return

    task_dir = out_root / name
    if task_dir.exists() and any(task_dir.iterdir()):
        raise SystemExit(f"Refusing to overwrite existing task: {task_dir}; use another --out-dir")
    task_dir.mkdir(parents=True, exist_ok=True)
    write_donor_evidence(name, addr, task_dir)

    struct_text, module = extract_struct_defs(name, addr, mac_hits)
    combined_asm = extract_asm_for_cluster(cluster)

    (task_dir / "prompt.md").write_text(
        gen_prompt(name, addr, size, sec, module, mac_hits or [], struct_text))
    (task_dir / "object_context.md").write_text(
        gen_object_context(name, addr, cluster, module, struct_text))
    (task_dir / "asm.s").write_text(asm or "")
    (task_dir / "combined.s").write_text(combined_asm or "")
    (task_dir / "candidate.c").write_text(gen_candidate_c(cluster))
    (task_dir / "related_symbols.md").write_text(
        gen_combined_related_symbols(cluster))
    (task_dir / "verify.sh").write_text(
        gen_object_verify(name, addr, cluster))
    (task_dir / "verify.sh").chmod(0o755)
    (task_dir / "status.md").write_text(
        gen_status(name, status))

    print(f"OK [{len(cluster)} functions, ctx={context}]")


def ensure_pack(name, addr, size, out_root, mac_hits=None, callee_list=None, asm=None,
                status="TODO", sec="text", *, write_x86=False, callers=None):
    """Ensure OUT_ROOT/NAME has its pack files without overwriting existing hand-written files."""
    if asm is None:
        asm = extract_asm(addr, size, name)
    if asm is None:
        return None
    task_dir = out_root / name
    if not task_dir.exists() or not any(task_dir.iterdir()):
        generate_pack(name, addr, size, out_root, mac_hits, callee_list, asm, status, sec,
                      write_x86=write_x86, quiet=True, callers=callers)
        return task_dir
    # Directory already exists: populate only missing pack files, preserve everything else.
    if not (task_dir / "asm.s").is_file():
        (task_dir / "asm.s").write_text(asm)
    if not (task_dir / "donor_evidence.md").is_file() or (write_x86 and not (task_dir / "jp_x86.s").is_file()):
        write_donor_evidence(name, addr, task_dir, write_x86=write_x86)
    elif not (task_dir / "jp_ghidra.c").is_file():
        jp_pair = _jp_anchors_map().get(addr)
        if jp_pair is not None and jp_pair[2] == "supported":
            pc_decomp_cache.install(name, task_dir, addr)
    if mac_hits is None:
        mac_hits = find_mac_hits(name) or (find_mac_hits(f"fn_{addr:08X}") if not name.startswith("fn_") else [])
    if callee_list is None:
        callee_list = callees_of(addr)
    if callers is None:
        callers = callers_of(addr)
    struct_text = None
    module = None
    if not (task_dir / "prompt.md").is_file() or not (task_dir / "context.md").is_file():
        struct_text, module = extract_struct_defs(name, addr, mac_hits)
        if not (task_dir / "prompt.md").is_file():
            (task_dir / "prompt.md").write_text(gen_prompt(name, addr, size, sec, module, mac_hits, struct_text))
        if not (task_dir / "context.md").is_file():
            (task_dir / "context.md").write_text(gen_context(name, addr, struct_text, module))
    if not (task_dir / "related_symbols.md").is_file():
        (task_dir / "related_symbols.md").write_text(
            gen_related_symbols(name, addr, callers, callee_list, mac_hits, find_data_refs(asm)))
    if not (task_dir / "verify.sh").is_file():
        (task_dir / "verify.sh").write_text(gen_verify(name, addr, size, module))
        (task_dir / "verify.sh").chmod(0o755)
    if not (task_dir / "status.md").is_file():
        (task_dir / "status.md").write_text(gen_status(name, status))
    return task_dir


def main(argv=None):
    parser = argparse.ArgumentParser(
        description="Generate decomp task pack and compact brief for a function (or batch for a module)."
    )
    parser.add_argument("target", nargs="?", default="", help="Function name, fn_ADDR, hex address, or module name")
    parser.add_argument("--out-dir", default="work",
                        help="Output directory (default: work/; ignored by git)")
    parser.add_argument("--top", type=int, default=0,
                        help="For module targets, generate top N highest-scored (default: all)")
    parser.add_argument("--all", action="store_true",
                        help="For module targets, generate for all unnamed")
    parser.add_argument("--status", default="TODO",
                        choices=["TODO", "IN_PROGRESS", "VERIFIED", "PROMOTED", "PARKED", "BLOCKED"],
                        help="Initial status for generated tasks (default: TODO)")
    parser.add_argument("--index", action="store_true",
                        help="Re-index existing task directories without regenerating")
    parser.add_argument("--object", "-O", action="store_true",
                        help="Generate object-neighborhood pack (cluster-based)")
    parser.add_argument("--context", type=int, default=2,
                        help="Number of adjacent functions on each side (default: 2)")
    parser.add_argument("--brief-only", "-b", action="store_true",
                        help="Print the compact brief without writing files under --out-dir")
    parser.add_argument("--quiet", "-q", action="store_true",
                        help="Write pack files without printing the brief")
    parser.add_argument("--json", action="store_true",
                        help="Print the brief as JSON")
    parser.add_argument("--max-bytes", type=int, default=14000,
                        help="Maximum printed brief size in bytes (default: 14000)")
    parser.add_argument("--max-asm", type=int, default=120,
                        help="Maximum annotated assembly instructions in brief (default: 120)")
    parser.add_argument("--max-draft-lines", type=int, default=90,
                        help="Maximum lines of best draft in brief (default: 90)")
    parser.add_argument("--no-score", action="store_true",
                        help="Do not invoke score_fn.py when a draft has no cached score")
    parser.add_argument("--x86", action="store_true",
                        help="Also generate jp_x86.s via pc_gc_body.py for paired functions")
    args = parser.parse_args(argv)

    target = args.target
    out_root = ROOT / args.out_dir

    # Re-index mode (no target needed)
    if args.index:
        if not out_root.exists():
            print(f"Error: {out_root} does not exist; nothing to index")
            return
        index_text = gen_index([], out_root)
        index_path = out_root / "index.md"
        index_path.write_text(index_text)
        print(f"Index written: {index_path}")
        return

    # Module batch mode
    if target.lower() in MODULES:
        mod_lo, mod_hi = MODULES[target.lower()]
        funcs = load_symtab()
        in_range = [f for f in funcs if mod_lo <= f[0] < mod_hi]
        unnamed = [(a, n, s) for a, n, s, _ in in_range if n.startswith("fn_") and s > 0]
        if not unnamed:
            print(f"No unnamed functions in {target}")
            return

        # Score and sort unnamed by priority
        scored = []
        for addr, name, size in unnamed:
            mac_hits = find_mac_hits(name)
            if not mac_hits:
                mac_hits = find_mac_hits(f"fn_{addr:08X}")
            callee_list = callees_of(addr)
            asm = extract_asm(addr, size)
            score = priority_score(name, addr, size, mac_hits, callee_list, asm or "")
            scored.append((score, addr, name, size, mac_hits, callee_list, asm))

        scored.sort(key=lambda x: (-x[0], x[2]))

        count = len(scored)
        if not args.all and args.top:
            count = min(args.top, count)

        mode_str = "object-neighborhood " if args.object else ""
        print(f"Generating {count} {mode_str}tasks for {target} (sorted by priority)...")
        for item in scored[:count]:
            score, addr, name, size, mac_hits, callee_list, asm = item
            display_name = name
            label = priority_label(score)
            print(f"  [{score:2d} {label}] {display_name} @ 0x{addr:08X}...", end=" ", flush=True)
            if args.object:
                generate_object_pack(name, addr, size, out_root, mac_hits, callee_list,
                                     asm, args.status, context=args.context)
            else:
                generate_pack(name, addr, size, out_root, mac_hits, callee_list, asm, args.status,
                              write_x86=args.x86)
                print("OK")

        # Write index
        index_text = gen_index([], out_root)
        if index_text:
            (out_root / "index.md").write_text(index_text)
        print(f"\nDone — {count} task packs written to {out_root}/ ({out_root}/index.md updated)")
        return

    # Single function mode
    if not target:
        parser.error("provide a function name, fn_ADDR, hex address, module name, or --index")

    resolved = resolve_target(target)
    if not resolved:
        print(f"Error: '{target}' not found in symbols.txt", file=sys.stderr)
        sys.exit(1)

    name, addr, size, sec = resolved
    mac_hits = find_mac_hits(name)
    if not mac_hits and not name.startswith("fn_"):
        mac_hits = find_mac_hits(f"fn_{addr:08X}")
    callers = callers_of(addr)
    callee_list = callees_of(addr)
    asm, asm_source = locate_asm(addr, size, name)
    if asm is None:
        print(f"Error: assembly not found for {name} (0x{addr:08X}); run bash build.sh", file=sys.stderr)
        sys.exit(1)

    if args.object:
        generate_object_pack(name, addr, size, out_root, mac_hits, callee_list,
                             asm, args.status, sec, context=args.context)
        print(f"Done — wrote object task pack to {out_root}/{name}/")
        return

    if not args.brief_only:
        ensure_pack(name, addr, size, out_root, mac_hits, callee_list, asm, args.status, sec,
                    write_x86=args.x86, callers=callers)

    if args.quiet:
        return

    brief_data = build_brief(
        name, addr, size, sec, asm, asm_source, out_root,
        max_asm=args.max_asm, max_draft_lines=args.max_draft_lines,
        max_bytes=args.max_bytes, run_score=not args.no_score,
        write_files=not args.brief_only, mac_hits=mac_hits, callers=callers,
    )
    if args.json:
        print(json.dumps(brief_data, indent=1))
    else:
        print(brief_data["brief"], end="")


def generate_pack(name, addr, size, out_root, mac_hits=None, callee_list=None, asm=None,
                  status="TODO", sec="text", *, write_x86=False, quiet=False, callers=None):
    display_name = name

    if not quiet:
        print(f"{display_name} @ 0x{addr:08X}...", end=" ", flush=True)

    if asm is None:
        asm = extract_asm(addr, size, display_name)
    if asm is None:
        if not quiet:
            print("SKIP (asm not found)")
        return

    task_dir = out_root / display_name
    if task_dir.exists() and any(task_dir.iterdir()):
        raise SystemExit(f"Refusing to overwrite existing task: {task_dir}; use another --out-dir")
    task_dir.mkdir(parents=True, exist_ok=True)
    write_donor_evidence(name, addr, task_dir, write_x86=write_x86)

    if mac_hits is None:
        mac_hits = find_mac_hits(display_name)
        if not mac_hits and not display_name.startswith("fn_"):
            mac_hits = find_mac_hits(f"fn_{addr:08X}")

    if callee_list is None:
        callee_list = callees_of(addr)

    struct_text, module = extract_struct_defs(display_name, addr, mac_hits)
    if callers is None:
        callers = callers_of(addr)
    data_refs = find_data_refs(asm)

    (task_dir / "prompt.md").write_text(
        gen_prompt(display_name, addr, size, sec, module, mac_hits, struct_text))
    (task_dir / "context.md").write_text(
        gen_context(display_name, addr, struct_text, module))
    (task_dir / "asm.s").write_text(asm)
    (task_dir / "related_symbols.md").write_text(
        gen_related_symbols(display_name, addr, callers, callee_list, mac_hits, data_refs))
    (task_dir / "verify.sh").write_text(
        gen_verify(display_name, addr, size, module))
    (task_dir / "verify.sh").chmod(0o755)
    (task_dir / "status.md").write_text(
        gen_status(display_name, status))


if __name__ == "__main__":
    main()
