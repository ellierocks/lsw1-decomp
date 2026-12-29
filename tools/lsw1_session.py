#!/usr/bin/env python3
"""One front door for agents: load the build once, answer questions in milliseconds.

The session reads the current checkout's build (`build/GL5E4F/asm`, `report.json`),
`config/GL5E4F/symbols.txt` and `splits.txt`, the C definitions under `src/`, the JP PC
pairs, the hillclimb ledgers, the plan's parks and the fact store
(`tools/lsw1_facts.py`). Every request first checks those inputs for changes, so the
answer is always the one a cold run would give for the same files.

    python3 tools/lsw1_session.py lookup NuFileOpen         # one-shot, same answer as the session
    python3 tools/lsw1_session.py asm 0x800035F0
    python3 tools/lsw1_session.py callers NuFileSeek depth=2
    python3 tools/lsw1_session.py twins                     # unmatched functions shaped like matched ones
    python3 tools/lsw1_session.py help                      # every operation and parameter
    python3 tools/lsw1_session.py brief                     # agent guide with examples from this build
    python3 tools/lsw1_session.py serve                     # JSON lines on stdin/stdout
    python3 tools/lsw1_session.py mcp                       # Model Context Protocol over stdio

The session wraps the existing tools; it does not replace them. `score` runs
`score_fn.py`, `verify` runs `verify_fn.py --strict-symbols`, `decompile` reads or makes
`work/NAME/{ghidra.c,jp_ghidra.c,draft_m2c.c}`. objdiff percentages are objdiff's: a
100% function is not strictly VERIFIED, and a VERIFIED function is not PROMOTED
(AGENTS.md invariants). See docs/agent_session.md.
"""
from __future__ import annotations

import bisect
import gc
import hashlib
import json
import os
import pickle
import re
import subprocess
import sys
import time
from collections import Counter
from dataclasses import dataclass, field
from pathlib import Path
from typing import Any, Callable

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import lsw1_facts  # noqa: E402

VERSION = "1"
BUILD = ROOT / "build/GL5E4F"
ASM_DIR = BUILD / "asm"
REPORT = BUILD / "report.json"
SYMBOLS = ROOT / "config/GL5E4F/symbols.txt"
SPLITS = ROOT / "config/GL5E4F/splits.txt"
SRC = ROOT / "src"
PLAN = ROOT / "config/plan.toml"
CACHE_NAME = "session_cache.pickle"
# What `_load_*` builds, saved for the next one-shot run. Facts load with the store; shapes/grams on first use.
CACHED = ("data_syms", "data_sizes", "data_ptrs", "units", "unit_starts", "report", "defs", "_file_defs",
          "callers", "xrefs", "_shapes", "_families", "pc_pairs", "ledger", "_file_ledger",
          "parked", "rejected", "digests", "by_name", "_sorted_addrs")
TWIN_MIN_INSNS = 12          # shorter shapes (getters, thin wrappers) repeat everywhere and prove nothing

_SYM_RE = re.compile(r"^(\S+) = (\.\w+):0x([0-9A-Fa-f]{8}); // type:(\w+)(?: size:0x([0-9A-Fa-f]+))?")
_INSN_RE = re.compile(r"^/\* ([0-9A-F]{8}) [0-9A-F]{8}  ((?:[0-9A-F]{2} ?){4}) \*/\t(.*)$")
_IDENT_RE = re.compile(r"[A-Za-z_][\w$]*")
_RELOC_RE = re.compile(r"([A-Za-z_][\w$]*)@(ha|h|l|sda21|sda2)")
_BRANCH_RE = re.compile(r"^(b|bl)\s+([A-Za-z_][\w$]*)\s*$")


class SessionError(Exception):
    def __init__(self, code: str, message: str, candidates: list | None = None):
        super().__init__(message)
        self.code, self.message, self.candidates = code, message, candidates or []


@dataclass
class Function:
    name: str
    addr: int
    size: int
    section: str
    asm_file: str = ""
    lines: list[tuple[int, str, str]] = field(default_factory=list)   # (addr, word hex, text)
    callees: list[str] = field(default_factory=list)
    refs: list[str] = field(default_factory=list)


def _hex(addr: int) -> str:
    return f"0x{addr:08X}"


def _stamp(path: Path) -> tuple:
    try:
        st = path.stat()
        return (st.st_mtime_ns, st.st_size)
    except OSError:
        return (0, -1)


def _tree_stamp(root: Path, suffixes: tuple[str, ...]) -> tuple:
    if not root.is_dir():
        return ()
    items = []
    for dirpath, _dirs, files in os.walk(root):
        for f in files:
            if f.endswith(suffixes):
                p = os.path.join(dirpath, f)
                try:
                    st = os.stat(p)
                except OSError:
                    continue
                items.append((p, st.st_mtime_ns, st.st_size))
    items.sort()
    return tuple(items)


_SHAPE_FN = None
_SHAPE_CACHE: dict[str, str] = {}


def _shape(text: str) -> str:
    global _SHAPE_FN
    hit = _SHAPE_CACHE.get(text)
    if hit is not None:
        return hit
    if _SHAPE_FN is None:
        import pattern_library
        _SHAPE_FN = pattern_library.shape
    try:
        val = _SHAPE_FN(text)
    except (ValueError, IndexError):
        val = text.split(None, 1)[0]
    _SHAPE_CACHE[text] = val
    return val


def _matching_brace(text: str, start: int) -> int:
    depth = 0
    i = start
    n = len(text)
    while i < n:
        c = text[i]
        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                return i + 1
        elif c in "\"'":
            q = c
            i += 1
            while i < n and text[i] != q:
                i += 2 if text[i] == "\\" else 1
        elif text.startswith("/*", i):
            j = text.find("*/", i + 2)
            i = n if j < 0 else j + 1
        elif text.startswith("//", i):
            j = text.find("\n", i)
            i = n if j < 0 else j
        i += 1
    return n


# ----------------------------------------------------------------------------- the session

class Session:
    """Everything an answer needs, kept in memory and refreshed when its files change."""

    def __init__(self, root: Path = ROOT):
        self.root = root
        self.build = root / "build/GL5E4F"
        self.paths = {
            "symbols": root / "config/GL5E4F/symbols.txt",
            "splits": root / "config/GL5E4F/splits.txt",
            "report": self.build / "report.json",
            "facts": root / "config/GL5E4F/facts.jsonl",
            "plan": root / "config/plan.toml",
        }
        self.stamps: dict[str, tuple] = {}
        self.token = 0
        self.changes: list[tuple[int, int, str]] = []     # (token, addr, reason)
        self.digests: dict[int, str] = {}
        self.load_seconds = 0.0
        self.funcs: dict[int, Function] = {}
        self.by_name: dict[str, int] = {}
        self.data_syms: dict[str, int] = {}
        self.data_sizes: dict[int, int] = {}
        self.data_ptrs: dict[str, list[str]] = {}          # function name -> data objects holding a pointer to it
        self.units: list[tuple[int, int, str, str]] = []   # (start, end, section, unit)
        self.unit_starts: list[int] = []
        self.report: dict[str, dict] = {}
        self.defs: dict[str, tuple[str, str]] = {}          # name -> (src path, digest of definition)
        self._file_defs: dict[str, tuple[tuple[int, int], list[tuple[str, str]]]] = {}
        self.callers: dict[str, list[str]] = {}
        self.xrefs: dict[str, list[str]] = {}
        self._shapes: dict[int, str] | None = None
        self._grams: dict[int, Counter] | None = None       # shape 4-grams, for near twins
        self._families: dict[str, list[int]] | None = None
        self.pc_pairs: dict[int, dict] = {}
        self.ledger: dict[str, dict] = {}
        self._file_ledger: dict[str, tuple[tuple[int, int], tuple[str, bool] | None]] = {}
        self.parked: dict[str, str] = {}
        self.rejected: dict[int, set[str]] = {}
        self.facts = lsw1_facts.FactStore(self.paths["facts"])
        t0 = time.perf_counter()
        stamps = self._input_stamps()
        if not self._read_cache(stamps) or self.stamps != stamps:
            self.refresh(initial=True, stamps=stamps)
            self._write_cache()
        self.load_seconds = time.perf_counter() - t0

    # ------------------------------------------------------------------ loading

    def _input_stamps(self) -> dict[str, tuple]:
        out = {k: _stamp(p) for k, p in self.paths.items()}
        out["asm"] = _tree_stamp(self.build / "asm", (".s",))
        out["src"] = _tree_stamp(self.root / "src", (".c", ".cpp"))
        out["pc"] = _stamp(self._pc_anchor_file())
        out["ledger"] = _tree_stamp(self._ledger_dir(), (".json",))
        out["rejected"] = _stamp(self.root / "docs/symbol_donors/rejected_renames.tsv")
        return out

    def _cache_key(self, stamps: dict[str, tuple]) -> dict:
        """Every input the loaders read, and the tools that read them."""
        return {**stamps, "tools": _tree_stamp(ROOT / "tools", (".py",)), "python": sys.version}

    def _read_cache(self, stamps: dict[str, tuple]) -> bool:
        """Reuse the parsed graph when the symbols, assembly and tools are unchanged."""
        key = self._cache_key(stamps)
        collecting = gc.isenabled()
        gc.disable()                                        # half the load time otherwise
        try:
            with (self.build / CACHE_NAME).open("rb") as handle:
                previous = pickle.load(handle)
                if previous.keys() != key.keys() or any(
                    previous[k] != key[k] for k in ("symbols", "asm", "tools", "python")
                ):
                    return False
                saved, funcs = pickle.load(handle)
        except Exception:                                   # none yet, or cut short: parse as usual
            return False
        finally:
            if collecting:
                gc.enable()
        self.__dict__.update(saved)
        self.funcs = {f[1]: Function(*f) for f in funcs}
        self.stamps = {k: previous[k] for k in stamps}
        return True

    def _write_cache(self) -> None:
        # Files that changed while they were being read must not be saved under their new stamps.
        if not self.build.is_dir() or self._input_stamps() != self.stamps:
            return
        temp = self.build / f"{CACHE_NAME}.{os.getpid()}"
        try:
            with temp.open("wb") as handle:
                pickle.dump(self._cache_key(self.stamps), handle, pickle.HIGHEST_PROTOCOL)
                pickle.dump(({k: getattr(self, k) for k in CACHED if hasattr(self, k)},
                             [(f.name, f.addr, f.size, f.section, f.asm_file, f.lines, f.callees, f.refs)
                              for f in self.funcs.values()]), handle, pickle.HIGHEST_PROTOCOL)
            temp.replace(self.build / CACHE_NAME)
        except OSError:
            temp.unlink(missing_ok=True)

    def _ensure_shapes(self) -> None:
        if self._shapes is not None and self._families is not None:
            return
        shapes: dict[int, str] = {}
        families: dict[str, list[int]] = {}
        for addr, f in self.funcs.items():
            if len(f.lines) < TWIN_MIN_INSNS:
                continue
            seq = [_shape(t) for _, _, t in f.lines]
            key = hashlib.sha1("\n".join(seq).encode()).hexdigest()[:16]
            shapes[addr] = key
            families.setdefault(key, []).append(addr)
        self._shapes = shapes
        self._families = families

    @property
    def shapes(self) -> dict[int, str]:
        self._ensure_shapes()
        return self._shapes  # type: ignore[return-value]

    @property
    def families(self) -> dict[str, list[int]]:
        self._ensure_shapes()
        return self._families  # type: ignore[return-value]

    @property
    def grams(self) -> dict[int, Counter]:
        if self._grams is None:
            self._grams = {}
            for addr in self.shapes:
                seq = [_shape(t) for _, _, t in self.funcs[addr].lines]
                self._grams[addr] = Counter("|".join(seq[i:i + 4]) for i in range(len(seq) - 3))
        return self._grams

    def refresh(self, initial: bool = False, stamps: dict[str, tuple] | None = None) -> list[str]:
        """Reload what changed; give every function whose answer changed the next token."""
        if stamps is None:
            stamps = self._input_stamps()
        changed = [k for k, v in stamps.items() if self.stamps.get(k) != v]
        if not changed:
            return []
        self.stamps = stamps
        if {"symbols", "asm"} & set(changed):
            self._load_symbols()
            self._load_asm()
            changed = sorted(set(changed) | {"graph"})
        if "splits" in changed:
            self._load_splits()
        if "report" in changed:
            self._load_report()
        if "src" in changed:
            self._load_defs()
        if "facts" in changed:
            self.facts.load()
        if "pc" in changed:
            self._load_pc()
        if "ledger" in changed:
            self._load_ledger()
        if "plan" in changed:
            self._load_plan()
        if "rejected" in changed:
            self._load_rejected()
        digests = {a: self._digest(f) for a, f in self.funcs.items()}
        if not initial:
            self.token += 1
            reason = "+".join(sorted(changed))
            for addr in sorted(set(digests) | set(self.digests)):
                if digests.get(addr) != self.digests.get(addr):
                    self.changes.append((self.token, addr, reason))
        self.digests = digests
        return changed

    def _load_symbols(self) -> None:
        self.funcs.clear()
        self.by_name.clear()
        self.data_syms.clear()
        self.data_sizes.clear()
        for line in self.paths["symbols"].read_text().splitlines():
            m = _SYM_RE.match(line)
            if not m:
                continue
            name, section, addr, kind, size = m.group(1), m.group(2), int(m.group(3), 16), m.group(4), m.group(5)
            if kind == "function" and section in (".text", ".init"):
                self.funcs[addr] = Function(name, addr, int(size or "0", 16), section)
                self.by_name[name] = addr
            else:
                self.data_syms[name] = addr
                if size:
                    self.data_sizes[addr] = int(size, 16)
        self._sorted_addrs = sorted(self.funcs)

    def _load_asm(self) -> None:
        self.data_ptrs = {}
        asm = self.build / "asm"
        if not asm.is_dir():
            return
        for path in sorted(asm.rglob("*.s")):
            rel = str(path.relative_to(self.root))
            cur: Function | None = None
            cur_obj: str | None = None
            for raw in path.read_text(errors="replace").splitlines():
                if raw.startswith(".fn "):
                    name = raw[4:].split(",", 1)[0].strip()
                    addr = self.by_name.get(name)
                    cur = self.funcs.get(addr) if addr is not None else None
                    if cur is not None:
                        cur.asm_file, cur.lines, cur.callees, cur.refs = rel, [], [], []
                    continue
                if raw.startswith(".endfn"):
                    if cur is not None:
                        cur.callees = sorted(set(cur.callees))
                        cur.refs = sorted(set(cur.refs))
                    cur = None
                    continue
                if raw.startswith(".obj "):
                    cur_obj = raw[5:].split(",", 1)[0].strip()
                    continue
                if raw.startswith(".endobj"):
                    cur_obj = None
                    continue
                if cur is not None:
                    m = _INSN_RE.match(raw)
                    if not m:
                        continue
                    text = m.group(3).split("/*", 1)[0].strip()
                    cur.lines.append((int(m.group(1), 16), m.group(2).replace(" ", ""), text))
                    parts = text.split(None, 1)
                    ops = parts[1] if len(parts) > 1 else ""
                    bm = _BRANCH_RE.match(text)
                    if bm and bm.group(2) in self.by_name:
                        if bm.group(2) != cur.name:
                            cur.callees.append(bm.group(2))
                        continue
                    for sym in _RELOC_RE.findall(ops):
                        if sym[0] in self.by_name:
                            cur.callees.append(sym[0])
                        else:
                            cur.refs.append(sym[0])
                elif cur_obj is not None:
                    s = raw.strip()
                    if s.startswith(".4byte ") or "\t.4byte " in raw:
                        target = s.split(".4byte", 1)[1].strip().split()[0]
                        if target in self.by_name:
                            self.data_ptrs.setdefault(target, []).append(cur_obj)
        self.callers = {}
        self.xrefs = {}
        for f in self.funcs.values():
            for c in f.callees:
                self.callers.setdefault(c, []).append(f.name)
            for r in f.refs:
                self.xrefs.setdefault(r, []).append(f.name)
        self._shapes = None
        self._families = None
        self._grams = None

    def _load_splits(self) -> None:
        units = []
        unit = None
        for line in self.paths["splits"].read_text().splitlines():
            if line and not line[0].isspace() and line.endswith(":") and line != "Sections:":
                unit = line[:-1]
                continue
            m = re.match(r"\s+(\.\w+)\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)", line)
            if m and unit:
                units.append((int(m.group(2), 16), int(m.group(3), 16), m.group(1), unit))
        units.sort()
        self.units = units
        self.unit_starts = [u[0] for u in units]

    def _load_report(self) -> None:
        self.report = {}
        path = self.paths["report"]
        if not path.is_file():
            return
        data = json.loads(path.read_text())
        for unit in data.get("units", []):
            for fn in unit.get("functions", []) or []:
                pct = fn.get("fuzzy_match_percent")
                self.report[fn["name"]] = {"percent": round(float(pct), 3) if pct is not None else 0.0,
                                           "report_unit": unit.get("name", "")}

    def _load_defs(self) -> None:
        import next_target
        self.defs = {}
        src = self.root / "src"
        if not src.is_dir():
            self._file_defs.clear()
            return
        seen_files: set[str] = set()
        for path in sorted(src.rglob("*")):
            if path.suffix not in (".c", ".cpp") or not path.is_file():
                continue
            rel = str(path.relative_to(self.root))
            seen_files.add(rel)
            stamp = _stamp(path)
            cached = self._file_defs.get(rel)
            if cached is not None and cached[0] == stamp:
                entries = cached[1]
            else:
                text = path.read_text(errors="replace")
                entries = []
                for m in next_target.DEFINITION_RE.finditer(text):
                    name = m.group(1)
                    body = text[m.start():_matching_brace(text, m.end() - 1)]
                    entries.append((name, hashlib.sha1(body.encode()).hexdigest()[:12]))
                for regex in (next_target.NEWLIB_DEFUN_RE, next_target.KR_DEFINITION_RE):
                    for m in regex.finditer(text):
                        entries.append((m.group(1), ""))
                self._file_defs[rel] = (stamp, entries)
            for name, digest in entries:
                self.defs.setdefault(name, (rel, digest))
        for stale in list(self._file_defs):
            if stale not in seen_files:
                del self._file_defs[stale]

    def _pc_anchor_file(self) -> Path | None:
        """This checkout's anchors, else the primary checkout's (worktrees rarely run the PC analysis)."""
        local = self.root / "build/pc_analysis/gc_pc_anchors.tsv"
        if local.is_file() or self.root != ROOT:
            return local
        try:
            import ghidra_decompile
            primary = ghidra_decompile.primary_checkout() / "build/pc_analysis/gc_pc_anchors.tsv"
        except Exception:
            return local
        return primary if primary.is_file() else local

    def _load_pc(self) -> None:
        self.pc_pairs = {}
        path = self._pc_anchor_file()
        if not path or not path.is_file():
            return
        for line in path.read_text().splitlines():
            cols = line.split("\t")
            if len(cols) < 5 or not cols[0].startswith("0x"):
                continue
            try:
                self.pc_pairs[int(cols[0], 16)] = {"pc_function": cols[2], "evidence": cols[3],
                                                   "audit": cols[4].split(":", 1)[0].strip()}
            except ValueError:
                continue

    def _ledger_dir(self) -> Path:
        try:
            import shared_work
            return shared_work.ledger_dir()
        except Exception:
            return self.root / "work/hillclimb"

    def _load_ledger(self) -> None:
        self.ledger = {}
        root = self._ledger_dir()
        if not root.is_dir():
            self._file_ledger.clear()
            return
        seen: set[str] = set()
        for rec in root.glob("*/*.json"):
            key = str(rec)
            seen.add(key)
            stamp = _stamp(rec)
            cached = self._file_ledger.get(key)
            if cached is not None and cached[0] == stamp:
                parsed = cached[1]
            else:
                parsed = None
                try:
                    data = json.loads(rec.read_text())
                    name = data.get("function")
                    if name:
                        parsed = (name, data.get("returncode") == 0)
                except (OSError, ValueError):
                    parsed = None
                self._file_ledger[key] = (stamp, parsed)
            if parsed is None:
                continue
            name, verified = parsed
            row = self.ledger.setdefault(name, {"attempts": 0, "verified": False})
            row["attempts"] += 1
            row["verified"] = row["verified"] or verified
        for stale in list(self._file_ledger):
            if stale not in seen:
                del self._file_ledger[stale]

    def _load_plan(self) -> None:
        self.parked = {}
        try:
            import plan
            self.parked = plan.parked_names(plan.load_plan(self.paths["plan"]))
        except Exception:
            self.parked = {}

    def _load_rejected(self) -> None:
        try:
            import rejected_renames
            self.rejected = rejected_renames.load_rejected(self.root / "docs/symbol_donors/rejected_renames.tsv")
        except Exception:
            self.rejected = {}

    def _digest(self, f: Function) -> str:
        """Everything `lookup` and `asm` print for the function, hashed."""
        parts = [f.name, str(f.size), f.asm_file, ",".join(f.callees), ",".join(f.refs),
                 ",".join(sorted(self.callers.get(f.name, []))), ",".join(self.data_ptrs.get(f.name, [])),
                 json.dumps(self.report.get(f.name)), json.dumps(self.defs.get(f.name)),
                 self.unit_of(f.addr)[1], json.dumps(self.pc_pairs.get(f.addr)),
                 json.dumps(self.ledger.get(f.name)), self.parked.get(f.name, ""),
                 ",".join(sorted(fa.id for fa in self.facts.at(f.addr, include_retracted=True)
                                 if fa.retracted is None)),
                 hashlib.sha1("".join(w for _, w, _ in f.lines).encode()).hexdigest()]
        return hashlib.sha1("\x00".join(parts).encode()).hexdigest()

    # ------------------------------------------------------------------ lookups

    def unit_of(self, addr: int) -> tuple[str, str]:
        i = bisect.bisect_right(self.unit_starts, addr) - 1
        if i >= 0:
            start, end, section, unit = self.units[i]
            if start <= addr < end:
                return section, unit
        return "", ""

    def resolve(self, ref: str | int | None) -> Function:
        if ref is None or ref == "":
            raise SessionError("bad-request", "give a function name or address")
        if isinstance(ref, str) and ref in self.by_name:
            return self.funcs[self.by_name[ref]]
        addr = None
        if isinstance(ref, int):
            addr = ref
        else:
            m = re.fullmatch(r"(?:fn_)?(?:0x)?([0-9A-Fa-f]{8})", ref.strip())
            if m:
                addr = int(m.group(1), 16)
        if addr is not None:
            i = bisect.bisect_right(self._sorted_addrs, addr) - 1
            if i >= 0:
                f = self.funcs[self._sorted_addrs[i]]
                if f.addr <= addr < f.addr + max(f.size, 4):
                    return f
            raise SessionError("not-found", f"no function contains {_hex(addr)}")
        low = ref.lower()
        cands = sorted(n for n in self.by_name if low in n.lower())[:10]
        if not cands:
            import difflib
            cands = difflib.get_close_matches(ref, list(self.by_name), n=5, cutoff=0.75)
        raise SessionError("not-found", f"no function is named `{ref}`", cands)

    def status(self, f: Function) -> dict:
        rep = self.report.get(f.name)
        led = self.ledger.get(f.name, {})
        out = {
            "objdiff_percent": rep["percent"] if rep else None,
            "c_definition": self.defs.get(f.name, ("", ""))[0] or None,
            "hillclimb_attempts": led.get("attempts", 0),
            "hillclimb_verified": led.get("verified", False),
        }
        if f.name in self.parked:
            out["parked"] = self.parked[f.name]
        return out

    def brief_row(self, f: Function) -> dict:
        rep = self.report.get(f.name)
        return {"name": f.name, "address": _hex(f.addr), "size": f.size,
                "unit": self.unit_of(f.addr)[1],
                "objdiff_percent": rep["percent"] if rep else None}


# ----------------------------------------------------------------------------- operations

@dataclass
class Op:
    name: str
    fn: Callable[..., Any]
    summary: str
    params: dict[str, tuple[str, str]]          # name -> (json type, description)
    primary: str | None = None
    read_only: bool = True
    says: str = ""
    does_not_say: str = ""


OPS: dict[str, Op] = {}


def op(name: str, summary: str, params: dict[str, tuple[str, str]] | None = None, primary: str | None = None,
       read_only: bool = True, says: str = "", does_not_say: str = ""):
    def deco(fn):
        OPS[name] = Op(name, fn, summary, params or {}, primary, read_only, says, does_not_say)
        return fn
    return deco


def _page(rows: list, limit: int, cursor: int) -> dict:
    limit = max(1, min(int(limit), 500))
    cursor = max(0, int(cursor))
    page = rows[cursor:cursor + limit]
    nxt = cursor + limit if cursor + limit < len(rows) else None
    return {"rows": page, "total": len(rows), "next": nxt}


@op("info", "Build state, input freshness, counts and the session token.",
    says="Which inputs were read, how old they are and how many functions each knows",
    does_not_say="That the build matches your sources; run tools/build-quiet after source changes")
def op_info(s: Session) -> dict:
    def age(path: Path) -> float | None:
        try:
            return round((time.time() - path.stat().st_mtime) / 3600, 2)
        except OSError:
            return None
    matched = sum(1 for r in s.report.values() if r["percent"] >= 100.0)
    newest_src = max((st[1] for st in s.stamps.get("src", ())), default=0)
    report_mtime = s.stamps.get("report", (0,))[0]
    return {
        "root": str(s.root), "token": s.token, "load_seconds": round(s.load_seconds, 3),
        "functions": len(s.funcs), "functions_with_asm": sum(1 for f in s.funcs.values() if f.lines),
        "report_functions": len(s.report), "objdiff_100": matched,
        "c_definitions": len(s.defs), "units": len({u[3] for u in s.units}),
        "pc_pairs": len(s.pc_pairs), "pc_supported": sum(1 for p in s.pc_pairs.values() if p["audit"] == "supported"),
        "facts": sum(1 for f in s.facts.facts.values() if f.retracted is None), "fact_errors": s.facts.errors,
        "report_age_hours": age(s.paths["report"]),
        "report_older_than_src": bool(report_mtime and newest_src > report_mtime),
        "twin_families": sum(1 for v in s.families.values() if len(v) > 1),
    }


@op("functions", "List functions by name substring/regex, unit, status or size.",
    {"name": ("string", "case-insensitive substring of the name"),
     "regex": ("string", "Python regex on the name"),
     "unit": ("string", "substring of the split unit, e.g. nucore/nufile"),
     "status": ("string", "matched (objdiff 100), unmatched, undefined (no C definition), parked"),
     "min_size": ("integer", "bytes"), "max_size": ("integer", "bytes"),
     "sort": ("string", "address (default), size, -size, percent, -percent"),
     "limit": ("integer", "rows per page (default 50)"), "cursor": ("integer", "from `next`")},
    primary="name",
    says="Symbols with their unit, size and objdiff percent",
    does_not_say="Strict verification or promotion state")
def op_functions(s: Session, name: str = "", regex: str = "", unit: str = "", status: str = "",
                 min_size: int = 0, max_size: int = 0, sort: str = "address", limit: int = 50,
                 cursor: int = 0) -> dict:
    rx = re.compile(regex) if regex else None
    rows = []
    for f in sorted(s.funcs.values(), key=lambda f: f.addr):
        if name and name.lower() not in f.name.lower():
            continue
        if rx and not rx.search(f.name):
            continue
        if unit and unit not in s.unit_of(f.addr)[1]:
            continue
        if min_size and f.size < int(min_size):
            continue
        if max_size and f.size > int(max_size):
            continue
        pct = (s.report.get(f.name) or {}).get("percent")
        if status == "matched" and not (pct is not None and pct >= 100.0):
            continue
        if status == "unmatched" and (pct is None or pct >= 100.0):
            continue
        if status == "undefined" and f.name in s.defs:
            continue
        if status == "parked" and f.name not in s.parked:
            continue
        rows.append(s.brief_row(f))
    keys = {"size": lambda r: r["size"], "-size": lambda r: -r["size"],
            "percent": lambda r: r["objdiff_percent"] if r["objdiff_percent"] is not None else -1,
            "-percent": lambda r: -(r["objdiff_percent"] if r["objdiff_percent"] is not None else -1)}
    if sort in keys:
        rows.sort(key=keys[sort])
    return _page(rows, limit, cursor)


@op("lookup", "Everything known about one function: unit, status, calls, data, PC pair, facts, artifacts.",
    {"function": ("string", "name, fn_ADDR, or any address inside the function")}, primary="function",
    says="Retail callers/callees (direct `bl` and @ha/@l references), data the code addresses, data holding "
         "a pointer to it, objdiff percent, the C file defining it, the JP PC pair and its audit, hillclimb "
         "attempts, parks, facts and local artifacts",
    does_not_say="Indirect or virtual callers (except data-table pointers), strict verification, or that a "
                 "`likely` fact or PC pair is right")
def op_lookup(s: Session, function: str) -> dict:
    f = s.resolve(function)
    section, unit = s.unit_of(f.addr)
    pair = s.pc_pairs.get(f.addr)
    artifacts = {}
    work = s.root / "work" / f.name
    for name in ("ghidra.c", "jp_ghidra.c", "draft_m2c.c", "asm.s", "donor_evidence.md", "PARKED.md", "notes.md"):
        if (work / name).is_file():
            artifacts[name] = str((work / name).relative_to(s.root))
    facts = [fa.to_json() for fa in s.facts.at(f.addr)]
    for fa in facts:
        if fa["kind"] == "name" and fa["value"] != f.name:
            fa["note"] = "differs from symbols.txt: a pending rename (tools/ls1_rename.py), not the current name"
    family = s.families.get(s.shapes.get(f.addr, ""), [])
    return {
        "name": f.name, "address": _hex(f.addr), "size": f.size, "section": f.section,
        "unit": unit, "instructions": len(f.lines), "asm_file": f.asm_file or None,
        "status": s.status(f),
        "callers": sorted(set(s.callers.get(f.name, []))),
        "callees": f.callees,
        "data_refs": f.refs,
        "pointed_to_by_data": sorted(set(s.data_ptrs.get(f.name, []))),
        "pc_pair": pair,
        "rejected_names": sorted(s.rejected.get(f.addr, set())),
        "facts": facts,
        "twins": len(family) - 1 if family else 0,
        "artifacts": artifacts,
        "token": s.token,
    }


@op("context", "Compact one-call target brief: annotated asm, touched types/prototypes/externs, "
               "sibling functions, best draft and first difference.",
    {"function": ("string", "name, fn_ADDR, or any address inside the function"),
     "max_bytes": ("integer", "default 14000"),
     "max_asm": ("integer", "default 120"),
     "max_draft_lines": ("integer", "default 90"),
     "score": ("boolean", "run score_fn.py when the best draft has no cached score (default true)")},
    primary="function",
    says="Target metadata, touched prototypes/externs/structs, annotated retail asm, sibling examples, "
         "and best existing draft with its first difference",
    does_not_say="Strict verification or promotion; run `verify` after `tools/build-quiet`")
def op_context(s: Session, function: str, max_bytes: int = 14000, max_asm: int = 120,
               max_draft_lines: int = 90, score: bool = True) -> dict:
    import ls1_task_pack as tp
    f = s.resolve(function)
    asm_text, asm_src = tp.locate_asm(f.addr, f.size, f.name)
    if asm_text is None:
        if not f.lines:
            raise SessionError("no-asm", f"{f.name} has no assembly in build/GL5E4F/asm; run tools/build-quiet")
        asm_text = "\n".join([f".fn {f.name}, global",
                              *[f"/* {a:08X} 00000000  {w[0:2]} {w[2:4]} {w[4:6]} {w[6:8]} */\t{t}"
                                for a, w, t in f.lines],
                              f".endfn {f.name}"])
    brief_data = tp.build_brief(
        f.name, f.addr, f.size, f.section.lstrip("."), asm_text, asm_src, s.root / "work",
        max_asm=int(max_asm), max_draft_lines=int(max_draft_lines),
        max_bytes=int(max_bytes), run_score=bool(score), write_files=False,
    )
    out = {k: v for k, v in brief_data.items() if k != "brief"}
    out["text"] = brief_data["brief"]
    return out


@op("asm", "Target assembly of one function, as build/GL5E4F/asm has it.",
    {"function": ("string", "name or address"), "max_lines": ("integer", "default 400")}, primary="function",
    says="The retail instructions with relocations resolved to symbols",
    does_not_say="Anything about your compiled object; use `score` for that")
def op_asm(s: Session, function: str, max_lines: int = 400) -> dict:
    f = s.resolve(function)
    if not f.lines:
        raise SessionError("no-asm", f"{f.name} has no assembly in build/GL5E4F/asm; run tools/build-quiet")
    lines = [f"/* {a:08X} {w} */\t{t}" for a, w, t in f.lines]
    cut = len(lines) > int(max_lines)
    text = "\n".join(lines[:int(max_lines)])
    return {"name": f.name, "address": _hex(f.addr), "text": text, "lines": len(lines), "truncated": cut}


def _walk(s: Session, start: str, edges: Callable[[str], list[str]], depth: int, limit: int) -> list[dict]:
    seen = {start}
    out = []
    frontier = [start]
    for d in range(1, max(1, int(depth)) + 1):
        nxt = []
        for name in frontier:
            for other in sorted(set(edges(name))):
                if other in seen:
                    continue
                seen.add(other)
                row = s.brief_row(s.funcs[s.by_name[other]]) if other in s.by_name else {"name": other}
                row.update(depth=d, via=name)
                out.append(row)
                nxt.append(other)
                if len(out) >= limit:
                    return out
        frontier = nxt
    return out


@op("callers", "Functions that call this one (direct calls), to a depth.",
    {"function": ("string", "name or address"), "depth": ("integer", "default 1"),
     "limit": ("integer", "default 200")}, primary="function",
    says="Direct `bl`/address references in retail code, and data tables holding a pointer to it",
    does_not_say="Calls through computed pointers")
def op_callers(s: Session, function: str, depth: int = 1, limit: int = 200) -> dict:
    f = s.resolve(function)
    rows = _walk(s, f.name, lambda n: s.callers.get(n, []), depth, int(limit))
    return {"root": f.name, "callers": rows, "data_tables": sorted(set(s.data_ptrs.get(f.name, [])))}


@op("callees", "Functions this one calls, to a depth.",
    {"function": ("string", "name or address"), "depth": ("integer", "default 1"),
     "limit": ("integer", "default 200")}, primary="function",
    says="Direct calls in retail code", does_not_say="Calls through computed pointers")
def op_callees(s: Session, function: str, depth: int = 1, limit: int = 200) -> dict:
    f = s.resolve(function)
    rows = _walk(s, f.name, lambda n: s.funcs[s.by_name[n]].callees if n in s.by_name else [], depth, int(limit))
    return {"root": f.name, "callees": rows}


@op("xrefs", "Functions whose code addresses a data symbol (lbl_, str_ or a named global).",
    {"symbol": ("string", "data symbol name"), "limit": ("integer", "default 200")}, primary="symbol",
    says="@ha/@l/@sda21 references in retail code",
    does_not_say="References through a base pointer plus offset after the first load")
def op_xrefs(s: Session, symbol: str, limit: int = 200) -> dict:
    users = sorted(set(s.xrefs.get(symbol, [])))
    if not users and symbol not in s.data_syms:
        cands = sorted(n for n in s.data_syms if symbol.lower() in n.lower())[:10]
        raise SessionError("not-found", f"no data symbol `{symbol}`", cands)
    addr = s.data_syms.get(symbol)
    return {"symbol": symbol, "address": _hex(addr) if addr is not None else None,
            "size": s.data_sizes.get(addr) if addr is not None else None,
            "users": [s.brief_row(s.funcs[s.by_name[u]]) for u in users[:int(limit)]], "total": len(users)}


@op("twins", "Functions with the same instruction shape (registers and opcodes; offsets, constants and "
             "targets ignored). With a function: its family. Without: families that mix matched and "
             "unmatched functions, most unmatched bytes first. `near=true` with a function ranks matched "
             "functions by shared 4-instruction shapes instead.",
    {"function": ("string", "name or address (optional)"), "limit": ("integer", "families or rows, default 20"),
     "near": ("boolean", "rank similar matched functions with C (needs a function)"),
     "min_score": ("number", "near: lowest similarity, 0..1 (default 0.5)")},
    primary="function",
    says="That the retail code has the same shape, so a matched twin's C is a template worth trying",
    does_not_say="That the twin's C compiles to this function; types, offsets and calls still differ")
def op_twins(s: Session, function: str = "", limit: int = 20, near: bool = False, min_score: float = 0.5) -> dict:
    def family_rows(addrs: list[int]) -> list[dict]:
        rows = []
        for a in sorted(addrs):
            f = s.funcs[a]
            row = s.brief_row(f)
            row["c_definition"] = s.defs.get(f.name, ("", ""))[0] or None
            rows.append(row)
        return rows
    if near and not function:
        raise SessionError("bad-request", "near=true needs a function")
    if function and near:
        f = s.resolve(function)
        mine = s.grams.get(f.addr)
        if not mine:
            return {"name": f.name, "near": [], "note": f"shapes need {TWIN_MIN_INSNS}+ instructions"}
        total = sum(mine.values())
        rows = []
        for addr, theirs in s.grams.items():
            g = s.funcs[addr]
            if addr == f.addr or g.name not in s.defs or (s.report.get(g.name) or {}).get("percent", 0) < 100:
                continue
            union = total + sum(theirs.values())
            inter = sum((mine & theirs).values())
            score = inter / (union - inter) if union > inter else 0.0
            if score >= float(min_score):
                row = s.brief_row(g)
                row.update(score=round(score, 3), c_definition=s.defs[g.name][0])
                rows.append(row)
        rows.sort(key=lambda r: -r["score"])
        return {"name": f.name, "near": rows[:int(limit)], "total": len(rows),
                "note": "score is the Jaccard overlap of 4-instruction shape windows; 1.0 is an exact twin"}
    if function:
        f = s.resolve(function)
        key = s.shapes.get(f.addr)
        if key is None:
            return {"name": f.name, "twins": [], "note": f"shapes need {TWIN_MIN_INSNS}+ instructions"}
        return {"name": f.name, "shape": key,
                "twins": [r for r in family_rows(s.families[key]) if r["name"] != f.name]}
    fams = []
    for key, addrs in s.families.items():
        if len(addrs) < 2:
            continue
        rows = family_rows(addrs)
        done = [r for r in rows if r["objdiff_percent"] is not None and r["objdiff_percent"] >= 100.0
                and r["c_definition"]]
        todo = [r for r in rows if r["objdiff_percent"] is None or r["objdiff_percent"] < 100.0]
        if done and todo:
            fams.append({"shape": key, "unmatched_bytes": sum(r["size"] for r in todo),
                         "templates": done[:3], "unmatched": todo})
    fams.sort(key=lambda x: -x["unmatched_bytes"])
    return {"families": fams[:int(limit)], "total_families": len(fams),
            "total_unmatched_functions": sum(len(x["unmatched"]) for x in fams),
            "total_unmatched_bytes": sum(x["unmatched_bytes"] for x in fams)}


def _run(cmd: list[str], root: Path, timeout: int) -> dict:
    t0 = time.perf_counter()
    try:
        p = subprocess.run(cmd, cwd=root, capture_output=True, text=True, timeout=timeout)
    except subprocess.TimeoutExpired:
        raise SessionError("timeout", f"{' '.join(cmd[1:3])} took longer than {timeout} s")
    out = p.stdout[-12000:]
    err = p.stderr[-4000:]
    return {"command": " ".join(cmd[1:]), "returncode": p.returncode, "stdout": out, "stderr": err,
            "seconds": round(time.perf_counter() - t0, 2)}


@op("decompile", "Reference C for one function: ghidra (GC), jp (JP PC x86 pair, supported audits only) or "
                 "m2c (draft). Reads work/NAME/ artifacts; `make=true` produces a missing one.",
    {"function": ("string", "name or address"), "source": ("string", "ghidra (default), jp or m2c"),
     "make": ("boolean", "run the producing tool when the artifact is missing"),
     "max_bytes": ("integer", "default 20000")}, primary="function",
    says="Control flow and data use as the named decompiler reads them",
    does_not_say="Matching source; Ghidra and the PC body are references, m2c output is a draft")
def op_decompile(s: Session, function: str, source: str = "ghidra", make: bool = False,
                 max_bytes: int = 20000) -> dict:
    f = s.resolve(function)
    files = {"ghidra": "ghidra.c", "jp": "jp_ghidra.c", "m2c": "draft_m2c.c"}
    if source not in files:
        raise SessionError("bad-request", "source is ghidra, jp or m2c")
    path = s.root / "work" / f.name / files[source]
    ran = None
    if not path.is_file() and make:
        py = sys.executable
        if source == "ghidra":
            ran = _run([py, "tools/ghidra_decompile.py", "decompile", f.name], s.root, 600)
        elif source == "m2c":
            ran = _run([py, "tools/draft_fn.py", f.name, "--no-ghidra"], s.root, 300)
        else:
            import pc_decomp_cache
            path.parent.mkdir(parents=True, exist_ok=True)
            pc_decomp_cache.install(f.name, path.parent, f.addr)
    if not path.is_file():
        hint = {"ghidra": "make=true runs tools/ghidra_decompile.py decompile",
                "m2c": "make=true runs tools/draft_fn.py --no-ghidra",
                "jp": "make=true copies it from the PC decompile cache (supported pairs only)"}[source]
        raise SessionError("no-artifact", f"no {path.relative_to(s.root)}; {hint}")
    text = path.read_text(errors="replace")
    out = {"name": f.name, "source": source, "path": str(path.relative_to(s.root)),
           "text": text[:int(max_bytes)], "truncated": len(text) > int(max_bytes)}
    if source == "jp":
        out["pc_pair"] = s.pc_pairs.get(f.addr)
    if ran:
        out["made_by"] = {k: ran[k] for k in ("command", "returncode", "seconds")}
    return out


@op("score", "Compile a C file and score one function against retail (tools/score_fn.py).",
    {"function": ("string", "name or address"), "file": ("string", "C file, relative to the checkout"),
     "diff": ("boolean", "add the first differing rows (--diff-json)")}, primary="function", read_only=False,
    says="Whether the compiled function equals retail bytes and relocations, and where it first differs",
    does_not_say="Acceptance: run `verify` after `tools/build-quiet`, then the unit's promotion gate")
def op_score(s: Session, function: str, file: str, diff: bool = False) -> dict:
    f = s.resolve(function)
    cmd = [sys.executable, "tools/score_fn.py", f.name, file] + (["--diff-json"] if diff else [])
    return _run(cmd, s.root, 300)


@op("verify", "Strictly verify one function in the built objects (tools/verify_fn.py --strict-symbols).",
    {"function": ("string", "name or address"), "build": ("boolean", "pass --build")}, primary="function",
    read_only=False,
    says="VERIFIED or the first strict difference, on the current build",
    does_not_say="PROMOTED: sections, relocations and linked ranges need the unit gate")
def op_verify(s: Session, function: str, build: bool = False) -> dict:
    f = s.resolve(function)
    cmd = [sys.executable, "tools/verify_fn.py", f.name, "--strict-symbols"] + (["--build"] if build else [])
    return _run(cmd, s.root, 900)


@op("facts", "Facts recorded for an address, or all of them.",
    {"function": ("string", "name or address; data addresses too (optional)"),
     "status": ("string", "proven, likely or asserted"), "retracted": ("boolean", "include retracted")},
    primary="function",
    says="Recorded claims with their status, evidence, author and date",
    does_not_say="That a likely or asserted claim is right; symbols.txt and target asm decide")
def op_facts(s: Session, function: str = "", status: str = "", retracted: bool = False) -> dict:
    facts = list(s.facts.facts.values())
    if function:
        addr = _fact_addr(s, function)
        facts = [f for f in facts if f.addr == addr]
    if not retracted:
        facts = [f for f in facts if f.retracted is None]
    if status:
        facts = [f for f in facts if f.status == status]
    return {"facts": [f.to_json() for f in facts], "errors": s.facts.errors}


def _fact_addr(s: Session, ref: str) -> int:
    if ref in s.data_syms:
        return s.data_syms[ref]
    try:
        f = s.resolve(ref)
        return f.addr
    except SessionError:
        pass
    try:
        return lsw1_facts.parse_addr(ref)
    except lsw1_facts.FactError as exc:
        raise SessionError("not-found", str(exc))


@op("annotate", "Record a fact about a function or data address (config/GL5E4F/facts.jsonl, append-only).",
    {"function": ("string", "name, address, or a data symbol"),
     "kind": ("string", "name, type, sig, field (`OFFSET NAME TYPE`) or note"),
     "value": ("string", "one line"),
     "status": ("string", "proven (asm/reloc/runtime shows it), likely (heuristic or donor lead), "
                          "asserted (someone stated it)"),
     "evidence": ("string", "the instructions, lead or person behind it"),
     "by": ("string", "author (default $LSW1_AGENT or $USER)")},
    read_only=False,
    says="The fact was valid and appended; its id",
    does_not_say="That symbols.txt changed: a `name` fact is a proposal; rename with tools/ls1_rename.py")
def op_annotate(s: Session, function: str, kind: str, value: str, status: str, evidence: str,
                by: str = "") -> dict:
    addr = _fact_addr(s, function)
    if addr not in s.funcs and addr not in set(s.data_syms.values()):
        raise SessionError("not-found", f"{_hex(addr)} is not a symbol address in symbols.txt")
    try:
        fact = s.facts.add(addr, kind, value, status, evidence, by, s.rejected)
    except lsw1_facts.FactError as exc:
        raise SessionError("invalid-fact", str(exc))
    s.refresh()
    return {"fact": fact.to_json(), "token": s.token}


@op("retract", "Retract a fact by id, with a reason.",
    {"fact": ("string", "fact id"), "reason": ("string", "why it is wrong"), "by": ("string", "author")},
    primary="fact", read_only=False)
def op_retract(s: Session, fact: str, reason: str, by: str = "") -> dict:
    try:
        fact = s.facts.retract(fact, reason, by)
    except lsw1_facts.FactError as exc:
        raise SessionError("invalid-fact", str(exc))
    s.refresh()
    return {"fact": fact.to_json(), "token": s.token}


@op("changes_since", "Functions whose `lookup` or `asm` answer changed after a token, and which inputs changed.",
    {"token": ("integer", "a token from an earlier answer"), "limit": ("integer", "default 200"),
     "cursor": ("integer", "from `next`")}, primary="token",
    says="Exactly the functions to re-read after a rebuild, a rename, a new C definition or a fact",
    does_not_say="Changes before this session started; a one-shot run always starts at token 0")
def op_changes_since(s: Session, token: int = 0, limit: int = 200, cursor: int = 0) -> dict:
    latest: dict[int, tuple[int, str]] = {}
    for tok, addr, reason in s.changes:
        if tok > int(token):
            latest[addr] = (tok, reason)
    rows = []
    for addr, (tok, reason) in sorted(latest.items()):
        f = s.funcs.get(addr)
        rows.append({"name": f.name if f else None, "address": _hex(addr), "changed_in": tok,
                     "inputs": reason})
    out = _page(rows, limit, cursor)
    out["since"] = int(token)
    return out


@op("help", "Every operation, its parameters, and what its answer does and does not say.")
def op_help(s: Session | None = None) -> dict:
    return {"version": VERSION, "ops": [
        {"op": o.name, "summary": o.summary, "read_only": o.read_only,
         "params": {k: f"{t}: {d}" for k, (t, d) in o.params.items()},
         **({"says": o.says} if o.says else {}), **({"does_not_say": o.does_not_say} if o.does_not_say else {})}
        for o in OPS.values()]}


# ----------------------------------------------------------------------------- dispatch

def call(s: Session, name: str, params: dict) -> dict:
    """Run one operation. Raises SessionError with a stable code."""
    o = OPS.get(name)
    if o is None:
        raise SessionError("unknown-op", f"no operation `{name}`", sorted(OPS))
    if name != "help":
        s.refresh()
    allowed = set(o.params)
    extra = set(params) - allowed
    if extra:
        raise SessionError("bad-request", f"`{name}` takes {', '.join(sorted(allowed)) or 'no parameters'}; "
                                          f"unknown: {', '.join(sorted(extra))}")
    try:
        return o.fn(s, **params)
    except TypeError as exc:
        raise SessionError("bad-request", str(exc))
    except re.error as exc:
        raise SessionError("bad-request", f"bad regex: {exc}")


def answer(s: Session, req: dict) -> dict:
    rid = req.get("id")
    params = {k: v for k, v in req.items() if k not in ("id", "op")}
    try:
        result = call(s, str(req.get("op", "")), params)
        return {"id": rid, "ok": True, "token": s.token, "result": result}
    except SessionError as exc:
        return {"id": rid, "ok": False, "token": s.token,
                "error": {"code": exc.code, "message": exc.message, "candidates": exc.candidates}}
    except Exception as exc:  # keep the session alive; report the failure
        return {"id": rid, "ok": False, "token": s.token,
                "error": {"code": "internal", "message": f"{type(exc).__name__}: {exc}", "candidates": []}}


def serve(s: Session, inp=sys.stdin, out=sys.stdout, log=sys.stderr) -> int:
    print(f"lsw1 session ready: {len(s.funcs)} functions in {s.load_seconds:.2f} s; "
          'send {"op":"help"}', file=log, flush=True)
    for line in inp:
        line = line.strip()
        if not line:
            continue
        try:
            req = json.loads(line)
            if not isinstance(req, dict):
                raise ValueError("a request is a JSON object")
        except ValueError as exc:
            resp = {"id": None, "ok": False, "token": s.token,
                    "error": {"code": "bad-json", "message": str(exc), "candidates": []}}
        else:
            resp = answer(s, req)
        out.write(json.dumps(resp) + "\n")
        out.flush()
    return 0


# ----------------------------------------------------------------------------- MCP

MCP_VERSIONS = ("2025-11-25", "2025-06-18", "2025-03-26", "2024-11-05")
_JSON_TYPES = {"string": "string", "integer": "integer", "boolean": "boolean", "number": "number"}
REQUIRED = {"lookup": ["function"], "context": ["function"], "asm": ["function"], "callers": ["function"],
            "callees": ["function"], "xrefs": ["symbol"], "decompile": ["function"],
            "score": ["function", "file"], "verify": ["function"],
            "annotate": ["function", "kind", "value", "status", "evidence"],
            "retract": ["fact", "reason"], "changes_since": ["token"]}


def mcp_tools() -> list[dict]:
    tools = []
    for o in OPS.values():
        desc = o.summary
        if o.says:
            desc += f" Says: {o.says}."
        if o.does_not_say:
            desc += f" Does not say: {o.does_not_say}."
        tools.append({
            "name": o.name,
            "description": desc,
            "inputSchema": {"type": "object",
                            "properties": {k: {"type": _JSON_TYPES[t], "description": d}
                                           for k, (t, d) in o.params.items()},
                            "required": REQUIRED.get(o.name, [])},
            "annotations": {"readOnlyHint": o.read_only, "openWorldHint": False},
        })
    return tools


def _render(name: str, result: dict) -> str:
    text = result.get("text") if isinstance(result, dict) else None
    body = json.dumps({k: v for k, v in result.items() if k != "text"}, indent=1)
    return f"{text}\n\n{body}" if isinstance(text, str) else body


def mcp_handle(s: Session, msg: dict) -> dict | None:
    method = msg.get("method")
    mid = msg.get("id")
    if mid is None:            # a notification
        return None
    if method == "initialize":
        asked = (msg.get("params") or {}).get("protocolVersion")
        return {"jsonrpc": "2.0", "id": mid, "result": {
            "protocolVersion": asked if asked in MCP_VERSIONS else MCP_VERSIONS[0],
            "capabilities": {"tools": {"listChanged": False}},
            "serverInfo": {"name": "lsw1", "version": VERSION},
            "instructions": "LSW1 decomp session: start with `info`, then `lookup` a function. "
                            "Answers come from the current checkout's build; `changes_since` lists what to re-read.",
        }}
    if method == "ping":
        return {"jsonrpc": "2.0", "id": mid, "result": {}}
    if method == "tools/list":
        return {"jsonrpc": "2.0", "id": mid, "result": {"tools": mcp_tools()}}
    if method == "tools/call":
        p = msg.get("params") or {}
        name = p.get("name", "")
        try:
            result = call(s, name, dict(p.get("arguments") or {}))
            content = _render(name, result)
            is_err = False
        except SessionError as exc:
            content = json.dumps({"code": exc.code, "message": exc.message, "candidates": exc.candidates})
            is_err = True
        except Exception as exc:
            content = json.dumps({"code": "internal", "message": f"{type(exc).__name__}: {exc}"})
            is_err = True
        return {"jsonrpc": "2.0", "id": mid, "result": {"content": [{"type": "text", "text": content}],
                                                         "isError": is_err}}
    return {"jsonrpc": "2.0", "id": mid, "error": {"code": -32601, "message": f"method not found: {method}"}}


def mcp(s: Session, inp=sys.stdin, out=sys.stdout) -> int:
    for line in inp:
        line = line.strip()
        if not line:
            continue
        try:
            msg = json.loads(line)
        except ValueError:
            resp = {"jsonrpc": "2.0", "id": None, "error": {"code": -32700, "message": "parse error"}}
        else:
            resp = mcp_handle(s, msg) if isinstance(msg, dict) else {
                "jsonrpc": "2.0", "id": None, "error": {"code": -32600, "message": "invalid request"}}
        if resp is not None:
            out.write(json.dumps(resp) + "\n")
            out.flush()
    return 0


# ----------------------------------------------------------------------------- brief

def brief(s: Session) -> str:
    """The agent guide, with examples taken from this build."""
    fams = op_twins(s, limit=1)["families"]
    matched = next((f for f in sorted(s.funcs.values(), key=lambda f: f.addr)
                    if (s.report.get(f.name) or {}).get("percent", 0) >= 100 and s.callers.get(f.name)), None)
    todo = next((f for f in sorted(s.funcs.values(), key=lambda f: f.addr)
                 if f.name in s.report and s.report[f.name]["percent"] < 100 and f.callees and f.refs), None)
    ex = todo or matched
    lines = [
        "# LSW1 session brief", "",
        f"Generated from {s.root.name} at token {s.token}: {len(s.funcs)} functions, "
        f"{sum(1 for r in s.report.values() if r['percent'] >= 100)} at objdiff 100%, "
        f"{len(s.defs)} C definitions.", "",
        "Start the session once and keep it: `python3 tools/lsw1_session.py serve` (JSON lines) or "
        "`python3 tools/lsw1_session.py mcp` (MCP over stdio). One-shot commands give the same answers.", "",
        "## First questions", "",
        "```jsonl",
        '{"id":1,"op":"info"}',
    ]
    if ex:
        lines += [f'{{"id":2,"op":"lookup","function":"{ex.name}"}}',
                  f'{{"id":3,"op":"asm","function":"{_hex(ex.addr)}","max_lines":40}}',
                  f'{{"id":4,"op":"callers","function":"{ex.name}","depth":2}}']
        if ex.refs:
            lines.append(f'{{"id":5,"op":"xrefs","symbol":"{ex.refs[0]}"}}')
    lines += ['{"id":6,"op":"twins","limit":5}', "```", ""]
    if fams:
        fam = fams[0]
        n = len(fam["unmatched"])
        what = "1 unmatched function" if n == 1 else f"{n} unmatched functions"
        verb = "shares" if n == 1 else "share"
        lines += [f"Largest twin family now: {what} ({fam['unmatched_bytes']} B) {verb} the shape of "
                  f"`{fam['templates'][0]['name']}` "
                  f"({fam['templates'][0]['c_definition']}). Read its C before drafting.", ""]
    lines += [
        "## Rules", "",
        "- objdiff 100% is not VERIFIED and VERIFIED is not PROMOTED. `score` is the inner loop; "
        "`verify` after `tools/build-quiet` decides the function; the unit gate decides promotion.",
        "- Record what you work out with `annotate`. Status `proven` needs the instructions, relocation or "
        "capture; `likely` names the heuristic or donor lead; `asserted` names who said it "
        "(ask Ellie about gameplay). A `name` fact is a proposal until tools/ls1_rename.py applies it.",
        "- After a rebuild, a rename or a new fact, `changes_since` with your last token lists exactly the "
        "functions to re-read.",
        "- Each op's `help` entry says what its answer does and does not say.", "",
        "## Operations", "",
    ]
    for o in OPS.values():
        lines.append(f"- `{o.name}`: {o.summary}")
    return "\n".join(lines) + "\n"


# ----------------------------------------------------------------------------- CLI

def _coerce(op_name: str, key: str, value: str):
    o = OPS.get(op_name)
    kind = o.params.get(key, ("string", ""))[0] if o else "string"
    if kind == "integer":
        return int(value, 0)
    if kind == "boolean":
        return value.lower() in ("1", "true", "yes", "on")
    if kind == "number":
        return float(value)
    return value


def main(argv: list[str] | None = None) -> int:
    argv = list(sys.argv[1:] if argv is None else argv)
    as_json = "--json" in argv
    argv = [a for a in argv if a != "--json"]
    if not argv or argv[0] in ("-h", "--help"):
        print(__doc__)
        return 0
    cmd, rest = argv[0], argv[1:]
    if cmd == "help":
        print(json.dumps(op_help(), indent=1))
        return 0
    s = Session()
    if cmd == "serve":
        return serve(s)
    if cmd == "mcp":
        return mcp(s)
    if cmd == "brief":
        print(brief(s), end="")
        return 0
    if cmd not in OPS:
        print(f"unknown operation {cmd}; try `help`", file=sys.stderr)
        return 2
    params: dict[str, Any] = {}
    for item in rest:
        if "=" in item and not item.startswith("0x"):
            k, v = item.split("=", 1)
            params[k] = _coerce(cmd, k, v)
        elif OPS[cmd].primary and OPS[cmd].primary not in params:
            params[OPS[cmd].primary] = _coerce(cmd, OPS[cmd].primary, item)
        else:
            print(f"unexpected argument {item!r}; use key=value", file=sys.stderr)
            return 2
    resp = answer(s, {"op": cmd, **params})
    if not resp["ok"]:
        print(json.dumps(resp["error"], indent=1), file=sys.stderr)
        return 1
    result = resp["result"]
    if as_json:
        print(json.dumps(result, indent=1))
    else:
        print(_render(cmd, result))
    return 0


if __name__ == "__main__":
    sys.exit(main())
