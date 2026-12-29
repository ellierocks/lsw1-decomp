#!/usr/bin/env python3
"""Benchmark a sprint run: startup latency, setup steps, attempt and match throughput, per model.

    python3 tools/sprint_bench.py start --model claude-sonnet-5-5 --launched-at 1762300000 [--lane unit --unit U]
    python3 tools/sprint_bench.py time bootstrap -- bash tools/bootstrap.sh   # timed setup step
    python3 tools/sprint_bench.py mark first-draft                            # free-form milestone
    python3 tools/sprint_bench.py report                                      # this run
    python3 tools/sprint_bench.py compare                                     # all finished runs

Events go to `work/sprint_bench.jsonl` in this checkout. `score_fn.py` appends one `score`
event per scored attempt automatically once `start` has run, so attempts, first score, first
match and matches per hour need no bookkeeping. `sprint_finish.py` appends the verified result
and copies the run summary to `$LSW1_CACHE/bench/` (default `~/.cache/lsw1/bench/`), which
outlives the worktree, so `compare` can rank runs and models side by side.

`--launched-at` is the epoch second the thread was launched (the launcher passes it in the
kickoff prompt). With the worktree's `.git` file time it splits startup into worktree creation
and agent boot. Times are wall-clock; model names are whatever the launcher states, never
inferred. `lane`, `unit` and the plan `item` name what the run worked on (`tools/kickoff.py
--start` sets them), and `off_plan` holds the reason for an off-plan run; records written before
a field existed read it as None. Nothing here reads transcripts,
credentials or quotas.
"""
from __future__ import annotations

import argparse
import json
import os
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
EVENTS = ROOT / "work" / "sprint_bench.jsonl"


def cache_dir() -> Path:
    return Path(os.environ.get("LSW1_CACHE", Path.home() / ".cache" / "lsw1")) / "bench"


OFF_ENV = "LSW1_BENCH_OFF"


def append(kind: str, path: Path | None = None, now: float | None = None, **data) -> dict | None:
    """Append one event; a no-op (None) until `start` has created the log, unless kind is start.
    $LSW1_BENCH_OFF turns off writes to the default log, so unit tests that drive the real
    scorers never land in a checkout's open run."""
    if path is None and os.environ.get(OFF_ENV):
        return None
    path = path or EVENTS
    if kind != "start" and not path.exists():
        return None
    event = {"t": round(time.time() if now is None else now, 3), "kind": kind, **data}
    path.parent.mkdir(parents=True, exist_ok=True)
    line = json.dumps(event) + "\n"
    # Search workers, sweep processes and hand scores append concurrently. One locked
    # write per event keeps lines whole even past the pipe-atomic size.
    with path.open("a") as fh:
        try:
            import fcntl
            fcntl.flock(fh, fcntl.LOCK_EX)
        except (ImportError, OSError):
            pass
        fh.write(line)
    return event


def load(path: Path | None = None) -> list[dict]:
    path = path or EVENTS
    if not path.exists():
        return []
    events = []
    for line in path.read_text().splitlines():
        if not line.strip():
            continue
        try:
            events.append(json.loads(line))
        except ValueError:  # a line torn by a crash is not an event
            continue
    return events


def _metrics():
    """tools/sprint_metrics.py, imported as a script sibling or as tools.sprint_metrics."""
    try:
        import sprint_metrics
    except ImportError:
        from . import sprint_metrics
    return sprint_metrics


def summarize(events: list[dict], usage: dict | None = None) -> dict:
    """One run's summary. Attempts are deduplicated by id; `compiler_calls` counts score events
    (one compile each), `cache_hits` the sweep's reused verdicts. `first_match_seconds` is the
    first strict MATCH from any scorer, logged with or without `--no-queue`;
    `first_verified_seconds` is the first finish verification. USAGE is provider-reported
    token usage (sprint_metrics.record_usage); without it tokens are unknown."""
    sm = _metrics()
    events = sm.dedupe_events(events)
    start = next((e for e in events if e["kind"] == "start"), None)
    if start is None:
        raise ValueError("no start event; run sprint_bench.py start first")
    t0 = start["t"]
    scores = [e for e in events if e["kind"] == "score" and sm.real_score(e)]
    cached = [e for e in events if e["kind"] == "cache"]
    found = sorted((e for e in scores + cached if sm.is_match(e)), key=lambda e: e["t"])
    matched_names = list(dict.fromkeys(e["name"] for e in found))
    verifies = [e for e in events if e["kind"] == "verify"]
    steps: dict[str, float] = {}
    for e in events:
        if e["kind"] == "time":
            steps[e["label"]] = steps.get(e["label"], 0) + e["seconds"]
    finish = next((e for e in reversed(events) if e["kind"] == "finish"), None)
    end = (finish or events[-1])["t"]
    by_source: dict[str, dict] = {}
    for e in scores + cached:
        row = by_source.setdefault(e.get("source", "unrecorded"),
                                   {"attempts": 0, "compiler_calls": 0, "cache_hits": 0, "errors": 0, "matches": 0})
        row["attempts"] += 1
        row["cache_hits" if e["kind"] == "cache" else "compiler_calls"] += 1
        row["errors"] += e.get("verdict") == "ERROR"
        row["matches"] += sm.is_match(e)
    phase_totals: dict[str, float] = {}
    for e in scores:
        for k, v in (e.get("phases") or {}).items():
            phase_totals[k] = round(phase_totals.get(k, 0) + v, 3)
    keys = [(e["name"], e.get("src"), e.get("compiler")) for e in scores if e.get("src")]
    functions = sm.function_table(events, t0)
    verified_ok = [e for e in verifies if e.get("ok")]
    tokens = (usage or {}).get("coverage") and usage or {"coverage": "unknown: no provider usage imported"}
    out = {
        "run_id": start.get("run_id"), "model": start.get("model"), "lane": start.get("lane"),
        "item": start.get("item"), "off_plan": start.get("off_plan"),
        "unit": (finish or {}).get("unit") or start.get("unit"),
        "started_at": t0, "wall_seconds": round(end - t0, 1),
        "startup": {k: start[k] for k in ("worktree_seconds", "agent_boot_seconds", "launch_to_start_seconds")
                    if start.get(k) is not None},
        "steps_seconds": {k: round(v, 1) for k, v in steps.items()},
        "marks": {e["label"]: round(e["t"] - t0, 1) for e in events if e["kind"] == "mark"},
        "attempts": len(scores),
        "compiler_calls": len(scores),
        "cache_hits": len(cached),
        "duplicate_attempts": len(keys) - len(set(keys)),
        "compile_errors": sum(1 for e in scores if e.get("verdict") == "ERROR"),
        "by_source": by_source,
        "score_phase_seconds": phase_totals,
        "functions_scored": len({e["name"] for e in scores + cached}),
        "first_score_seconds": round(scores[0]["t"] - t0, 1) if scores else None,
        "first_match_seconds": round(found[0]["t"] - t0, 1) if found else None,
        "first_match": ({"name": found[0]["name"], "source": found[0].get("source"),
                         "transform": found[0].get("transform")} if found else None),
        "first_verified_seconds": round(min(e["t"] for e in verified_ok) - t0, 1) if verified_ok else None,
        "verified_without_logged_match": sorted({e["name"] for e in verified_ok} - set(matched_names)
                                                - {e["name"] for e in verified_ok
                                                   if e.get("provenance") == "pre-existing"}),
        "attempt_matches": len(matched_names),
        "attempts_per_match": round(len(scores) / len(matched_names), 1) if matched_names else None,
        "abandoned_seconds": round(sum(f["abandoned_seconds"] for f in functions.values()), 1),
        "functions": functions,
        "tokens": tokens,
    }
    if finish:
        out.update({k: finish[k] for k in ("new_verified", "new_verified_bytes", "verified", "verified_bytes", "parked", "deferred", "code_bytes_delta",
                                           "data_bytes_delta", "counted_bytes", "yield_bytes", "active_seconds", "phases", "tool_commits", "parked_names",
                                           "deferred_names") if k in finish})
        active = finish.get("active_seconds") or out["wall_seconds"]
        if active:
            if finish.get("new_verified") is not None:
                out["new_verified_per_active_hour"] = round(finish["new_verified"] * 3600 / active, 1)
            if finish.get("new_verified_bytes") is not None:
                out["new_verified_bytes_per_active_hour"] = round(finish["new_verified_bytes"] * 3600 / active)
            out["verified_per_active_hour"] = round(finish.get("verified", 0) * 3600 / active, 1)
            if "verified_bytes" in finish:
                out["verified_bytes_per_active_hour"] = round(finish["verified_bytes"] * 3600 / active)
            if finish.get("yield_bytes") is not None:
                out["yield_bytes_per_active_hour"] = round(finish["yield_bytes"] * 3600 / active)
    return out


def start(model: str, run_id: str | None, launched_at: float | None, now: float | None = None,
          lane: str | None = None, unit: str | None = None, item: str | None = None,
          off_plan: str | None = None) -> dict:
    now = time.time() if now is None else now
    if EVENTS.exists():
        EVENTS.rename(EVENTS.with_name(f"sprint_bench.{int(EVENTS.stat().st_mtime)}.jsonl"))
    data = {"model": model, "run_id": run_id or f"{ROOT.name}-{int(now)}"}
    data.update({k: v for k, v in (("lane", lane), ("unit", unit), ("item", item), ("off_plan", off_plan)) if v})
    git_file = ROOT / ".git"
    if launched_at:
        data["launch_to_start_seconds"] = round(now - launched_at, 1)
        if git_file.is_file():  # a linked worktree; its .git file is written at creation
            created = git_file.stat().st_mtime
            data["worktree_seconds"] = round(max(0.0, created - launched_at), 1)
            data["agent_boot_seconds"] = round(now - max(created, launched_at), 1)
    return append("start", now=now, **data)


def archive_events(src: Path | None = None, directory: Path | None = None) -> Path | None:
    """Copy an event log to `<bench cache>/events/<run_id>.jsonl` so tools/workflow_metrics.py
    can still read it after the worktree is cleaned up. A longer copy already there is kept."""
    src = src or EVENTS
    events = load(src)
    run_id = next((e.get("run_id") for e in events if e["kind"] == "start"), None)
    if not run_id:
        return None
    out = (directory or cache_dir() / "events") / f"{run_id}.jsonl"
    if out.exists() and out.stat().st_size > src.stat().st_size:
        return out
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_bytes(src.read_bytes())
    return out


def finish(record: dict, usage: dict | None = None) -> Path | None:
    """Append the finish event, copy the run summary to the shared bench cache and archive
    the raw events next to it. USAGE is the provider usage report, when one was imported."""
    if append("finish", **record) is None:
        return None
    summary = summarize(load(), usage)
    out = cache_dir() / f"{summary['run_id']}.json"
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(summary, indent=2) + "\n")
    archive_events()
    return out


COMPARE_KEYS = ("run_id", "model", "lane", "unit", "item", "off_plan", "started_at", "verified", "verified_bytes",
                "new_verified", "new_verified_bytes", "counted_bytes", "yield_bytes", "code_bytes_delta", "data_bytes_delta", "parked", "active_seconds", "verified_per_active_hour",
                "verified_bytes_per_active_hour", "new_verified_per_active_hour", "new_verified_bytes_per_active_hour", "yield_bytes_per_active_hour", "attempts_per_match", "first_match_seconds",
                "startup", "steps_seconds")


def compare(directory: Path | None = None) -> list[dict]:
    """Finished runs from the shared bench cache, oldest first; absent fields read as None."""
    rows = []
    for path in sorted((directory or cache_dir()).glob("*.json")):
        try:
            s = json.loads(path.read_text())
        except (OSError, ValueError):
            continue
        rows.append({k: s.get(k) for k in COMPARE_KEYS})
    return sorted(rows, key=lambda r: r.get("started_at") or 0)


def reconcile(events: list[dict], replay_reports: list[Path] = (), ledgers: list[Path] = ()) -> dict:
    """Check the bench log against independent records of the same work. Every replay attempt
    (report.json, full sha256 of the compiled text) and hillclimb ledger attempt (sha256 of
    each source) should have a score event whose `src` is that hash's 16-hex prefix, and
    every finish-verified new function should have a logged MATCH. Records made outside the
    run's time window are not expected in it and are skipped. Returns counts and the
    unmatched hashes or names; `ok` is true when nothing logged is missing."""
    sm = _metrics()
    from datetime import datetime
    events = sm.dedupe_events(events)
    start_event = next((e for e in events if e["kind"] == "start"), None)
    t0 = start_event["t"] if start_event else float("-inf")
    t1 = max((e["t"] for e in events), default=float("inf"))
    logged = {(e.get("name"), e.get("src")) for e in events if e["kind"] == "score" and e.get("src")}
    out = {"replay": {"expected": 0, "logged": 0, "missing": []},
           "hillclimb": {"expected": 0, "logged": 0, "missing": []}}
    for path in replay_reports:
        report = json.loads(Path(path).read_text())
        mtime = Path(path).stat().st_mtime
        if not (t0 <= mtime <= t1 + 60):
            continue
        for a in report.get("attempts", []):
            if not a.get("sha256"):
                continue
            row = out["replay"]
            row["expected"] += 1
            key = (report["name"], a["sha256"][:16])
            if key in logged:
                row["logged"] += 1
            else:
                row["missing"].append(f"{report['name']}:{key[1]}")
    for directory in ledgers:
        for path in sorted(Path(directory).glob("*.json")):
            try:
                rec = json.loads(path.read_text())
                when = datetime.fromisoformat(rec["timestamp"]).timestamp()
            except (OSError, ValueError, KeyError):
                continue
            if not (t0 <= when <= t1 + 60) or rec.get("returncode") == 2 and not rec.get("report", {}).get("verdict"):
                continue
            row = out["hillclimb"]
            row["expected"] += 1
            name = rec.get("function")
            hashes = {v["sha256"][:16] for v in rec.get("sources", {}).values() if v.get("sha256")}
            if any((name, h) in logged for h in hashes):
                row["logged"] += 1
            else:
                row["missing"].append(f"{name}:{path.name}")
    matched = {e["name"] for e in events if sm.is_match(e)}
    unlogged = sorted({e["name"] for e in events if e["kind"] == "verify" and e.get("ok")
                       and e.get("provenance") != "pre-existing"} - matched)
    out["verified_without_logged_match"] = unlogged
    out["ok"] = not (out["replay"]["missing"] or out["hillclimb"]["missing"] or unlogged)
    return out


def current_start(path: Path | None = None) -> dict | None:
    """This checkout's open run: its start event, or None when none was started or it finished."""
    events = load(path)
    start_event = next((e for e in events if e["kind"] == "start"), None)
    if start_event is None or any(e["kind"] == "finish" for e in events):
        return None
    return start_event


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    s = sub.add_parser("start", help="begin a run's event log")
    s.add_argument("--model", required=True, help="exact model id the launcher selected")
    s.add_argument("--run-id")
    s.add_argument("--launched-at", type=float, help="epoch seconds when the thread was launched")
    s.add_argument("--lane", help="what the run works on: sweep, near-misses, unit, workflow")
    s.add_argument("--unit", help="the unit a unit sprint works on")
    s.add_argument("--item", help="the config/plan.toml item the run works on")
    s.add_argument("--off-plan", metavar="REASON", help="why this run is off plan")
    t = sub.add_parser("time", help="run a command and record its duration")
    t.add_argument("label")
    t.add_argument("command", nargs=argparse.REMAINDER)
    m = sub.add_parser("mark", help="record a milestone")
    m.add_argument("label")
    sub.add_parser("report", help="summarize this checkout's run")
    sub.add_parser("compare", help="list finished runs from the shared bench cache")
    r = sub.add_parser("reconcile", help="check the log against replay reports and hillclimb ledgers")
    r.add_argument("--events", type=Path, help="event log (default: this checkout's)")
    r.add_argument("--replay", type=Path, nargs="*", default=[], metavar="REPORT",
                   help="replay_candidates.py report.json files")
    r.add_argument("--ledger", type=Path, nargs="*", default=[], metavar="DIR",
                   help="hillclimb ledger directories")
    args = ap.parse_args(argv)
    if args.cmd == "start":
        print(json.dumps(start(args.model, args.run_id, args.launched_at, lane=args.lane, unit=args.unit,
                               item=args.item, off_plan=args.off_plan),
                         indent=2))
    elif args.cmd == "time":
        cmd = args.command[1:] if args.command[:1] == ["--"] else args.command
        if not cmd:
            ap.error("time needs a command after --")
        t0 = time.time()
        code = subprocess.call(cmd, cwd=ROOT)
        secs = round(time.time() - t0, 1)
        append("time", label=args.label, seconds=secs, returncode=code)
        print(f"bench: {args.label} took {secs}s (exit {code})", file=sys.stderr)
        return code
    elif args.cmd == "mark":
        if append("mark", label=args.label) is None:
            ap.error("no run started; run sprint_bench.py start first")
    elif args.cmd == "report":
        try:
            print(json.dumps(summarize(load()), indent=2))
        except ValueError as exc:
            ap.error(str(exc))
    elif args.cmd == "reconcile":
        result = reconcile(load(args.events), args.replay, args.ledger)
        print(json.dumps(result, indent=2))
        return 0 if result["ok"] else 1
    else:
        print(json.dumps(compare(), indent=2))
    return 0


if __name__ == "__main__":
    sys.exit(main())
