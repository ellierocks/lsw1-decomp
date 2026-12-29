#!/usr/bin/env python3
"""The matching plan (config/plan.toml) joined with the objdiff report: progress, claims, next item.

    python3 tools/plan.py                 # stages, the current stage's items, claims, warnings, yield
    python3 tools/plan.py --json          # bounded JSON summary (--full for complete dump)
    python3 tools/plan.py --next          # the next item id, its units and its functions left
    python3 tools/plan.py --item hubs [--limit N] [--json]  # bounded per-item view with seeds & parks
    python3 tools/plan.py --release hubs  # drop this checkout's claim record for an item
    python3 tools/plan.py --park "fn_X=best 45/81: mismatch; next: idea" [--park ...]
                                          # add [[parked]] row (or mark existing retried)
    python3 tools/plan.py --park-update "fn_X=best 50/81: ...; next: ..." [--candidates N]
                                          # update an existing [[parked]] row in place
    python3 tools/plan.py --park-close fn_X [--park-close ...]  # remove [[parked]] row(s) (alias --unpark)
    python3 tools/plan.py --park-show fn_X [--json]             # inspect [[parked]] row(s)
    python3 tools/plan.py --no-remote     # skip the GitHub open-PR query

The yield plan counts each below-100% function and each uncounted data section once.
A park retains its bytes and its saved hypothesis. Ranked items use expected counted
bytes per hour. Farm wins and parked retries are alternate views of those same functions.
Run --validate against a fresh retail build to check coverage and totals.

Claims: `claim(ID)` (run by `kickoff.py --start --item ID`) writes
`<git common dir>/lsw1-plan-claims/ID.json`, which every local worktree sees. A local or origin
branch or an open PR named `t3/plan-ID` also claims the item, as does a legacy
`t3/sprint-<unit>` branch for an item listing that unit. A record is stale (ignored) when its
worktree is gone, its branch is gone, its branch gained commits since the claim and they are
merged into origin/main, or it has outlived its run: an unfinished record expires CLAIM_HOURS
after the claim (an unattended run lasts about an hour, and its worktree outlives it), and a
record `sprint_finish.py` marked finished holds only while its branch has an open PR, at most
FINISHED_HOURS. This checkout's own claim is "mine", not taken.

In the yield plan, active_items() sorts open, unblocked, unclaimed items by expected
counted bytes per hour. Earlier plans retain their stage-based order. kickoff.py --start
--item accepts any active item.

A park below RETRY_RATIO whose `candidates` count (distinct compiled candidates when parked) is
under sprint_metrics.PARK_FLOOR is unfinished, not a plateau: it stays a target of its item for one
more attempt (reopened_parks), and re-parking it as "retried:" closes it.

The parked-retry lane is the synthetic item `parked-retry` (stage `retry`): parked functions
whose reason records a best of at least RETRY_RATIO ("best N/M"), closest first. A run that
re-parks one (`--park` on a parked function) replaces its reason with a "retried:" one, which
leaves the leaves the lane, so each near miss gets one fresh attempt. After that the unattended permuter
farm (`tools/permute_farm.sh`) works every parked function at RETRY_RATIO or closer with no
tokens spent, likeliest yield first (`--farm-backlog`; tools/farm_yield.py ranks, refreshes
and reseeds). A function the farm matched (an `output-0*` in `shared_work.farm_dir()`)
becomes the synthetic item `permuter-wins` (stage `retry`), which ranks ahead of every other
item: porting a found match is the cheapest progress there is.
`plan_targets()` is what other tools default to: this checkout's claimed item, else the next item.
"""
from __future__ import annotations

import argparse
import copy
import hashlib
import json
import os
import re
import subprocess
import sys
import tempfile
import time
import tomllib
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(Path(__file__).resolve().parent))
import pr_ownership  # noqa: E402
import retail_report  # noqa: E402
import shared_work  # noqa: E402

PLAN = ROOT / "config" / "plan.toml"
REPORT = ROOT / retail_report.TARGET
PLAN_PREFIX = "t3/plan-"
CLAIMS = "lsw1-plan-claims"
CLAIM_HOURS = 3.0     # an unfinished claim expires: unattended runs last about an hour
FINISHED_HOURS = 6.0  # a finished claim holds this long at most while its PR is open
RETRY_ID, RETRY_STAGE = "parked-retry", "retry"
FARM_ID = "permuter-wins"
RETRY_RATIO = 0.85    # a park this close to a match is worth one fresh attempt
RETRIED = "retried: "


class PlanError(Exception):
    """The plan or the report is missing or unreadable."""


def _tool_version(*names: str) -> str:
    """Digest of the code that computes cached results, so editing a rule never serves old answers."""
    here = Path(__file__).resolve().parent
    return hashlib.sha256(b"".join((here / n).read_bytes() for n in names)).hexdigest()[:16]


_CACHE_VERSION = _tool_version("plan.py", "strict_gap.py", "farm_yield.py")


def _cache_dir() -> Path:
    return Path(os.environ.get("LSW1_CACHE", Path.home() / ".cache" / "lsw1")) / "tool-cache"


def _cache_path(kind: str, key: str) -> Path:
    digest = hashlib.sha256(key.encode()).hexdigest()[:16]
    return _cache_dir() / f"{kind}-{digest}.json"


def _file_stamp(path: Path) -> list[int] | None:
    try:
        st = path.stat()
        return [st.st_mtime_ns, st.st_size]
    except OSError:
        return None


def _load_cache(path: Path, version: str = _CACHE_VERSION) -> dict | None:
    try:
        data = json.loads(path.read_text())
        if isinstance(data, dict) and data.get("v") == version:
            return data
    except (OSError, ValueError):
        pass
    return None


def _save_cache(path: Path, payload: dict) -> None:
    try:
        path.parent.mkdir(parents=True, exist_ok=True)
        fd, tmp = tempfile.mkstemp(prefix=".tmp-", suffix=".json", dir=path.parent)
        try:
            with os.fdopen(fd, "w") as fh:
                json.dump(payload, fh, separators=(",", ":"))
            os.replace(tmp, path)
        except Exception:
            try:
                os.unlink(tmp)
            except OSError:
                pass
    except OSError:
        pass


def git(*args: str, cwd: Path | None = None) -> str | None:
    try:
        out = subprocess.run(["git", *args], cwd=cwd or ROOT, capture_output=True, text=True, timeout=15)
    except (OSError, subprocess.TimeoutExpired):
        return None
    return out.stdout.strip() if out.returncode == 0 else None


# --- inputs ---------------------------------------------------------------------------------

def load_plan(path: Path | None = None) -> dict:
    path = path or PLAN
    try:
        return tomllib.loads(path.read_text())
    except (OSError, tomllib.TOMLDecodeError) as exc:
        raise PlanError(f"cannot read {path}: {exc}") from exc


def load_report(path: Path | None = None) -> dict:
    if path is None:
        if reason := retail_report.problem(ROOT):
            raise PlanError(f"{reason}; run tools/build-quiet")
        path = REPORT
    try:
        return json.loads(path.read_text())
    except (OSError, ValueError) as exc:
        raise PlanError(f"cannot read {path} ({exc}); run bash build.sh") from exc


def index_report(report: dict) -> dict:
    """{"units": {unit: [fn]}, "by_name": {name: [fn]}, "data": (matched, total)}; fn has name,
    unit, size, matched. Unit names lose the report's `main/` prefix."""
    units: dict[str, list[dict]] = {}
    by_name: dict[str, list[dict]] = {}
    for u in report.get("units", []):
        name = u["name"].removeprefix("main/")
        fns = units.setdefault(name, [])
        for f in u.get("functions", []):
            fn = {"name": f["name"], "unit": name, "size": int(f.get("size") or 0),
                  "matched": float(f.get("fuzzy_match_percent") or 0) >= 100.0}
            fns.append(fn)
            by_name.setdefault(f["name"], []).append(fn)
    m = report.get("measures", {})
    return {"units": units, "by_name": by_name,
            "data": (int(m.get("matched_data") or 0), int(m.get("total_data") or 0))}


def parked_names(plan: dict) -> dict[str, str]:
    return {p["function"]: p.get("reason", "") for p in plan.get("parked", []) if p.get("function")}


def reopened_parks(plan: dict) -> set[str]:
    """Parked functions their item still offers: parked under PARK_FLOOR distinct compiled
    candidates, not retried since, and too far off for the parked-retry lane. A row without a
    `candidates` count stays parked."""
    from sprint_metrics import PARK_FLOOR
    return {p["function"] for p in plan.get("parked", [])
            if p.get("function") and p.get("candidates", PARK_FLOOR) < PARK_FLOOR
            and not p.get("reason", "").startswith(RETRIED)
            and (park_closeness(p.get("reason", "")) or 0) < RETRY_RATIO}


def park_closeness(reason: str) -> float | None:
    """The best N/M ratio a park reason records ("best 45/47", "Best 100/101 ..."), else None."""
    m = (re.search(r"(?i)\bbest\D{0,3}(\d+)\s*/\s*(\d+)", reason)
         or re.search(r"\b(\d+)\s*/\s*(\d+)\b", reason))
    if not m or not int(m[2]) or int(m[1]) > int(m[2]):
        return None
    return int(m[1]) / int(m[2])


def farm_wins(farm: Path | None = None) -> set[str]:
    """Functions the permuter farm matched: a directory with an output-0* (score 0, strict MATCH)."""
    farm = farm or shared_work.farm_dir()
    if not farm.is_dir():
        return set()
    wins: set[str] = set()
    try:
        with os.scandir(farm) as top:
            for d in top:
                if not d.is_dir(follow_symlinks=False):
                    continue
                try:
                    with os.scandir(d.path) as inner:
                        if any(o.name.startswith("output-0") and o.is_dir(follow_symlinks=False) for o in inner):
                            wins.add(d.name)
                except OSError:
                    continue
    except OSError:
        return set()
    return wins


def unmatched(name: str, idx: dict, strict: set[str] | frozenset) -> bool:
    fns = idx["by_name"].get(name, [])
    return bool(fns) and name not in strict and not all(f["matched"] for f in fns)


def farm_item(idx: dict, strict: set[str] | frozenset, wins: set[str]) -> dict:
    """The permuter-wins lane: farm matches not yet ported into the source, smallest first."""
    rows = sorted((idx["by_name"][n][0]["size"], n) for n in wins if unmatched(n, idx, strict))
    return {"id": FARM_ID, "stage": RETRY_STAGE, "units": sorted({f["unit"] for _, n in rows
                                                                 for f in idx["by_name"][n]}),
            "blocked": None, "data": False, "whole_units": False, "retry": True, "farm": True,
            "note": ("permuter farm matches: port each with `python3 tools/permute_review.py NAME --root "
                     f"{shared_work.farm_dir()}`, then verify_fn.py NAME --build --strict-symbols"),
            "functions": [n for _, n in rows], "fn_left": len(rows), "closeness": {n: 1.0 for _, n in rows},
            "bytes_left": sum(s for s, _ in rows), "min_size": min((s for s, _ in rows), default=0),
            "parked": [], "strict_only": [], "closed": not rows}


def farm_backlog(parked: dict[str, str], idx: dict, strict: set[str] | frozenset,
                 farm: Path | None = None, ledger: Path | None = None, prepare: bool = False,
                 explain=None, seeded=True) -> list[str]:
    """Parked functions at RETRY_RATIO or closer for the permuter farm (unmatched, not already a
    farm win), ranked by likely yield (tools/farm_yield.py); resting targets are left out. With
    prepare, refresh and reseed the chosen directories; explain(line) gets one line per target.
    seeded (default: built from src and the ledger) leaves out functions with no candidate."""
    import farm_yield
    farm = farm or shared_work.farm_dir()
    cands = farm_candidates(parked, idx, strict, farm)
    ledger = ledger or shared_work.ledger_dir()
    if seeded is True:
        seeded = default_seeds(ledger)
    chosen = farm_yield.rank(cands, farm, ledger, seeded=seeded or None)
    if prepare:
        farm_yield.prepare(chosen, farm)
    if explain:
        for c in chosen:
            explain(f"{c.tier:9} {c.name}  {c.why}")
        explain(f"{len(chosen)} of {len(cands)} candidates; {len(cands) - len(chosen)} resting or without a candidate")
    return [c.name for c in chosen]


def default_seeds(ledger: Path):
    import farm_yield
    objects = ROOT / "build" / "GL5E4F" / "src"
    return farm_yield.seeds(ROOT / "src", ledger, objects if objects.is_dir() else None)


def farm_candidates(parked: dict[str, str], idx: dict, strict: set[str] | frozenset,
                    farm: Path) -> list[tuple[str, float, int]]:
    """(name, closeness, size) for unmatched parked functions at RETRY_RATIO or closer that the
    farm has not matched yet."""
    wins, cands = farm_wins(farm), []
    for name, reason in parked.items():
        ratio = park_closeness(reason)
        if ratio is None or ratio < RETRY_RATIO or name in wins or not unmatched(name, idx, strict):
            continue
        cands.append((name, ratio, idx["by_name"][name][0]["size"]))
    return cands


def farm_seedless(parked: dict[str, str] | None = None, idx: dict | None = None,
                  strict: set[str] | frozenset | None = None, farm: Path | None = None,
                  ledger: Path | None = None, seeded=None) -> list[str]:
    """Farm candidates that no candidate defines and that are not resting after a failed
    draft, in the farm's order (tools/farm_seed.py drafts them). parked, idx and strict
    default to config/plan.toml and the current report."""
    import farm_yield
    if idx is None:
        report = load_report()
        idx, strict = index_report(report), strict_only(report)
    parked = parked_names(load_plan()) if parked is None else parked
    farm = farm or shared_work.farm_dir()
    ledger = ledger or shared_work.ledger_dir()
    cands = farm_candidates(parked, idx, strict or frozenset(), farm)
    seeded = seeded or default_seeds(ledger)
    return [c.name for c in farm_yield.rank(cands, farm, ledger, seeded=seeded, include_seedless=True)
            if c.tier == "seedless"]


def retry_item(parked: dict[str, str], idx: dict, strict: set[str] | frozenset) -> dict:
    """The parked-retry lane: unmatched parked functions at RETRY_RATIO or closer that were not
    retried yet, closest first."""
    rows = []
    for name, reason in parked.items():
        ratio = park_closeness(reason)
        fns = idx["by_name"].get(name, [])
        if (ratio is None or ratio < RETRY_RATIO or reason.startswith(RETRIED) or name in strict
                or not fns or all(f["matched"] for f in fns)):
            continue
        rows.append((-ratio, fns[0]["size"], name))
    rows.sort()
    return {"id": RETRY_ID, "stage": RETRY_STAGE, "units": sorted({f["unit"] for _, _, n in rows
                                                                  for f in idx["by_name"][n]}),
            "blocked": None, "data": False, "whole_units": False, "retry": True,
            "note": f"parked functions at {RETRY_RATIO:.0%} or closer, one fresh attempt each",
            "functions": [n for _, _, n in rows], "fn_left": len(rows),
            "closeness": {n: round(-r, 3) for r, _, n in rows},
            "bytes_left": sum(s for _, s, _ in rows), "min_size": min((s for _, s, _ in rows), default=0),
            "parked": [], "strict_only": [], "closed": not rows}


# --- evaluation -----------------------------------------------------------------------------

def item_functions(item: dict, idx: dict) -> tuple[list[dict], list[str]]:
    """(the item's report functions, names of its units/functions the report lacks)."""
    fns, missing = [], []
    for unit in item.get("units", []):
        if unit in idx["units"]:
            fns.extend(idx["units"][unit])
        else:
            missing.append(f"unit {unit}")
    for name in item.get("functions", []):
        if name in idx["by_name"]:
            fns.extend(idx["by_name"][name])
        else:
            missing.append(f"function {name}")
    return fns, missing


def data_remaining(report: dict) -> dict[str, int]:
    """Objdiff credits complete data sections. Split .bss at the retail region boundaries."""
    from bss_owners import COMMON_START, SDK_BSS_START

    remaining = {}
    for unit in report.get("units", []):
        for section in unit.get("sections", []):
            name = section["name"]
            if name in (".init", ".text") or section.get("fuzzy_match_percent") == 100:
                continue
            size = int(section["size"])
            if name == ".bss":
                lo = int(section["metadata"]["virtual_address"])
                for region, start, end in (("game", 0, SDK_BSS_START), ("sdk", SDK_BSS_START, COMMON_START),
                                           ("common", COMMON_START, 1 << 32)):
                    key = f".bss/{region}"
                    remaining[key] = remaining.get(key, 0) + max(0, min(lo + size, end) - max(lo, start))
            else:
                remaining[name] = remaining.get(name, 0) + size
    return remaining


def evaluate(plan: dict, report: dict, strict: set[str] | frozenset = frozenset()) -> dict:
    """Per-item and per-stage figures, the current stage and the plan-revision warnings that
    need only the plan and the report (claims and bench runs add more in status()). STRICT names
    the strict-only functions: done for matching, so not targets."""
    idx = index_report(report)
    parked = parked_names(plan)
    reopened = reopened_parks(plan)
    held = parked.keys() - reopened
    ranked = plan.get("order") == "yield"
    sections = data_remaining(report) if ranked else {}
    used_sections, item_ids = set(), set()
    stages, covered, warnings = [], set(), []
    for stage in plan.get("stage", []):
        items = []
        for item in stage.get("item", []):
            rec = {"id": item["id"], "stage": stage["id"], "units": list(item.get("units", [])),
                   "blocked": item.get("blocked"), "note": item.get("note"), "data": bool(item.get("data")),
                   "whole_units": bool(item.get("units"))}
            if ranked:
                if rec["id"] in item_ids or rec["id"] in (FARM_ID, RETRY_ID):
                    warnings.append(f"duplicate or reserved item id {rec['id']}")
                item_ids.add(rec["id"])
                rec["bytes_per_hour"] = stage["bytes_per_hour"]
            if item.get("sections"):
                keys = item["sections"]
                if used_sections.intersection(keys) or len(set(keys)) != len(keys):
                    warnings.append(f"item {item['id']} repeats a data section")
                used_sections.update(keys)
                left_bytes = sum(sections.get(key, 0) for key in keys)
                rec.update(data=True, functions=[], fn_left=0, bytes_left=left_bytes, min_size=0,
                           parked=[], strict_only=[], closed=left_bytes == 0)
            elif rec["data"]:
                matched, total = idx["data"]
                rec.update(functions=[], fn_left=0, bytes_left=total - matched, min_size=0, parked=[], strict_only=[],
                           closed=total > 0 and matched >= total)
            else:
                fns, missing = item_functions(item, idx)
                for f in fns:
                    key = (f["unit"], f["name"])
                    if ranked and key in covered:
                        warnings.append(f"function {f['name']} is in multiple items")
                    covered.add(key)
                left = [f for f in fns if not f["matched"]]
                todo = [f for f in left if f["name"] not in held and f["name"] not in strict]
                rec.update(functions=[f["name"] for f in todo], fn_left=len(todo),
                           strict_only=sorted({f["name"] for f in left if f["name"] in strict
                                               and f["name"] not in held}),
                           bytes_left=sum(f["size"] for f in todo),
                           min_size=min((f["size"] for f in todo), default=0),
                           parked=sorted({f["name"] for f in left if f["name"] in held}),
                           reopened=sorted({f["name"] for f in todo if f["name"] in reopened}),
                           units=rec["units"] or sorted({f["unit"] for f in fns}), closed=not todo)
                if ranked:
                    rec.update(fn_left=len(left), bytes_left=sum(f["size"] for f in left), closed=not left)
                    if left and not todo and not rec["blocked"]:
                        rec["blocked"] = "all remaining functions need a new park or promotion hypothesis"
                for m in missing:
                    warnings.append(f"item {item['id']} names {m}, which the report lacks")
            items.append(rec)
        stages.append({"id": stage["id"], "title": stage.get("title", ""), "items": items,
                       **({k: stage[k] for k in ("bytes_per_hour", "gate", "exit", "reorder")} if ranked else {}),
                       "alongside": bool(stage.get("alongside")),
                       "closed": all(i["closed"] for i in items),
                       "fn_left": sum(i["fn_left"] for i in items),
                       "bytes_left": sum(i["bytes_left"] for i in items),
                       "data": any(i["data"] for i in items)})
    uncovered: dict[str, int] = {}
    for unit, fns in idx["units"].items():
        for f in fns:
            if not f["matched"] and (unit, f["name"]) not in covered:
                uncovered[unit] = uncovered.get(unit, 0) + 1
    for unit, n in sorted(uncovered.items()):
        warnings.append(f"{n} unmatched function(s) of {unit} are in no item")
    if ranked:
        for key in sorted(sections.keys() - used_sections):
            if sections[key]:
                warnings.append(f"data section {key} is in no item")
        measures = report["measures"]
        for kind in ("code", "data"):
            expected = int(measures["total_" + kind]) - int(measures.get("matched_" + kind, 0))
            planned = sum(i["bytes_left"] for s in stages for i in s["items"] if i["data"] == (kind == "data"))
            if planned != expected:
                warnings.append(f"{kind} coverage {planned:,} B differs from retail {expected:,} B")
    current = (next((s for s in stages if not s["closed"] and not s["alongside"]), None)
               or next((s for s in stages if not s["closed"]), None))
    if ranked:
        current = max((s for s in stages if open_items(s)), key=lambda s: s["bytes_per_hour"], default=None)
    retry, wins = retry_item(parked, idx, strict), farm_item(idx, strict, farm_wins())
    retry_stage = {"id": RETRY_STAGE, "title": "Parked near misses (retry lane)", "items": [wins, retry],
                   "alongside": False, "retry": True, "closed": retry["closed"] and wins["closed"],
                   "fn_left": retry["fn_left"] + wins["fn_left"],
                   "bytes_left": retry["bytes_left"] + wins["bytes_left"], "data": False}
    if not ranked:
        stages.append(retry_stage)
    return {"revision": plan.get("revision"), "stages": stages, "current": current["id"] if current else None,
            "warnings": warnings, "parked": parked, "order": plan.get("order"),
            "views": [retry_stage] if ranked else [], "retry_bytes_per_hour": plan.get("retry_bytes_per_hour", 0)}


def find_item(state: dict, item_id: str) -> dict | None:
    return next((i for s in state["stages"] + state.get("views", []) for i in s["items"] if i["id"] == item_id), None)


def stage_of(state: dict, stage_id: str | None) -> dict | None:
    return next((s for s in state["stages"] + state.get("views", []) if s["id"] == stage_id), None)


# --- claims ---------------------------------------------------------------------------------

def claims_dir(root: Path | None = None) -> Path:
    common = git("rev-parse", "--path-format=absolute", "--git-common-dir", cwd=root or ROOT)
    return Path(common or (root or ROOT) / ".git") / CLAIMS


def current_branch(root: Path | None = None) -> str:
    return git("branch", "--show-current", cwd=root or ROOT) or ""


def claim(item_id: str, root: Path | None = None, now: float | None = None) -> Path:
    """Record this checkout's claim on ITEM_ID; returns the record path."""
    root = (root or ROOT).resolve()
    path = claims_dir(root) / f"{item_id}.json"
    path.parent.mkdir(parents=True, exist_ok=True)
    record = {"item": item_id, "branch": current_branch(root), "worktree": str(root),
              "head": git("rev-parse", "HEAD", cwd=root), "time": round(now or time.time())}
    path.write_text(json.dumps(record, indent=2) + "\n")
    return path


def release(item_id: str, root: Path | None = None) -> bool:
    path = claims_dir(root) / f"{item_id}.json"
    if path.is_file():
        path.unlink()
        return True
    return False


def finish_claims(root: Path | None = None, now: float | None = None) -> list[str]:
    """Mark this checkout's claim records finished (run by sprint_finish.py); the items they
    name. A finished record then holds only while the branch has an open PR."""
    root = (root or ROOT).resolve()
    d, done = claims_dir(root), []
    for path in sorted(d.glob("*.json")) if d.is_dir() else []:
        try:
            rec = json.loads(path.read_text())
        except (OSError, ValueError):
            continue
        if rec.get("worktree") != str(root) or rec.get("finished"):
            continue
        rec["finished"] = round(now or time.time())
        path.write_text(json.dumps(rec, indent=2) + "\n")
        done.append(rec.get("item") or path.stem)
    return done


def record_stale(rec: dict, root: Path | None = None, open_heads: set[str] | None = None,
                 now: float | None = None) -> str | None:
    """Why a claim record no longer holds, or None while it does. OPEN_HEADS are the head
    branches of open PRs, None when GitHub was not asked."""
    tree = rec.get("worktree")
    if not tree or not Path(tree).exists():
        return f"worktree {tree} is gone"
    now = now or time.time()
    if rec.get("finished"):
        hours = (now - rec["finished"]) / 3600
        if hours > FINISHED_HOURS:
            return f"finished {hours:.1f} h ago"
        if open_heads is not None and rec.get("branch") not in open_heads:
            return "finished with no open PR"
    elif rec.get("time") and (now - rec["time"]) / 3600 > CLAIM_HOURS:
        return f"expired: claimed {(now - rec['time']) / 3600:.1f} h ago and never finished"
    branch = rec.get("branch")
    if not branch:
        return None
    tip = git("rev-parse", "--verify", "-q", f"refs/heads/{branch}", cwd=root)
    if tip is None:
        return f"branch {branch} is gone"
    # A fresh branch is an ancestor of origin/main before its first commit; only commits made
    # after the claim and then merged end it.
    if tip != rec.get("head") and git("merge-base", "--is-ancestor", tip, "origin/main", cwd=root) is not None:
        return f"branch {branch} is merged into origin/main"
    return None


def read_records(root: Path | None = None, open_heads: set[str] | None = None,
                 now: float | None = None) -> list[dict]:
    out = []
    d = claims_dir(root)
    for path in sorted(d.glob("*.json")) if d.is_dir() else []:
        try:
            rec = json.loads(path.read_text())
        except (OSError, ValueError):
            continue
        rec.setdefault("item", path.stem)
        rec["path"] = str(path)
        rec["stale"] = record_stale(rec, root, open_heads, now)
        out.append(rec)
    return out


def _active_prefixed_branches(prefix: str, remote: bool = True, include_current: bool = False) -> set[str]:
    heads: set[str] = set(pr_ownership.unmerged_branches(ROOT, prefix))
    if remote:
        heads.update(pr_ownership.open_pr_heads(ROOT) or ())
    cur = pr_ownership.current_branch(ROOT)
    return {h[len(prefix):] for h in heads if h.startswith(prefix) and (include_current or h != cur)}


def plan_branches(remote: bool = True) -> dict[str, str]:
    """{item: source} for unmerged local/origin branches and open PRs named t3/plan-ITEM;
    the current branch is included (it is "mine")."""
    return {name: "branch or PR" for name in _active_prefixed_branches(PLAN_PREFIX, remote=remote, include_current=True)}


@pr_ownership.snapshot()
def claims(state: dict, remote: bool = True, root: Path | None = None, records: list[dict] | None = None,
           branches: dict[str, str] | None = None, sprints: set[str] | None = None) -> dict:
    """{"items": {item: {"by", "mine"}}, "stale": [records]} from claim records, t3/plan-* branches
    and PRs, and legacy t3/sprint-* branches owning one of an item's units."""
    root = (root or ROOT).resolve()
    me = str(root)
    branch = pr_ownership.current_branch(root) if root == ROOT.resolve() else current_branch(root)
    records = read_records(root, pr_ownership.open_pr_heads(root) if remote else None) if records is None else records
    branches = plan_branches(remote) if branches is None else branches
    if sprints is None:
        sprints = _active_prefixed_branches("t3/sprint-", remote=remote, include_current=False)
    out: dict[str, dict] = {}
    stale = []

    def add(item, by, mine):
        cur = out.get(item)
        if cur is None or (mine and not cur["mine"]):
            out[item] = {"by": by, "mine": mine}
    # Keep finished claims for ownership, but route this checkout to its unfinished claim first.
    for rec in sorted(records, key=lambda rec: bool(rec.get("finished"))):
        if rec.get("stale"):
            stale.append(rec)
            continue
        mine = rec.get("worktree") == me
        add(rec["item"], f"{rec.get('branch') or '?'} ({rec.get('worktree')})", mine)
    if branch.startswith(PLAN_PREFIX):
        add(branch[len(PLAN_PREFIX):], f"current branch {branch}", True)
    for item, src in branches.items():
        add(item, f"{PLAN_PREFIX}{item} {src}", branch == PLAN_PREFIX + item)
    if sprints:
        import next_target as nt
        whole = [i for s in state["stages"] for i in s["items"] if i["whole_units"]]
        units = frozenset(u for i in whole for u in i["units"])
        for i in whole:
            for u in i["units"]:
                if nt.owned_by_sprint(u, sprints, units):
                    add(i["id"], f"t3/sprint-* owns {u}", False)
    return {"items": out, "stale": stale}


def mine(cl: dict) -> str | None:
    return next((item for item, c in cl["items"].items() if c["mine"]), None)


def taken(cl: dict, item_id: str) -> bool:
    c = cl["items"].get(item_id)
    return bool(c and not c["mine"])


def open_items(stage: dict) -> list[dict]:
    return [i for i in stage["items"] if not i["closed"] and not i["blocked"]]


def next_item(state: dict, cl: dict) -> dict | None:
    """{"item", "stage", "lookahead"} or None: see the module docstring. This checkout's own
    claimed item comes first while it is open."""
    own = mine(cl)
    if own:
        item = find_item(state, own)
        if item and not item["closed"]:
            return {"item": item, "stage": item["stage"], "lookahead": False, "mine": True}
    active = active_items(state, cl)
    if not active:
        return None
    item, lookahead = active[0]
    return {"item": item, "stage": item["stage"], "lookahead": lookahead, "mine": False}


QUICK_SIZE = 0x180  # bytes: kickoff's HARD_SIZE; a smaller function can match in one pass


def quick(item: dict) -> bool:
    """The item has a function left under QUICK_SIZE (or is the data item)."""
    return bool(item.get("data")) or 0 < item.get("min_size", 0) < QUICK_SIZE


def active_items(state: dict, cl: dict) -> list[tuple[dict, bool]]:
    """[(item, lookahead)] for every open, unblocked, unclaimed item, best first. Stages are a
    priority, not a gate: an unattended run that plateaus on a large function parks it and moves
    on, so quick work anywhere beats a large function of the current stage. Tiers, each in plan
    order: quick items of the alongside and current stages; quick items of later stages; the
    parked-retry lane; the rest of the alongside and current stages; the rest of later stages.
    The permuter-wins item, when open, comes before all of them."""
    if state.get("order") == "yield":
        items = [i for stage in state["stages"] + state["views"] for i in open_items(stage)
                 if not taken(cl, i["id"])]
        items.sort(key=lambda i: (bool(i.get("farm")), i.get("bytes_per_hour", state["retry_bytes_per_hour"])),
                   reverse=True)
        return [(i, False) for i in items]
    now, later, retry, seen_current = [], [], [], False
    for stage in state["stages"]:
        if stage["closed"]:
            continue
        free = [i for i in open_items(stage) if not taken(cl, i["id"])]
        if stage.get("retry"):
            retry += free
        elif not seen_current and (stage["alongside"] or stage["id"] == state["current"]):
            now += free
        else:
            later += free
        seen_current = seen_current or stage["id"] == state["current"]
    wins = [i for i in retry if i.get("farm")]
    retry = [i for i in retry if not i.get("farm")]
    tiers = ([(i, False) for i in wins] + [(i, False) for i in now if quick(i)] + [(i, True) for i in later if quick(i)]
             + [(i, False) for i in retry]
             + [(i, False) for i in now if not quick(i)] + [(i, True) for i in later if not quick(i)])
    return tiers


SHORT_BUDGET = 30  # minutes: a run this short cannot finish a strict-only unit or a retried near miss


def short_items(state: dict, cl: dict) -> list[tuple[dict, bool]]:
    """active_items() a short run can finish, best first: permuter-farm ports, then the other
    items smallest unparked function first. Drops the data item, which advances only through the
    strict-only lane, and the parked-retry lane, whose near misses already took one full pass.
    Hillclimb's 15-minute runs of 2026-12-02 finished no-change on exactly those two and on
    terrain-2's single 7,100-byte function."""
    rows = [(i, la) for i, la in active_items(state, cl)
            if not i["data"] and (i.get("farm") or not i.get("retry"))]
    return sorted(rows, key=lambda r: (not r[0].get("farm"), r[0]["min_size"]))


def batch_items(state: dict, cl: dict, n: int) -> list[tuple[dict, bool]]:
    """Up to N distinct free items for parallel children, one item each, in active_items() order."""
    return active_items(state, cl)[:n]


# --- bench yield ----------------------------------------------------------------------------

def bench_records() -> list[dict]:
    try:
        import sprint_bench as sb
    except Exception:
        return []
    # Respect mocks of sprint_bench.compare in unit tests.
    if getattr(sb.compare, "__module__", "") != "sprint_bench":
        try:
            return sb.compare()
        except Exception:
            return []
    directory = sb.cache_dir()
    if not directory.is_dir():
        return []
    files: dict[str, tuple[int, int, str]] = {}
    try:
        with os.scandir(directory) as it:
            for entry in it:
                if not entry.name.endswith(".json") or entry.name.startswith("."):
                    continue
                try:
                    st = entry.stat()
                except OSError:
                    continue
                files[entry.name] = (st.st_mtime_ns, st.st_size, entry.path)
    except OSError:
        return []
    cpath = _cache_path("bench-records", str(directory.resolve()))
    cached = _load_cache(cpath) or {}
    entries = cached.get("files") if isinstance(cached.get("files"), dict) else {}
    new_entries: dict[str, list] = {}
    rows: list[dict] = []
    dirty = len(entries) != len(files)
    for name, (mtime_ns, size, abspath) in sorted(files.items()):
        prev = entries.get(name)
        if prev and prev[0] == mtime_ns and prev[1] == size:
            rec = prev[2]
        else:
            dirty = True
            try:
                raw = json.loads(Path(abspath).read_text())
            except (OSError, ValueError):
                continue
            rec = {k: raw.get(k) for k in sb.COMPARE_KEYS}
        new_entries[name] = [mtime_ns, size, rec]
        rows.append(rec)
    if dirty:
        _save_cache(cpath, {"v": _CACHE_VERSION, "files": new_entries})
    return sorted(rows, key=lambda r: r.get("started_at") or 0)


def stage_yield(state: dict, records: list[dict]) -> dict[str, dict]:
    """{stage: {runs, zero (runs that matched nothing), verified, verified_bytes, active_hours, fn_per_hour, bytes_per_hour}} over
    finished bench runs that carry an item id."""
    out: dict[str, dict] = {}
    for rec in records:
        item = find_item(state, rec.get("item") or "")
        if not item or not rec.get("active_seconds") or rec.get("new_verified") is None:
            continue
        y = out.setdefault(item["stage"], {"runs": 0, "zero": 0, "verified": 0, "verified_bytes": 0,
                                           "active_hours": 0.0})
        y["runs"] += 1
        y["zero"] += not rec["new_verified"]
        y["verified"] += rec["new_verified"] or 0
        y["verified_bytes"] += rec.get("new_verified_bytes") or 0
        y["active_hours"] += rec["active_seconds"] / 3600
    for y in out.values():
        y["fn_per_hour"] = y["verified"] / y["active_hours"]
        y["bytes_per_hour"] = y["verified_bytes"] / y["active_hours"]
    return out


# --- the joined view ------------------------------------------------------------------------

def strict_only(report: dict) -> set[str]:
    """Strict-only names for the built report; empty when the check cannot run."""
    try:
        import strict_gap
        return strict_gap.verified(REPORT, report)
    except Exception as exc:  # a missing build object must not stop the plan
        print(f"warning: strict-only check skipped ({exc})", file=sys.stderr)
        return set()


def _fn_meta_from_report(report: dict) -> tuple[list[str], dict[str, list]]:
    """(sorted 100%-matched names, {name: [unit, size, fuzzy_pct]} for below-100% functions)."""
    by_name: dict[str, list[tuple[str, int, float]]] = {}
    for u in report.get("units", []):
        unit = u["name"].removeprefix("main/")
        for f in u.get("functions", []):
            by_name.setdefault(f["name"], []).append(
                (unit, int(f.get("size") or 0), float(f.get("fuzzy_match_percent") or 0.0))
            )
    matched: list[str] = []
    meta: dict[str, list] = {}
    for name, rows in by_name.items():
        if all(pct >= 100.0 for _, _, pct in rows):
            matched.append(name)
        else:
            unit, size, pct = rows[0]
            meta[name] = [unit, size, round(pct, 2)]
    matched.sort()
    return matched, meta


def evaluated_bundle(check_report: bool = True) -> dict:
    """Stat-validated cached evaluation for the checkout's default PLAN and REPORT.

    Checks Ninja report freshness unless CHECK_REPORT is False (caller already checked).
    Invalidated whenever config/plan.toml, build/GL5E4F/report.json, strict_verified.json,
    or permuter farm wins change.
    """
    if check_report:
        if reason := retail_report.problem(ROOT):
            raise PlanError(f"{reason}; run tools/build-quiet")
    plan_stamp = _file_stamp(PLAN)
    report_stamp = _file_stamp(REPORT)
    strict_cache_path = REPORT.parent / "strict_verified.json"
    strict_stamp = _file_stamp(strict_cache_path)
    wins = sorted(farm_wins())
    cpath = _cache_path("plan-eval", f"{PLAN.resolve()}|{REPORT.resolve()}")
    if plan_stamp and report_stamp and strict_stamp:
        cached = _load_cache(cpath)
        if (cached and cached.get("plan_stamp") == plan_stamp
                and cached.get("report_stamp") == report_stamp
                and cached.get("strict_stamp") == strict_stamp
                and cached.get("wins") == wins):
            return {
                "state": cached["state"],
                "measures": dict(cached.get("measures") or {}),
                "matched": set(cached.get("matched") or ()),
                "fn_meta": cached.get("fn_meta") or {},
                "strict": set(cached.get("strict") or ()),
                "park_rows": cached.get("park_rows") or {},
            }
    report = load_report(REPORT)
    plan_cfg = load_plan(PLAN)
    strict = strict_only(report)
    state = evaluate(plan_cfg, report, strict)
    matched, fn_meta = _fn_meta_from_report(report)
    park_rows = {p["function"]: p for p in plan_cfg.get("parked", []) if p.get("function")}
    measures = dict(report.get("measures") or {})
    strict_stamp = _file_stamp(strict_cache_path)
    if plan_stamp and report_stamp and strict_stamp:
        _save_cache(cpath, {
            "v": _CACHE_VERSION,
            "plan_stamp": plan_stamp,
            "report_stamp": report_stamp,
            "strict_stamp": strict_stamp,
            "wins": wins,
            "state": state,
            "measures": measures,
            "matched": matched,
            "fn_meta": fn_meta,
            "strict": sorted(strict),
            "park_rows": park_rows,
        })
    return {
        "state": copy.deepcopy(state),
        "measures": measures,
        "matched": set(matched),
        "fn_meta": fn_meta,
        "strict": set(strict),
        "park_rows": park_rows,
    }


def status(remote: bool = True, plan: dict | None = None, report: dict | None = None,
           cl: dict | None = None, records: list[dict] | None = None,
           strict: set[str] | None = None, check_report: bool = True) -> dict:
    """STRICT defaults to the built report's strict-only set, or none for a given REPORT."""
    use_cache = (plan is None and report is None and strict is None
                 and getattr(load_report, "__module__", "") == __name__
                 and getattr(load_plan, "__module__", "") == __name__
                 and getattr(strict_only, "__module__", "") == __name__)
    if use_cache:
        bundle = evaluated_bundle(check_report=check_report)
        state = bundle["state"]
    else:
        if report is None:
            report = load_report()
            strict = strict_only(report) if strict is None else strict
        state = evaluate(plan if plan is not None else load_plan(), report, strict or frozenset())
    cl = claims(state, remote=remote) if cl is None else cl
    records = bench_records() if records is None else records
    state["claims"] = cl
    state["next"] = next_item(state, cl)
    state["mine"] = mine(cl)
    if state["current"] and not active_items(state, cl):
        state["warnings"].append("no open item is free (what is left is claimed, parked or blocked)")
    state["yield"] = stage_yield(state, records)
    return state


def target_item(state: dict) -> dict | None:
    """This checkout's claimed item, else the next item."""
    if state.get("mine"):
        # A dispatch can retain earlier claims until verification while working a later item.
        try:
            baseline = json.loads((ROOT / "work" / "sprint_baseline.json").read_text())
            active = baseline.get("unattended", {}).get("active") or {}
        except (OSError, ValueError):
            active = {}
        claim = state.get("claims", {}).get("items", {}).get(active.get("item"), {})
        if claim.get("mine"):
            item = find_item(state, active["item"])
            if item:
                return item
        item = find_item(state, state["mine"])
        if item:
            return item
    return state["next"]["item"] if state.get("next") else None


def functions_for(item_id: str, state: dict | None = None) -> list[str]:
    """ITEM_ID's unmatched, unparked function names."""
    if state is None:
        report = load_report()
        state = evaluate(load_plan(), report, strict_only(report))
    item = find_item(state, item_id)
    if item is None:
        raise PlanError(f"no item {item_id} in {PLAN.relative_to(ROOT)}")
    return list(item["functions"])


def plan_targets(remote: bool = False, state: dict | None = None) -> dict:
    """{"item": id or None, "mine": bool, "functions": [...], "stage": [names of the current
    stage's open items]}: the default target set for other tools. Never raises; an unreadable
    plan or report gives an empty set with an "error"."""
    try:
        state = state or status(remote=remote, records=[])
    except PlanError as exc:
        return {"item": None, "mine": False, "functions": [], "stage": [], "error": str(exc)}
    item = target_item(state)
    cur = stage_of(state, item["stage"] if item else state["current"])
    stage = [n for i in (open_items(cur) if cur else []) for n in i["functions"]]
    return {"item": item["id"] if item else None, "stage_id": cur["id"] if cur else None,
            "mine": bool(item and item["id"] == state.get("mine")),
            "functions": list(item["functions"]) if item else [], "stage": stage}


# --- CLI ------------------------------------------------------------------------------------

def warning_lines(state: dict) -> list[str]:
    return [f"plan needs revision: {w}" for w in state["warnings"]]


def describe_next(state: dict) -> str:
    nxt = state["next"]
    if not nxt:
        return "no recommendable item"
    i = nxt["item"]
    tag = (" (yours)" if nxt.get("mine") else " (farm port)" if i.get("farm")
           else " (retry lane: parked near misses, closest first)" if i.get("retry")
           else " (later stage: quick work ahead of the current stage's large functions)" if nxt["lookahead"] else "")
    left = (f"{i['bytes_left']:,} data bytes left" if i["data"]
            else f"{i['fn_left']} functions, {i['bytes_left']:,} bytes left")
    return f"stage {nxt['stage']}, item {i['id']}{tag}: {left}"


def print_status(state: dict) -> None:
    print(f"Plan revision {state['revision']} (config/plan.toml); current stage: {state['current'] or 'none'}")
    print(f"\n{'stage':<20}{'items':>6}{'open':>6}{'fn left':>9}{'bytes left':>12}  state")
    for s in state["stages"]:
        n_open = sum(1 for i in s["items"] if not i["closed"])
        mark = "closed" if s["closed"] else ("current" if s["id"] == state["current"]
                                             else "alongside" if s["alongside"] else "retry lane" if s.get("retry")
                                             else "")
        mark += " (data bytes)" if s["data"] else ""
        print(f"{s['id']:<20}{len(s['items']):>6}{n_open:>6}{s['fn_left']:>9}{s['bytes_left']:>12,}  {mark}")
    if state.get("order") == "yield":
        print("\nExpected counted B/h and next gate")
        for stage in state["stages"]:
            print(f"  {stage['id']:<18} {stage['bytes_per_hour']:>8,}  {stage['gate']}")
    shown = [s for s in state["stages"] if not s["closed"] and s["alongside"]
             and state["stages"].index(s) < state["stages"].index(stage_of(state, state["current"]))]
    retry = [s for s in state["stages"] if s.get("retry") and not s["closed"]]
    for cur in shown + [s for s in [stage_of(state, state["current"])] if s] + retry:
        print(f"\nStage {cur['id']} ({cur['title']}{', alongside' if cur['alongside'] else ''}):")
        print(f"  {'item':<18}{'fn left':>8}{'bytes left':>12}  claim")
        for i in cur["items"]:
            c = state["claims"]["items"].get(i["id"])
            if i["closed"]:
                who = "closed"
            elif i["blocked"]:
                who = f"blocked: {i['blocked']}"
            elif c:
                who = ("mine: " if c["mine"] else "claimed: ") + c["by"]
            else:
                who = "-"
            extra = f" ({len(i['parked'])} parked)" if i["parked"] else ""
            extra += f" ({len(i['strict_only'])} strict-only)" if i.get("strict_only") else ""
            print(f"  {i['id']:<18}{i['fn_left']:>8}{i['bytes_left']:>12,}  {who}{extra}")
    for rec in state["claims"]["stale"]:
        print(f"stale claim ignored: {rec['item']} ({rec['stale']}; {rec['path']})")
    print(f"\nNext: {describe_next(state)}")
    if state["next"]:
        print(f"  python3 tools/kickoff.py --start --item {state['next']['item']['id']} --model MODEL")
    for line in warning_lines(state):
        print(line)
    print("\nYield per stage (finished item bench runs):")
    if not state["yield"]:
        print("  no measurement yet (kickoff.py --start --item ID opens a bench run)")
    for sid, y in state["yield"].items():
        print(f"  {sid}: {y['runs']} run(s) ({y.get('zero', 0)} matched nothing), {y['verified']} fn / {y['verified_bytes']:,} B in "
              f"{y['active_hours']:.1f} active h = {y['fn_per_hour']:.1f} fn/h, {y['bytes_per_hour']:,.0f} B/h")


def jsonable(state: dict) -> dict:
    out = dict(state)
    out["claims"] = {"items": state["claims"]["items"], "stale": state["claims"]["stale"]}
    return out


def _compact_item(item: dict, max_fns: int = 0) -> dict:
    out = {k: item[k] for k in ("id", "stage", "fn_left", "bytes_left", "min_size", "closed",
                                "blocked", "data", "bytes_per_hour", "note", "retry", "farm")
           if k in item and item[k] is not None}
    out["units_count"] = len(item.get("units", []))
    out["target_count"] = len(item.get("functions", []))
    out["parked_count"] = len(item.get("parked", []))
    out["reopened_count"] = len(item.get("reopened", []))
    out["strict_only_count"] = len(item.get("strict_only", []))
    if max_fns > 0 and item.get("functions"):
        fns = item["functions"]
        out["functions"] = fns[:max_fns]
        if len(fns) > max_fns:
            out["functions_omitted"] = f"{len(fns) - max_fns} more; use --item {item['id']} --json or --full"
    return out


def compact_json(state: dict) -> dict:
    """Bounded JSON summary for `plan.py --json` (~6 KB instead of 177 KB). Use `--full` for all."""
    def compact_stages(stages):
        return [{k: s[k] for k in ("id", "title", "bytes_per_hour", "gate", "exit", "reorder",
                                   "alongside", "retry", "closed", "fn_left", "bytes_left", "data")
                 if k in s}
                | {"items": [_compact_item(i) for i in s["items"]]}
                for s in stages]

    nxt = state.get("next")
    compact_next = (dict(nxt, item=_compact_item(nxt["item"], max_fns=10)) if nxt else None)
    return {
        "revision": state.get("revision"),
        "order": state.get("order"),
        "current": state.get("current"),
        "mine": state.get("mine"),
        "next": compact_next,
        "claims": {"items": state["claims"]["items"], "stale": state["claims"]["stale"]},
        "warnings": state.get("warnings", []),
        "yield": state.get("yield", {}),
        "stages": compact_stages(state.get("stages", [])),
        "views": compact_stages(state.get("views", [])),
        "parked_count": len(state.get("parked", {})),
        "omitted": "parked entries and full item function lists omitted; use --item ID --json, --park-show FN, or --full",
    }


def parse_park_reason(reason: str) -> dict:
    """Split a [[parked]] reason string into best score, hypothesis summary and next idea."""
    text = (reason or "").strip()
    retried = text.startswith(RETRIED)
    body = text[len(RETRIED):].strip() if retried else text
    m = re.search(r"(?i)\bnext\s*:\s*", body)
    if m:
        hypothesis = body[:m.start()].rstrip(" ;.")
        next_idea = body[m.end():].strip()
    else:
        hypothesis = body
        next_idea = ""
    best_m = (re.search(r"(?i)\bbest\D{0,3}(\d+\s*/\s*\d+)", body)
              or re.search(r"\b(\d+\s*/\s*\d+)\b", body))
    best = best_m.group(1).replace(" ", "") if best_m else None
    return {
        "best": best,
        "closeness": park_closeness(text),
        "retried": retried,
        "hypothesis": hypothesis,
        "next_idea": next_idea,
    }


def _truncate(text: str, width: int) -> str:
    text = " ".join((text or "").split())
    if len(text) <= width:
        return text
    return text[:width - 1].rstrip() + "…"


def park_entries(names: list[str], path: Path | None = None) -> dict[str, dict]:
    """Return {fn: row_dict + parsed fields} for requested parked names from config/plan.toml."""
    rows = {p["function"]: p for p in load_plan(path).get("parked", []) if p.get("function")}
    out: dict[str, dict] = {}
    for name in dict.fromkeys(names):
        row = rows.get(name)
        if row is not None:
            parsed = parse_park_reason(row.get("reason", ""))
            out[name] = dict(row, parsed=parsed)
    return out


def _pct(ratio: float, exact: int | None = None, target: int | None = None) -> str:
    if exact is not None and target is not None and exact < target and ratio >= 0.995:
        return f"{ratio * 100:.1f}%"
    if ratio >= 0.995 and ratio < 1.0:
        return f"{ratio * 100:.1f}%"
    return f"{ratio:.0%}"


def item_targets(item: dict, state: dict, fn_meta: dict[str, list] | None = None,
                 sweep_rows: list[dict] | None = None, sweep_dir: Path | None = None,
                 ledger_seeds: dict[str, dict] | None = None, defined: set[str] | None = None,
                 farm_dir: Path | None = None) -> list[dict]:
    """Enriched, cheapest-first target list for a code item: source path, best saved seed & score,
    and park hypothesis/next idea. Sweep strict matches are placed last."""
    sweep_by = {r["name"]: r for r in sweep_rows or [] if r.get("name")}
    parked_map = state.get("parked") or {}
    reopened_set = set(item.get("reopened") or ())
    closeness_map = item.get("closeness") or {}
    farm = farm_dir or (shared_work.farm_dir() if item.get("farm") else None)
    entries = []
    for idx_pos, name in enumerate(item.get("functions") or []):
        meta = (fn_meta or {}).get(name)
        srow = sweep_by.get(name)
        lseed = (ledger_seeds or {}).get(name)
        unit = (meta[0] if meta else None) or (srow.get("unit") if srow else None) or (lseed.get("unit") if lseed else None)
        size = (int(meta[1]) if meta else 0) or (int(srow.get("size") or 0) if srow else 0)
        obj_pct = meta[2] if meta else None
        source = (srow.get("source") if srow else None) or (f"src/{unit}.c" if unit else None)
        source_exists = bool(source and (ROOT / source).is_file())
        in_src = bool(defined is not None and name in defined)
        park_reason = parked_map.get(name)
        park = parse_park_reason(park_reason) if park_reason else None

        # Determine best saved seed and score across farm, sweep, ledger, src, and park note.
        seed = {"kind": "none", "label": "none", "path": None, "ratio": 0.0, "exact": None, "target": None}
        candidates: list[tuple[float, int, dict]] = []
        if item.get("farm") and farm and (farm / name).is_dir():
            win_dir = next((p for p in sorted((farm / name).glob("output-0*")) if p.is_dir()), None)
            if win_dir:
                candidates.append((1.01, 4, {"kind": "farm", "label": f"farm score 0 ({win_dir.name})",
                                             "path": str(win_dir), "ratio": 1.0, "exact": None, "target": None}))
        if srow and srow.get("verdict") in ("MATCH", "MISMATCH"):
            sc = float(srow["closeness"]) if srow.get("closeness") is not None else (
                srow["exact"] / srow["target"] if srow.get("target") else 0.0)
            draft_path = (sweep_dir / name / "sweep_draft.c") if sweep_dir else None
            rel_draft = (str(draft_path.relative_to(ROOT))
                         if draft_path and draft_path.is_file() and ROOT in draft_path.parents
                         else (str(draft_path) if draft_path and draft_path.is_file() else None))
            ex, tot = srow.get("exact"), srow.get("target")
            score_txt = f"{ex}/{tot} ({_pct(sc, ex, tot)})" if ex is not None and tot else _pct(sc)
            candidates.append((sc, 3 if rel_draft else 1, {
                "kind": "sweep", "label": f"sweep {score_txt}", "path": rel_draft,
                "ratio": sc, "exact": ex, "target": tot, "verdict": srow.get("verdict"),
            }))
        if lseed:
            lr = float(lseed["ratio"])
            candidates.append((lr, 2, {
                "kind": "ledger", "label": f"ledger {lseed['exact']}/{lseed['target']} ({_pct(lr, lseed['exact'], lseed['target'])})",
                "path": lseed["path"], "ratio": lr, "exact": lseed["exact"], "target": lseed["target"],
                "verdict": lseed.get("verdict"), "hypothesis": lseed.get("hypothesis") or "",
                "src_keys": lseed.get("src_keys") or [],
            }))
        if in_src:
            sr = (obj_pct / 100.0) if obj_pct is not None else 0.0
            lbl = f"in src ({obj_pct:.1f}% objdiff)" if obj_pct is not None else "in src"
            candidates.append((sr, 2, {
                "kind": "src", "label": lbl, "path": source, "ratio": sr, "exact": None, "target": None,
            }))
        if park and park.get("closeness") is not None:
            pr = float(park["closeness"])
            candidates.append((pr, 0, {
                "kind": "park", "label": f"park {park['best']} ({_pct(pr)})", "path": None,
                "ratio": pr, "exact": None, "target": None,
            }))
        elif name in closeness_map:
            cr = float(closeness_map[name])
            candidates.append((cr, 0, {
                "kind": "park", "label": f"park ({_pct(cr)})", "path": None,
                "ratio": cr, "exact": None, "target": None,
            }))
        if candidates:
            candidates.sort(key=lambda c: (c[0], c[1]), reverse=True)
            seed = candidates[0][2]

        sweep_match = bool(srow and srow.get("verdict") == "MATCH")
        best_ratio = max((c[0] for c in candidates), default=0.0)
        entries.append({
            "name": name,
            "unit": unit,
            "source": source,
            "source_exists": source_exists,
            "size": size,
            "objdiff_percent": obj_pct,
            "defined": in_src,
            "reopened": name in reopened_set,
            "sweep_matched": sweep_match,
            "seed": seed,
            "park": park,
            "best_ratio": round(best_ratio, 4),
            "_order": idx_pos,
        })
    entries.sort(key=lambda e: (e["sweep_matched"], -e["best_ratio"], e["size"], e["_order"]))
    for e in entries:
        e.pop("_order", None)
    return entries


def _update_toml_block(block: str, reason: str | None, candidates: int | None, retried: bool | None,
                       triage_question: str | None, triage_range: str | None,
                       triage_compile_if: str | None) -> str:
    """Update fields in a single [[parked]] TOML block while preserving other fields."""
    lines = block.splitlines()
    header = lines[:2]  # [[parked]] and function = "..."
    fields: list[tuple[str, str]] = []
    for line in lines[2:]:
        if "=" in line:
            k, _, v = line.partition("=")
            fields.append((k.strip(), v.strip()))
    field_map = dict(fields)
    order = [k for k, _ in fields]

    def set_field(key: str, val_toml: str | None):
        if val_toml is None:
            field_map.pop(key, None)
            if key in order:
                order.remove(key)
        else:
            field_map[key] = val_toml
            if key not in order:
                order.append(key)

    cur_reason = tomllib.loads(f"r = {field_map['reason']}")["r"] if "reason" in field_map else ""
    new_reason = cur_reason if reason is None else reason
    if retried is True and not new_reason.startswith(RETRIED):
        new_reason = RETRIED + new_reason
    elif retried is False and new_reason.startswith(RETRIED):
        new_reason = new_reason[len(RETRIED):]
    if reason is not None or retried is not None:
        set_field("reason", json.dumps(new_reason))
    if candidates is not None:
        set_field("candidates", str(int(candidates)))
    for key, val in (("triage_range", triage_range), ("triage_question", triage_question),
                     ("triage_compile_if", triage_compile_if)):
        if val is not None:
            set_field(key, None if val == "" else json.dumps(val))
    return "\n".join(header + [f"{k} = {field_map[k]}" for k in order]) + "\n"


def update_park_functions(rows: list[str], path: Path | None = None,
                          candidates: int | None = None, retried: bool | None = None,
                          triage_question: str | None = None, triage_range: str | None = None,
                          triage_compile_if: str | None = None) -> list[str]:
    """Update existing [[parked]] row(s) in config/plan.toml in place without hand-editing.

    Each entry in ROWS is either `FN=REASON` (updates reason plus any optional metadata) or `FN`
    (updates only optional metadata flags such as candidates / retried / triage fields).
    """
    path = path or PLAN
    parsed: list[tuple[str, str | None]] = []
    for row in rows:
        if "=" in row:
            fn, _, reason = row.partition("=")
            fn, reason = fn.strip(), reason.strip()
            if not fn or not reason:
                raise PlanError(f"--park-update needs FN=reason (or bare FN with metadata flags): {row!r}")
            parsed.append((fn, reason))
        else:
            fn = row.strip()
            if not fn:
                raise PlanError(f"--park-update needs a function name: {row!r}")
            if (candidates is None and retried is None and triage_question is None
                    and triage_range is None and triage_compile_if is None):
                raise PlanError(f"--park-update {fn!r} needs =REASON or a metadata flag (--candidates/--retried/--triage-*)")
            parsed.append((fn, None))
    text = path.read_text()
    updated: list[str] = []
    for fn, reason in parsed:
        pat = re.compile(rf'\[\[parked\]\]\nfunction = {re.escape(json.dumps(fn))}\n(?:(?!\[)[^\n]+\n)*')
        m = pat.search(text)
        if not m:
            raise PlanError(f"{fn} is not parked in {path.name}; use --park '{fn}=...' to add it")
        replacement = _update_toml_block(m.group(0), reason, candidates, retried,
                                         triage_question, triage_range, triage_compile_if)
        text = text[:m.start()] + replacement + text[m.end():]
        updated.append(fn)
    if updated:
        tomllib.loads(text)  # never write a plan that no longer parses
        path.write_text(text)
    return updated


def park_functions(rows: list[str], path: Path | None = None,
                   counts: dict[str, int | None] | None = None) -> tuple[list[str], list[str]]:
    """Record plateaus ("FN=reason") in the plan: append a `[[parked]]` row for a new name, and
    replace the reason of an already parked one with a "retried: " reason (it leaves the retry
    lane). COUNTS are distinct compiled candidates per function, recorded as `candidates` on new
    rows (none on record counts as 0). Returns (names added, names re-parked). A run that matches nothing still leaves its
    plateau here, so the next run does not retry the same functions blind."""
    path = path or PLAN
    parsed = []
    for row in rows:
        fn, sep, reason = row.partition("=")
        fn, reason = fn.strip(), reason.strip()
        if not sep or not fn or not reason:
            raise PlanError(f"--park needs FN=reason (best score, mismatch, next hypothesis): {row!r}")
        parsed.append((fn, reason))
    text = path.read_text()
    have = {p["function"] for p in tomllib.loads(text).get("parked", []) if p.get("function")}
    out, added, again = [], [], []
    for fn, reason in parsed:
        if fn in have:
            new = reason if reason.startswith(RETRIED) else RETRIED + reason
            pat = re.compile(rf'(\[\[parked\]\]\nfunction = {re.escape(json.dumps(fn))}\nreason = ).*')
            text, n = pat.subn(lambda m: m[1] + json.dumps(new), text, count=1)
            if n:
                again.append(fn)
            continue
        have.add(fn)
        added.append(fn)
        out.append(f'[[parked]]\nfunction = {json.dumps(fn)}\nreason = {json.dumps(reason)}\n'
                   + (f'candidates = {counts.get(fn) or 0}\n' if counts is not None else ""))
    if out:
        text = text.rstrip("\n") + "\n\n" + "\n".join(out)
    if added or again:
        tomllib.loads(text)  # never write a plan that no longer parses
        path.write_text(text)
    return added, again


def unpark_functions(names: list[str], path: Path | None = None) -> list[str]:
    """Drop the `[[parked]]` rows of functions now matched (a farm or retry win), so their stale
    plateau notes do not linger or need hand edits. Returns the names removed."""
    path = path or PLAN
    text = path.read_text()
    removed = []
    for fn in dict.fromkeys(names):
        pat = re.compile(rf'\n*\[\[parked\]\]\nfunction = {re.escape(json.dumps(fn))}\n(?:(?!\[)[^\n]+\n)*')
        text, n = pat.subn("\n\n", text, count=1)
        if n:
            removed.append(fn)
    if removed:
        text = text.strip("\n") + "\n"
        tomllib.loads(text)  # never write a plan that no longer parses
        path.write_text(text)
    return removed


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--full", action="store_true",
                    help="with --json: include all parked entries and every stage's function list")
    ap.add_argument("--limit", type=int, default=None,
                    help="with --item/--next: max target rows to show (default 15 text / 25 json; 0 for all)")
    ap.add_argument("--validate", action="store_true", help="check exclusive plan coverage against the retail report")
    ap.add_argument("--next", action="store_true", help="print the next item and its targets")
    ap.add_argument("--item", help="print one item's targets")
    ap.add_argument("--batch", type=int, metavar="N",
                    help="list N distinct free items, one per child, with their claim commands")
    ap.add_argument("--release", metavar="ID", help="remove the claim record for ID")
    ap.add_argument("--park", action="append", default=[], metavar="FN=REASON",
                    help="record a plateau as a [[parked]] row in config/plan.toml (existing rows become retried)")
    ap.add_argument("--park-update", action="append", default=[], metavar="FN[=REASON]",
                    help="update an existing [[parked]] row in config/plan.toml in place")
    ap.add_argument("--park-close", "--unpark", dest="park_close", action="append", default=[], metavar="FN",
                    help="remove [[parked]] row(s) from config/plan.toml")
    ap.add_argument("--park-show", action="append", default=[], metavar="FN",
                    help="inspect [[parked]] row(s) without opening config/plan.toml")
    ap.add_argument("--candidates", type=int, default=None,
                    help="with --park-update: set the candidates count")
    ap.add_argument("--retried", action="store_true", default=None,
                    help="with --park-update: mark the park as retried")
    ap.add_argument("--no-retried", dest="retried", action="store_false",
                    help="with --park-update: clear the retried prefix")
    ap.add_argument("--triage-question", default=None, help="with --park-update: set (or '' to clear) triage_question")
    ap.add_argument("--triage-range", default=None, help="with --park-update: set (or '' to clear) triage_range")
    ap.add_argument("--triage-compile-if", default=None, help="with --park-update: set (or '' to clear) triage_compile_if")
    ap.add_argument("--no-remote", action="store_true", help="do not ask GitHub for open t3/plan-* PRs")
    ap.add_argument("--farm-backlog", action="store_true",
                    help="print parked near misses for the permuter farm, likeliest yield first, one per line")
    ap.add_argument("--prepare", action="store_true",
                    help="with --farm-backlog: refresh and reseed the chosen farm directories")
    ap.add_argument("--explain", action="store_true",
                    help="with --farm-backlog: print each target's tier and reason to stderr")
    args = ap.parse_args(argv)
    if args.park_show:
        try:
            entries = park_entries(args.park_show)
        except PlanError as exc:
            print(f"error: {exc}", file=sys.stderr)
            return 2
        if args.json:
            print(json.dumps({fn: entries.get(fn) for fn in args.park_show}, indent=2))
            return 0 if entries else 1
        missing = [fn for fn in args.park_show if fn not in entries]
        for fn in args.park_show:
            row = entries.get(fn)
            if not row:
                continue
            p = row["parsed"]
            cand = f", candidates={row['candidates']}" if "candidates" in row else ""
            tag = " [retried]" if p["retried"] else ""
            print(f"{fn}{tag} (best={p['best'] or '-'}{cand}):")
            if p["hypothesis"]:
                print(f"  hypothesis: {p['hypothesis']}")
            if p["next_idea"]:
                print(f"  next:       {p['next_idea']}")
            for key in ("triage_range", "triage_question", "triage_compile_if"):
                if row.get(key):
                    print(f"  {key}: {row[key]}")
        if missing:
            print(f"not parked: {' '.join(missing)}", file=sys.stderr)
            return 1
        return 0
    if args.park_update:
        try:
            updated = update_park_functions(
                args.park_update, candidates=args.candidates, retried=args.retried,
                triage_question=args.triage_question, triage_range=args.triage_range,
                triage_compile_if=args.triage_compile_if,
            )
        except PlanError as exc:
            print(f"error: {exc}", file=sys.stderr)
            return 2
        print(f"updated {len(updated)} park(s) in config/plan.toml: {' '.join(updated)}")
        return 0
    if args.park_close:
        try:
            removed = unpark_functions(args.park_close)
        except PlanError as exc:
            print(f"error: {exc}", file=sys.stderr)
            return 2
        missing = [fn for fn in dict.fromkeys(args.park_close) if fn not in removed]
        print(f"closed {len(removed)} park(s) in config/plan.toml: {' '.join(removed) or '-'}")
        if missing:
            print(f"not parked: {' '.join(missing)}", file=sys.stderr)
            return 1 if not removed else 0
        return 0
    if args.park:
        try:
            import workflow_metrics as wm
            counts = wm.hypothesis_counts([row.partition("=")[0].strip() for row in args.park],
                                          wm.load_runs(wm.log_paths()))
            added, again = park_functions(args.park, counts=counts)
        except PlanError as exc:
            print(f"error: {exc}", file=sys.stderr)
            return 2
        print(f"parked {len(added)} in config/plan.toml: {' '.join(added) or '-'}")
        if again:
            print(f"re-parked {len(again)} (reason replaced, marked retried): {' '.join(again)}")
        return 0
    try:
        if args.farm_backlog:
            report = load_report()
            names = farm_backlog(parked_names(load_plan()), index_report(report), strict_only(report),
                                 prepare=args.prepare,
                                 explain=(lambda line: print(line, file=sys.stderr)) if args.explain else None)
            print("\n".join(names))
            return 0
        if args.release:
            print(f"released {args.release}" if release(args.release) else f"no claim record for {args.release}")
            return 0
        bundle = None
        if args.validate:
            report = load_report()
            state = evaluate(load_plan(), report, strict_only(report))
        elif args.next or args.item or args.batch:
            bundle = evaluated_bundle(check_report=True)
            state = bundle["state"]
            cl = claims(state, remote=not args.no_remote)
            state["claims"] = cl
            state["next"] = next_item(state, cl)
            state["mine"] = mine(cl)
            state["yield"] = {}
        else:
            state = status(remote=not args.no_remote)
    except PlanError as exc:
        print(f"error: {exc}", file=sys.stderr)
        return 2
    if args.validate:
        for warning in warning_lines(state):
            print(warning)
        if state["warnings"]:
            return 1
        print("Plan covers the retail report.")
        return 0
    if args.batch:
        rows = batch_items(state, state["claims"], args.batch)
        if args.json:
            print(json.dumps([dict(i, lookahead=la) for i, la in rows], indent=2))
            return 0
        if not rows:
            print("error: no free item", file=sys.stderr)
            return 2
        for item, la in rows:
            tag = " (retry lane)" if item.get("retry") else " (later stage)" if la else ""
            print(f"{item['id']:<20} {item['stage']:<16} {item['fn_left']:>4} fn {item['bytes_left']:>8,} B{tag}"
                  f"   python3 tools/kickoff.py --start --item {item['id']} --model MODEL")
        if len(rows) < args.batch:
            print(f"only {len(rows)} free item(s); give no child a single function instead", file=sys.stderr)
        return 0
    if args.next or args.item:
        item = state["next"]["item"] if args.next and state["next"] else find_item(state, args.item or "")
        if item is None:
            print("error: " + (f"no item {args.item}" if args.item else "no recommendable item"), file=sys.stderr)
            return 2
        targets: list[dict] = []
        if not item.get("data") and item.get("functions"):
            import next_target as nt
            sweep_dir = Path(os.environ.get("LSW1_SWEEP_DIR") or ROOT / "work" / "sweep")
            sweep_rows = None
            try:
                sweep_rows = json.loads((sweep_dir / "results.json").read_text())
            except (OSError, ValueError):
                pass
            targets = item_targets(
                item, state, fn_meta=(bundle or {}).get("fn_meta"),
                sweep_rows=sweep_rows, sweep_dir=sweep_dir,
                ledger_seeds=nt.best_ledger_seeds(set(item["functions"])),
                defined=nt.defined_in_src(),
            )
        limit = args.limit if args.limit is not None else (25 if args.json else 15)
        shown_targets = targets[:limit] if limit > 0 else targets
        truncated = len(targets) - len(shown_targets)
        if args.json:
            payload = dict(item, targets=shown_targets, targets_total=len(targets),
                           targets_truncated=truncated > 0)
            if truncated > 0:
                payload["targets_note"] = f"{truncated} more targets omitted; pass --limit 0 for all"
            print(json.dumps(payload, indent=2))
            return 0
        print(describe_next(state) if args.next else f"item {item['id']} (stage {item['stage']})")
        if item["blocked"]:
            print(f"blocked: {item['blocked']}")
        if item.get("data"):
            print(f"bytes left: {item['bytes_left']:,} B")
            if item.get("note"):
                print("note: " + item["note"])
            return 0
        if item["units"]:
            u_shown = item["units"][:8] if limit > 0 and len(item["units"]) > 8 else item["units"]
            u_more = f" (+{len(item['units']) - len(u_shown)} more)" if len(u_shown) < len(item["units"]) else ""
            print(f"units ({len(item['units'])}): " + " ".join(u_shown) + u_more)
        reopen_n = len(item.get("reopened") or [])
        print(f"targets ({len(targets)}, {reopen_n} reopened; cheapest first"
              + (f", showing {len(shown_targets)}" if truncated > 0 else "") + "):")
        for idx_i, t in enumerate(shown_targets, 1):
            src = t["source"] or "-"
            seed_lbl = t["seed"]["label"]
            tag = " [reopened]" if t["reopened"] else (" [sweep MATCH]" if t["sweep_matched"] else "")
            line = f"  {idx_i:2d}. {t['name']:<28} {t['size']:#6x}  {src:<36}  {seed_lbl}{tag}"
            print(line)
            if t["park"] and t["park"].get("next_idea"):
                print(f"      next: {_truncate(t['park']['next_idea'], 120)}")
        if truncated > 0:
            print(f"  ... {truncated} more not shown (--limit 0 for all; --park-show FN for full park note)")
        if item["parked"]:
            p_shown = item["parked"][:10] if limit > 0 and len(item["parked"]) > 10 else item["parked"]
            p_more = f" (+{len(item['parked']) - len(p_shown)} more)" if len(p_shown) < len(item["parked"]) else ""
            print(f"parked ({len(item['parked'])}; inspect with --park-show FN): " + " ".join(p_shown) + p_more)
        if item.get("strict_only"):
            print("strict-only (verified; awaits promotion): " + " ".join(item["strict_only"]))
        return 0
    if args.json:
        print(json.dumps(jsonable(state) if args.full else compact_json(state), indent=2, default=str))
        return 0
    print_status(state)
    return 0


if __name__ == "__main__":
    sys.exit(main())
