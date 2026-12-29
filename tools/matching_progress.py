#!/usr/bin/env python3
"""
Thin CLI for code matching progress.

Usage:
  python3 tools/matching_progress.py
  python3 tools/matching_progress.py --report
  python3 tools/matching_progress.py --json
  python3 tools/matching_progress.py --strict-gap   # add strict-verified functions objdiff scores <100%
  python3 tools/matching_progress.py --handoff      # one line for hillclimb --metric and --score
"""

import argparse
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import progress

# Same file sprint_finish.py writes at kickoff. Read here so a run can print the
# before → after line without importing the finish tool (that import is heavy).
BASELINE = Path(__file__).resolve().parent.parent / "work" / "sprint_baseline.json"


def source_backed_unit_count() -> int:
    objdiff_path = Path(progress.PROJECT_ROOT) / "objdiff.json"
    if not objdiff_path.is_file():
        return 0

    with open(objdiff_path, "r", encoding="utf-8") as f:
        config = json.load(f)

    count = 0
    for unit in config.get("units", []):
        if unit.get("base_path") or unit.get("metadata", {}).get("source_path"):
            count += 1
    return count


def decompiled_source_count() -> int:
    src_root = Path(progress.PROJECT_ROOT) / "src"
    total = 0
    for suffix in ("*.c", "*.cc", "*.cpp"):
        total += sum(1 for _ in src_root.rglob(suffix))
    return total


def split_file_has_objects() -> bool:
    splits_path = Path(progress.PROJECT_ROOT) / "config" / "GL5E4F" / "splits.txt"
    if not splits_path.is_file():
        return False

    with open(splits_path, "r", encoding="utf-8") as f:
        for raw_line in f:
            line = raw_line.strip()
            if not line or line.startswith("#"):
                continue
            if line == "Sections:":
                continue
            if line.startswith("."):
                continue
            return True
    return False


def strict_only_gap(report_path: Path, check=None) -> dict:
    """Strict-verified functions objdiff still scores under 100%.

    Uses the report cache in `strict_gap.verified`. Repeating `--strict-gap` used to call
    `strict_match` for every candidate on every invocation (about 10–20s, and runs do it
    several times). The first call after a build still checks; later calls read the cache.
    """
    import strict_gap
    report = json.loads(Path(report_path).read_text())
    ok = strict_gap.verified(Path(report_path), report, check=check)
    rows = [r for r in strict_gap.candidates(report, 90.0) if r["name"] in ok]
    return {"functions": len(rows), "bytes": sum(r["size"] for r in rows)}


def hillclimb_line(measures: dict, strict_functions: int, baseline: dict | None) -> str:
    """One pasteable line: `--metric "before% → after%"` and `--score N`.

    The score is objdiff `matched_functions` plus strict-only functions, the figure the
    hillclimb brief asks for. The before percent comes from the kickoff baseline when that
    baseline stored `code_percent`; otherwise the metric is the current percent only.
    """
    after = measures.get("matched_code_percent")
    before = (baseline or {}).get("code_percent") if baseline else None
    matched = int(measures.get("matched_functions") or 0)
    score = matched + int(strict_functions)
    if before is not None and after is not None:
        metric = f"{float(before):.6f}% → {float(after):.6f}%"
    elif after is not None:
        metric = f"{float(after):.6f}%"
    else:
        metric = "unknown"
    return f'--metric "{metric}" --score {score}'


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Show current objdiff code matching progress",
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog=__doc__,
    )
    parser.add_argument(
        "--report", "-r",
        action="store_true",
        help="Auto-generate build/GL5E4F/report.json before display",
    )
    parser.add_argument(
        "--json", "-j",
        action="store_true",
        help="Emit matching progress as JSON",
    )
    parser.add_argument(
        "--strict-gap",
        action="store_true",
        help="Also count functions that pass verify_fn.py --strict-symbols but sit below 100%% in objdiff "
             "(literal relocs on section symbols). Reported separately; the objdiff figures are unchanged.",
    )
    parser.add_argument(
        "--handoff",
        action="store_true",
        help="Print one line for hillclimb --metric and --score. Implies --strict-gap. "
             "Prints that line instead of the report.",
    )
    parser.add_argument(
        "--compact",
        action="store_true",
        help="Print a one-line code/data summary (and delta against work/sprint_baseline.json when present).",
    )
    args = parser.parse_args()
    if args.handoff:
        args.strict_gap = True

    if args.report and not progress.generate_report():
        sys.exit(1)

    matching = progress.read_report(progress.REPORT_PATH)
    if not matching:
        print(f"  {progress.red('!')} No report.json found. Run with --report or:")
        print("    ninja build/GL5E4F/report.json")
        print(f"  Expected at: {progress.REPORT_PATH}")
        sys.exit(1)

    source_backed_units = source_backed_unit_count()
    source_files = decompiled_source_count()
    has_object_splits = split_file_has_objects()

    gap = strict_only_gap(Path(progress.REPORT_PATH)) if args.strict_gap else None

    if args.handoff:
        baseline = json.loads(BASELINE.read_text()) if BASELINE.is_file() else None
        print(hillclimb_line(matching, gap["functions"] if gap else 0, baseline))
        if baseline is None or baseline.get("code_percent") is None:
            print("baseline has no code_percent; --metric is the current figure only "
                  "(kickoff --start saves it)", file=sys.stderr)
        return

    if args.json:
        payload = {
            "matching": {
                "total_code": matching.get("total_code", 0),
                "matched_code": matching.get("matched_code", 0),
                "matched_code_percent": matching.get("matched_code_percent", 0),
                "fuzzy_match_percent": matching.get("fuzzy_match_percent", 0),
                "complete_code_percent": matching.get("complete_code_percent", 0),
                "total_functions": matching.get("total_functions", 0),
                "matched_functions": matching.get("matched_functions", 0),
                "total_units": matching.get("total_units", 0),
                "complete_units": matching.get("complete_units", 0),
                "total_data": matching.get("total_data", 0),
                "matched_data": matching.get("matched_data", 0),
                "matched_data_percent": matching.get("matched_data_percent", 0),
            },
            "source_backed_units": source_backed_units,
            "decompiled_source_files": source_files,
            "has_object_splits": has_object_splits,
        }
        if gap is not None:
            payload["strict_only"] = gap
        print(json.dumps(payload, indent=2))
        return

    if args.compact:
        code_b = int(float(matching.get("matched_code") or 0))
        code_tot = int(float(matching.get("total_code") or 0))
        code_pct = float(matching.get("matched_code_percent") or 0)
        fns = int(matching.get("matched_functions") or 0)
        fns_tot = int(matching.get("total_functions") or 0)
        data_b = int(float(matching.get("matched_data") or 0))
        data_tot = int(float(matching.get("total_data") or 0))
        data_pct = float(matching.get("matched_data_percent") or 0)
        line = (f"code {code_pct:.4f}% ({code_b:,}/{code_tot:,} B, {fns:,}/{fns_tot:,} fn); "
                f"data {data_pct:.2f}% ({data_b:,}/{data_tot:,} B)")
        if gap is not None:
            line += f"; strict-only {gap['functions']:,} fn ({gap['bytes']:,} B)"
        if BASELINE.is_file():
            try:
                base = json.loads(BASELINE.read_text())
                dc = code_b - int(base.get("code") or 0)
                df = fns - int(base.get("functions") or 0)
                delta = f"code {dc:+,} B ({df:+d} fn)"
                if base.get("data") is not None:
                    delta += f", data {data_b - int(base['data']):+,} B"
                line += f" | delta: {delta}"
            except (OSError, ValueError):
                pass
        print(line)
        return

    if source_backed_units == 0:
        print(f"  {progress.yellow('!')} No source-backed objdiff units are configured.")
        print("    objdiff.json currently contains only autogenerated section units,")
        print("    so game-code matched bytes/functions will read as 0 by construction.")
        print()

    print(f"  Tracked source-backed units: {source_backed_units}")
    print(f"  Decompiled source files:     {source_files}")
    print(f"  Object-level splits:         {'yes' if has_object_splits else 'no'}")
    print()

    progress.print_matching_progress(matching)
    if gap is not None:
        print()
        print(f"  Strict-verified but below 100% in objdiff: {gap['functions']:,} functions, "
              f"{gap['bytes']:,} bytes (not in the figures above)")
    if BASELINE.is_file():
        try:
            base = json.loads(BASELINE.read_text())
            dc = int(float(matching.get("matched_code") or 0)) - int(base.get("code") or 0)
            df = int(matching.get("matched_functions") or 0) - int(base.get("functions") or 0)
            parts = [f"code {dc:+,} B ({df:+d} fn)"]
            if base.get("data") is not None:
                dd = int(float(matching.get("matched_data") or 0)) - int(base["data"])
                parts.append(f"data {dd:+,} B")
            print(f"\n  Delta vs sprint baseline: {', '.join(parts)}")
        except (OSError, ValueError):
            pass


if __name__ == "__main__":
    main()
