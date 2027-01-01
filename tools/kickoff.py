#!/usr/bin/env python3
"""Start here: checkout and sweep state, the plan's next item, and the command to begin.

    python3 tools/kickoff.py                      # read-only report, a few seconds
    python3 tools/kickoff.py --resume-target FN SOURCE  # live retry brief for an existing seed
    python3 tools/kickoff.py --no-remote          # without the GitHub open-PR ownership query
    python3 tools/kickoff.py --start --item ID    # claim a plan item: audit, queue, baseline, bench
    python3 tools/kickoff.py --start --item next  # the recommended item; a short --budget-minutes picks one that fits
    python3 tools/kickoff.py --start UNIT [FN ...] --off-plan "REASON"           # off-plan unit sprint
    python3 tools/kickoff.py --start-lane sweep|near-misses --off-plan "REASON"  # off-plan lane
    python3 tools/kickoff.py --start-lane strict-only [--unit UNIT] [--source-only]  # promote a unit
    python3 tools/kickoff.py --park-strict UNIT "blocker; next: idea"  # park it for every checkout now

Recommendation: the plan's next item (`tools/plan.py`, config/plan.toml, docs/strategy.md):
the first free item in `plan.active_items()` order, which ranks items with a quick function
(under QUICK_SIZE) first in any stage, then the parked-retry lane, then the remaining large
work, current stage first. A missing sweep is rerun first; a stale one (a commit
touched src/, include/ or the sweep tools since it ran) is rerun on the item's units; the lane
table prints the `--all` rerun that covers every stale target (`rerun_commands`). The lane
figures (near misses, drafts, units, workflow blockers) are printed as off-plan context, with
the lane the pre-plan rule would pick.

`--start` never builds: it refuses when the checkout is behind origin/main (`--allow-behind`),
when HEAD carries commits another local branch holds (a child cut from its parent's branch
instead of origin/main; `--allow-stacked`) or when build outputs are missing or the report is stale. It prints
ownership conflicts, saves the queue and baseline through `sprint_finish.record_baseline` and opens a
`sprint_bench` run with lane, unit, item and model (`--model`, else `$LSW1_MODEL`; a manual
start without one is refused, the hillclimb dispatcher's `--unattended --start` is not).
`--start --item ID` also claims the item (`plan.claim`); it
refuses a blocked, closed or unlisted item (`plan.active_items`), and `--start UNIT` and `--start-lane` refuse
outright, unless `--off-plan "REASON"` is given, which is then recorded in the bench run and the
saved queue. An item another checkout claims needs `--force` as well. The near-miss lane's queue
is the plan target set's near misses, then the rest of the current stage's (`--all`: global).
Rerunning `--start` for the same lane, unit and item only adds new queue names; `--restart`
replaces another lane's baseline. `sprint_finish.py` closes the bench run.

`--start-lane strict-only` needs no `--off-plan` (AGENTS.md runs it before plan items). It takes
the unit with the most strict-only bytes that no live claim holds and the parked table in
docs/strict_only_promotion.md does not list (`--unit` names one; `--source-only` skips units
whose `.rodata` start is wrong, because a split change holds an unattended PR for review),
claims it as `strict-only-UNIT` so a parallel run takes another, saves the objdiff report to
`work/report-before-LEAF.json` and prints the playbook commands for it. The parked set is this
checkout's table, origin/main's, and the park records `--park-strict UNIT REASON` writes to
`<git common dir>/lsw1-strict-parks/` along with the table row: a park holds for every local
checkout at once, not only after its docs PR merges, and its record is dropped when origin/main
lists the unit (or after PARK_HOURS, or when its worktree is gone).
"""
from __future__ import annotations

import argparse
import json
import os
import re
import shlex
import subprocess
import sys
import time

ENTRY_TIME = time.time()
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import next_target as nt  # noqa: E402
import plan  # noqa: E402
import pr_ownership  # noqa: E402
import retail_report  # noqa: E402
import sprint_bench as sb  # noqa: E402
import sprint_finish as sf  # noqa: E402
import sprint_metrics as metrics  # noqa: E402


import contextlib  # noqa: E402


@contextlib.contextmanager
def bench_source(label: str):
    """Tag in-process score_fn attempts so bench logs keep kickoff probes apart from hand edits."""
    previous = os.environ.get("LSW1_BENCH_SOURCE")
    os.environ["LSW1_BENCH_SOURCE"] = previous or label
    try:
        yield
    finally:
        if previous is None:
            os.environ.pop("LSW1_BENCH_SOURCE", None)
        else:
            os.environ["LSW1_BENCH_SOURCE"] = previous

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / "build" / "GL5E4F"
BLOCKERS = ROOT / "docs" / "sweep_blockers.md"
# Inputs whose change can move a sweep verdict.
SWEEP_INPUTS = ("src", "include", ":(glob)tools/sweep*.py", "tools/sweep_repairs", "tools/patches")
BANDS = ((0.9, ">=90"), (0.8, "80-90"), (0.5, "50-80"), (0.0, "<50"))
NEAR, DRAFT = 0.9, 0.8
QUEUE_LIMIT = 40
LANES = ("sweep", "near-misses", "unit")


def git(*args: str) -> str:
    out = subprocess.run(["git", *args], cwd=ROOT, capture_output=True, text=True)
    return out.stdout.strip() if out.returncode == 0 else ""


def default_sweep_dir() -> Path:
    return Path(os.environ.get("LSW1_SWEEP_DIR") or ROOT / "work" / "sweep")


# --- checkout -------------------------------------------------------------------------------

def build_state() -> dict:
    """What scoring needs: generated target assembly (sweep, score_fn) and the report and DOL
    (sprint_finish baseline)."""
    asm = BUILD / "asm"
    outputs = {"asm": asm.is_dir() and any(asm.rglob("*.s")), "report": (ROOT / retail_report.TARGET).is_file(),
               "dol": (BUILD / "main.dol").is_file()}
    missing = [name for name, exists in outputs.items() if not exists]
    report_problem = retail_report.problem(ROOT)
    problem = f"missing {', '.join(missing)}" if missing else report_problem
    return {"missing": missing, "problem": problem, "report_problem": report_problem}


def report_figures(measures: dict | None = None) -> dict | None:
    if measures is not None:
        return {
            "matched_functions": int(measures.get("matched_functions") or 0),
            "total_functions": int(measures.get("total_functions") or 0),
            "matched_code": int(float(measures.get("matched_code") or 0)),
            "total_code": int(measures.get("total_code") or 0),
        }
    try:
        import progress
        return progress.read_report(BUILD / "report.json")
    except Exception:  # an unreadable report reads as absent
        return None


def checkout_state(load_report: bool = True) -> dict:
    counts = git("rev-list", "--left-right", "--count", "origin/main...HEAD").split()
    behind, ahead = (int(counts[0]), int(counts[1])) if len(counts) == 2 else (None, None)
    fetch_head = Path(git("rev-parse", "--path-format=absolute", "--git-common-dir") or ROOT / ".git") / "FETCH_HEAD"
    build = build_state()
    branch = pr_ownership.current_branch(ROOT) or "detached"
    return {"branch": branch, "head": git("rev-parse", "--short", "HEAD"),
            "behind": behind, "ahead": ahead,
            "fetched_hours": (time.time() - fetch_head.stat().st_mtime) / 3600 if fetch_head.exists() else None,
            "build": build,
            "report": (None if build["report_problem"] or not load_report else report_figures())}


# --- sweep ----------------------------------------------------------------------------------

def load_sweep(directory: Path) -> tuple[list[dict] | None, dict | None, float | None]:
    """(results rows, meta.json sidecar, results.json mtime); None for whatever is absent."""
    results, meta = directory / "results.json", directory / "meta.json"
    rows = mtime = info = None
    try:
        rows = json.loads(results.read_text())
        mtime = results.stat().st_mtime
    except (OSError, ValueError):
        pass
    try:
        info = json.loads(meta.read_text())
    except (OSError, ValueError):
        pass
    return rows, info, mtime


def changed_commits(*rev_args: str) -> list[tuple[str, set[str]]] | None:
    """(hash, paths it changed under the sweep inputs) per matching commit, newest first
    (None on error)."""
    out = subprocess.run(["git", "log", "--format=%x00%H", "--name-only", *rev_args, "--", *SWEEP_INPUTS],
                         cwd=ROOT, capture_output=True, text=True)
    if out.returncode:
        return None
    commits = []
    for chunk in out.stdout.split("\0")[1:]:
        lines = [l for l in chunk.splitlines() if l.strip()]
        commits.append((lines[0], set(lines[1:])))
    return commits


def unit_of_source(path: str) -> str | None:
    """The unit a src/ C file holds (`src/<unit>.c`), or None for any other input."""
    for ext in (".c", ".cpp"):
        if path.startswith("src/") and path.endswith(ext):
            return path[len("src/"):-len(ext)]
    return None


def _refreshed(commit: str, paths: set[str], units: dict[str, str]) -> bool:
    """True when every path is a unit source an `--all --unit` sweep rescored after COMMIT."""
    for path in paths:
        unit = unit_of_source(path)
        heads = [head for prefix, head in units.items() if unit and unit.startswith(prefix)]
        if not any(subprocess.run(["git", "merge-base", "--is-ancestor", commit, head], cwd=ROOT,
                                  capture_output=True).returncode == 0 for head in heads):
            return False
    return True


def stale_commits(meta: dict | None, mtime: float | None, applied_sources: set[str] = frozenset()
                  ) -> tuple[list[set[str]] | None, str]:
    """Paths of each commit on HEAD touching the sweep inputs since the swept commit
    (meta.json), else since results.json was written. A commit that changed only sources
    the sweep applied matches to is its own output landing and does not count, nor does
    one whose sources an `--all --unit` sweep rescored since (meta `units`).
    (None, reason) when neither is known."""
    head = (meta or {}).get("head")
    if head and git("cat-file", "-t", head) == "commit":
        commits, basis = changed_commits(f"{head}..HEAD"), f"since {head[:8]}"
    elif mtime is not None:
        # "@N +0000" is always an epoch. A bare "@N" under nine digits is approxidate text: "@1" is
        # "the 1st of this month at this time of day", which is now on the 1st.
        commits, basis = changed_commits(f"--since=@{int(mtime)} +0000", "HEAD"), "since results.json was written"
    else:
        return None, "no sweep"
    if commits is None:
        return None, basis
    units = (meta or {}).get("units") or {}
    return [paths for commit, paths in commits
            if not paths <= applied_sources and not (units and _refreshed(commit, paths, units))], basis


def commits_since(meta: dict | None, mtime: float | None, applied_sources: set[str] = frozenset()
                  ) -> tuple[int | None, str]:
    """How many commits `stale_commits` counts, with its basis."""
    commits, basis = stale_commits(meta, mtime, applied_sources)
    return (None if commits is None else len(commits)), basis


def sweep_status(rows, meta, mtime, now: float | None = None) -> dict:
    """missing / stale / fresh, with the reason and, when stale, the paths that made it so
    (`paths`; None when the whole sweep must rerun)."""
    if rows is None:
        return {"state": "missing", "why": "no results.json"}
    age = ((now or time.time()) - mtime) / 3600 if mtime else None
    if any(r.get("verdict") == "NO-ASM" for r in rows):
        return {"state": "stale", "why": "NO-ASM rows (swept without a build)", "age_hours": age, "paths": None}
    if (meta or {}).get("scope") == "plan":
        return {"state": "stale", "why": "the last full sweep covered only the plan item", "age_hours": age,
                "paths": None}
    applied = {r["source"] for r in rows if r.get("applied") and r.get("source")}
    commits, basis = stale_commits(meta, mtime, applied)
    if commits is None:
        return {"state": "stale", "why": "swept commit unknown", "age_hours": age, "paths": None}
    if commits:
        return {"state": "stale", "why": f"{len(commits)} commit(s) to sweep inputs {basis}", "age_hours": age,
                "paths": set().union(*commits)}
    return {"state": "fresh", "why": f"no commits to sweep inputs {basis}", "age_hours": age}


def rerun_commands(sweep: dict) -> list[str]:
    """The sweep that covers every stale target: `--all --unit U` for each unit whose source
    changed when only unit sources did, else the whole `--all` sweep (a header, sweep tool,
    repair or patch change can move any verdict). Nothing when the sweep is fresh."""
    if sweep["state"] == "fresh":
        return []
    paths = sweep.get("paths")
    units = {unit_of_source(p) for p in paths or ()}
    if sweep["state"] == "stale" and paths and None not in units:
        units = sorted(units)
        return [f"python3 tools/sweep.py --all --unit {u} --apply" for u in units]
    return ["python3 tools/sweep.py --all --apply"]


def closeness(row: dict) -> float:
    if row.get("closeness") is not None:
        return float(row["closeness"])
    return row["exact"] / row["target"] if row.get("target") else 0.0


def verdict_mix(rows: list[dict]) -> dict[str, int]:
    mix: dict[str, int] = {}
    for r in rows:
        mix[r.get("verdict", "?")] = mix.get(r.get("verdict", "?"), 0) + 1
    return dict(sorted(mix.items(), key=lambda kv: -kv[1]))


def bands(rows: list[dict]) -> list[tuple[str, int, int]]:
    """(band, functions, bytes) for MISMATCH rows by exact-instruction ratio."""
    out = {label: [0, 0] for _, label in BANDS}
    for r in rows:
        if r.get("verdict") != "MISMATCH":
            continue
        c = closeness(r)
        label = next(label for low, label in BANDS if c >= low)
        out[label][0] += 1
        out[label][1] += r.get("size", 0)
    return [(label, *out[label]) for _, label in BANDS]


def available(rows: list[dict], low: float, high: float, ready: set[str] | None,
              owned: set[str]) -> list[dict]:
    """MISMATCH rows in [low, high) that are still undone, unclaimed and in no owned unit,
    largest size x ratio first. READY None skips the done/claimed filter."""
    out = [r for r in rows if r.get("verdict") == "MISMATCH" and not r.get("applied")
           and low <= closeness(r) < high and r.get("unit") not in owned
           and (ready is None or r["name"] in ready)]
    return sorted(out, key=lambda r: -r.get("size", 0) * closeness(r))


def sweep_matched(rows: list[dict] | None, names) -> list[dict]:
    """Sweep rows among NAMES whose draft already strict-matches (verdict MATCH), in NAMES order.
    The report does not know them until the draft is applied and built, so plan targets still
    list them; they are a `sweep.py --apply`, not hand work (gap 23)."""
    by = {r["name"]: r for r in rows or [] if r.get("verdict") == "MATCH"}
    return [by[n] for n in dict.fromkeys(names) if n in by]


def sweep_apply_line(matched: list[dict]) -> str:
    units = sorted({r["unit"] for r in matched})
    names = " ".join(r["name"] for r in matched[:8]) + (" ..." if len(matched) > 8 else "")
    cmd = " && ".join([f"python3 tools/sweep.py --unit {u} --apply" for u in units] + ["bash build.sh"])
    return (f"  sweep already strict-matches {len(matched)} of them ({names}); apply, don't hand-match: {cmd}")


def top_units(rows: list[dict], n: int = 3) -> list[tuple[str, int]]:
    by: dict[str, int] = {}
    for r in rows:
        by[r["unit"]] = by.get(r["unit"], 0) + r.get("size", 0)
    return sorted(by.items(), key=lambda kv: -kv[1])[:n]


# --- workflow blockers ----------------------------------------------------------------------

def _cells(line: str) -> list[str]:
    return [c.strip() for c in line.strip().strip("|").split("|")]


def _int(text: str) -> int | None:
    m = re.search(r"\d[\d,]*", text.replace("_", ""))
    return int(m.group().replace(",", "")) if m else None


def read_blockers(path: Path, n: int = 3) -> list[dict] | None:
    """Top rows of the "Ranked by bytes" table in docs/sweep_blockers.md, or None when the
    file or table is absent. Each row: its cells and, when a column header names 80%, its
    bytes at >=80% exact."""
    try:
        lines = path.read_text().splitlines()
    except OSError:
        return None
    start = next((i for i, l in enumerate(lines) if re.search(r"ranked by bytes", l, re.I)), None)
    if start is None:
        return None
    table = []
    for line in lines[start + 1:]:
        if line.lstrip().startswith("|"):
            table.append(line)
        elif table or line.startswith("#"):
            break
    if len(table) < 3:
        return None
    header = _cells(table[0])
    col80 = next((i for i, h in enumerate(header) if "80" in h), None)
    cols = {h.lower(): i for i, h in enumerate(header)}
    out = []
    for line in table[2:2 + n]:
        cells = _cells(line)

        def cell(i):
            return _int(cells[i]) if i is not None and i < len(cells) else None
        out.append({"cells": cells, "header": header, "name": cells[0].strip("`") if cells else "?",
                    "functions": cell(cols.get("functions")), "bytes": cell(cols.get("bytes")),
                    "bytes80": cell(col80)})
    return out


# --- measured yield -------------------------------------------------------------------------

def lane_of(rec: dict) -> str | None:
    """A record's lane; records from before the field were unit sprints when they name a unit."""
    return rec.get("lane") or ("unit" if rec.get("unit") else None)


def yield_bytes(rec: dict) -> int | None:
    """Bytes a run newly matched: `yield_bytes` (new strict matches plus functions the report
    newly counts, so a promotion is not 0), else `new_verified_bytes` for older records."""
    return rec["yield_bytes"] if rec.get("yield_bytes") is not None else rec.get("new_verified_bytes")


def lane_rates(records: list[dict]) -> dict[str, float]:
    """Newly matched bytes per active hour (yield_bytes); legacy validation counts are not yield."""
    tot: dict[str, list[float]] = {}
    for rec in records:
        lane, active, got = lane_of(rec), rec.get("active_seconds"), yield_bytes(rec)
        if lane and active and got is not None:
            t = tot.setdefault(lane, [0.0, 0.0])
            t[0] += got
            t[1] += active
    return {lane: b * 3600 / s for lane, (b, s) in tot.items() if s}


def yield_lines(records: list[dict], n: int = 3) -> list[str]:
    if not records:
        return ["no measurement (no finished bench runs in ~/.cache/lsw1/bench)"]
    out = []
    for rec in records[-n:]:
        when = time.strftime("%Y-%m-%d", time.localtime(rec["started_at"])) if rec.get("started_at") else "?"
        active = rec.get("active_seconds")
        head = (f"{when} {lane_of(rec) or 'lane?'} {rec.get('unit') or '-'} {rec.get('model') or 'model?'}: "
                f"{rec.get('verified') or 0} verified")
        if not active:
            out.append(head + " (no active time recorded)")
            continue
        hours = active / 3600
        got = yield_bytes(rec)
        if got is not None:
            line = (f"{head}; {rec['new_verified']} new in {hours:.1f} active h, "
                    f"{got:,} B = {got / hours:,.0f} B/h")
            if rec.get("counted_bytes"):
                line += f" (counted {rec['counted_bytes']:,} B)"
        else:
            line = head + "; new matches unknown (legacy verification count is not yield)"
        if rec.get("code_bytes_delta") is not None:
            line += f"; report delta {rec['code_bytes_delta']:,} B (may include main drift)"
        out.append(line)
    return out


# --- recommendation -------------------------------------------------------------------------

def recommend(sweep: dict, near: dict, unit: dict | None, blocker: dict | None,
              rates: dict[str, float]) -> tuple[str, str, str | None]:
    """(lane, why, alternative or None) by the rule in the module docstring."""
    alt = None
    if (sweep["state"] != "missing" and blocker and blocker.get("bytes80") is not None
            and blocker["bytes80"] > near["bytes"]):
        alt = (f"workflow fix `{blocker.get('name') or blocker['cells'][0]}`: {blocker['bytes80']:,} B at >=80% exceeds the "
               f"near misses' {near['bytes']:,} B")
    if sweep["state"] != "fresh":
        return "sweep", f"sweep is {sweep['state']} ({sweep['why']}); rerunning collects the cheapest bytes", alt
    if near["functions"] and unit and "near-misses" in rates and "unit" in rates:
        lane = max(("near-misses", "unit"), key=lambda k: rates[k])
        return lane, (f"measured {rates[lane]:,.0f} verified B/active h vs "
                      f"{rates['unit' if lane == 'near-misses' else 'near-misses']:,.0f}"), alt
    if near["functions"]:
        return "near-misses", f"{near['functions']} unclaimed near misses, {near['bytes']:,} B", alt
    if unit:
        return "unit", f"no unclaimed near misses; top unit {unit['unit']} ({unit['wave_bytes']:,} B first wave)", alt
    if blocker:
        return "workflow", "no near misses or ready units", None
    return "none", "no near misses, ready units or ranked blockers", None


# --- report ---------------------------------------------------------------------------------

def _bench_records() -> list[dict]:
    if getattr(sb.compare, "__module__", "") == "sprint_bench":
        return plan.bench_records()
    return sb.compare()


def _cached_boundary_rows() -> list[dict]:
    """Cached rodata_promote.boundary_rows(), invalidated whenever splits.txt or main.dol changes."""
    splits = ROOT / "config" / "GL5E4F" / "splits.txt"
    dol = ROOT / "orig" / "GL5E4F" / "sys" / "main.dol"
    s_stamp, d_stamp = nt.file_stamp(splits), nt.file_stamp(dol)
    cpath = nt.cache_path("rodata-boundaries", f"{splits.resolve()}|{dol.resolve()}")
    if s_stamp and d_stamp:
        cached = nt.load_cache(cpath)
        if cached and cached.get("s") == s_stamp and cached.get("d") == d_stamp and isinstance(cached.get("rows"), list):
            return cached["rows"]
    import rodata_promote as rp
    rows = rp.boundary_rows()
    if s_stamp and d_stamp:
        nt.save_cache(cpath, {"v": nt._CACHE_VERSION, "s": s_stamp, "d": d_stamp, "rows": rows})
    return rows


@pr_ownership.snapshot()
def gather(sweep_dir: Path, remote: bool) -> dict:
    rows, meta, mtime = load_sweep(sweep_dir)
    checkout = checkout_state(load_report=False)
    report_problem = checkout["build"]["report_problem"]
    records = _bench_records()
    plan_state, plan_error, bundle = None, None, None
    if report_problem:
        plan_error = "run tools/build-quiet, then rerun kickoff"
    else:
        try:
            if (getattr(plan_status, "__module__", "") == __name__
                    and getattr(plan.status, "__module__", "") == "plan"
                    and getattr(plan.load_report, "__module__", "") == "plan"
                    and getattr(plan.load_plan, "__module__", "") == "plan"
                    and getattr(plan.strict_only, "__module__", "") == "plan"):
                bundle = plan.evaluated_bundle(check_report=False)
                checkout["report"] = report_figures(bundle["measures"])
                ps = bundle["state"]
                cl = plan.claims(ps, remote=remote)
                ps["claims"] = cl
                ps["next"] = plan.next_item(ps, cl)
                ps["mine"] = plan.mine(cl)
                if ps["current"] and not plan.active_items(ps, cl):
                    ps["warnings"].append("no open item is free (what is left is claimed, parked or blocked)")
                ps["yield"] = plan.stage_yield(ps, records)
                plan_state = ps
            else:
                checkout["report"] = report_figures()
                plan_state = plan_status(remote)
        except plan.PlanError as exc:
            plan_error = str(exc)
    try:
        if getattr(nt.collect, "__module__", "") == "next_target":
            ready_rows, _ = nt.collect(max_size=0x100000,
                                       matched=bundle["matched"] if bundle else None,
                                       include_opensaga=False)
        else:
            ready_rows, _ = nt.collect(max_size=0x100000)
    except nt.TargetError as exc:
        ready_rows, ready_error = None, str(exc)
    else:
        ready_error = None
    ready = {r["name"] for r in ready_rows} if ready_rows is not None else None
    owned = nt.owned_units(ready_rows, remote=remote) if ready_rows else set()
    units = []
    if ready_rows is not None:
        small = [r for r in ready_rows if r["size"] <= 0x200]
        ranked, _ = nt.rank_units(small, owned, 3)
        units = [{"unit": u, "ready": len(rs), "left": rs[0]["unit_left"],
                  "wave_bytes": sum(r["size"] for r in rs[:nt.WAVE_SIZE])} for u, rs in ranked]
    if report_problem:
        so_state = None
    elif getattr(strict_only_state, "__module__", "") == __name__:
        so_state = strict_only_state(plan_state=plan_state,
                                     strict=bundle["strict"] if bundle else None,
                                     fn_meta=bundle["fn_meta"] if bundle else None)
    else:
        so_state = strict_only_state()
    return {"plan": plan_state, "plan_error": plan_error,
            "checkout": checkout, "sweep_dir": sweep_dir, "rows": rows,
            "sweep": sweep_status(rows, meta, mtime), "meta": meta, "ready": ready,
            "ready_error": ready_error, "owned": owned, "units": units,
            "blockers": read_blockers(BLOCKERS), "records": records, "worktrees": worktree_summary(),
            "strict_only": so_state}


def _strict_units_from_meta(strict: set[str], fn_meta: dict[str, list]) -> list[dict]:
    """Group strict-only functions by unit (largest total bytes first), matching rodata_layout.group."""
    by: dict[str, dict] = {}
    for name in sorted(strict):
        meta = fn_meta.get(name)
        if not meta:
            continue
        unit, size = meta[0], int(meta[1])
        u = by.setdefault(unit, {"unit": unit, "functions": [], "bytes": 0})
        u["functions"].append(name)
        u["bytes"] += size
    return sorted(by.values(), key=lambda u: (-u["bytes"], u["unit"]))


def strict_only_state(plan_state: dict | None = None, strict: set[str] | None = None,
                      fn_meta: dict[str, list] | None = None) -> dict | None:
    """Free strict-only bytes waiting on `.rodata` layout, filtering out parked and claimed units.

    Returns None when the build report is missing, tools fail, or no free strict-only unit exists.
    """
    try:
        if strict is not None and fn_meta is not None:
            units = _strict_units_from_meta(strict, fn_meta)
        else:
            import rodata_layout as rl
            if not rl.REPORT.is_file():
                return None
            units = rl.group(rl.gap_rows())
        if not units:
            return None
        leads = {r["unit"] for r in _cached_boundary_rows()}
        parked = all_parked()
    except Exception:  # noqa: BLE001 - a lane hint, never a kickoff failure
        return None
    claimed = {k for k, c in ((plan_state or {}).get("claims", {}).get("items", {})).items()
               if not c.get("mine")}
    free, parked_n, claimed_n = [], 0, 0
    for u in units:
        if u["unit"] in parked:
            parked_n += 1
        elif strict_key(u["unit"]) in claimed:
            claimed_n += 1
        else:
            free.append(u)
    if not free:
        return None
    free_source = [u for u in free if u["unit"] not in leads]
    return {
        "bytes": sum(u["bytes"] for u in free),
        "functions": sum(len(u["functions"]) for u in free),
        "units": [(u["unit"], u["bytes"], u["unit"] in leads) for u in free[:3]],
        "source_only_free": len(free_source),
        "source_only_bytes": sum(u["bytes"] for u in free_source),
        "source_only_functions": sum(len(u["functions"]) for u in free_source),
        "source_only_units": [(u["unit"], u["bytes"]) for u in free_source[:3]],
        "parked_count": parked_n,
        "claimed_count": claimed_n,
        "boundary_count": len(free) - len(free_source),
    }


STRICT_REL = "docs/strict_only_promotion.md"
STRICT_DOC = ROOT / STRICT_REL
STRICT_PREFIX = "strict-only-"


def strict_parked(text: str | None = None) -> dict[str, str]:
    """{unit: reason} from the "Parked units" table of the strict-only playbook."""
    if text is None:
        text = STRICT_DOC.read_text() if STRICT_DOC.is_file() else ""
    out, on = {}, False
    for line in text.splitlines():
        if line.startswith("## "):
            on = line.strip() == "## Parked units"
        elif on and line.startswith("|"):
            cells = _cells(line)
            if len(cells) >= 2 and cells[0].startswith("`"):
                out[cells[0].strip("`")] = cells[1]
    return out


PARKS = "lsw1-strict-parks"
PARK_HOURS = 72.0  # a park whose docs PR never reached origin/main stops holding after this


def parks_dir(root: Path | None = None) -> Path:
    """Park records live beside the plan claims, in the git common dir every worktree shares."""
    return plan.claims_dir(root).parent / PARKS


def park_doc(text: str, unit: str, reason: str) -> str:
    """TEXT with UNIT's row in the Parked units table set to REASON (replaced or appended)."""
    lines, out, on, done = text.splitlines(), [], False, False
    row = f"| `{unit}` | {reason} |"
    for i, line in enumerate(lines):
        if line.startswith("## "):
            if on and not done:
                while out and not out[-1].strip():
                    out.pop()
                out += [row, ""]
                done = True
            on = line.strip() == "## Parked units"
        elif on and line.startswith("|") and _cells(line)[0] == f"`{unit}`":
            out.append(row)
            done = True
            continue
        out.append(line)
    if not done:
        if not on:
            raise ValueError("no ## Parked units table")
        while out and not out[-1].strip():
            out.pop()
        out.append(row)
    return "\n".join(out) + "\n"


def park_strict(unit: str, reason: str, root: Path | None = None, now: float | None = None) -> Path:
    """Park UNIT now: its row goes into this checkout's playbook table (commit it for the docs
    PR) and a record goes into the shared parks dir, so every local kickoff skips the unit
    before that PR merges. Returns the record path."""
    root = (root or ROOT).resolve()
    doc = root / STRICT_REL
    doc.write_text(park_doc(doc.read_text(), unit, reason))
    path = parks_dir(root) / f"{strict_key(unit)}.json"
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps({"unit": unit, "reason": reason, "worktree": str(root),
                                "branch": plan.current_branch(root),
                                "time": round(now or time.time())}, indent=2) + "\n")
    return path


def pending_parks(main_parked: dict[str, str], root: Path | None = None,
                  now: float | None = None) -> dict[str, str]:
    """{unit: reason} of park records not yet on origin/main. A record whose unit MAIN_PARKED
    already lists is done and removed; one older than PARK_HOURS or whose worktree is gone
    no longer holds (its docs PR never landed) and is removed too."""
    d, out, now = parks_dir(root), {}, now or time.time()
    for path in sorted(d.glob("*.json")) if d.is_dir() else []:
        try:
            rec = json.loads(path.read_text())
            unit = rec["unit"]
        except (OSError, ValueError, KeyError):
            continue
        tree = rec.get("worktree")
        if (unit in main_parked or (now - rec.get("time", 0)) / 3600 > PARK_HOURS
                or not tree or not Path(tree).exists()):
            path.unlink(missing_ok=True)
            continue
        out[unit] = rec.get("reason", "")
    return out


def all_parked(root: Path | None = None) -> dict[str, str]:
    """Parked units: this checkout's table, origin/main's (a checkout behind main misses parks
    merged since it branched) and pending park records (parks whose docs PR has not merged)."""
    main = strict_parked(git("show", f"origin/main:{STRICT_REL}"))
    return {**pending_parks(main, root), **main, **strict_parked()}


def strict_key(unit: str) -> str:
    return STRICT_PREFIX + unit.replace("/", "-")


def strict_choose(units: list[dict], leads: dict[str, dict], parked: dict[str, str],
                  claimed: set[str], want: str | None = None, source_only: bool = False,
                  force: bool = False) -> tuple[dict | None, str | None]:
    """(unit row with its boundary lead, or None; why nothing was chosen). UNITS come from
    rodata_layout.group(), largest first."""
    if want:
        row = next((u for u in units if u["unit"] == want), None)
        if row is None:
            return None, f"{want} has no strict-only functions"
        if strict_key(want) in claimed and not force:
            return None, f"{want} is claimed by another checkout (--force to take it)"
        return dict(row, lead=leads.get(want)), None
    skipped = []
    for u in units:
        why = ("parked" if u["unit"] in parked else "claimed" if strict_key(u["unit"]) in claimed
               else "wrong TU start" if source_only and u["unit"] in leads else None)
        if why is None:
            return dict(u, lead=leads.get(u["unit"])), None
        skipped.append(why)
    counts = ", ".join(f"{skipped.count(w)} {w}" for w in dict.fromkeys(skipped))
    return None, f"no free strict-only unit ({counts or 'none left'})"


def strict_pick(args) -> dict | None:
    """Choose and describe the unit for --start-lane strict-only; None after printing why not."""
    import rodata_layout as rl
    units = rl.group(rl.gap_rows())
    leads = {r["unit"]: r for r in _cached_boundary_rows()}
    records = plan.read_records(ROOT, None if args.no_remote else pr_ownership.open_pr_heads(ROOT))
    me = str(ROOT.resolve())
    claimed = {r["item"] for r in records if not r.get("stale") and r.get("worktree") != me}
    row, why = strict_choose(units, leads, all_parked(), claimed, args.unit, args.source_only, args.force)
    if row is None:
        print(f"strict-only lane: {why}; start the plan's next item instead "
              "(python3 tools/kickoff.py)", file=sys.stderr)
        return None
    leaf = row["unit"].rsplit("/", 1)[-1]
    before = ROOT / "work" / f"report-before-{leaf}.json"
    before.parent.mkdir(exist_ok=True)
    if not before.exists() or args.restart:
        before.write_bytes(rl.REPORT.read_bytes())
    lead = row["lead"]
    print(f"strict-only: {row['unit']} ({len(row['functions'])} functions, {row['bytes']:,} B)"
          + (f"; {lead['kind']}" if lead else "")
          + (f", proposed .rodata start 0x{lead['proposed_start']:08X}" if lead and lead.get("proposed_start") else ""))
    return dict(row, key=strict_key(row["unit"]), before=before)


def strict_steps(strict: dict) -> list[str]:
    unit, before = strict["unit"], strict["before"].relative_to(ROOT)
    lines = []
    if strict.get("lead"):
        lines.append("  python3 tools/rodata_promote.py boundaries | grep -A3 " + unit
                     + "    # the boundary fix comes first; its PR waits for review")
    lines += [f"  python3 tools/rodata_promote.py order {unit} --write    # --inline FN... for deferred functions",
              f"  python3 tools/rodata_layout.py diff {unit}    # iterate until the functions sit at retail offsets",
              f"  bash build.sh && python3 tools/rodata_promote.py gate {unit} --base {before} --markdown",
              f"  playbook: docs/strict_only_promotion.md; a unit that will not gate: python3 tools/kickoff.py --park-strict {unit} 'blocker; next: idea'",
              f"  python3 tools/sprint_finish.py FN... --unit {unit} --merge    # FN...: the gate's newly counted names"]
    return lines


def plan_status(remote: bool) -> dict:
    """plan.status() (a seam for tests)."""
    return plan.status(remote=remote)


def sweep_commands(sweep: dict, units: list[str]) -> list[str]:
    """The sweep the plan item needs first: the whole tree when there is none, the item's units
    when it is stale, nothing when it is fresh."""
    if sweep["state"] == "missing":
        return ["python3 tools/sweep.py --all --apply"]
    if sweep["state"] == "stale":
        return [f"python3 tools/sweep.py --unit {u} --apply" for u in units] or ["python3 tools/sweep.py --all --apply"]
    return []


def plan_lines(state: dict) -> list[str]:
    """The plan section: current stage, next item, its sweep precondition and the start command."""
    ps = state.get("plan")
    if ps is None:
        return [f"Plan:     unavailable ({state.get('plan_error')})"]
    nxt = ps["next"]
    lines = [f"Plan:     revision {ps['revision']}, current stage {ps['current'] or 'none'}"]
    if ps.get("mine"):
        lines.append(f"          this checkout claims item {ps['mine']}")
    stale = ps["claims"]["stale"]
    if len(stale) <= 2:
        for rec in stale:
            lines.append(f"          stale claim ignored: {rec['item']} ({rec['stale']})")
    else:
        lines.append(f"          stale claims ignored ({len(stale)}): " + ", ".join(r["item"] for r in stale))
    lines += ["          " + l for l in plan.warning_lines(ps)]
    if not nxt:
        return lines + ["\nRecommendation: no recommendable plan item; revise config/plan.toml (docs/strategy.md#revising-the-plan)."]
    item = nxt["item"]
    lines.append(f"\nRecommendation: {plan.describe_next(ps)}")
    # Farm matches are already strict matches; porting them needs no sweep first.
    pre = [] if item.get("farm") or item.get("data") else sweep_commands(state["sweep"], item["units"])
    if pre:
        lines.append(f"  first, the sweep is {state['sweep']['state']} ({state['sweep']['why']}): " + " && ".join(pre))
    if not nxt.get("mine"):
        model = os.environ.get("LSW1_MODEL") or "MODEL"
        lines.append(f"  python3 tools/kickoff.py --start --item {item['id']} --model {model}")
    matched = sweep_matched(state.get("rows"), item.get("functions", []))
    if matched:
        lines.append(sweep_apply_line(matched))
    if item.get("farm"):
        lines += farm_port_lines(item.get("functions", []))
    if item.get("data") and item.get("note"):
        lines.append("  " + item["note"])
    return lines


def farm_port_lines(names: list[str]) -> list[str]:
    """How to port permuter farm matches: review the score-0 output, port it, verify strictly."""
    farm = plan.shared_work.farm_dir()
    head = names[0] if names else "NAME"
    return [f"  python3 tools/permute_review.py {head} --root {farm}    # score-0 output and where it goes (may be absent from source); port it by hand",
            f"  python3 tools/verify_fn.py {head} --build --strict-symbols",
            f"  python3 tools/sprint_finish.py --unit src/UNIT.c --matched-from-diff --merge    # drops matched [[parked]] rows; don't edit them by hand"]


WORKTREE_CACHE_TTL = 30.0  # seconds: guards untracked files that do not touch .git/index


def _worktree_stamp(common: Path, porcelain: str) -> list:
    """Fast invalidation stamp for worktree_summary(): worktree list + refs + HEAD/index mtimes."""
    stamps: list = [porcelain]
    for rel in ("packed-refs", "HEAD", "index", "refs/heads"):
        stamps.append(nt.file_stamp(common / rel))
    wt_dir = common / "worktrees"
    if wt_dir.is_dir():
        try:
            with os.scandir(wt_dir) as it:
                for entry in sorted(it, key=lambda e: e.name):
                    if entry.is_dir(follow_symlinks=False):
                        p = Path(entry.path)
                        stamps.append([entry.name, nt.file_stamp(p / "HEAD"), nt.file_stamp(p / "index")])
        except OSError:
            pass
    return stamps


def worktree_summary() -> str | None:
    """One line from worktree_cleanup's read-only audit, or None when it fails.

    Cached briefly by git worktree/ref/index stamps so repeated kickoff runs take ~2 ms.
    """
    try:
        common_str = git("rev-parse", "--path-format=absolute", "--git-common-dir")
        if not common_str:
            return None
        common = Path(common_str)
        main_checkout = common.parent
        porcelain = subprocess.run(["git", "worktree", "list", "--porcelain"], cwd=main_checkout,
                                   capture_output=True, text=True, check=True).stdout
        stamp = _worktree_stamp(common, porcelain)
        cpath = nt.cache_path("worktree-summary", str(common.resolve()))
        now = time.time()
        cached = nt.load_cache(cpath)
        if (cached and cached.get("stamp") == stamp
                and now - float(cached.get("time") or 0) <= WORKTREE_CACHE_TTL
                and isinstance(cached.get("summary"), str)):
            return cached["summary"]
        import worktree_cleanup as wc
        trees = wc.worktrees(main_checkout)
        lines = wc.audit(trees, main_checkout, ROOT.resolve(), main_checkout / "work" / "archive" / "worktrees")
    except Exception:
        return None
    items = [l[2:] for l in lines if l.startswith("- ")]
    kinds: dict[str, int] = {}
    for item in items:
        kind = item.split(":", 1)[0]
        kinds[kind] = kinds.get(kind, 0) + 1
    parked = 0
    for l in lines:
        cells = _cells(l) if l.startswith("| ") and not l.startswith("| worktree") else []
        if len(cells) >= 7 and cells[6].isdigit():
            parked += int(cells[6])
    detail = ", ".join(f"{v} {k}" for k, v in kinds.items()) or "none need attention"
    summary = f"{len(trees)} worktrees: {detail}; {parked} parked notes"
    nt.save_cache(cpath, {"v": nt._CACHE_VERSION, "stamp": stamp, "time": now, "summary": summary})
    return summary


def lane_table(state: dict) -> tuple[list[str], dict, dict | None, dict | None]:
    rows, ready, owned = state["rows"] or [], state["ready"], state["owned"]
    sweep = state["sweep"]
    near = available(rows, NEAR, 1.01, ready, owned)
    drafts = available(rows, DRAFT, NEAR, ready, owned)
    near_lane = {"functions": len(near), "bytes": sum(r["size"] for r in near)}
    lines = []
    age = f", {sweep['age_hours']:.0f} h old" if sweep.get("age_hours") is not None else ""
    word = "fresh" if sweep["state"] == "fresh" else f"{sweep['state']}: rerun"
    lines.append(f"  sweep        {word} ({sweep['why']}{age})  ->  "
                 + (" && ".join(rerun_commands(sweep)) or "python3 tools/sweep.py --all --apply"))

    def units_of(rs):
        return ", ".join(f"{u} {b:,}" for u, b in top_units(rs)) or "-"
    filt = "" if ready is not None else " (unfiltered: ready list unavailable)"
    if state["rows"] is None:
        filt = " (no sweep yet)"
    so = state.get("strict_only")
    if so:
        so_free = so.get("source_only_free")
        if so_free is None:
            top = ", ".join(f"{u} {b:,}" + (" (wrong TU start)" if lead else "") for u, b, lead in so["units"])
            lines.append(f"  strict-only  {so['functions']} fn, {so['bytes']:,} B verified but not counted; top {top}"
                         f"  ->  docs/strict_only_promotion.md (python3 tools/rodata_promote.py boundaries)")
        elif so_free > 0:
            top = ", ".join(f"{u} {b:,}" for u, b in so["source_only_units"])
            note = f" ({so['parked_count']} parked)" if so.get("parked_count") else ""
            lines.append(f"  strict-only  {so['source_only_functions']} fn, {so['source_only_bytes']:,} B free{note}; top {top}"
                         f"  ->  python3 tools/kickoff.py --start-lane strict-only --model MODEL")
        else:
            top = ", ".join(f"{u} {b:,}" for u, b, _ in so["units"])
            reasons = [f"{n} {lbl}" for n, lbl in (
                (so.get("parked_count", 0), "parked"),
                (so.get("claimed_count", 0), "claimed"),
                (so.get("boundary_count", 0), "wrong TU start"),
            ) if n]
            lines.append(f"  strict-only  none free for --source-only ({', '.join(reasons)}: {top}; needs split review)")
    lines.append(f"  near-misses  {len(near)} fn, {near_lane['bytes']:,} B at >=90%{filt}; top {units_of(near)}"
                 f"  ->  python3 tools/sweep_permute.py --apply, or python3 tools/kickoff.py --start-lane near-misses --off-plan REASON")
    hint = (f"python3 tools/score_fn.py {drafts[0]['name']} {drafts[0]['source']} "
            f"--body {state['sweep_dir'] / drafts[0]['name'] / 'sweep_draft.c'} --diff-json") if drafts else "-"
    lines.append(f"  drafts 80-90 {len(drafts)} fn, {sum(r['size'] for r in drafts):,} B; top {units_of(drafts)}"
                 f"  ->  {hint}")
    if state["units"]:
        for i, u in enumerate(state["units"], 1):
            lines.append(f"  unit #{i}      {u['unit']}: {u['ready']} ready, {u['left']} left, "
                         f"{u['wave_bytes']:,} B first wave  ->  python3 tools/kickoff.py --start {u['unit']} --off-plan REASON")
    else:
        lines.append(f"  unit         {state['ready_error'] or 'no ready units'}")
    blockers = state["blockers"]
    if blockers is None:
        lines.append("  workflow     no ranked blockers  ->  run python3 tools/sweep_report.py")
    for i, b in enumerate(blockers or [], 1):
        figures = [f"{b[k]:,} {unit_}" for k, unit_ in (("functions", "fn"), ("bytes", "B")) if b.get(k) is not None]
        if b.get("bytes80") is not None:
            figures.append(f"{b['bytes80']:,} B at >=80%")
        name = b.get("name") or b["cells"][0]
        lines.append(f"  workflow #{i}  {name}: {', '.join(figures) or ' · '.join(b['cells'][1:4])}"
                     f"  ->  python3 tools/sweep_report.py --class {name}")
    wt = state["worktrees"]
    lines.append(f"  worktrees    {wt or 'audit unavailable'}  ->  python3 tools/worktree_cleanup.py --audit")
    unit = state["units"][0] if state["units"] else None
    return lines, near_lane, unit, (blockers or [None])[0]


def print_report(state: dict) -> None:
    c = state["checkout"]
    rel = (f"{c['behind']} behind, {c['ahead']} ahead of origin/main" if c["behind"] is not None
           else "origin/main unknown")
    fetched = f" (fetched {c['fetched_hours']:.0f} h ago)" if c["fetched_hours"] is not None else ""
    b = c["build"]
    build = "incomplete" if b["problem"] else "ready"
    if b["missing"]:
        build += " (missing " + ", ".join(b["missing"]) + ")"
    print(f"Checkout: {c['branch']} @ {c['head']}, {rel}{fetched}; build {build}")
    rep = c["report"]
    if rep:
        print(f"Report:   {int(rep.get('matched_functions', 0)):,}/{int(rep.get('total_functions', 0)):,} functions, "
              f"{int(float(rep.get('matched_code', 0))):,}/{int(rep.get('total_code', 0)):,} code bytes "
              "(last build/GL5E4F/report.json)")
        print("          Unit promotion blockers: python3 tools/promotion_deps.py [--unit UNIT]")
    elif b["report_problem"]:
        print(f"Report:   unavailable ({b['report_problem']})")
    else:
        print("Report:   none (bash build.sh writes it)")
    rows = state["rows"]
    if rows is None:
        print(f"Sweep:    none at {state['sweep_dir']}")
    else:
        mix = ", ".join(f"{k} {v}" for k, v in verdict_mix(rows).items())
        print(f"Sweep:    {state['sweep']['state']}, {len(rows):,} rows ({mix})")
        print("          MISMATCH bands: " + "; ".join(f"{label} {n} fn/{size:,} B"
                                                      for label, n, size in bands(rows)))
    lines, near_lane, unit, blocker = lane_table(state)
    print("\nOff-plan lanes (context; starting one needs --off-plan REASON):")
    print("\n".join(lines))
    print("\nMeasured yield (new strict matches per active hour, sprint_bench):")
    print("\n".join("  " + l for l in yield_lines(state["records"])))
    lane, why, alt = recommend(state["sweep"], near_lane, unit, blocker, lane_rates(state["records"]))
    print(f"  off-plan lane rule would pick {lane}: {why}" + (f"; alternative {alt}" if alt else ""))
    if b["missing"] and not b["report_problem"]:
        print("\nRun tools/build-quiet, then rerun kickoff.")
    print()
    print("\n".join(plan_lines(state)))


# --- start ----------------------------------------------------------------------------------

def plan_ordered(rows: list[dict], scope: list[str] | None) -> list[dict]:
    """ROWS inside SCOPE (ordered plan target names), in scope order, or ROWS when SCOPE is None."""
    if scope is None:
        return rows
    rank = {n: i for i, n in reversed(list(enumerate(scope)))}
    return sorted((r for r in rows if r["name"] in rank), key=lambda r: rank[r["name"]])


def build_queue(lane: str, unit: str | None, names: list[str], rows: list[dict] | None,
                ready_rows: list[dict] | None, owned: set[str], scope: list[str] | None = None) -> list[str]:
    """Given names, else the lane's default queue (docs/sprint_workflow.md#kickoff). SCOPE (plan
    target names, ordered) restricts and orders the near-miss lane; the plan lane is SCOPE."""
    if lane == "plan":
        # Sweep matches stay queued (finish accounts for them once applied) but go last.
        swept = {r["name"] for r in sweep_matched(rows, scope or [])}
        return metrics.dedupe(names + [n for n in scope or [] if n not in swept]
                              + [n for n in scope or [] if n in swept])
    if names or lane == "sweep":
        return metrics.dedupe(names)
    ready = {r["name"] for r in ready_rows} if ready_rows is not None else None
    if lane == "near-misses":
        near = available(rows or [], NEAR, 1.01, ready, owned if scope is None else set())
        return [r["name"] for r in plan_ordered(near, scope)][:QUEUE_LIMIT]
    near = [r["name"] for r in available(rows or [], NEAR, 1.01, ready, set()) if r["unit"] == unit]
    fill = [r["name"] for r in ready_rows or [] if r["unit"] == unit and r["size"] <= 0x200
            and not r["claimed"]][:QUEUE_LIMIT]
    return metrics.dedupe(near + fill)


def audit_conflicts(unit: str | None, owned: set[str]) -> list[str]:
    out = []
    if unit and unit in owned:
        out.append(f"unit {unit} is owned by another active t3/sprint-* branch or PR")
    if unit:
        summary = worktree_summary()
        if summary:
            out.append(f"worktrees: {summary} (details: python3 tools/worktree_cleanup.py --audit)")
    return out


def plan_gate(lane: str, item_id: str | None, args, state: dict | None = None) -> tuple[str | None, dict | None]:
    """(error or None, plan state or None). A plan item must be the next one (or this checkout's)
    and not claimed elsewhere; everything else needs --off-plan REASON. The near-miss lane's plan
    scope comes from the state."""
    if state is None:
        try:
            state = plan_status(not args.no_remote)
        except plan.PlanError as exc:
            if args.off_plan and not item_id:
                return None, None
            return f"error: {exc}", None
    nxt = state["next"]
    hint = (f"the plan's next item is {nxt['item']['id']} (python3 tools/kickoff.py --start --item "
            f"{nxt['item']['id']})" if nxt else "the plan has no recommendable item (python3 tools/plan.py)")
    if lane == "strict-only":
        return None, None
    if not item_id:
        if not args.off_plan:
            what = f"--start-lane {lane}" if lane != "unit" else "--start UNIT"
            return (f"error: {what} is off plan; {hint}. Pass --off-plan \"REASON\" to proceed "
                    "(docs/strategy.md#rule)"), state
        return None, state
    item = plan.find_item(state, item_id)
    if item is None:
        return f"error: no item {item_id} in config/plan.toml", state
    if item["closed"]:
        return f"error: item {item_id} is closed", state
    if plan.taken(state["claims"], item_id) and not args.force:
        return (f"error: item {item_id} is claimed by {state['claims']['items'][item_id]['by']}; "
                f"{hint}, or pass --force"), state
    active = {i["id"] for i, _ in plan.active_items(state, state["claims"])}
    own = nxt and nxt.get("mine") and nxt["item"]["id"] == item_id
    forced = args.force and plan.taken(state["claims"], item_id)
    if item_id not in active and not own and not forced and not args.off_plan:
        why = (f"blocked ({item['blocked'].rstrip('.')})" if item["blocked"]
               else "not an active plan item")
        return f"error: item {item_id} is {why}; {hint}. Pass --off-plan \"REASON\" to proceed", state
    return None, state


def resolve_next(args, state: dict | None = None) -> tuple[str | None, str]:
    """(item id or None, why) for `--item next`: this checkout's open claim, else the plan's
    next item, else, when `budget_minutes` is at most plan.SHORT_BUDGET, the first of
    plan.short_items(): a short run skips the data item, the parked-retry lane and big functions."""
    if state is None:
        try:
            state = plan_status(not args.no_remote)
        except plan.PlanError as exc:
            return None, str(exc)
    nxt, minutes = state["next"], budget_minutes(args)
    if nxt and nxt.get("mine"):
        return nxt["item"]["id"], "this checkout's claim"
    if minutes is not None and minutes <= plan.SHORT_BUDGET:
        rows = plan.short_items(state, state["claims"])
        if not rows:
            return None, f"no plan item fits a {minutes:g}-minute run (python3 tools/plan.py)"
        item = rows[0][0]
        skipped = f"; the plan's next is {nxt['item']['id']}" if nxt and nxt["item"]["id"] != item["id"] else ""
        return item["id"], (f"fits a {minutes:g}-minute run: smallest function {item['min_size']} B"
                            f"{skipped}")
    if not nxt:
        return None, "the plan has no recommendable item (python3 tools/plan.py)"
    return nxt["item"]["id"], "the plan's next item"


HARD_SIZE = 0x180  # bytes: a function this big rarely matches in one 20-minute pass
DEFAULT_MATCHES_PER_MIN = 0.2  # bench fallback: about nine new matches in a 45-minute run


def matches_per_min(records: list[dict], model: str | None = None) -> float:
    """New strict matches per active minute. Prefer this model's finished runs when they
    cover at least 20 minutes; otherwise every finished run; otherwise the fallback."""

    def take(rows: list[dict]) -> tuple[float, float]:
        matched = active = 0.0
        for rec in rows:
            seconds = rec.get("active_seconds") or 0
            got = rec.get("new_verified")
            if got is None or seconds <= 0:
                continue
            matched += got
            active += seconds
        return matched, active

    if model and model != "unknown":
        matched, active = take([rec for rec in records if rec.get("model") == model])
        if active >= 20 * 60 and matched:
            return matched / (active / 60)
    matched, active = take(records)
    if active >= 20 * 60 and matched:
        return matched / (active / 60)
    return DEFAULT_MATCHES_PER_MIN


def budget_minutes(args) -> float | None:
    """Minutes to size a started item to. `--budget-minutes` wins, then
    `$LSW1_BUDGET_MINUTES`, then 45. Zero or negative disables the advice."""
    if getattr(args, "budget_minutes", None) is not None:
        minutes = args.budget_minutes
    elif os.environ.get("LSW1_BUDGET_MINUTES"):
        minutes = float(os.environ["LSW1_BUDGET_MINUTES"])
    else:
        minutes = 45.0
    return None if minutes <= 0 else minutes


def budget_lines(order: list[str], rows: list[dict] | None, minutes: float | None,
                 per_min: float) -> list[str]:
    """How many hand functions a run of MINUTES minutes can start, cheapest first.
    Sweep matches are applied, not counted against the budget. Empty when the budget
    is disabled or the item already fits."""
    if not minutes or minutes <= 0 or not order:
        return []
    swept = {r["name"] for r in sweep_matched(rows, order)}
    hand = [name for name in order if name not in swept]
    fit = max(1, int(minutes * per_min))
    sweep_note = f" ({len(swept)} already sweep-matched)" if swept else ""
    if len(hand) <= fit:
        return [f"budget: {minutes:.0f} min fits this item's {len(hand)} hand function(s) "
                f"at {per_min:.2f} new matches/min{sweep_note}"]
    rest = hand[fit:]
    tail = ", ".join(rest[:8]) + (" ..." if len(rest) > 8 else "")
    return [f"budget: {minutes:.0f} min fits about {fit} of {len(hand)} hand functions "
            f"at {per_min:.2f} new matches/min{sweep_note}. Start {', '.join(hand[:fit])}; "
            f"defer the rest if the clock is short ({tail})."]


def start_timer(resumed: bool) -> None:
    """Run the sprint timer for a bench run. The last run's finish leaves the file paused: a new
    run starts from zero, or it would report the last run's active time as its own."""
    timing = ROOT / "work" / "sprint_timing.json"
    if not timing.exists():
        sf.phase(timing, "matching")
    elif json.loads(timing.read_text()).get("active") in (None, "paused"):
        if not resumed:
            timing.unlink()
        sf.phase(timing, "matching")


def item_profile(rows: list[dict] | None, functions: list[str], sizes: dict[str, int],
                 minutes: float | None = None, per_min: float | None = None) -> list[str]:
    """Cheapest-first order for an item plus a "hard item" warning when nothing in it looks
    quick: every function is large and none has a sweep near miss. Lines to print."""
    best = {r.get("name"): r.get("closeness") for r in rows or []}
    sizes = {**{r.get("name"): int(r.get("size") or 0) for r in rows or []}, **sizes}
    order = sorted(functions, key=lambda f: (-(best.get(f) or 0), sizes.get(f, 0)))
    lines = ["work order, cheapest first (sweep ratio, bytes): " + ", ".join(
        f"{f} ({(best.get(f) or 0):.0%}, {sizes.get(f, 0):#x})" for f in order)]
    quick = [f for f in functions if sizes.get(f, 0) < HARD_SIZE or (best.get(f) or 0) >= NEAR]
    if functions and not quick:
        lines.append(f"HARD ITEM: no function under {HARD_SIZE:#x} bytes or at {NEAR:.0%} in the sweep. "
                     "Expect plateaus. Stop rule: at 30 min without a strict match, park what you "
                     "tried with `tools/plan.py --park`, commit it for the PR and start the next item "
                     "(`tools/kickoff.py` ranks items with quick functions first).")
    if rows is not None:
        missing = [name for name in order if name not in best]
        if missing:
            shown = ", ".join(missing[:8]) + (" ..." if len(missing) > 8 else "")
            lines.append(f"no sweep draft: {shown} (no sweep row; a unit with no C source is never "
                         "drafted, docs/workflow_gaps.md#8)")
    lines.extend(budget_lines(order, rows, minutes, per_min if per_min is not None else DEFAULT_MATCHES_PER_MIN))
    return lines


def inherited_commits() -> list[tuple[str, str, list[str]]]:
    """Commits HEAD carries past origin/main that another local branch also holds: a child
    worktree cut from its parent's branch instead of origin/main ships the parent's unmerged
    commits in its PR (2026-12-03: #402 carried a docs park commit of t3/730b1880-park3).
    [(short hash, subject, other branches)], oldest first; a fresh sprint has none."""
    me = git("branch", "--show-current")
    out = []
    for sha in git("rev-list", "--reverse", "origin/main..HEAD").split():
        others = [b for b in git("for-each-ref", "--format=%(refname:short)", "--contains", sha,
                                 "refs/heads").split() if b != me]
        if not others:
            break
        out.append((sha[:8], git("log", "-1", "--format=%s", sha), others))
    return out


INHERITED_ERROR = ("error: HEAD carries {n} commit(s) from other unmerged branches ({first} {subject}: "
                   "{branches}), so this sprint's PR would ship them; start from origin/main "
                   "(`git reset --keep origin/main` on a fresh branch) or pass --allow-stacked "
                   "for a deliberate stack")


def refuse_inherited(args) -> bool:
    """Print INHERITED_ERROR and return True when HEAD carries another branch's commits."""
    if getattr(args, "allow_stacked", False):
        return False
    found = inherited_commits()
    if not found:
        return False
    sha, subject, branches = found[0]
    print(INHERITED_ERROR.format(n=len(found), first=sha, subject=subject,
                                 branches=", ".join(branches[:3])), file=sys.stderr)
    return True


MODEL_ERROR = ("error: name the model for the bench record: --model ID (the exact id the launcher "
               "selected, e.g. claude-opus-5-5) or $LSW1_MODEL; per-model yield cannot use runs "
               "recorded as 'unknown'")


def _extract_ledger_seed(target: dict) -> str | None:
    """Extract a ProDG game ledger seed snapshot to work/<FN>/seed.c if absent; return relative path or None."""
    seed = target.get("seed") or {}
    if seed.get("kind") != "ledger" or not seed.get("path"):
        return None
    unit = target.get("unit") or ""
    if not unit or unit.startswith(("dolphin/", "sn/", "runtime/")):
        return None
    src_rel = target.get("source")
    dest = ROOT / "work" / target["name"] / "seed.c"
    if dest.is_file():
        return str(dest.relative_to(ROOT))
    try:
        rec = json.loads(Path(seed["path"]).read_text())
        sources = rec.get("sources") or {}
        blob = (sources.get(src_rel) if src_rel else None) or next(iter(sources.values()), None)
        text = blob.get("text") if isinstance(blob, dict) else None
        if not text:
            return None
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_text(text)
        return str(dest.relative_to(ROOT))
    except (OSError, ValueError):
        return None


# AGENTS.md "Ellie" says the same; other models read the start brief, not AGENTS.md.
KEEP_GOING = (
    "Keep going: after the merge, start the next plan item without asking. Stop only when",
    "  `agent-usage` says stop, when 30 min pass without a strict match and the queue is exhausted,",
    "  or for a question only Ellie can answer (game knowledge). End with one table of totals,",
    "  not a per-PR recap.",
)


def start_target_brief(item: dict, targets: list[dict], rows: list[dict] | None,
                       minutes: float | None, per_min: float) -> tuple[list[str], dict | None, list[str]]:
    """Format the concise start brief for a code plan item.

    Returns (brief_lines, first_hand_target, next_commands).
    """
    hand = [t for t in targets if not t["sweep_matched"]]
    lines: list[str] = []
    if hand:
        quick = [t for t in hand if (t["size"] and t["size"] < HARD_SIZE) or t["best_ratio"] >= NEAR]
        if not quick:
            lines.append(f"HARD ITEM: no function under {HARD_SIZE:#x} bytes or at {NEAR:.0%}. "
                         "Stop rule: at 30 min without a strict match, park with `tools/plan.py --park`, "
                         "commit it for the PR and start the next item.")
        lines.extend(budget_lines([t["name"] for t in targets], rows, minutes, per_min))
        limit = 12 if len(hand) <= 12 else 10
        shown = hand[:limit]
        cut = len(hand) - len(shown)
        hdr = f"Functions ({len(hand)} hand, cheapest first"
        hdr += f"; showing top {len(shown)}, all: python3 tools/plan.py --item {item['id']} --limit 0):" if cut else "):"
        lines.append(hdr)
        for idx_i, t in enumerate(shown, 1):
            src = t["source"] or "-"
            tag = " [reopened]" if t["reopened"] else ""
            lines.append(f"  {idx_i:2d}. {t['name']:<26} {t['size']:#6x}  {src:<34}  {t['seed']['label']}{tag}")
        if cut:
            lines.append(f"  ... +{cut} more (python3 tools/plan.py --item {item['id']} --limit 0)")

    head = hand[0] if hand else None
    next_cmds: list[str] = []
    if head:
        src = head["source"] or "src/UNIT.c"
        seed = head["seed"]
        extracted = None
        if seed["kind"] == "ledger" and not head["defined"]:
            extracted = _extract_ledger_seed(head)
        lines.append(f"\nFirst target: {head['name']} ({head['size']:#x} B, {src})")
        seed_detail = seed["label"]
        if extracted:
            seed_detail += f" -> {extracted}"
        elif seed.get("path") and seed["kind"] != "src":
            seed_detail += f" ({seed['path']})"
        lines.append(f"  seed:       {seed_detail}")
        park = head.get("park")
        hyp = (park.get("hypothesis") if park else "") or seed.get("hypothesis") or ""
        nxt_idea = park.get("next_idea") if park else ""
        if hyp:
            lines.append(f"  hypothesis: {plan._truncate(hyp, 200)}")
        if nxt_idea:
            lines.append(f"  next idea:  {plan._truncate(nxt_idea, 200)}")
        if seed["kind"] == "sweep" and seed.get("path"):
            next_cmds.append(f"  python3 tools/score_fn.py {head['name']} {src} --body {seed['path']} --diff-json")
        elif head["defined"]:
            next_cmds.append(f"  python3 tools/score_fn.py {head['name']} {src} --diff-json")
        elif extracted:
            next_cmds.append(f"  python3 tools/score_fn.py {head['name']} {extracted} --diff-json")
        elif head.get("source_exists"):
            next_cmds.append(f"  python3 tools/draft_fn.py {head['name']} --no-ghidra --score")
            next_cmds.append(f"  python3 tools/score_fn.py {head['name']} {src} --body work/{head['name']}/draft_m2c.c --diff-json")
        else:
            next_cmds.append(f"  python3 tools/score_fn.py {head['name']} {src} --diff-json")
        next_cmds.append(f"  python3 tools/sprint_finish.py --unit {src} --matched-from-diff --merge "
                         "--parked 'FN=score: mismatch; next: idea' --deferred FN ...")
    return lines, head, next_cmds


@pr_ownership.snapshot()
def start(lane: str, unit: str | None, names: list[str], args, item_id: str | None = None) -> int:
    if problem := build_state()["problem"]:
        print(f"error: {problem}; run tools/build-quiet, then rerun kickoff", file=sys.stderr)
        return 2
    bundle = None
    preloaded_state = None
    if (lane != "strict-only"
            and getattr(plan_status, "__module__", "") == __name__
            and getattr(plan.status, "__module__", "") == "plan"
            and getattr(plan.load_report, "__module__", "") == "plan"
            and getattr(plan.load_plan, "__module__", "") == "plan"
            and getattr(plan.strict_only, "__module__", "") == "plan"):
        try:
            bundle = plan.evaluated_bundle(check_report=False)
            ps = bundle["state"]
            cl = plan.claims(ps, remote=not args.no_remote)
            ps["claims"] = cl
            ps["next"] = plan.next_item(ps, cl)
            ps["mine"] = plan.mine(cl)
            ps["yield"] = {}
            preloaded_state = ps
        except plan.PlanError:
            bundle = preloaded_state = None
    if item_id == "next":
        item_id, why = resolve_next(args, state=preloaded_state)
        if item_id is None:
            print(f"error: {why}", file=sys.stderr)
            return 2
        print(f"next item: {item_id} ({why})")
    error, state = plan_gate(lane, item_id, args, state=preloaded_state)
    if error:
        print(error, file=sys.stderr)
        return 2
    if args.off_plan:
        print(f"off plan: {args.off_plan}")
    if not args.model or args.model == "unknown":
        print(MODEL_ERROR, file=sys.stderr)
        return 2
    if not args.allow_behind:
        behind = sf.behind_origin()
        if behind:
            print(sf.BEHIND_ERROR.format(behind), file=sys.stderr)
            return 2
    if refuse_inherited(args):
        return 2
    strict = None
    if lane == "strict-only":
        strict = strict_pick(args)
        if strict is None:
            return 3
        unit, names = strict["unit"], strict["functions"]
    item = plan.find_item(state, item_id) if item_id and state else None
    scope = plan.functions_for(item_id, state) if item_id else None
    ready_rows: list[dict] = []
    owned: set[str] = set()
    if not (lane == "plan" and item and item.get("data")):
        try:
            if getattr(nt.collect, "__module__", "") == "next_target":
                ready_rows, _ = nt.collect(max_size=0x100000,
                                           names=set(scope) if (lane == "plan" and scope) else None,
                                           matched=bundle["matched"] if bundle else None,
                                           include_opensaga=False)
            else:
                ready_rows, _ = nt.collect(max_size=0x100000)
        except nt.TargetError as exc:
            print(f"error: {exc}", file=sys.stderr)
            return 2
        if lane != "plan":
            owned = nt.owned_units(ready_rows, remote=not args.no_remote)
            conflicts = audit_conflicts(unit, owned)
            for line in conflicts:
                print(f"ownership: {line}")
            if unit and conflicts and conflicts[0].startswith("unit ") and not args.force:
                print("error: another sprint owns this unit; pick another or pass --force", file=sys.stderr)
                return 2
    if lane == "near-misses" and state and not args.all:
        targets = plan.plan_targets(state=state)
        scope = targets["functions"] + targets["stage"]
        print(f"near misses: plan item {targets['item']}, then the rest of stage {targets['stage_id']} "
              "(--all for the global order)")
    rows, _, _ = load_sweep(args.sweep_dir)
    queue = list(names) if strict else build_queue(lane, unit, names, rows, ready_rows, owned, scope)
    tag = {"lane": lane, "unit": unit, "item": item_id}
    extra = dict(tag, **({"off_plan": args.off_plan} if args.off_plan else {}))
    base = json.loads(sf.BASELINE.read_text()) if sf.BASELINE.is_file() else None
    if base and {k: base.get(k) for k in tag} == tag and not args.restart:
        added = metrics.queue_add(sf.BASELINE, queue) or []
        print(f"baseline: kept ({lane} {unit or item_id or ''} at {base.get('head')}); queue +{len(added)}")
    elif base and not args.restart:
        print(f"error: {sf.BASELINE.relative_to(ROOT)} belongs to lane {base.get('lane')} "
              f"{base.get('unit') or base.get('item') or ''}; finish it first or pass --restart", file=sys.stderr)
        return 2
    else:
        code = sf.record_baseline(queue, allow_behind=True, extra=extra)
        if code:
            return code
    target_brief_lines: list[str] = []
    target_next_cmds: list[str] = []
    if item_id:
        print(f"claim: {plan.claim(item_id)}")
    if strict:
        print(f"claim: {plan.claim(strict['key'])}")
    current = sb.current_start()
    resumed = bool(current and all(current.get(k) == v for k, v in tag.items()) and not args.restart)
    start_timer(resumed)
    if resumed:
        print(f"bench: run {current.get('run_id')} already open")
    else:
        opened = sb.start(args.model, None, args.launched_at, lane=lane, unit=unit, item=item_id,
                          off_plan=args.off_plan)
        print(f"bench: opened run {opened['run_id']} (lane {lane}{f', item {item_id}' if item_id else ''}, "
              f"model {args.model})")
    swept = sweep_matched(rows, queue) if lane == "plan" else []
    if swept:
        print(sweep_apply_line(swept).strip())
    if item_id and item and not item.get("data") and item_id != plan.FARM_ID:
        fn_meta = dict((bundle or {}).get("fn_meta") or {})
        for r in ready_rows:
            fn_meta.setdefault(r["name"], [r.get("unit"), int(r.get("size") or 0), None])
        defined = {r["name"] for r in ready_rows if r.get("defined")}
        ledger_seeds = (nt.best_ledger_seeds(set(scope or ()))
                        if getattr(nt.collect, "__module__", "") == "next_target" else {})
        enriched = plan.item_targets(
            item, state, fn_meta=fn_meta, sweep_rows=rows, sweep_dir=args.sweep_dir,
            ledger_seeds=ledger_seeds, defined=defined,
        )
        per_min = matches_per_min(_bench_records(), args.model)
        target_brief_lines, _, target_next_cmds = start_target_brief(
            item, enriched, rows, budget_minutes(args), per_min,
        )
        for line in target_brief_lines:
            print(line)
    else:
        print(f"queue: {len(queue)} names" + (f": {' '.join(queue[:12])}{' ...' if len(queue) > 12 else ''}"
                                              if queue else ""))
    print("\nNext:")
    if strict:
        for line in strict_steps(strict):
            print(line)
    elif lane == "sweep":
        rows_, meta_, mtime_ = load_sweep(args.sweep_dir)
        rerun = rerun_commands(sweep_status(rows_, meta_, mtime_)) or ["python3 tools/sweep.py --all --apply"]
        print("  " + " && ".join(rerun + ["bash build.sh"]))
        print("  python3 tools/sprint_finish.py FN... --unit sweep --queue FN... --merge")
    elif item and item.get("data"):
        print("  " + (item.get("note") or "See docs/strategy.md for the data lane."))
    elif lane == "plan" and item_id == plan.FARM_ID:
        for line in farm_port_lines(queue):
            print(line)
    elif lane == "plan" and target_next_cmds:
        for line in target_next_cmds:
            print(line)
    elif lane == "plan":
        swept_names = {r["name"] for r in swept}
        head = next((n for n in queue if n not in swept_names), None)
        first = next((r for r in ready_rows if r["name"] == head), None)
        src = (first or {}).get("source_path") or (f"src/{first['unit']}.c" if first and first.get("unit") else "src/UNIT.c")
        print(f"  python3 tools/score_fn.py {head or 'NAME'} {src} --diff-json")
        print(f"  python3 tools/sprint_finish.py --unit {src} --matched-from-diff --merge "
              "--parked 'FN=score: mismatch; next: idea' --deferred FN ...")
    else:
        src = f"src/{unit}.c" if unit else "src/UNIT.c"
        print(f"  python3 tools/score_fn.py {queue[0] if queue else 'NAME'} {src} --diff-json")
        print(f"  python3 tools/sprint_finish.py --unit {src} --matched-from-diff --merge "
              "--parked 'FN=score: mismatch; next: idea' --deferred FN ...")
    print()
    for line in KEEP_GOING:
        print(line)
    return 0


def resume_target(name: str, source: str, body: str | None, float_probe: Path | None = None) -> int:
    """Prepare a read-only retry brief from current strict evidence and the plan."""
    from contextlib import redirect_stdout
    from io import StringIO

    import score_fn
    from verify_fn import EXIT_ERROR, EXIT_MATCH, EXIT_MISMATCH, EXIT_UNVERIFIED

    try:
        park = plan.parked_names(plan.load_plan()).get(name)
    except plan.PlanError as exc:
        print(f"error: {exc}", file=sys.stderr)
        return EXIT_ERROR
    score = [sys.executable, "tools/score_fn.py", name, source, "--no-queue", "--json"]
    if body:
        score += ["--body", body]
    with redirect_stdout(StringIO()) as output, bench_source("kickoff_resume"):
        status = score_fn.main(score[2:])
    if status not in (EXIT_MATCH, EXIT_MISMATCH, EXIT_UNVERIFIED):
        return EXIT_ERROR
    print(f"Target: {name}")
    print(f"Seed command: {shlex.join(score)}")
    report = json.loads(output.getvalue())
    print(f"{report['verdict']}  score={report['score']}  "
          f"exact={report['exact_insns']}/{report['target_insns']}")
    if report["differences"]:
        first = report["differences"][0]
        location = (f"target #{first['index_t']}" if first["index_t"] is not None
                    else f"candidate #{first['index_m']}")
        print(f"First difference: {first['kind']} at {location}: {first['detail']}")
    if status == EXIT_UNVERIFIED:
        for reference in report["references"]:
            print(f"Reference: {reference['reference']} ({reference['status']})")
    if park:
        print(f"Park history (historical, may use a different seed): {park}")
    if float_probe and status != EXIT_MATCH:
        if run_float_probe(name, Path(source), Path(body) if body else None,
                           float_probe, report):
            return 0
    if status == EXIT_MATCH:
        print("Next: use the project strict verification and promotion workflow.")
    elif park and "next:" in park.lower():
        comparison = score.copy()
        if body:
            comparison[-1] = "work/next-hypothesis.c"
        else:
            comparison[3] = "work/next-hypothesis.c"
        print("Next: make one candidate for the park's next hypothesis, then compare it:")
        print(f"  {shlex.join(comparison)}")
    elif status == EXIT_UNVERIFIED:
        print("Next: investigate the unverified relocation or data references above.")
    elif not park:
        search = ["python3", "tools/variant_search.py", name, source, "--limit", "8"]
        if body:
            search += ["--body", body]
        print(f"Next bounded search (if the first difference suggests a source rewrite): {shlex.join(search)}")
    else:
        print("Next: inspect the parked results and choose a different hypothesis.")
    return 0


def run_float_probe(name: str, source: Path, body: Path | None, output: Path, seed: dict) -> bool:
    """Save and score one candidate; return true only for a strict match."""
    from contextlib import redirect_stderr, redirect_stdout
    from io import StringIO

    import float_probe
    import score_fn
    from verify_fn import EXIT_MATCH

    if not (metrics.near_miss(seed["exact_insns"], seed["target_insns"])
            or seed["verdict"] == "MATCH (unverified references)"):
        print("Float probe abstained: seed is outside the near-match range.")
        return False
    if score_fn.unit_mw_settings(source) or score_fn.default_compiler(source) != "prodg":
        print("Float probe abstained: only ProDG game units are supported.")
        return False
    rewritten, evidence, reason = float_probe.prepare(name, source, body)
    if reason:
        print(f"Float probe abstained: {reason}.")
        return False
    output.parent.mkdir(parents=True, exist_ok=True)
    with output.open("x") as handle:
        handle.write(rewritten)
    command = [sys.executable, "tools/score_fn.py", name, str(output), "--no-queue", "--json",
               "--compiler", "prodg", "-I", str(source.resolve().parent)]
    print("Float probe: " + ", ".join(f"{label} = {literal}" for label, literal in evidence.items()))
    print(f"Probe command: {shlex.join(command)}")
    with redirect_stdout(StringIO()) as result, redirect_stderr(StringIO()) as diagnostics, \
            bench_source("float_probe"):
        status = score_fn.main(command[2:])
    report = json.loads(result.getvalue()) if result.getvalue() else {"verdict": "ERROR"}
    if diagnostics.getvalue():
        print(diagnostics.getvalue().rstrip(), file=sys.stderr)
    print(f"Probe result: {report['verdict']}", end="")
    if "score" in report:
        print(f" score={report['score']} exact={report['exact_insns']}/{report['target_insns']}", end="")
    print()
    next_step = ("Use the project strict verification and promotion workflow for the saved candidate."
                 if status == EXIT_MATCH
                 else "Keep the seed and use the probe result to narrow the remaining difference.")
    with output.with_suffix(output.suffix + ".score.json").open("x") as handle:
        json.dump({"candidate": str(output), "command": command, "literals": evidence,
                   "strict_status": status, "report": report, "diagnostics": diagnostics.getvalue(),
                   "next": next_step}, handle, indent=2)
        handle.write("\n")
    print(f"Next: {next_step}")
    if status == EXIT_MATCH:
        return True
    return False


def unattended(args) -> int:
    """Claim, checkpoint and rotate within one dispatch baseline."""
    import fcntl
    import unattended_shortlist as ranking

    if args.start is not None and not (args.launched_at and 0 < args.launched_at <= time.time()):
        print("error: unattended start requires a past dispatch timestamp (--launched-at)", file=sys.stderr)
        return 2
    build = build_state()
    if build["missing"] or (build["report_problem"] and not args.checkpoint):
        print(f"{build['problem']}; run tools/build-quiet, then rerun kickoff.", file=sys.stderr)
        return 2
    if args.start is not None and not args.allow_behind and (behind := sf.behind_origin()):
        print(sf.BEHIND_ERROR.format(behind), file=sys.stderr)
        return 2
    if args.start is not None and refuse_inherited(args):
        return 2
    claim_dir = plan.claims_dir()
    claim_dir.mkdir(parents=True, exist_ok=True)
    with (claim_dir / "unattended.lock").open("a") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        try:
            return unattended_locked(args, ranking)
        except (plan.PlanError, nt.TargetError, OSError, ValueError) as exc:
            print(f"error: {exc}", file=sys.stderr)
            return 2


@pr_ownership.snapshot()
def unattended_locked(args, ranking) -> int:
    base = json.loads(sf.BASELINE.read_text()) if sf.BASELINE.is_file() else {}
    run = base.get("unattended")
    now = time.time()
    if base and not run:
        raise ValueError("finish the existing sprint before starting unattended work")
    if args.checkpoint:
        if not run or not run.get("active"):
            raise ValueError("no active unattended target")
        active = run["active"]
        name = active["name"]
        if args.checkpoint == "continue":
            deadline = min(now + 8 * 60, run["launched"] + 20 * 60, run["handoff"])
            if (not (args.evidence or "").strip() or active.get("extension")
                    or now > active["check"] or deadline <= now):
                raise ValueError("continue once before the checkpoint, with new evidence and a specific next experiment")
            active["extension"] = args.evidence
            active["check"] = deadline
        else:
            if args.checkpoint == "verified" and not sf.verify(name):
                raise ValueError(f"{name} does not have a strict proof in the current source")
            if args.checkpoint == "defer" and not (args.evidence or "").strip():
                raise ValueError("describe the missing evidence and how to obtain it with --evidence")
            run["outcomes"][name] = {"status": args.checkpoint, "evidence": args.evidence}
            run["active"] = None
        metrics.write_state(sf.BASELINE, base)
        sb.append("checkpoint", name=name, status=args.checkpoint, evidence=args.evidence)
    if args.handoff:
        print("Handoff window. Finish verification, record the result with Hillclimb, and end the run.")
        return 0
    if run and run.get("active"):
        active = run["active"]
        remaining = max(0, round(active["check"] - now))
        if now >= run["handoff"]:
            print("Handoff window. Finish verification, record the result with Hillclimb, and end the run.")
        else:
            print(f"Continue {active['name']}; checkpoint in {remaining} s. "
                  "At the checkpoint, verify or defer and rotate.")
            print(*active["commands"], sep="\n")
        return 0

    launch = run["launched"] if run else (args.launched_at or now)
    minutes = budget_minutes(args) or 45
    handoff = run["handoff"] if run else launch + (minutes - min(5, minutes / 3)) * 60
    if now >= handoff:
        print("Handoff window. Finish verification, record the result with Hillclimb, and end the run.")
        return 0
    state = plan_status(not args.no_remote)
    names = {n for stage in state["stages"] for item in stage["items"] for n in item["functions"]}
    rows, _ = nt.collect(max_size=0x100000, names=names)
    owned = nt.owned_units(rows, remote=not args.no_remote)
    sweep, meta, mtime = load_sweep(args.sweep_dir)
    if sweep_status(sweep, meta, mtime)["state"] != "fresh":
        sweep = []
    ranked = ranking.evidence(state, rows, owned, set(run["outcomes"]) if run else set(), ROOT, now,
                              sweep=sweep, sweep_dir=args.sweep_dir)
    ready = [r for r in ranked if r["tier"] < 4]
    proven = sum(r["size"] for r in ready if r["tier"] < 2)
    if args.launched_at is not None or run:
        print(f"Dispatch to decision: {time.time() - launch:.1f} s.")
    print(f"Ready: {len(ready)} targets, {proven:,} B with saved proof pending port/reverification, "
          f"{sum(r['size'] for r in ready) - proven:,} B in focused experiments (yield unknown).")
    if not ready:
        print("No claim offered.")
        if ranked:
            row = ranked[0]
            print(f"Evidence task for {row['name']} ({row['size']:,} B, "
                  f"saved score {'historical' if row['seed'] else 'unknown'}): {row['next_step']}.")
            if row["seed"]:
                print(unattended_seed_command(row))
            elif row.get("source"):
                print(f"python3 tools/draft_fn.py {shlex.quote(row['name'])} --no-ghidra")
                print("Use hillclimb.py try --body with the draft and the normal donor note to save one score.")
            else:
                print(f"python3 tools/ls1_task_pack.py {shlex.quote(row['name'])} --out-dir work")
        return 0
    row = ready[0]
    name, item = row["name"], row["item"]
    seed = row["seed"]
    score = (f"{seed['exact']}/{seed['total']}" + ("" if seed["current"] else " historical")
             if seed else "unknown")
    print(f"Next: {item} / {name} ({row['size']:,} B, saved score {score}). {row['next_step']}.")
    if args.start is None and not args.checkpoint:
        return 0
    if time.time() >= handoff:
        print("Handoff window. Finish verification, record the result with Hillclimb, and end the run.")
        return 0
    if not run:
        run = {"launched": launch, "handoff": handoff, "outcomes": {}}
        code = sf.record_baseline([name], allow_behind=True, extra={"unattended": run})
        if code:
            return code
        base = json.loads(sf.BASELINE.read_text())
        start_timer(resumed=False)
        sb.start(args.model, None, launch, lane="plan", item=item)
    elif name not in base["queue"]:
        base["queue"].append(name)
        base["strict_baseline"][name] = sf.verify(name)
    print(f"claim: {plan.claim(item)}")
    commands = (farm_port_lines([name])[:2] if row["tier"] == 0
                else [unattended_seed_command(row)])
    run["active"] = {"name": name, "item": item, "check": min(time.time() + 8 * 60, handoff),
                     "commands": commands}
    base.update(unattended=run, lane="plan", item=item)
    metrics.write_state(sf.BASELINE, base)
    sb.append("decision", name=name, item=item, tier=row["tier"], bytes=row["size"], saved_score=score)
    print(f"queue head: {name}. Checkpoint within 8 min, or earlier if the named experiment is exhausted.")
    print(*commands, sep="\n")
    print("Run kickoff.py --unattended --checkpoint {verified,defer,continue}; "
          "use --evidence for defer (blocker and how to resolve it) or continue (new finding and next experiment).")
    return 0


def unattended_seed_command(row):
    command = f"python3 tools/kickoff.py --resume-target {shlex.quote(row['name'])}"
    triage = " --triage" if row.get("triage") else ""
    if body := row["seed"].get("body"):
        return f"{command} {shlex.quote(row['source_path'])} --body {shlex.quote(str(body))}{triage}"
    source = row["seed"]["source"]
    path = ROOT / "work" / "unattended-seeds" / source["sha256"] / Path(row["source_path"]).name
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(source["text"])
    return f"{command} {shlex.quote(str(path))}{triage}"


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--start", nargs="*", metavar="UNIT [FN]",
                    help="start a plan item (with --item ID) or, off plan, a unit sprint")
    ap.add_argument("--resume-target", nargs=2, metavar=("FN", "SOURCE"),
                    help="print a live score, first difference and park handoff without claiming work")
    ap.add_argument("--triage", action="store_true", help="with --resume-target: run one bounded decision pass")
    ap.add_argument("--triage-tight", action="store_true", help="with --triage: score only the seed")
    ap.add_argument("--body", help="with --resume-target: candidate definition to splice into SOURCE")
    ap.add_argument("--float-probe", type=Path, metavar="NEW_SOURCE",
                    help="with --resume-target: save and score one evidence-backed float-pool candidate")
    ap.add_argument("--item", help="the config/plan.toml item to start (with --start); `next` picks it, "
                    "sized to --budget-minutes")
    ap.add_argument("--start-lane", choices=["sweep", "near-misses", "strict-only"],
                    help="start an automatic lane (sweep and near-misses are off plan)")
    ap.add_argument("--unit", help="strict-only lane: the unit to promote (default: the top free one)")
    ap.add_argument("--park-strict", nargs=2, metavar=("UNIT", "REASON"),
                    help="park a strict-only unit: add its playbook row and a shared park record")
    ap.add_argument("--source-only", action="store_true",
                    help="strict-only lane: skip units whose .rodata start is wrong (unattended runs)")
    ap.add_argument("--off-plan", metavar="REASON",
                    help="start something other than the plan's next item, recording why")
    ap.add_argument("--all", action="store_true", help="near-miss lane: global order instead of the plan scope")
    ap.add_argument("--no-remote", action="store_true", help="do not ask GitHub for open sprint PRs")
    ap.add_argument("--sweep-dir", type=Path, default=None,
                    help="sweep results to read (default $LSW1_SWEEP_DIR or work/sweep)")
    ap.add_argument("--model", default=os.environ.get("LSW1_MODEL") or "unknown",
                    help="model id for the bench record (default $LSW1_MODEL)")
    ap.add_argument("--budget-minutes", type=float, default=None,
                    help="minutes left in this run (default $LSW1_BUDGET_MINUTES or 45; 0 disables)")
    ap.add_argument("--launched-at", type=float, help="epoch seconds the thread was launched (bench startup split)")
    ap.add_argument("--allow-behind", action="store_true", help="start even when behind origin/main")
    ap.add_argument("--allow-stacked", action="store_true",
                    help="start even when HEAD carries another unmerged branch's commits")
    ap.add_argument("--restart", action="store_true", help="replace an existing baseline and bench run")
    ap.add_argument("--force", action="store_true", help="start a unit or item another branch or checkout owns")
    ap.add_argument("--unattended", action="store_true", help="use the evidence-ranked dispatch shortlist")
    ap.add_argument("--checkpoint", choices=["verified", "defer", "continue"])
    ap.add_argument("--evidence", help="checkpoint finding or blocker and the specific next experiment")
    ap.add_argument("--handoff", action="store_true", help="record this checkpoint and finish without rotating")
    args = ap.parse_args(argv)
    if args.triage and (not args.resume_target or args.float_probe):
        ap.error("--triage requires --resume-target and chooses its own probe")
    if args.triage_tight and not args.triage:
        ap.error("--triage-tight requires --triage")
    args.sweep_dir = args.sweep_dir or default_sweep_dir()
    if args.unattended:
        if (args.item or args.start or args.start_lane or args.resume_target or args.force
                or args.body or args.float_probe
                or args.restart or args.off_plan or (args.checkpoint and args.start is not None)):
            ap.error("use --unattended alone, with --start, or with --checkpoint")
        if args.handoff and args.checkpoint not in {"verified", "defer"}:
            ap.error("--handoff needs a verified or deferred checkpoint")
        return unattended(args)
    if args.checkpoint or args.evidence or args.handoff:
        ap.error("--checkpoint, --evidence and --handoff require --unattended")
    if args.park_strict:
        unit, reason = args.park_strict
        unit = unit.removeprefix("src/").removesuffix(".c").removesuffix(".cpp")
        if not reason.strip():
            ap.error("--park-strict needs a reason")
        path = park_strict(unit, reason.strip())
        print(f"parked {unit}: row in {STRICT_REL} (commit it for the docs PR); "
              f"every local kickoff skips it now ({path})")
        return 0
    if args.resume_target:
        if args.start is not None or args.start_lane or args.item:
            ap.error("--resume-target does not start a sprint; run sprint start separately")
        if args.float_probe and (args.float_probe.exists()
                                 or args.float_probe.with_suffix(args.float_probe.suffix + ".score.json").exists()):
            ap.error("--float-probe requires a new candidate and report path")
        if args.triage:
            import retry_triage

            try:
                launched_at = args.launched_at if args.launched_at is not None else ENTRY_TIME
                return retry_triage.dispatch(*args.resume_target, args.body, launched_at, args.triage_tight)
            except (ValueError, OSError) as exc:
                ap.error(str(exc))
        return resume_target(*args.resume_target, args.body, args.float_probe)
    if args.body or args.float_probe:
        ap.error("--body and --float-probe need --resume-target")
    if args.off_plan is not None and not args.off_plan.strip():
        ap.error("--off-plan needs a reason")
    if args.start is not None and args.start_lane:
        ap.error("choose --start or --start-lane")
    if args.item and args.start is None:
        ap.error("--item needs --start")
    if args.start is not None:
        if args.item:
            if args.start:
                ap.error("--start --item ID takes no unit; the item names its functions")
            return start("plan", None, [], args, item_id=args.item)
        if not args.start:
            ap.error("--start needs --item ID (or, off plan, a UNIT)")
        return start("unit", args.start[0].removeprefix("src/").removesuffix(".c"), args.start[1:], args)
    if (args.unit or args.source_only) and args.start_lane != "strict-only":
        ap.error("--unit and --source-only belong to --start-lane strict-only")
    if args.start_lane:
        return start(args.start_lane, None, [], args)
    print_report(gather(args.sweep_dir, remote=not args.no_remote))
    return 0


if __name__ == "__main__":
    sys.exit(main())
