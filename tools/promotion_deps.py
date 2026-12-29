#!/usr/bin/env python3
"""Rank split units by uncounted bytes and show the remaining promotion checks.

    python3 tools/promotion_deps.py
    python3 tools/promotion_deps.py --unit auto/game/main --json
    python3 tools/promotion_deps.py --data [--section .rodata] [--source-only] [--json]

Use a current retail build. This read-only diagnostic never promotes a unit.
"""
from __future__ import annotations

import argparse
import json
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import bss_owners
import dol_compare
import plan
import rodata_layout
import strict_gap
import target_scores
import target_yield
import verify_fn as vf
import verify_unit

ROOT = Path(__file__).resolve().parent.parent
BUILD = plan.REPORT.parent
NON_DATA_SECTIONS = frozenset({".text", ".init", ".ctors", ".dtors", "extab", "extabindex"})
_AUTO_GAP = re.compile(r"^auto_\d+_([0-9A-Fa-f]+)_(\w+)$")


def dependencies(unit, scores, strict, definitions):
    """Count unmatched functions (including strict-only) and whole uncredited data sections once."""
    name = unit["name"].removeprefix("main/")
    row = dict(unit=name, linked=bool(unit.get("metadata", {}).get("complete")),
               functions=[], strict_only=[], data=[], blockers=[])
    for f in unit.get("functions", []):
        if f.get("fuzzy_match_percent") == 100:
            continue
        fn = f["name"]
        details = dict(name=fn, size=int(f["size"]), objdiff_percent=f.get("fuzzy_match_percent"))
        if fn in strict:
            details.update(ratio=1.0, ratio_source="strict", note=strict[fn])
            row["strict_only"].append(details)
        else:
            details.update(scores[fn].fields())
            details["state"] = "unmatched" if fn in definitions else "missing"
            row["functions"].append(details)
    for s in unit.get("sections", []):
        if s["name"] not in (".text", ".init") and s.get("fuzzy_match_percent") != 100:
            row["data"].append(dict(section=s["name"], size=int(s["size"]),
                                    objdiff_percent=s.get("fuzzy_match_percent")))
    left = sum(x["size"] for group in ("functions", "strict_only", "data") for x in row[group])
    m = unit.get("measures", {})
    done = sum(int(m.get("matched_" + k, 0)) for k in ("code", "data"))
    row.update(remaining_bytes=left, matched_bytes=done)
    return row


def ranking(rows):
    """List unlinked candidates first, then already linked units for reference."""
    return sorted(rows, key=lambda r: (r["linked"], r["remaining_bytes"], -r["matched_bytes"], r["unit"]))


class Build:
    """Share the two DOLs, symbol indexes and relocation survey across split units."""
    def __init__(self):
        self.splits = vf.SPLITS.read_text()
        self.dol = vf.load_dol(vf.DOL_PATH, [])
        self.symbols = vf.SymbolTable()
        self.linked = verify_unit.linked_symbol_addresses(vf.Elf(BUILD / "main.elf"))
        self.retail = dol_compare.parse_dol(vf.DOL_PATH.read_bytes())
        self.built = dol_compare.parse_dol((BUILD / "main.dol").read_bytes())
        self.diffs = None
        if dol_compare.layout(self.retail) == dol_compare.layout(self.built):
            self.diffs = dol_compare.diff_bytes(self.built, self.retail)
        self.pools = None

    def inspect(self, unit, scores, strict):
        name = unit["name"].removeprefix("main/")
        ranges = verify_unit.split_ranges(self.splits, name)
        source = vf.SRC_OBJ_DIR / f"{name}.o"
        mine = vf.Elf(source) if source.is_file() else None
        definitions = {s.name for s in mine.function_symbols()} if mine else set()
        row = dependencies(unit, scores, strict, definitions)
        blockers = row["blockers"]
        if not row["linked"]:
            blockers.append("source not linked, retail ranges pending")
        elif self.diffs is None:
            blockers.append("linked DOL layout differs from retail")
        elif self.built.data[:dol_compare.HEADER_SIZE] != self.retail.data[:dol_compare.HEADER_SIZE]:
            blockers.append("linked DOL header differs from retail")
        elif ranges:
            bad = dol_compare.check_ranges(self.built, self.retail, self.diffs, list(ranges.values()))
            if bad:
                blockers.append(f"{len(bad)} linked bytes differ, first at 0x{bad[0]:08X}")
        if not ranges:
            blockers.append("missing or invalid split ranges")
        elif not mine:
            blockers.append("source object missing, section and relocation proof pending")
        else:
            target = vf.Elf(vf.TARGET_OBJ_DIR / f"{name}.o")
            if verify_unit.prove_unit(target, mine, ranges, self.symbols, self.dol) is None:
                blockers.append(verify_unit.LAST_REFUSAL)
            if row["linked"]:
                refusal = verify_unit.check_linked_bss(ranges, mine, self.linked)
                if refusal:
                    blockers.append(refusal)
        if row["strict_only"]:
            self.pool_notes(row)
        return row

    def pool_notes(self, row):
        if self.pools is None:
            self.pools = rodata_layout.Dol()
        layout = rodata_layout.unit_layout(row["unit"], self.pools)
        offsets = {f["function"]: f for f in layout.get("functions", [])}
        for f in row["strict_only"]:
            refs = offsets.get(f["name"])
            if refs and not refs["aligned"]:
                f["note"] = ".rodata offsets differ"
                f["offsets"] = refs
            elif not f["note"]:
                f["note"] = "check symbol aliases and relocations"
                if layout.get("error"):
                    f["note"] += ", " + layout["error"]


def _parked_strict(doc_path: Path | None = None) -> dict[str, str]:
    path = doc_path or (ROOT / "docs" / "strict_only_promotion.md")
    if not path.is_file():
        return {}
    out, on = {}, False
    for line in path.read_text().splitlines():
        if line.startswith("## "):
            on = line.strip() == "## Parked units"
        elif on and line.startswith("|"):
            cells = [c.strip() for c in line.strip().strip("|").split("|")]
            if len(cells) >= 2 and cells[0].startswith("`"):
                out[cells[0].strip("`")] = cells[1]
    return out


def _short_clause(text: str, limit: int = 64) -> str:
    first = text.split(". ", 1)[0].rstrip(".").strip()
    return first if len(first) <= limit else first[:limit - 3].rstrip() + "..."


def _elf_section_info(obj_path: Path, sec_name: str) -> dict | None:
    if not obj_path.is_file():
        return None
    try:
        elf = vf.Elf(obj_path)
    except Exception:
        return None
    sec = next((s for s in elf.sections if s.name == sec_name), None)
    if sec is None:
        return {"size": 0, "bytes": b"", "syms": []}
    is_nobits = sec.sh_type == 8
    raw = b"" if is_nobits else elf.section_bytes(sec)
    syms = [s.name for s in elf.symbols if s.shndx == sec.index and s.name and s.sym_type != rodata_layout.STT_SECTION]
    return {"size": sec.size, "bytes": raw, "syms": syms, "nobits": is_nobits}


def _first_diff(a: bytes, b: bytes) -> int:
    n = min(len(a), len(b))
    return next((i for i in range(n) if a[i] != b[i]), n)


def _classify_data_section(
    unit: str,
    section: str,
    size: int,
    percent: float,
    address: int | None,
    has_source: bool,
    linked: bool,
    auto_generated: bool,
    parked: dict[str, str],
    target_info: dict | None,
    built_info: dict | None,
    rodata_owners: list[str] | None = None,
) -> tuple[bool, str, str]:
    """Return (actionable, blocker, next_command) for one uncounted data section."""
    end = (address + size) if address is not None else None
    if has_source:
        if section == ".rodata":
            if target_info and built_info:
                tsz, bsz = target_info["size"], built_info["size"]
                tb, bb = target_info["bytes"], built_info["bytes"]
                pad_syms = any(n.startswith(("pad_", "gap_")) for n in target_info["syms"])
                if linked and bsz < tsz and (pad_syms or tb.startswith(bb)):
                    return False, f"linked; section pad (built {bsz} vs retail {tsz} B)", "none (linked; alignment pad)"
            if address is not None and address % 8 != 0:
                if unit in parked:
                    return False, f"parked: {_short_clause(parked[unit])}", f"python3 tools/rodata_layout.py diff {unit}"
                return True, f"4-mod-8 start (0x{address:08X})", "python3 tools/rodata_promote.py boundaries"
            park_note = " (strict-only parked)" if unit in parked else ""
            if target_info and built_info:
                tsz, bsz = target_info["size"], built_info["size"]
                tb, bb = target_info["bytes"], built_info["bytes"]
                if bsz > tsz and bb.startswith(tb):
                    return True, f"extra +0x{bsz - tsz:X} B trailing pool{park_note}", f"python3 tools/rodata_promote.py promote {unit}"
                if bsz < tsz and tb.startswith(bb):
                    return True, f"missing +0x{tsz - bsz:X} B trailing pool{park_note}", f"python3 tools/rodata_promote.py promote {unit}"
                fd = _first_diff(tb, bb)
                return (
                    True,
                    f"layout diff at +0x{fd:X} (built 0x{bsz:X} vs retail 0x{tsz:X}){park_note}",
                    f"python3 tools/rodata_promote.py promote {unit}",
                )
            if unit in parked:
                return False, f"parked: {_short_clause(parked[unit])}", f"python3 tools/rodata_layout.py diff {unit}"
            return True, f".rodata below 100% ({percent:.2f}%)", f"python3 tools/rodata_promote.py promote {unit}"

        # Non-.rodata section with source
        if linked:
            if target_info and built_info:
                tsz, bsz = target_info["size"], built_info["size"]
                tb, bb = target_info["bytes"], built_info["bytes"]
                if not built_info["syms"] and bsz == tsz:
                    return False, f"linked; anonymous {section} (no built symbols)", "none (linked)"
                if tsz > bsz and (target_info.get("nobits") or tb.startswith(bb)):
                    return False, f"linked; trailing pad (built {bsz} vs retail {tsz} B)", "none (linked; alignment pad)"
                if tsz == bsz and tb == bb:
                    return False, "linked; symbol size/alignment diff", f"python3 tools/verify_unit.py {unit} --sections {section}"
                return False, f"linked; section diff (built {bsz} vs retail {tsz} B)", f"python3 tools/verify_unit.py {unit} --sections {section}"
            return False, f"linked; {section} at {percent:.2f}%", f"python3 tools/verify_unit.py {unit} --sections {section}"

        if section == ".bss":
            return True, f"unlinked .bss ({size:,} B)", f"python3 tools/bss_promote.py {unit} --apply"
        if target_info and built_info:
            return (
                True,
                f"unlinked {section} (built {built_info['size']} vs retail {target_info['size']} B)",
                f"python3 tools/verify_unit.py {unit} --sections {section}",
            )
        return True, f"unlinked {section} ({percent:.2f}%)", f"python3 tools/verify_unit.py {unit} --sections {section}"

    if auto_generated:
        span = f"0x{address:08X}..0x{end:08X}" if address is not None and end is not None else unit
        if section == ".bss":
            if address is not None and address >= bss_owners.COMMON_START:
                return (
                    True,
                    "unsplit COMMON .bss gap",
                    f"python3 tools/common_promote.py --range 0x{address:08X} 0x{end:08X} "
                    f"--unit common/lbl_{address:08X}.c --write",
                )
            if address is not None and address >= bss_owners.SDK_BSS_START:
                return False, "unsplit SDK .bss gap", "python3 tools/bss_owners.py --runs"
            return True, "unsplit game .bss gap", "python3 tools/bss_promote.py --all --apply"
        if section == ".rodata":
            owners = rodata_owners or []
            if len(owners) == 1:
                return False, f"unsplit .rodata gap (ref: {owners[0]})", "python3 tools/rodata_anchors.py"
            if owners:
                shown = ", ".join(owners[:2]) + (f" +{len(owners) - 2}" if len(owners) > 2 else "")
                return False, f"unsplit .rodata gap (refs: {shown})", "python3 tools/rodata_anchors.py"
            return False, "unsplit .rodata gap (no code refs)", f"inspect {span}"
        return False, f"unsplit {section} gap (no source owner)", f"inspect {span}"

    return False, "no source file", f"create src/{unit}.c"


def uncounted_data_sections(
    report: dict,
    splits_text: str,
    parked: dict[str, str] | None = None,
    build_dir: Path | None = None,
    src_dir: Path | None = None,
    section_filter: str | None = None,
    source_only: bool = False,
    dol_reached: dict[int, set[str]] | None = None,
) -> list[dict]:
    """Rank every uncounted data section in REPORT (including dtk gap units), largest first."""
    all_splits = rodata_layout.all_split_ranges(splits_text)
    parked = _parked_strict() if parked is None else parked
    build_dir = build_dir or BUILD
    src_dir = src_dir or (ROOT / "src")
    rows: list[dict] = []
    need_dol = False
    raw_items = []
    for u in report.get("units", []):
        uname = u["name"].removeprefix("main/")
        meta = u.get("metadata") or {}
        linked = bool(meta.get("complete"))
        auto_gen = bool(meta.get("auto_generated"))
        has_src = (src_dir / f"{uname}.c").is_file() or (src_dir / f"{uname}.cpp").is_file()
        if source_only and not has_src:
            continue
        for s in u.get("sections", []):
            sname = s["name"]
            if sname in NON_DATA_SECTIONS:
                continue
            if section_filter and sname != section_filter:
                continue
            size = int(s.get("size") or 0)
            pct = float(s.get("fuzzy_match_percent") or 0.0)
            if size <= 0 or pct >= 100.0:
                continue
            rng = all_splits.get(uname, {}).get(sname)
            addr = rng[0] if rng else None
            if addr is None and auto_gen:
                m = _AUTO_GAP.match(uname)
                if m:
                    addr = int(m[1], 16)
            if addr is None and s.get("virtual_address") is not None:
                va = s["virtual_address"]
                addr = int(va, 0) if isinstance(va, str) else int(va)
            if auto_gen and sname == ".rodata" and addr is not None:
                need_dol = True
            raw_items.append((size, sname, pct, uname, addr, has_src, linked, auto_gen))

    if need_dol and dol_reached is None and (build_dir / "obj").is_dir():
        old_build = rodata_layout.BUILD
        try:
            rodata_layout.BUILD = build_dir
            dol_reached = rodata_layout.Dol().reached
        finally:
            rodata_layout.BUILD = old_build

    for size, sname, pct, uname, addr, has_src, linked, auto_gen in raw_items:
        target_info = _elf_section_info(build_dir / "obj" / f"{uname}.o", sname) if has_src else None
        built_info = _elf_section_info(build_dir / "src" / f"{uname}.o", sname) if has_src else None
        owners = None
        if auto_gen and sname == ".rodata" and addr is not None and dol_reached:
            owners = sorted({o for a, us in dol_reached.items() if addr <= a < addr + size for o in us})
        actionable, blocker, next_cmd = _classify_data_section(
            uname, sname, size, pct, addr, has_src, linked, auto_gen,
            parked, target_info, built_info, owners,
        )
        rows.append({
            "size": size,
            "section": sname,
            "percent": round(pct, 2),
            "unit": uname,
            "address": f"0x{addr:08X}" if addr is not None else None,
            "has_source": has_src,
            "linked": linked,
            "auto_generated": auto_gen,
            "actionable": actionable,
            "blocker": blocker,
            "next": next_cmd,
        })
    return sorted(rows, key=lambda r: (-r["size"], r["unit"], r["section"]))


def data_summary(rows: list[dict]) -> dict:
    by_sec: dict[str, dict[str, int]] = {}
    for r in rows:
        entry = by_sec.setdefault(r["section"], {"count": 0, "bytes": 0})
        entry["count"] += 1
        entry["bytes"] += r["size"]
    act = [r for r in rows if r["actionable"]]
    src = [r for r in rows if r["has_source"]]
    return {
        "total_sections": len(rows),
        "total_bytes": sum(r["size"] for r in rows),
        "source_sections": len(src),
        "source_bytes": sum(r["size"] for r in src),
        "actionable_sections": len(act),
        "actionable_bytes": sum(r["size"] for r in act),
        "by_section": by_sec,
    }


def print_data_rows(rows: list[dict]) -> None:
    s = data_summary(rows)
    sec_parts = ", ".join(
        f"{sec} {info['bytes']:,} B ({info['count']})"
        for sec, info in sorted(s["by_section"].items(), key=lambda kv: -kv[1]["bytes"])
    )
    print(f"Uncounted data: {s['total_sections']} sections, {s['total_bytes']:,} B "
          f"(source-backed: {s['source_sections']} / {s['source_bytes']:,} B; "
          f"actionable: {s['actionable_sections']} / {s['actionable_bytes']:,} B)")
    if sec_parts:
        print(f"By section: {sec_parts}")
    if not rows:
        return
    print("   Bytes  Sec      Pct    Unit                                Blocker  |  Next")
    for r in rows:
        flag = "*" if r["actionable"] else " "
        print(f"{flag}{r['size']:7,}  {r['section']:<7} {r['percent']:5.1f}%  {r['unit']:<34}  "
              f"{r['blocker']}  |  {r['next']}")


def print_rows(rows):
    print("Unit  |  remaining B  |  counted B  |  source link and blockers")
    for row in rows:
        status = "linked" if row["linked"] else "pending"
        print(f"{row['unit']}  |  {row['remaining_bytes']:,}  |  {row['matched_bytes']:,}  |  {status}")
        for f in row["functions"]:
            ratio = "-" if f["ratio"] is None else f"{f['ratio']:.1%} ({f['ratio_source']})"
            print(f"  {f['state']} {f['name']}  {f['size']} B  {ratio}")
        for f in row["strict_only"]:
            print(f"  strict-only {f['name']}  {f['size']} B  {f['note']}")
        for d in row["data"]:
            print(f"  uncounted {d['section']}  {d['size']} B")
        for blocker in row["blockers"]:
            print(f"  {blocker}")


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--unit", help="split path without extension")
    ap.add_argument("--data", action="store_true",
                    help="rank every remaining uncounted data section with size, blocker and next command")
    ap.add_argument("--section", help="filter --data to one section (e.g. .rodata, .data, .bss)")
    ap.add_argument("--source-only", action="store_true", help="with --data, show only sections with a source file")
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args(argv)
    if args.data:
        try:
            report = plan.load_report()
            rows = uncounted_data_sections(
                report,
                vf.SPLITS.read_text(),
                section_filter=args.section,
                source_only=args.source_only,
            )
            if args.unit:
                rows = [r for r in rows if r["unit"] == args.unit]
        except (plan.PlanError, vf.ToolError, OSError, ValueError) as exc:
            ap.error(f"{exc} (run tools/build-quiet)")
        if args.json:
            print(json.dumps({"summary": data_summary(rows), "sections": rows}, indent=2))
        else:
            print_data_rows(rows)
        return
    try:
        report = plan.load_report()
        units = {u["name"].removeprefix("main/"): u for u in report["units"]}
        splits = dol_compare.parse_splits(vf.SPLITS.read_text())
        names = [path.rsplit(".", 1)[0] for path in splits]
        if args.unit:
            if args.unit not in names:
                ap.error(f"unknown split unit {args.unit}")
            names = [args.unit]
        missing = set(names) - units.keys()
        if missing:
            ap.error(f"report lacks split units {sorted(missing)}")
        subset = {"units": [units[n] for n in names]}
        strict = strict_gap.verified(plan.REPORT, subset, min_percent=0)
        notes = {n: strict_gap.verified.notes.get(n) for n in strict}
        scores = target_scores.load_scores(subset, target_yield.sessions({}))
        build = Build()
        rows = ranking([build.inspect(u, scores, notes) for u in subset["units"]])
    except (plan.PlanError, vf.ToolError, OSError, ValueError, struct.error) as exc:
        ap.error(f"{exc} (run tools/build-quiet)")
    if args.json:
        print(json.dumps(rows, indent=2))
    else:
        print_rows(rows)


if __name__ == "__main__":
    main()
