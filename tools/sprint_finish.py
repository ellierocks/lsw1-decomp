#!/usr/bin/env python3
"""One-pass sprint finish: infer the sprint from kickoff's baseline, build if needed, run every gate, print the PR record.

    python3 tools/sprint_finish.py                       # zero-arg finish from work/sprint_baseline.json
    python3 tools/sprint_finish.py --merge               # fetch and merge origin/main first (pushed branch)
    python3 tools/sprint_finish.py --rebase              # rebase onto origin/main (refused once pushed)
    python3 tools/sprint_finish.py --short-handoff "WHY" # hand off attempted <25-candidate functions with a reason
    python3 tools/sprint_finish.py --baseline            # at kickoff, after tools/build-quiet
    python3 tools/sprint_finish.py --queue-add FN...     # add functions to the saved queue

With no arguments, finish reads `work/sprint_baseline.json` saved by `kickoff.py --start` (or
`--baseline`), works out the unit/item, changed `src/` files, queue, matched functions (from diff,
bench log, checkpoints or explicit names), parked functions (from `--parked` and `config/plan.toml`
changes) and deferred queue entries; enforces queue accounting and the 25-candidate hypothesis
floor; rebuilds with `bash build.sh` when the build is stale (or reuses a fresh build); runs every
independent gate in parallel (`verify_fn --strict-symbols`, `verify_unit` on modified complete
units and newly counted data sections, `dol_compare --linked-units`, `plan --validate`, regression
checks against baseline, `git diff --check`, and portable syntax checks for changed Python/shell
files); closes the bench run and plan claim on success; and prints a compact status plus the
ready-to-paste PR summary. It never edits sources or pushes.
"""
from __future__ import annotations

import argparse
import concurrent.futures
import contextlib
import hashlib
import io
import json
import os
import re
import signal
import subprocess
import sys
import time
import tomllib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import retail_report
import sprint_metrics as metrics
import strict_gap  # noqa: E402
import verify_fn as vf  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
BASELINE = ROOT / "work" / "sprint_baseline.json"
DOL = ROOT / "build" / "GL5E4F" / "main.dol"
ORIG_DOL = ROOT / "orig" / "GL5E4F" / "sys" / "main.dol"
OBJDIFF = ROOT / "objdiff.json"
SPLITS = ROOT / "config" / "GL5E4F" / "splits.txt"

FETCH_TIMEOUT = 60
MAX_WORKERS = 4
DEFERRED_TABLE_LIMIT = 5
DATA_SECTIONS = frozenset({".rodata", ".bss", ".sbss", ".data", ".sdata", ".sdata2"})


def run(cmd: list[str], **kw) -> subprocess.CompletedProcess:
    return subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, **kw)


def fetch(timeout: float = FETCH_TIMEOUT, cmd=None) -> bool:
    """`git fetch origin` with a timeout, so a stalled SSH connection cannot hang a sprint.

    The fetch runs in its own process group with no pipes, so a timeout also kills the
    `ssh` child that git spawns instead of waiting on its open output.
    """
    if cmd is None:
        cmd = (sys.executable, str(Path(__file__).resolve().parent / "git_origin.py"), "fetch", "-q", "origin")
    proc = subprocess.Popen(list(cmd), cwd=ROOT, stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL,
                            stderr=subprocess.DEVNULL, start_new_session=True)
    try:
        return proc.wait(timeout=timeout) == 0
    except subprocess.TimeoutExpired:
        os.killpg(proc.pid, signal.SIGKILL)
        proc.wait()
        return False


def _match_percent(entry: dict) -> float:
    val = entry.get("fuzzy_match_percent")
    return 0.0 if val is None else float(val)


def snapshot(report: dict | None = None, ok: set[str] | None = None) -> dict:
    path = ROOT / "build" / "GL5E4F" / "report.json"
    report = report if report is not None else json.loads(path.read_text())
    m = report["measures"]
    ok = strict_gap.verified(path, report) if ok is None else ok
    gap = [r for r in strict_gap.candidates(report, 90.0) if r["name"] in ok]
    pct = m.get("matched_code_percent")
    data_pct = m.get("matched_data_percent")
    # Every function already matched (100% in objdiff) or strict-only at this snapshot: a
    # later strict verification of a name outside this set is new work (new_verified_names).
    counted = sorted({fn["name"] for unit in report.get("units", []) for fn in unit.get("functions", [])
                      if _match_percent(fn) >= 100.0})
    counted_sections = sorted({
        f"{unit['name'].removeprefix('main/')}:{sec['name']}"
        for unit in report.get("units", [])
        for sec in unit.get("sections") or []
        if sec.get("name") in DATA_SECTIONS and _match_percent(sec) >= 100.0
    })
    done = sorted(set(counted) | {r["name"] for r in gap})
    return {"functions": int(m["matched_functions"]), "code": int(float(m["matched_code"])),
            "code_percent": None if pct is None else float(pct),
            "data": int(float(m.get("matched_data") or 0)),
            "data_percent": None if data_pct is None else float(data_pct),
            "strict_only_functions": len(gap), "strict_only_bytes": sum(r["size"] for r in gap),
            "matched_names": done, "counted_names": counted,
            "counted_sections": counted_sections,
            "dol_sha1": hashlib.sha1(DOL.read_bytes()).hexdigest() if DOL.is_file() else None,
            "head": run(["git", "rev-parse", "--short", "HEAD"]).stdout.strip()}


def verify(name: str) -> bool:
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf), contextlib.redirect_stderr(io.StringIO()):
        return vf.main([name, "--strict-symbols", "--allow-stale", "--quiet"]) == 0


_ORIGINAL_VERIFY = verify
_ORIGINAL_SNAPSHOT = snapshot
_ORIGINAL_STRICT_GAP_VERIFIED = strict_gap.verified


def _init_verify_worker(root_str: str) -> None:
    root = Path(root_str)
    if root != vf.ROOT:
        vf.ROOT = root
        vf.DOL_PATH = root / "orig" / "GL5E4F" / "sys" / "main.dol"
        vf.SPLITS = root / "config" / "GL5E4F" / "splits.txt"
        vf.SYMBOLS = root / "config" / "GL5E4F" / "symbols.txt"
        vf.TARGET_OBJ_DIR = root / "build" / "GL5E4F" / "obj"
        vf.SRC_OBJ_DIR = root / "build" / "GL5E4F" / "src"
        vf.REPORT_PATH = root / "build" / "GL5E4F" / "report.json"


def _verify_worker(name: str) -> tuple[str, bool]:
    return name, verify(name)


def _strict_gap_worker(name: str) -> tuple[str, bool, str | None]:
    ok, note = strict_gap.inspect(name)
    return name, ok, note


def verify_many(names: list[str], workers: int = MAX_WORKERS) -> dict[str, bool]:
    """Strictly verify NAMES; parallelizes across worker processes when verifying multiple functions."""
    if not names:
        return {}
    if len(names) == 1 or workers <= 1 or verify is not _ORIGINAL_VERIFY:
        return {fn: verify(fn) for fn in names}
    n_workers = min(workers, len(names), os.cpu_count() or 1)
    with concurrent.futures.ProcessPoolExecutor(
        max_workers=n_workers, initializer=_init_verify_worker, initargs=(str(ROOT),)
    ) as pool:
        return dict(pool.map(_verify_worker, names))


def _load_strict_gap_cache(report_path: Path, report: dict) -> tuple[str, Path, dict[str, bool], dict[str, str], list[str], list[str]]:
    key = strict_gap.report_key(report_path)
    cache_path = report_path.parent / strict_gap.CACHE_NAME
    checked: dict[str, bool] = {}
    notes: dict[str, str] = {}
    try:
        cached = json.loads(cache_path.read_text())
        if cached.get("report") == key:
            checked = dict(cached.get("checked") or {})
            notes = dict(cached.get("notes") or {})
    except (OSError, ValueError):
        pass
    names = [r["name"] for r in strict_gap.candidates(report, 90.0)]
    missing = [n for n in names if n not in checked]
    return key, cache_path, checked, notes, names, missing


def _save_strict_gap_cache(cache_path: Path, key: str, checked: dict[str, bool], notes: dict[str, str]) -> None:
    payload = {"report": key, "checked": checked, "notes": notes}
    try:
        tmp = cache_path.with_name(cache_path.name + f".{os.getpid()}.tmp")
        tmp.write_text(json.dumps(payload, indent=1))
        os.replace(tmp, cache_path)
    except OSError:
        pass


def validate_queue(queue: list[str], matched: list[str], parked: list[str], deferred=None) -> None:
    queue = metrics.dedupe(queue)
    if not queue:
        raise ValueError("supply the complete sprint queue with --queue (or save it at --baseline)")
    deferred = deferred or []
    names = list(matched) + deferred
    for row in parked:
        name, sep, note = row.partition("=")
        if not sep or not note.strip() or "next:" not in note.lower():
            raise ValueError("--parked requires FN=score: mismatch; next: hypothesis "
                             '(e.g. python3 tools/sprint_finish.py --parked "FN=41/51: mismatch; next: hypothesis")')
        names.append(name)
    if len(names) != len(set(names)):
        raise ValueError("a function cannot appear twice or be both matched and parked")
    missing = sorted(set(queue) - set(names))
    extra = sorted(set(names) - set(queue))
    if missing or extra:
        raise ValueError(f"queue accounting failed: unresolved={missing}, outside queue={extra}; "
                         "continue matching, record bounded plateaus with --parked, or add extra "
                         "functions with 'python3 tools/sprint_finish.py --queue-add FN ...'")


def park_evidence(names: list[str], runs=None) -> dict[str, int | None]:
    """Distinct compiled candidates per parked function, from every bench log workflow_metrics
    can find (this checkout, sibling worktrees, the bench cache). None: no hashed scores."""
    if not names:
        return {}
    import workflow_metrics as wm
    if runs is None:
        runs = wm.load_runs(wm.log_paths())
    return wm.hypothesis_counts(names, runs)


def short_parks(evidence: dict[str, int | None], floor: int | None = None) -> list[str]:
    """Parked functions with fewer than FLOOR distinct compiled candidates on record.

    A later pass matched 53% of the functions short passes left (docs/workflow_gaps.md#12):
    under the floor a function is unfinished, not a plateau. Unknown counts are not refused."""
    if floor is None:
        import workflow_metrics as wm
        floor = wm.HYPOTHESIS_FLOOR
    return [f"{fn} ({n})" for fn, n in evidence.items() if n is not None and n < floor]


def floor_refusal(parked: dict[str, int | None], deferred: dict[str, int | None],
                  short_park: str | None, short_handoff: str | None) -> str | None:
    """The error for parks or handoffs under the hypothesis floor without a stated reason, else
    None. A handoff (`--deferred`) of an attempted function below the floor stops as early as a
    short park does: the 2026-11-13 aisys-1 pass handed off 7 functions after 2-8 candidates
    (docs/workflow_gaps.md#25-handoffs-skipped-the-hypothesis-floor). Unattempted functions
    (no compiled candidate on record) are not refused."""
    errors = []
    short = short_parks(parked)
    if short and not short_park:
        errors.append(f"too few distinct compiled candidates to park: {', '.join(short)}; keep going or "
                      "run: python3 tools/sprint_finish.py --short-park REASON")
    short = short_parks(deferred)
    if short and not short_handoff:
        errors.append(f"too few distinct compiled candidates to hand off: {', '.join(short)}; keep going or "
                      "run: python3 tools/sprint_finish.py --short-handoff REASON "
                      "(what stopped the pass: time, rate limit, a named blocker) "
                      "and list the hypotheses left in the PR")
    if not errors:
        return None
    return ("error: " + ". ".join(errors) + ". Under 25 a function is unfinished, not a plateau "
            "(docs/sprint_workflow.md#matching-brief)")


def phase(path: Path, name: str, now: float | None = None, cap: float | None = None) -> dict:
    """Switch the timer phase. Time since the last activity event counts as active only up to
    the idle cap; `paused` stops the clock. Wall-clock is kept beside it."""
    return metrics.switch_phase(path, name, now, cap)


def pushed_commits(base_ref: str = "origin/main") -> list[str]:
    """Commits that `git rebase base_ref` would rewrite and that are already on a remote ref."""
    upstream = run(["git", "rev-parse", "--abbrev-ref", "--symbolic-full-name", "@{upstream}"])
    refs = [upstream.stdout.strip()] if upstream.returncode == 0 else []
    branch = run(["git", "rev-parse", "--abbrev-ref", "HEAD"]).stdout.strip()
    if branch and branch != "HEAD":
        refs.append(f"origin/{branch}")
    mine = set(run(["git", "rev-list", f"{base_ref}..HEAD"]).stdout.split())
    pushed: set[str] = set()
    for ref in dict.fromkeys(refs):
        if ref == base_ref or run(["git", "rev-parse", "--verify", "-q", ref]).returncode:
            continue
        pushed |= mine & set(run(["git", "rev-list", f"{base_ref}..{ref}"]).stdout.split())
    return sorted(pushed)


def rebase_refusal(commits: list[str]) -> str | None:
    """Message refusing a rebase of already-pushed commits, or None when it is safe."""
    if not commits:
        return None
    return (f"error: {len(commits)} commit(s) to rebase are already on the remote branch "
            f"({', '.join(c[:8] for c in commits[:5])}); rebasing needs a force push, which "
            "rewrites pushed history. Run: python3 tools/sprint_finish.py --merge")


# A file-scope definition: specifiers (and GCC attributes) on the name's line, then
# the parameter list and the opening brace. _DEF_SPLIT covers the return type on the
# line above a name that starts its own line (`static s32\nfn_X(void) {`).
_ATTR = r"__attribute__\s*\(\([^;{}\n]*?\)\)"
_SPECS = rf"(?![ \t#/*}}])(?:{_ATTR}\s*)*[A-Za-z_](?:{_ATTR}|[^;{{}}()\n=])*?"
_PARAMS = r"\s*\([^;{}]*?\)\s*\{"
_DEF = re.compile(rf"^{_SPECS}\b(?!__attribute__\b)(\w+){_PARAMS}", re.M)
_DEF_SPLIT = re.compile(rf"^({_SPECS})[ \t]*\n(?!__attribute__\b|_DEFUN(?:_VOID)?\b)([A-Za-z_]\w*){_PARAMS}", re.M)


def _definitions(text: str) -> list[tuple[str, str]]:
    """(name, specifiers before it) for each file-scope definition, in source order."""
    found = [(m.start(1), m.group(1), text[m.start():m.start(1)]) for m in _DEF.finditer(text)]
    found += [(m.start(2), m.group(2), m.group(1)) for m in _DEF_SPLIT.finditer(text)]
    return [(name, specs) for _, name, specs in sorted(found)]


def defined_functions(text: str) -> list[str]:
    """Names of functions defined at file scope in C `text`, in order."""
    return list(dict.fromkeys(name for name, _ in _definitions(text)))


def merge_base() -> str:
    return run(["git", "merge-base", "HEAD", "origin/main"]).stdout.strip() or "origin/main"


def global_functions(text: str) -> list[str]:
    """Like defined_functions, but without `static` helpers, which have no retail symbol."""
    # `static` may follow other specifiers (`inline static`, `const static`).
    return list(dict.fromkeys(name for name, specs in _definitions(text)
                              if not re.search(r"\bstatic\b", specs)))


def _unit_path(unit: str) -> Path:
    path = Path(unit)
    return path if path.is_absolute() else ROOT / path


def defined_at_base(unit: str, base: str | None = None) -> set[str]:
    """Functions UNIT already defined at the merge base (matched before this branch)."""
    rel = _unit_path(unit).resolve().relative_to(ROOT)
    old = run(["git", "show", f"{base or merge_base()}:{rel.as_posix()}"])
    return set(defined_functions(old.stdout)) if old.returncode == 0 else set()


def source_paths(sources: list[str], unit: str | None) -> list[str] | None:
    """Unit source files for diff accounting: every --source, else --unit when it is a file.
    None when a --source does not exist."""
    if sources:
        return sources if all(_unit_path(s).is_file() for s in sources) else None
    if unit:
        if _unit_path(unit).is_file():
            return [unit]
        for ext in (".c", ".cpp"):
            cand = f"src/{unit.removeprefix('src/')}{ext}" if not unit.endswith((".c", ".cpp")) else unit
            if _unit_path(cand).is_file():
                return [cand]
    return []


def changed_files(base: str | None = None) -> list[str]:
    """Repo-relative paths changed since BASE (committed, staged, unstaged, or untracked)."""
    ref = base or merge_base()
    diff = run(["git", "diff", "--name-only", ref])
    untracked = run(["git", "ls-files", "--others", "--exclude-standard"])
    paths = []
    for res in (diff, untracked):
        if res.returncode == 0:
            paths.extend(p.strip() for p in res.stdout.splitlines() if p.strip())
    return metrics.dedupe(paths)


def changed_sources(base: str | None = None) -> list[str]:
    """Existing `src/*.c` and `src/*.cpp` files changed since BASE."""
    return [p for p in changed_files(base)
            if p.startswith("src/") and p.endswith((".c", ".cpp")) and (ROOT / p).is_file()]


def plan_parks_from_diff(base: str | None = None) -> dict[str, str]:
    """{fn: reason} for `[[parked]]` rows added or updated in `config/plan.toml` on this branch."""
    plan_path = ROOT / "config" / "plan.toml"
    if not plan_path.is_file():
        return {}
    try:
        now_doc = tomllib.loads(plan_path.read_text())
    except (OSError, tomllib.TOMLDecodeError):
        return {}
    now_parks = {p["function"]: p.get("reason", "") for p in now_doc.get("parked", []) if p.get("function")}
    old = run(["git", "show", f"{base or merge_base()}:config/plan.toml"])
    old_parks: dict[str, str] = {}
    if old.returncode == 0 and old.stdout:
        try:
            old_doc = tomllib.loads(old.stdout)
            old_parks = {p["function"]: p.get("reason", "") for p in old_doc.get("parked", []) if p.get("function")}
        except tomllib.TOMLDecodeError:
            pass
    return {fn: reason for fn, reason in now_parks.items()
            if fn not in old_parks or old_parks[fn] != reason}


def bench_matched_names(events: list[dict] | None = None) -> list[str]:
    """Functions with a strict MATCH event in this checkout's bench log."""
    if events is None:
        import sprint_bench
        events = sprint_bench.load()
    return metrics.dedupe([e["name"] for e in metrics.dedupe_events(events)
                           if metrics.is_match(e) and e.get("name")])


def report_newly_matched(base: dict | None, queue: list[str]) -> list[str]:
    """Queue functions that are 100% in the current report.json and were not counted at baseline."""
    report_path = ROOT / "build" / "GL5E4F" / "report.json"
    if not queue or not report_path.is_file():
        return []
    try:
        report = json.loads(report_path.read_text())
    except (OSError, ValueError):
        return []
    before = set((base or {}).get("counted_names") or ())
    want = set(queue) - before
    if not want:
        return []
    found = []
    for unit in report.get("units") or []:
        for fn in unit.get("functions") or []:
            if fn.get("name") in want and _match_percent(fn) >= 100.0:
                found.append(fn["name"])
    return metrics.dedupe(found)


def matched_from_diff(unit: str, base: str | None = None) -> list[str]:
    """Non-static functions defined in UNIT now that were not defined there at the merge base."""
    before = defined_at_base(unit, base)
    return [fn for fn in global_functions(_unit_path(unit).read_text()) if fn not in before]


def drop_prior_matches(queue: list[str], named: set[str], prior: set[str]) -> tuple[list[str], list[str]]:
    """(queue, dropped): queue names already defined before this branch and not named in this
    finish. score_fn queues every function it scores, so rechecking an old match would otherwise
    fail queue accounting; it is a reverification, not progress, so it is not counted matched."""
    dropped = [n for n in queue if n in prior and n not in named]
    return [n for n in queue if n not in dropped], dropped


def tool_commits(base: str | None = None) -> list[str]:
    """Subjects of this branch's tooling commits, oldest first."""
    log = run(["git", "log", "--reverse", "--format=%s", f"{base or merge_base()}..HEAD"]).stdout
    return [s for s in log.splitlines() if re.match(r"(fix|feat|perf|refactor)\(tools\)", s)]


def merge_main() -> tuple[bool, str]:
    """Fetch and merge origin/main; abort cleanly on conflict. Returns (ok, message)."""
    if not fetch():
        return False, "git fetch failed or timed out; check network and rerun: python3 tools/sprint_finish.py --merge"
    merged = run(["git", "merge", "--no-edit", "origin/main"])
    if merged.returncode:
        run(["git", "merge", "--abort"])
        return False, ("merge of origin/main failed (conflict or dirty tree) and was aborted; "
                       "resolve with 'git merge origin/main', commit, then rerun: python3 tools/sprint_finish.py")
    return True, ""


def behind_origin(do_fetch: bool = True) -> int:
    """Commits HEAD lacks from origin/main, fetching first (a failed fetch warns and uses the
    last fetched origin/main)."""
    if do_fetch and not fetch():
        print(f"warning: git fetch failed or exceeded {FETCH_TIMEOUT}s; checking freshness "
              "against the last fetched origin/main", file=sys.stderr)
    behind = run(["git", "rev-list", "--count", "HEAD..origin/main"]).stdout.strip()
    return int(behind) if behind.isdigit() else 0


BEHIND_ERROR = ("error: HEAD is {} commits behind origin/main, so the workflow docs and tools may be "
                "stale; run: python3 tools/git_origin.py fetch origin && git rebase origin/main "
                "(or pass --allow-behind)")


def record_baseline(queue: list[str], allow_behind: bool = False, idle_cap: float | None = None,
                    extra: dict | None = None) -> int:
    """Save the kickoff baseline (objdiff figures, strict-only count, DOL hash, queue). Refuses
    with 2 when HEAD is behind origin/main unless allow_behind. EXTRA keys (kickoff's unit and
    lane) are stored beside the figures."""
    timing = ROOT / "work" / "sprint_timing.json"
    if not allow_behind:
        behind = behind_origin()
        if behind:
            print(BEHIND_ERROR.format(behind), file=sys.stderr)
            return 2
    if reason := retail_report.problem(ROOT):
        print(f"error: {reason}; run tools/build-quiet, then rerun the baseline", file=sys.stderr)
        return 2
    snap = snapshot()
    snap["queue"] = metrics.dedupe(queue)
    snap["strict_baseline"] = {name: verify(name) for name in snap["queue"]}
    snap.update(extra or {})
    BASELINE.parent.mkdir(exist_ok=True)
    BASELINE.write_text(json.dumps(snap, indent=2))
    data_note = f", {snap['data']:,} data bytes" if snap.get("data") is not None else ""
    print(f"baseline: {snap['functions']:,} functions, {snap['code']:,} code bytes{data_note}, "
          f"{snap['strict_only_functions']} strict-only; saved to {BASELINE.relative_to(ROOT)}")
    print(f"baseline hillclimb: {hillclimb_record(None, snap)}")
    # The baseline closes kickoff: a timer still in setup moves to matching here, so a
    # run that never switches by hand does not book all its matching as setup (#74).
    if timing.exists() and json.loads(timing.read_text()).get("active") == "setup":
        phase(timing, "matching", cap=idle_cap)
        print("timer: setup -> matching")
    return 0


def hillclimb_record(base: dict | None, snap: dict) -> str:
    """Pasteable `--metric` / `--score` line. Before percent is the kickoff baseline's
    `code_percent`; the score is matched functions plus strict-only functions."""
    from matching_progress import hillclimb_line
    measures = {"matched_code_percent": snap.get("code_percent"),
                "matched_functions": snap.get("functions") or 0}
    return hillclimb_line(measures, snap.get("strict_only_functions") or 0, base)


def new_verified_names(base: dict | None, results: dict[str, bool]) -> list[str] | None:
    """New strict matches: verified now and not verified at kickoff.

    A name in the kickoff queue uses its strict check at kickoff (`strict_baseline`). A name
    added to the queue later uses the kickoff report snapshot (`matched_names`: 100% in
    objdiff, or strict-only at 90% or better). Only a legacy baseline without that snapshot
    leaves novelty unknown. Never infer it from the report delta: strict-only matches and
    main drift make that unsafe.
    """
    base = base or {}
    before = base.get("strict_baseline")
    done = base.get("matched_names")
    names = [name for name, ok in results.items() if ok]
    if before is None:
        return None
    if done is None and any(name not in before for name in names):
        return None
    done = set(done or ())
    return [name for name in names
            if (not before[name] if name in before else name not in done)]


def newly_counted(base: dict | None, snap: dict, names) -> list[str] | None:
    """NAMES (this run's verified functions) that the report counts now (objdiff 100%) and did
    not count at kickoff: a promotion's yield, attributed to this run's own functions so main
    drift in the report delta is left out. None for a baseline without `counted_names`."""
    before = (base or {}).get("counted_names")
    if before is None:
        return None
    now, before = set(snap.get("counted_names") or ()), set(before)
    return [n for n in names if n in now and n not in before]


def verification_provenance(results: dict[str, bool], new_names: list[str] | None,
                            events: list[dict]) -> dict[str, str]:
    """How each finish-verified function was won: `pre-existing` (matched before this run's
    baseline), `automated` or `manual` (the first logged strict MATCH came from a tool or from
    a hand `score_fn.py` call), or `unlogged` (no MATCH in the bench log, e.g. a match made
    before the run started without a baseline). Failed verifications read `failed`."""
    first: dict[str, str] = {}
    for e in metrics.dedupe_events(events):
        if metrics.is_match(e):
            first.setdefault(e["name"], e.get("source", "unrecorded"))
    out = {}
    for fn, ok in results.items():
        if not ok:
            out[fn] = "failed"
        elif new_names is not None and fn not in new_names:
            out[fn] = "pre-existing"
        elif fn in first:
            out[fn] = "manual" if first[fn] in metrics.MANUAL_SOURCES else "automated"
        else:
            out[fn] = "unlogged"
    return out


def symbol_sizes(names) -> dict[str, int]:
    """`.text` sizes from symbols.txt for NAMES (absent names are left out)."""
    want, sizes = set(names), {}
    path = ROOT / "config" / "GL5E4F" / "symbols.txt"
    for line in path.read_text().splitlines() if path.is_file() else []:
        m = re.match(r"^(\S+) = \.text:0x[0-9A-Fa-f]+; // type:function size:0x([0-9A-Fa-f]+)", line)
        if m and m.group(1) in want:
            sizes[m.group(1)] = int(m.group(2), 16)
    return sizes


# --- gates ----------------------------------------------------------------------------------

def build_is_fresh() -> bool:
    """True when build.ninja, report.json and main.dol exist, config inputs have not changed
    since configure.py wrote build.ninja, and ninja reports no work to do."""
    ninja_file = ROOT / "build.ninja"
    report_file = ROOT / "build" / "GL5E4F" / "report.json"
    if not (ninja_file.is_file() and report_file.is_file() and DOL.is_file()):
        return False
    ninja_mtime = ninja_file.stat().st_mtime
    for rel in ("configure.py", "config/GL5E4F/splits.txt", "config/GL5E4F/symbols.txt", "tools/project.py"):
        p = ROOT / rel
        if p.is_file() and p.stat().st_mtime > ninja_mtime:
            return False
    try:
        res = run(["ninja", "-n", "build/GL5E4F/report.json", "build/GL5E4F/main.dol"], timeout=15)
    except (OSError, subprocess.TimeoutExpired):
        return False
    return res.returncode == 0 and res.stdout.strip() == "ninja: no work to do."


def check_dol_compare() -> dict:
    """Run dol_compare --linked-units in-process against orig/GL5E4F/sys/main.dol."""
    if not (DOL.is_file() and ORIG_DOL.is_file() and OBJDIFF.is_file() and SPLITS.is_file()):
        return {"skipped": True, "ok": True, "linked_units": 0, "failed_units": [], "whole_diffs": None}
    import dol_compare as dc
    try:
        built = dc.parse_dol(DOL.read_bytes())
        ref = dc.parse_dol(ORIG_DOL.read_bytes())
    except (OSError, ValueError) as exc:
        return {"skipped": False, "ok": False, "error": str(exc), "linked_units": 0, "failed_units": []}
    if dc.layout(built) != dc.layout(ref):
        return {"skipped": False, "ok": False, "error": "section layout differs from retail DOL",
                "linked_units": 0, "failed_units": []}
    header_ok = built.data[:dc.HEADER_SIZE] == ref.data[:dc.HEADER_SIZE]
    diffs = dc.diff_bytes(built, ref)
    named = dc.linked_unit_ranges(OBJDIFF, SPLITS)
    failed_units = []
    for name, ranges in sorted(named.items()):
        bad = dc.check_ranges(built, ref, diffs, ranges)
        if bad:
            failed_units.append(f"{name} ({len(bad)} B differ, first 0x{bad[0]:08X})")
    ok = header_ok and not failed_units
    err = "" if ok else ("DOL header differs" if not header_ok else f"linked units differ: {', '.join(failed_units[:5])}")
    return {"skipped": False, "ok": ok, "error": err, "linked_units": len(named),
            "failed_units": failed_units, "whole_diffs": len(diffs)}


def check_modified_units(sources: list[str], base: dict | None, report: dict, data_sprint: bool) -> dict:
    """Prove modified complete units and newly 100% data sections with verify_unit."""
    if not sources or not OBJDIFF.is_file() or not SPLITS.is_file() or not ORIG_DOL.is_file():
        return {"ok": True, "proved_units": [], "proved_sections": [], "failed": []}
    import verify_unit as vu
    try:
        objdiff = json.loads(OBJDIFF.read_text())
    except (OSError, ValueError):
        return {"ok": True, "proved_units": [], "proved_sections": [], "failed": []}
    complete_units = {
        vu.normalize_unit(u.get("metadata", {}).get("source_path") or u.get("name", ""))
        for u in objdiff.get("units", [])
        if u.get("metadata", {}).get("complete")
    }
    report_units = {u["name"].removeprefix("main/"): u for u in report.get("units") or []}
    before_secs = set((base or {}).get("counted_sections") or ())
    has_sec_baseline = base is not None and "counted_sections" in base
    splits_text = SPLITS.read_text()

    full_targets: list[str] = []
    sec_targets: dict[tuple[str, ...], list[str]] = {}
    for src in sources:
        unit = vu.normalize_unit(src)
        if not unit:
            continue
        if unit in complete_units:
            full_targets.append(unit)
            continue
        ru = report_units.get(unit)
        if not ru:
            continue
        ranges = vu.split_ranges(splits_text, unit) or {}
        secs_to_check = []
        for s in ru.get("sections") or []:
            sname = s.get("name")
            if sname not in DATA_SECTIONS or sname not in ranges:
                continue
            if _match_percent(s) < 100.0:
                continue
            key = f"{unit}:{sname}"
            if (has_sec_baseline and key not in before_secs) or (data_sprint and not has_sec_baseline):
                secs_to_check.append(sname)
        if secs_to_check:
            sec_targets.setdefault(tuple(sorted(secs_to_check)), []).append(unit)

    proved_units, proved_sections, failed = [], [], []
    if full_targets:
        for r in vu.verify_units(full_targets, build=False, allow_stale=True, vf=vf):
            if r["ok"]:
                proved_units.append(r["unit"])
            else:
                failed.append(f"{r['unit']}: {r['refusal']}")
    for secs, units in sec_targets.items():
        for r in vu.verify_units(units, sections=list(secs), build=False, allow_stale=True, vf=vf):
            if r["ok"]:
                proved_sections.append(f"{r['unit']} ({', '.join(secs)})")
            else:
                failed.append(f"{r['unit']} ({', '.join(secs)}): {r['refusal']}")
    return {"ok": not failed, "proved_units": proved_units, "proved_sections": proved_sections, "failed": failed}


def check_plan_validate(report: dict, strict_ok: set[str]) -> dict:
    """Validate config/plan.toml coverage against the already-loaded report and strict-only set."""
    plan_path = ROOT / "config" / "plan.toml"
    if not plan_path.is_file():
        return {"skipped": True, "ok": True, "warnings": []}
    import plan
    try:
        state = plan.evaluate(plan.load_plan(plan_path), report, strict_ok)
    except Exception as exc:
        return {"skipped": False, "ok": False, "warnings": [str(exc)]}
    warnings = plan.warning_lines(state)
    return {"skipped": False, "ok": not warnings, "warnings": warnings}


def check_regressions(base: dict | None, report: dict) -> dict:
    """Check whether any function or data section that was 100% at baseline dropped below 100%."""
    if not base:
        return {"ok": True, "functions": [], "sections": []}
    now_fns = {}
    now_secs = {}
    for u in report.get("units") or []:
        uname = u.get("name", "").removeprefix("main/")
        for f in u.get("functions") or []:
            now_fns[f["name"]] = _match_percent(f)
        for s in u.get("sections") or []:
            if s.get("name") in DATA_SECTIONS:
                now_secs[f"{uname}:{s['name']}"] = _match_percent(s)
    reg_fns = [f"{n} ({now_fns[n]:.1f}%)" for n in base.get("counted_names") or ()
               if n in now_fns and now_fns[n] < 100.0]
    reg_secs = [f"{k} ({now_secs[k]:.1f}%)" for k in base.get("counted_sections") or ()
                if k in now_secs and now_secs[k] < 100.0]
    return {"ok": not (reg_fns or reg_secs), "functions": reg_fns, "sections": reg_secs}


def check_portable(changed: list[str]) -> dict:
    """Run compileall when Python files changed and bash -n when shell scripts changed."""
    py_changed = any(p.endswith(".py") for p in changed)
    sh_changed = [p for p in changed if (p.endswith(".sh") or p == "tools/build-quiet") and (ROOT / p).is_file()]
    errors = []
    ran = []
    if py_changed:
        ran.append("compileall")
        res = run([sys.executable, "-m", "compileall", "-q", "configure.py", "tools", "tests"])
        if res.returncode:
            errors.append("compileall: " + (res.stdout + res.stderr).strip()[:300])
    if sh_changed:
        ran.append("bash -n")
        res = run(["bash", "-n", *sh_changed])
        if res.returncode:
            errors.append("bash -n: " + (res.stdout + res.stderr).strip()[:300])
    return {"ok": not errors, "ran": ran, "errors": errors}


def run_post_build_gates(functions: list[str], sources: list[str], base: dict | None,
                         data_sprint: bool, workers: int = MAX_WORKERS) -> dict:
    """Run all independent post-build gates in parallel (at most `workers` processes total)."""
    report_path = ROOT / "build" / "GL5E4F" / "report.json"
    report_data = json.loads(report_path.read_text()) if report_path.is_file() else {"measures": {}, "units": []}

    can_parallel_verify = (verify is _ORIGINAL_VERIFY) and workers > 1
    can_parallel_gap = (strict_gap.verified is _ORIGINAL_STRICT_GAP_VERIFIED
                        and snapshot is _ORIGINAL_SNAPSHOT and report_path.is_file() and workers > 1)

    gap_state = None
    gap_missing: list[str] = []
    if can_parallel_gap:
        gap_state = _load_strict_gap_cache(report_path, report_data)
        gap_missing = gap_state[5]

    total_proc_tasks = (len(functions) if can_parallel_verify else 0) + len(gap_missing)
    use_proc_pool = total_proc_tasks > 1

    results: dict[str, bool] = {}
    strict_ok: set[str] | None = None

    with concurrent.futures.ThreadPoolExecutor(max_workers=3) as io_pool:
        dol_fut = io_pool.submit(check_dol_compare)
        unit_fut = io_pool.submit(check_modified_units, sources, base, report_data, data_sprint)
        reg_fut = io_pool.submit(check_regressions, base, report_data)

        if use_proc_pool:
            n_proc = min(workers, total_proc_tasks, os.cpu_count() or 1)
            with concurrent.futures.ProcessPoolExecutor(
                max_workers=n_proc, initializer=_init_verify_worker, initargs=(str(ROOT),)
            ) as proc_pool:
                fn_futs = [proc_pool.submit(_verify_worker, fn) for fn in functions] if can_parallel_verify else []
                gap_futs = [proc_pool.submit(_strict_gap_worker, fn) for fn in gap_missing]
                if not can_parallel_verify:
                    results = {fn: verify(fn) for fn in functions}
                for fut in fn_futs:
                    fn, ok_fn = fut.result()
                    results[fn] = ok_fn
                if gap_state is not None:
                    key, cache_path, checked, notes, names, _ = gap_state
                    for fut in gap_futs:
                        fn, ok_fn, note = fut.result()
                        checked[fn] = ok_fn
                        if note:
                            notes[fn] = note
                    if gap_missing:
                        _save_strict_gap_cache(cache_path, key, checked, notes)
                    strict_gap.verified.notes = {n: notes[n] for n in names if checked.get(n) and notes.get(n)}
                    strict_ok = {n for n in names if checked.get(n)}
        else:
            results = {fn: verify(fn) for fn in functions}
            if gap_state is not None and not gap_missing:
                _, _, checked, notes, names, _ = gap_state
                strict_gap.verified.notes = {n: notes[n] for n in names if checked.get(n) and notes.get(n)}
                strict_ok = {n for n in names if checked.get(n)}
            elif report_path.is_file():
                strict_ok = strict_gap.verified(report_path, report_data)
            else:
                strict_ok = set()

        if snapshot is _ORIGINAL_SNAPSHOT:
            snap = snapshot(report=report_data, ok=strict_ok)
        else:
            snap = snapshot()
        plan_res = check_plan_validate(report_data, strict_ok if strict_ok is not None else set())
        dol_res = dol_fut.result()
        unit_res = unit_fut.result()
        reg_res = reg_fut.result()

    return {"results": results, "snap": snap, "report": report_data, "plan": plan_res,
            "dol": dol_res, "units": unit_res, "regressions": reg_res}


def _build_retail() -> tuple[int, str, Path]:
    """Run bash build.sh, saving full output to build/retail-finish.log."""
    log_dir = ROOT / "build"
    log_dir.mkdir(exist_ok=True)
    log_path = log_dir / "retail-finish.log"
    b = run(["bash", "build.sh"])
    combined = (b.stdout or "") + (b.stderr or "")
    try:
        log_path.write_text(combined)
    except OSError:
        pass
    return b.returncode, combined, log_path


def _extract_build_error(text: str) -> str:
    lines = text.splitlines()
    for i, line in enumerate(lines):
        if re.search(r"fatal error|error:|^FAIL[: ]|^FAILED:|^Missing |mismatch|Traceback", line, re.I):
            return "\n".join(lines[i:i + 8])
    return "\n".join(lines[-12:])


# --- CLI ------------------------------------------------------------------------------------

def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("functions", nargs="*", help="functions matched in this sprint (inferred from baseline/diff if omitted)")
    ap.add_argument("--baseline", action="store_true", help="record the kickoff baseline and exit")
    ap.add_argument("--rebase", action="store_true",
                    help="git fetch and rebase onto origin/main first (refused when commits are pushed)")
    ap.add_argument("--merge", action="store_true",
                    help="git fetch and merge origin/main first; safe on a pushed branch")
    ap.add_argument("--build", dest="force_build", action="store_true",
                    help="always run bash build.sh even when ninja reports the build is already fresh")
    ap.add_argument("--full", action="store_true",
                    help="print every deferred row and raw Timing/Provider JSON lines")
    ap.add_argument("--queue-add", nargs="+", metavar="FN", help="add functions to the saved sprint queue and exit")
    ap.add_argument("--idle-cap", type=float, metavar="SECONDS",
                    help=f"count at most this long between activity events as active time (default "
                         f"{int(metrics.DEFAULT_IDLE_CAP)}; env {metrics.IDLE_CAP_ENV}); saved with the timer")
    ap.add_argument("--parked", action="append", default=[], metavar="FN=NOTE", help="parked function row")
    ap.add_argument("--unit", help="unit/item name for the record heading (inferred from baseline if omitted)")
    ap.add_argument("--source", action="append", default=[], metavar="PATH",
                    help="unit source path(s) for diff/unit accounting (inferred from git diff if omitted)")
    ap.add_argument("--matched-from-diff", action="store_true",
                    help="add the functions newly defined in the --source files (or --unit) since the "
                         "merge base with origin/main (automatic when called with no function names)")
    ap.add_argument("--allow-behind", action="store_true",
                    help="record a baseline even when HEAD is behind origin/main")
    ap.add_argument("--queue", nargs="+", help="complete ordered sprint queue; saved with baseline")
    ap.add_argument("--phase", choices=["setup", "matching", "tooling", "finish", "paused"],
                    help="switch elapsed-time phase and exit; pause during user/CI waits")
    ap.add_argument("--timing", "--budget-status", dest="budget_status", action="store_true", help="report measured active time per phase")
    ap.add_argument("--usage", type=Path, help="import provider-reported usage JSON for one run")
    ap.add_argument("--deferred", nargs="*", default=[], help="queue entries not attempted or not finished this run")
    ap.add_argument("--short-park", metavar="REASON",
                    help="park functions with fewer than 25 distinct compiled candidates anyway (recorded)")
    ap.add_argument("--short-handoff", metavar="REASON",
                    help="hand off (--deferred) attempted functions with fewer than 25 distinct compiled "
                         "candidates anyway (recorded)")
    args = ap.parse_args(argv)
    if args.rebase and args.merge:
        ap.error("choose --merge or --rebase")
    if args.idle_cap is not None and args.idle_cap <= 0:
        ap.error("--idle-cap must be positive seconds")
    timing = ROOT / "work" / "sprint_timing.json"
    usage_path = ROOT / "work" / "sprint_usage.json"
    if args.usage:
        try:
            print(json.dumps(metrics.record_usage(usage_path, json.loads(args.usage.read_text())), indent=2))
        except (ValueError, OSError) as exc:
            ap.error(str(exc))
        return 0
    if args.queue_add:
        added = metrics.queue_add(BASELINE, args.queue_add)
        if added is None:
            ap.error("no sprint baseline; run: python3 tools/sprint_finish.py --baseline --queue FN ...")
        print(f"queue: added {', '.join(added) or 'nothing (already queued)'}; "
              f"{len(json.loads(BASELINE.read_text())['queue'])} entries")
        return 0
    if args.budget_status:
        if not timing.exists():
            ap.error("no timer running; start timing with: python3 tools/sprint_finish.py --phase setup")
        current = json.loads(timing.read_text())
        current = phase(timing, current["active"], cap=args.idle_cap)
        print(json.dumps(metrics.timing_report(current), indent=2))
        return 0
    if args.phase:
        current = phase(timing, args.phase, cap=args.idle_cap)
        print(json.dumps({**current, **metrics.timing_report(current)}, indent=2))
        return 0

    if args.baseline:
        return record_baseline(args.queue or [], args.allow_behind, args.idle_cap)

    base = json.loads(BASELINE.read_text()) if BASELINE.is_file() else None
    changed = changed_files()
    git_sources = [p for p in changed if p.startswith("src/") and p.endswith((".c", ".cpp")) and (ROOT / p).is_file()]

    # Resolve unit from flag, baseline, or single changed source file.
    if not args.unit:
        if base:
            args.unit = base.get("unit") or base.get("item") or base.get("lane")
        if not args.unit and len(git_sources) == 1:
            args.unit = git_sources[0]

    sources = source_paths(args.source, args.unit)
    if sources is None:
        ap.error("--source must name existing unit source files")
    if not args.source:
        sources = metrics.dedupe(sources + git_sources)

    explicit_functions = bool(args.functions)
    explicit_queue = bool(args.queue)
    explicit_parked = {p.partition("=")[0] for p in args.parked}
    explicit_deferred = set(args.deferred)
    checkpoints = (base or {}).get("unattended", {}).get("outcomes", {})

    queue = metrics.dedupe(args.queue or (base or {}).get("queue", []))

    # Pick up newly added/updated [[parked]] rows from config/plan.toml on this branch for queue members.
    if base is not None and queue:
        diff_parks = plan_parks_from_diff()
        already_claimed = set(args.functions) | explicit_parked | explicit_deferred
        for fn, reason in diff_parks.items():
            if fn in queue and fn not in already_claimed:
                args.parked.append(f"{fn}={reason}")
                explicit_parked.add(fn)

    parked_names = {p.partition("=")[0] for p in args.parked} | explicit_deferred

    # Infer matched functions from diff, bench log, report, and unattended checkpoints.
    if args.matched_from_diff and not sources:
        ap.error("--matched-from-diff needs --source (or --unit as the unit's source path)")
    if args.matched_from_diff or (base is not None and not explicit_functions):
        inferred_matched: list[str] = []
        for src in sources:
            inferred_matched.extend(fn for fn in matched_from_diff(src) if fn not in parked_names)
        if base is not None and not explicit_functions:
            bench_hits = set(bench_matched_names())
            strict_base = base.get("strict_baseline") or {}
            inferred_matched.extend(
                fn for fn in queue
                if fn in bench_hits and fn not in parked_names and not strict_base.get(fn)
            )
            inferred_matched.extend(
                fn for fn in report_newly_matched(base, queue) if fn not in parked_names
            )
            if base.get("lane") == "strict-only":
                defined_now = set().union(*(defined_functions(_unit_path(s).read_text()) for s in sources)) if sources else set()
                inferred_matched.extend(fn for fn in queue if fn in defined_now and fn not in parked_names)
        args.functions = metrics.dedupe(args.functions + inferred_matched)

    args.functions = metrics.dedupe(args.functions + [
        name for name, record in checkpoints.items()
        if record["status"] == "verified" and name not in parked_names])
    accounted = set(args.functions) | parked_names
    blocked = {name: record["evidence"] for name, record in checkpoints.items()
               if record["status"] == "defer" and name not in accounted}

    data_sprint = False
    if base is not None and not queue and not args.functions and not args.parked and not args.deferred and not blocked:
        # Data/section/tooling sprint started via kickoff (e.g. rodata, sdk-bss, game-bss, common).
        data_sprint = True
    elif not args.functions and not args.parked and not args.deferred and not blocked and not (base is not None and queue):
        if base is None:
            ap.error("no work/sprint_baseline.json found; start a sprint with "
                     "'python3 tools/kickoff.py --start --item next --model MODEL', "
                     "record a baseline with 'python3 tools/sprint_finish.py --baseline --queue FN ...', "
                     "or pass 'python3 tools/sprint_finish.py FN ... --unit UNIT --queue FN ...'")
        ap.error("name the matched functions (or use --baseline)")

    if not args.unit:
        ap.error("cannot infer unit; run: python3 tools/sprint_finish.py --unit UNIT ...")

    if not data_sprint:
        if sources and queue:
            named = set(args.functions) | parked_names | blocked.keys()
            prior = set().union(*(defined_at_base(src) for src in sources))
            queue, dropped = drop_prior_matches(queue, named, prior)
            if dropped:
                print(f"queue: {', '.join(dropped)} already matched before this branch "
                      "(reverified while scoring, not progress); left out of accounting", file=sys.stderr)
        if base is not None and not explicit_queue:
            strict_base = base.get("strict_baseline") or {}
            if strict_base and base.get("lane") != "strict-only":
                named = set(args.functions) | parked_names | blocked.keys()
                pre_ok = [n for n in queue if strict_base.get(n) and n not in named]
                if pre_ok:
                    queue = [n for n in queue if n not in pre_ok]
            # Bonus/data-sprint verified functions not in the original queue: include them in
            # accounting when queue came from baseline rather than an explicit --queue.
            if not queue:
                queue = metrics.dedupe([*args.functions, *[p.partition("=")[0] for p in args.parked],
                                        *args.deferred, *blocked])
            else:
                extra_matched = [fn for fn in args.functions if fn not in queue]
                if extra_matched and not explicit_functions:
                    queue = metrics.dedupe(queue + extra_matched)
            # Auto-defer remaining queue entries not matched/parked/blocked (still subject to floor_refusal!).
            covered = set(args.functions) | {p.partition("=")[0] for p in args.parked} | set(args.deferred) | set(blocked)
            remaining = [fn for fn in queue if fn not in covered]
            if remaining:
                args.deferred = metrics.dedupe(list(args.deferred) + remaining)
        if not queue and base is None:
            fn_list = " ".join(args.functions or ["FN1", "FN2"])
            print(f"error: no saved queue in work/sprint_baseline.json; run:\n"
                  f"  python3 tools/sprint_finish.py {fn_list} --unit {args.unit} --queue {fn_list}",
                  file=sys.stderr)
            return 2
        if queue:
            try:
                validate_queue(queue, args.functions, args.parked, [*args.deferred, *blocked])
            except ValueError as exc:
                print(f"error: {exc}", file=sys.stderr)
                return 2
        else:
            data_sprint = True

    import workflow_metrics as wm
    runs = wm.load_runs(wm.log_paths()) if args.parked or args.deferred else {}
    evidence = park_evidence([p.partition("=")[0] for p in args.parked], runs)
    handoffs = park_evidence(list(args.deferred), runs)
    refusal = floor_refusal(evidence, handoffs, args.short_park, args.short_handoff)
    if refusal:
        print(refusal, file=sys.stderr)
        return 2
    short = short_parks(evidence)
    short_handoff = short_parks(handoffs)
    if args.rebase:
        if not fetch():
            print("error: git fetch failed or timed out; retry: python3 tools/sprint_finish.py --rebase", file=sys.stderr)
            return 2
        refusal = rebase_refusal(pushed_commits())
        if refusal:
            print(refusal, file=sys.stderr)
            return 2
    if timing.exists():
        phase(timing, "finish")
    failures: list[str] = []
    head_before_sync = run(["git", "rev-parse", "HEAD"]).stdout.strip()
    if args.merge:
        ok, why = merge_main()
        if not ok:
            print(f"error: {why}", file=sys.stderr)
            if timing.exists():
                phase(timing, "paused")
            return 2
    if args.rebase and run(["git", "rebase", "origin/main"]).returncode:
        run(["git", "rebase", "--abort"])
        print("error: rebase failed and was aborted; resolve with 'git rebase origin/main', "
              "then rerun: python3 tools/sprint_finish.py", file=sys.stderr)
        if timing.exists():
            phase(timing, "paused")
        return 2
    head_after_sync = run(["git", "rev-parse", "HEAD"]).stdout.strip()
    synced = head_before_sync != head_after_sync
    if synced:
        changed = changed_files()
        if not args.source:
            git_sources = [p for p in changed if p.startswith("src/") and p.endswith((".c", ".cpp")) and (ROOT / p).is_file()]
            sources = metrics.dedupe(sources + git_sources)

    import sprint_bench
    t_build = time.time()
    need_build = args.force_build or synced or not build_is_fresh()
    tree_diff_fut = None
    portable_fut = None
    build_secs = 0.0
    # Run tree-only checks concurrently with the build when rebuilding.
    with concurrent.futures.ThreadPoolExecutor(max_workers=2) as pre_pool:
        tree_diff_fut = pre_pool.submit(run, ["git", "diff", "--check", "origin/main"])
        portable_fut = pre_pool.submit(check_portable, changed)
        if need_build:
            b_rc, b_out, b_log = _build_retail()
            build_secs = round(time.time() - t_build, 1)
            sprint_bench.append("time", label="finish-build", seconds=build_secs, returncode=b_rc)
            if b_rc:
                print(_extract_build_error(b_out), file=sys.stderr)
                print(f"error: build.sh failed (log: {b_log}); fix and rerun: python3 tools/sprint_finish.py",
                      file=sys.stderr)
                if timing.exists():
                    phase(timing, "paused")
                return 2
        check = tree_diff_fut.result()
        portable = portable_fut.result()

    if check.returncode:
        failures.append("git diff --check")
        print(check.stdout.strip(), file=sys.stderr)
    if not portable["ok"]:
        failures.append("portable checks")
        for err in portable["errors"]:
            print(f"error: {err}", file=sys.stderr)

    # Run independent post-build gates in parallel (capped at MAX_WORKERS processes total).
    t_gates = time.time()
    gate_out = run_post_build_gates(list(args.functions), sources, base, data_sprint, MAX_WORKERS)
    results = gate_out["results"]
    snap = gate_out["snap"]
    report_data = gate_out["report"]
    plan_res = gate_out["plan"]
    dol_res = gate_out["dol"]
    unit_res = gate_out["units"]
    reg_res = gate_out["regressions"]

    # If a deferred function became 100% in the fresh build (edited in-place without score_fn),
    # promote it from deferred to verified.
    if base is not None and not explicit_functions and args.deferred:
        before_counted = set(base.get("counted_names") or ())
        now_counted = set(snap.get("counted_names") or ())
        promoted_now = [fn for fn in args.deferred if fn in now_counted and fn not in before_counted]
        if promoted_now:
            extra_results = verify_many(promoted_now, MAX_WORKERS)
            results.update(extra_results)
            args.functions = metrics.dedupe(list(args.functions) + promoted_now)
            args.deferred = [fn for fn in args.deferred if fn not in set(promoted_now)]
            for fn in promoted_now:
                handoffs.pop(fn, None)
            short_handoff = short_parks(handoffs)
    gates_secs = round(time.time() - t_gates, 1)

    failures += [f"verify {fn}" for fn, ok in results.items() if not ok]
    same_dol = base is None or base.get("dol_sha1") == snap["dol_sha1"]
    if not same_dol:
        failures.append("DOL hash changed")
    if not dol_res["ok"]:
        failures.append(f"dol_compare ({dol_res.get('error', 'failed')})")
    if not unit_res["ok"]:
        failures += [f"verify_unit {e}" for e in unit_res["failed"]]
    if not plan_res["ok"]:
        failures.append("plan --validate")
        for w in plan_res["warnings"]:
            print(f"error: {w}", file=sys.stderr)
    if not reg_res["ok"]:
        if reg_res["functions"]:
            failures.append(f"function regressions: {', '.join(reg_res['functions'][:5])}")
        if reg_res["sections"]:
            failures.append(f"section regressions: {', '.join(reg_res['sections'][:5])}")

    parked = [p.split("=", 1) for p in args.parked]
    total_deferred = len(args.deferred) + len(blocked)
    build_label = f"{build_secs:.1f}s" if need_build else "reused"
    status_word = "FAIL" if failures else "PASS"
    print(f"{status_word}: `{args.unit}` ({sum(results.values())} matched, {len(parked)} parked, "
          f"{total_deferred} deferred; build {build_label}, gates {gates_secs:.1f}s)")

    print(f"\nSprint: `{args.unit}` ({sum(results.values())} matched, {len(parked)} parked, {total_deferred} deferred)\n")
    show_table = bool(results or parked or blocked or args.deferred)
    if show_table:
        print("| Function | Result |\n|---|---|")
        for fn, ok in results.items():
            print(f"| {fn} | {'VERIFIED' if ok else '**FAILED strict check**'} |")
        for fn, note in parked:
            n = evidence.get(fn)
            print(f"| {fn} | parked {note} ({n if n is not None else 'unknown'} distinct candidates) |")
        for fn, note in blocked.items():
            print(f"| {fn} | evidence-blocked: {note} |")
        if args.full or len(args.deferred) <= DEFERRED_TABLE_LIMIT:
            for fn in args.deferred:
                n = handoffs.get(fn)
                print(f"| {fn} | deferred: not finished this run ({n if n is not None else 'no'} distinct candidates); "
                      "resume next run |")
        else:
            shown = args.deferred[:DEFERRED_TABLE_LIMIT]
            rest = len(args.deferred) - len(shown)
            for fn in shown:
                n = handoffs.get(fn)
                print(f"| {fn} | deferred: not finished this run ({n if n is not None else 'no'} distinct candidates); "
                      "resume next run |")
            print(f"\nDeferred ({len(args.deferred)} total; +{rest} more omitted, pass `--full` to list all)")
    if short:
        print(f"\nShort parks ({args.short_park}): {', '.join(short)}")
    if short_handoff:
        print(f"\nShort handoffs ({args.short_handoff}): {', '.join(short_handoff)}")

    promoted_parts = list(unit_res["proved_units"]) + list(unit_res["proved_sections"])
    promoted_line = (", ".join(promoted_parts) + " (verify_unit and linked ranges clean)"
                     if promoted_parts else "none (promotion requires a separate complete-unit gate)")
    print(f"\n- Promoted: {promoted_line}")
    if base:
        drift = " (includes main drift)" if args.rebase or args.merge or base.get("head") != snap["head"] else ""
        code_delta = snap["code"] - int(base.get("code") or 0)
        fn_delta = snap["functions"] - int(base.get("functions") or 0)
        data_part = ""
        if base.get("data") is not None:
            data_delta = snap["data"] - int(base["data"])
            data_part = f", data {base['data']:,} → {snap['data']:,} B ({data_delta:+,} B)"
        elif snap.get("data"):
            data_part = f", data {snap['data']:,} B"
        print(f"- Report: functions {base['functions']:,} → {snap['functions']:,} ({fn_delta:+d}), "
              f"code {base['code']:,} → {snap['code']:,} B ({code_delta:+,} B){data_part}{drift}; "
              f"strict-only {base['strict_only_functions']} → {snap['strict_only_functions']} functions, "
              f"{base['strict_only_bytes']:,} → {snap['strict_only_bytes']:,} B")
        print(f"- Hillclimb: {hillclimb_record(base, snap)}")
    else:
        print(f"- Report: functions {snap['functions']:,}, code {snap['code']:,} B, "
              f"data {snap['data']:,} B (no baseline saved)")
        print(f"- Hillclimb: {hillclimb_record(None, snap)}")
    gate_bits = [f"build {build_label}"]
    if results:
        gate_bits.append(f"verify {sum(results.values())}/{len(results)}")
    if promoted_parts or not unit_res["ok"]:
        gate_bits.append(f"verify_unit {len(promoted_parts)} ok" if unit_res["ok"]
                         else f"verify_unit {len(unit_res['failed'])} FAILED")
    if not dol_res["skipped"]:
        gate_bits.append(f"dol_compare ok ({dol_res['linked_units']} linked units)"
                         if dol_res["ok"] else f"dol_compare FAILED ({dol_res.get('error', '')})")
    if not plan_res["skipped"]:
        gate_bits.append("plan ok" if plan_res["ok"] else "plan FAILED")
    gate_bits.append("regressions 0" if reg_res["ok"] else "regressions FAILED")
    gate_bits.append("diff --check ok" if not check.returncode else "diff --check FAILED")
    if portable["ran"]:
        gate_bits.append(f"{'+'.join(portable['ran'])} {'ok' if portable['ok'] else 'FAILED'}")
    print("- Gates: " + ", ".join(gate_bits))
    dol_extra = f", {dol_res['linked_units']} linked units clean" if (not dol_res["skipped"] and dol_res["ok"]) else ""
    print(f"- DOL: {'byte-identical' if same_dol else 'CHANGED'}{dol_extra} (sha1 {str(snap['dol_sha1'])[:8]}…)")
    print("- Donor: <one line, or \"no OpenSaga hits\">\n- Headers: <fields added with their consumer, or none>")
    tools_list = tool_commits()
    print("- Workflow: " + ("; ".join(tools_list) + " (add what each unlocked)" if tools_list
                            else "<tool fixes made this run and the matches they unlocked, or none>"))
    timing_report_data = None
    if timing.exists():
        timing_report_data = metrics.timing_report(phase(timing, "paused"))
        print("- Active time: " + ", ".join(f"{k}={v:.1f}s" for k, v in sorted(timing_report_data["phases"].items()))
              + f"; total active {timing_report_data['active_seconds']:.0f}s vs wall-clock {timing_report_data['wall_seconds']:.0f}s "
              f"({timing_report_data['idle_excluded_seconds']:.0f}s idle excluded)")
        if args.full:
            print("- Timing JSON: " + json.dumps(timing_report_data))
    usage_summary = metrics.usage_report(json.loads(usage_path.read_text()) if usage_path.exists() else {})
    if args.full or usage_path.exists():
        print("- Provider usage: " + json.dumps(usage_summary))

    verified_names = [fn for fn, ok in results.items() if ok]
    record = {"unit": args.unit, "verified": len(verified_names),
              "verified_bytes": sum(symbol_sizes(verified_names).values()), "parked": len(parked),
              "deferred": total_deferred, "tool_commits": len(tools_list), "failed": failures,
              "parked_names": [p[0] for p in parked], "deferred_names": [*args.deferred, *blocked],
              "parked_hypotheses": evidence, "short_park": args.short_park if short else None,
              "deferred_hypotheses": handoffs, "short_handoff": args.short_handoff if short_handoff else None}
    new_names = new_verified_names(base, results)
    record["new_verified"] = len(new_names) if new_names is not None else None
    record["new_verified_bytes"] = (sum(symbol_sizes(new_names).values())
                                    if new_names is not None else None)
    if results or new_names is not None:
        print("- New strict matches: " + (str(len(new_names)) if new_names is not None
                                         else "unknown (no complete strict baseline)"))
    sizes = symbol_sizes(list(results))
    for fn, how in verification_provenance(results, new_names, sprint_bench.load()).items():
        sprint_bench.append("verify", name=fn, ok=results[fn], bytes=sizes.get(fn), provenance=how)
    counted = newly_counted(base, snap, verified_names)
    if counted is not None:
        record["counted"] = symbol_sizes(counted)
        record["counted_bytes"] = sum(record["counted"].values())
        if counted or results:
            print(f"- Newly counted: {len(counted)} functions, {record['counted_bytes']:,} B of this run's "
                  "own functions (the report delta without main drift)")
    if new_names is not None and counted is not None:
        # Yield: bytes this run newly matched, strictly (a hand match) or in the report (a promotion).
        record["yield_bytes"] = sum(symbol_sizes(set(new_names) | set(counted)).values())
    if base:
        record["code_bytes_delta"] = snap["code"] - int(base.get("code") or 0)
        if base.get("data") is not None:
            record["data_bytes_delta"] = snap["data"] - int(base["data"])
    if timing_report_data is not None:
        record.update(active_seconds=timing_report_data["active_seconds"], phases=timing_report_data["phases"])

    if not failures:
        saved = sprint_bench.finish(record, usage=usage_summary)
        if saved:
            print(f"- Benchmark: {saved}")
        try:  # a finished run's claim now holds only while its PR is open (plan.record_stale)
            import plan
            done = plan.finish_claims()
        except Exception as exc:  # the claim store must not fail the finish
            print(f"- Plan claim: not marked finished ({exc})")
        else:
            if done:
                print(f"- Plan claim finished: {' '.join(done)} (held while the PR is open)")
        if verified_names:
            try:  # matched farm or retry wins: drop their stale [[parked]] rows (no hand edits)
                import plan
                gone = plan.unpark_functions(verified_names)
            except Exception as exc:
                print(f"- Plan parked rows: not updated ({exc})")
            else:
                if gone:
                    print(f"- Plan parked rows removed: {' '.join(gone)} (commit config/plan.toml with the matches)")
    if failures:
        print(f"\nFAILED: {', '.join(failures)}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
