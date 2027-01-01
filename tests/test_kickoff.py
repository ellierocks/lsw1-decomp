"""kickoff.py: lane table, sweep staleness, recommendation rule and --start idempotence.

No compiler, build or network: next_target, the audit and the snapshot are stubbed.
"""
import argparse
import contextlib
import io
import json
import os
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools import kickoff as ko
from tools import plan

sb, sf = ko.sb, ko.sf  # kickoff imports its siblings by bare name


def row(name, unit, size, exact, target, verdict="MISMATCH", **kw):
    return {"name": name, "unit": unit, "source": f"src/{unit}.c", "size": size, "verdict": verdict,
            "exact": exact, "target": target, "closeness": exact / target if target else 0.0, **kw}


ROWS = [row("a", "u1", 0x100, 95, 100), row("b", "u1", 0x80, 90, 100), row("c", "u2", 0x40, 99, 100),
        row("d", "u2", 0x200, 85, 100), row("e", "u3", 0x10, 40, 100), row("f", "u1", 0x20, 70, 100),
        row("m", "u1", 0x30, 10, 10, verdict="MATCH", applied=True), row("x", "u3", 0x30, 0, 0, verdict="COMPILE-ERROR")]


class ResumeTargetTests(unittest.TestCase):
    def test_unverified_seed_keeps_park_history_and_scores_without_queue(self):
        def score(args):
            self.assertEqual(args, ["Fn", "src/unit.c", "--no-queue", "--json", "--body", "draft.c"])
            print(json.dumps({
                "verdict": "MATCH (unverified references)", "score": [1], "exact_insns": 2,
                "target_insns": 2, "differences": [],
                "references": [{"reference": "literal", "status": "unverified"}],
            }))
            return 3

        plan_data = {"parked": [{"function": "Fn", "reason": "best 2/2; next: test literal layout"}]}
        with mock.patch.object(ko.plan, "load_plan", return_value=plan_data), \
                mock.patch("score_fn.main", side_effect=score), contextlib.redirect_stdout(io.StringIO()) as out:
            self.assertEqual(ko.main(["--resume-target", "Fn", "src/unit.c", "--body", "draft.c"]), 0)
        report = out.getvalue()
        self.assertIn("Reference: literal (unverified)", report)
        self.assertIn("next: test literal layout", report)
        self.assertIn("--body work/next-hypothesis.c", report)
        self.assertNotIn("Next: use the project strict verification", report)


class LaneTableTests(unittest.TestCase):
    def state(self, ready, owned=frozenset(), blockers=None, rows=ROWS):
        return {"rows": rows, "ready": ready, "owned": set(owned), "sweep_dir": Path("work/sweep"),
                "sweep": {"state": "fresh", "why": "no commits", "age_hours": 1.0}, "ready_error": None,
                "units": [{"unit": "u9", "ready": 5, "left": 7, "wave_bytes": 900}],
                "blockers": blockers, "worktrees": "3 worktrees: none need attention; 0 parked notes"}

    def test_bands_split_mismatches_by_ratio(self):
        self.assertEqual(ko.bands(ROWS), [(">=90", 3, 0x1C0), ("80-90", 1, 0x200),
                                          ("50-80", 1, 0x20), ("<50", 1, 0x10)])
        self.assertEqual(ko.verdict_mix(ROWS), {"MISMATCH": 6, "MATCH": 1, "COMPILE-ERROR": 1})

    def test_near_misses_skip_done_claimed_and_owned(self):
        lines, near, unit, blocker = ko.lane_table(self.state({"a", "b", "c", "d"}, owned={"u2"}))
        self.assertEqual(near, {"functions": 2, "bytes": 0x180})
        self.assertIn("2 fn, 384 B at >=90%", lines[1])
        self.assertIn("drafts 80-90 0 fn", lines[2])  # d is in an owned unit
        self.assertEqual(unit["unit"], "u9")
        self.assertIsNone(blocker)
        self.assertIn("run python3 tools/sweep_report.py", "\n".join(lines))
        _, near, _, _ = ko.lane_table(self.state(ready=None))
        self.assertEqual(near["functions"], 3)  # no ready list: unfiltered

    def test_blockers_table_is_parsed_defensively(self):
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "b.md"
            self.assertIsNone(ko.read_blockers(path))
            path.write_text("# Sweep blockers\n\nNo table here.\n")
            self.assertIsNone(ko.read_blockers(path))
            path.write_text("## Ranked by bytes\n\nTop 20.\n\n| class | functions | bytes | bytes >=80% | example |\n"
                            "| --- | ---: | ---: | ---: | --- |\n| `frame:x` | 12 | 9,000 | 4,096 | f |\n"
                            "| `unswept:no-source` | 3 | 200 | - | g |\n\n## Next\n| x |\n")
            rows = ko.read_blockers(path)
            self.assertEqual([r["name"] for r in rows], ["frame:x", "unswept:no-source"])
            self.assertEqual((rows[0]["functions"], rows[0]["bytes"], rows[0]["bytes80"]), (12, 9000, 4096))
            self.assertIsNone(rows[1]["bytes80"])
            text = "\n".join(ko.lane_table(self.state({"a"}, blockers=rows))[0])
            self.assertIn("workflow #1  frame:x: 12 fn, 9,000 B, 4,096 B at >=80%", text)
            self.assertIn("workflow #2  unswept:no-source: 3 fn, 200 B  ->", text)


class StalenessTests(unittest.TestCase):
    COMMIT_TIME = 1_700_000_000  # every fixture commit carries this date, so nothing depends on the clock

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        self.git("init", "-q", "-b", "main")
        self.commit("src/u1.c", "base")
        patch = mock.patch.object(ko, "ROOT", self.root)
        patch.start()
        self.addCleanup(patch.stop)

    def git(self, *args):
        return subprocess.run(["git", "-C", str(self.root), "-c", "user.name=t", "-c", "user.email=t@t",
                               "-c", "commit.gpgsign=false", "-c", "core.hooksPath=/dev/null", *args],
                              env={**os.environ, "GIT_AUTHOR_DATE": f"{self.COMMIT_TIME} +0000",
                                   "GIT_COMMITTER_DATE": f"{self.COMMIT_TIME} +0000"},
                              check=True, capture_output=True, text=True).stdout.strip()

    def commit(self, path, text):
        p = self.root / path
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(text)
        self.git("add", path)
        self.git("commit", "-qm", path + text)

    def test_missing_and_no_asm(self):
        self.assertEqual(ko.sweep_status(None, None, None)["state"], "missing")
        state = ko.sweep_status([row("a", "u1", 4, 0, 0, verdict="NO-ASM")], None, 1.0)
        self.assertEqual(state["state"], "stale")

    def test_swept_commit_counts_only_input_changes(self):
        meta = {"head": self.git("rev-parse", "HEAD")}
        rows = [row("a", "u1", 4, 1, 2), row("m", "u2", 4, 1, 1, verdict="MATCH", applied=True)]
        self.assertEqual(ko.sweep_status(rows, meta, 1.0)["state"], "fresh")
        self.commit("docs/x.md", "doc")
        self.assertEqual(ko.sweep_status(rows, meta, 1.0)["state"], "fresh")
        self.commit("src/u2.c", "the sweep's own applied match")
        self.assertEqual(ko.sweep_status(rows, meta, 1.0)["state"], "fresh")
        self.commit("tools/sweep_repairs/new.py", "repair")
        state = ko.sweep_status(rows, meta, 1.0)
        self.assertEqual(state["state"], "stale")
        self.assertIn("1 commit", state["why"])

    def test_rerun_covers_only_the_changed_units(self):
        # 2026-12-03: kickoff printed `sweep.py --apply`, a plan-only sweep that covered 0 targets.
        meta = {"head": self.git("rev-parse", "HEAD"), "scope": "all"}
        rows = [row("a", "u1", 4, 1, 2)]
        self.assertEqual(ko.rerun_commands(ko.sweep_status(rows, meta, 1.0)), [])
        self.commit("src/game/u3.c", "match")
        self.commit("src/u1.c", "match")
        state = ko.sweep_status(rows, meta, 1.0)
        self.assertEqual(ko.rerun_commands(state), ["python3 tools/sweep.py --all --unit game/u3 --apply",
                                                    "python3 tools/sweep.py --all --unit u1 --apply"])
        self.commit("include/h.h", "type")
        self.assertEqual(ko.rerun_commands(ko.sweep_status(rows, meta, 1.0)), ["python3 tools/sweep.py --all --apply"])
        self.assertEqual(ko.rerun_commands(ko.sweep_status(None, None, None)), ["python3 tools/sweep.py --all --apply"])

    def test_unit_sweep_clears_its_commits(self):
        meta = {"head": self.git("rev-parse", "HEAD"), "scope": "all"}
        rows = [row("a", "u1", 4, 1, 2)]
        self.commit("src/u1.c", "match")
        self.commit("src/u2.c", "match")
        meta["units"] = {"u1": self.git("rev-parse", "HEAD")}
        state = ko.sweep_status(rows, meta, 1.0)
        self.assertIn("1 commit", state["why"])
        self.assertEqual(ko.rerun_commands(state), ["python3 tools/sweep.py --all --unit u2 --apply"])
        meta["units"]["u2"] = self.git("rev-parse", "HEAD")
        self.assertEqual(ko.sweep_status(rows, meta, 1.0)["state"], "fresh")
        self.commit("src/u1.c", "later")  # after the unit sweep: stale again
        self.assertEqual(ko.sweep_status(rows, meta, 1.0)["state"], "stale")

    def test_plan_scoped_full_sweep_is_stale(self):
        meta = {"head": self.git("rev-parse", "HEAD"), "scope": "plan"}
        state = ko.sweep_status([row("a", "u1", 4, 1, 2)], meta, 1.0)
        self.assertEqual(state["state"], "stale")
        self.assertEqual(ko.rerun_commands(state), ["python3 tools/sweep.py --all --apply"])

    def test_mtime_fallback_and_unknown_commit(self):
        rows = [row("a", "u1", 4, 1, 2)]
        self.assertEqual(ko.sweep_status(rows, None, 4e9)["state"], "fresh")
        # 2027-01-01: git read `--since=@1` as "the 1st of this month, now", so this was "fresh"
        # whenever the second ticked over after the fixture's commit. Only on the 1st of a month.
        self.assertEqual(ko.sweep_status(rows, None, 1.0)["state"], "stale")  # base commit is newer
        self.assertEqual(ko.sweep_status(rows, None, self.COMMIT_TIME - 1)["state"], "stale")
        self.assertEqual(ko.sweep_status(rows, None, self.COMMIT_TIME + 1)["state"], "fresh")
        self.assertEqual(ko.sweep_status(rows, {"head": "0" * 40}, 4e9)["state"], "fresh")  # falls back


class RecommendTests(unittest.TestCase):
    fresh = {"state": "fresh", "why": "-"}
    unit = {"unit": "u9", "wave_bytes": 900}

    def test_stale_or_missing_sweep_comes_first(self):
        for state in ("stale", "missing"):
            lane, _, _ = ko.recommend({"state": state, "why": "x"}, {"functions": 3, "bytes": 99}, self.unit, None, {})
            self.assertEqual(lane, "sweep")

    def test_near_misses_then_unit_then_workflow(self):
        near = {"functions": 2, "bytes": 300}
        none = {"functions": 0, "bytes": 0}
        self.assertEqual(ko.recommend(self.fresh, near, self.unit, None, {})[0], "near-misses")
        self.assertEqual(ko.recommend(self.fresh, none, self.unit, None, {})[0], "unit")
        self.assertEqual(ko.recommend(self.fresh, none, None, {"cells": ["b"], "bytes80": 1}, {})[0], "workflow")
        self.assertEqual(ko.recommend(self.fresh, none, None, None, {})[0], "none")

    def test_measured_rates_override_and_blocker_alternative(self):
        near = {"functions": 2, "bytes": 300}
        lane, why, _ = ko.recommend(self.fresh, near, self.unit, None, {"near-misses": 100.0, "unit": 500.0})
        self.assertEqual(lane, "unit")
        self.assertIn("measured", why)
        self.assertEqual(ko.recommend(self.fresh, near, self.unit, None, {"unit": 500.0})[0], "near-misses")
        _, _, alt = ko.recommend(self.fresh, near, self.unit, {"cells": ["void *"], "bytes80": 301}, {})
        self.assertIn("void *", alt)
        self.assertIsNone(ko.recommend(self.fresh, near, self.unit, {"cells": ["v"], "bytes80": 300}, {})[2])

    def test_nuanim_rechecks_do_not_inflate_lane_yield(self):
        legacy = {"lane": "plan", "verified": 4, "verified_bytes": 2136,
                  "active_seconds": 674, "code_bytes_delta": 0}
        self.assertEqual(ko.lane_rates([legacy]), {})
        current = dict(legacy, new_verified=0, new_verified_bytes=0)
        self.assertEqual(ko.lane_rates([current]), {"plan": 0.0})
        self.assertIn("0 new", ko.yield_lines([current])[0])

    def test_rates_need_verified_bytes_and_old_records_stay_readable(self):
        old = {"unit": "src/u.c", "verified": 29, "active_seconds": 3600, "code_bytes_delta": 3680}
        new = {"lane": "near-misses", "verified": 4, "verified_bytes": 800, "new_verified": 4, "new_verified_bytes": 800, "active_seconds": 1800}
        self.assertEqual(ko.lane_rates([old, new]), {"near-misses": 1600.0})
        lines = ko.yield_lines([old, new])
        self.assertIn("unit src/u.c", lines[0])
        self.assertIn("new matches unknown", lines[0])
        self.assertIn("800 B = 1,600 B/h", lines[1])
        self.assertEqual(ko.yield_lines([]), ["no measurement (no finished bench runs in ~/.cache/lsw1/bench)"])

    def test_promotion_yield_counts_newly_counted_bytes(self):
        # A strict-only promotion verifies nothing new; before yield_bytes it read 0 B/h.
        promo = {"lane": "strict-only", "unit": "auto/u", "model": "m", "verified": 3, "verified_bytes": 920,
                 "new_verified": 0, "new_verified_bytes": 0, "counted_bytes": 920, "yield_bytes": 920,
                 "active_seconds": 1800}
        self.assertEqual(ko.lane_rates([promo]), {"strict-only": 1840.0})
        self.assertIn("920 B = 1,840 B/h (counted 920 B)", ko.yield_lines([promo])[0])


class StartTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        root = self.root = Path(self.tmp.name)
        build = root / "build" / "GL5E4F"
        (build / "asm").mkdir(parents=True)
        (build / "asm" / "u.s").write_text("")
        (build / "report.json").write_text("{}")
        (build / "main.dol").write_text("")
        (root / "work" / "sweep").mkdir(parents=True)
        (root / "work" / "sweep" / "results.json").write_text(json.dumps(
            [row("near1", "auto/u", 0x40, 19, 20), row("other", "auto/v", 0x40, 19, 20)]))
        ready = [{"name": n, "unit": u, "size": 0x40, "claimed": False, "unit_left": 3}
                 for n, u in (("near1", "auto/u"), ("t1", "auto/u"), ("t2", "auto/u"), ("other", "auto/v"))]
        self.behind = 0
        self.owned = set()
        self.claimed = []
        self.plan_claims = {"items": {}, "stale": []}
        fixture_plan = {"revision": 1, "stage": [
            {"id": "s1", "item": [{"id": "first", "functions": ["t2", "t1"]}, {"id": "second", "units": ["auto/u"]}]},
            {"id": "s2", "item": [{"id": "later", "units": ["auto/v"]}]}]}
        fixture_report = {"measures": {}, "units": [
            {"name": "main/auto/u", "functions": [{"name": n, "size": "64"} for n in ("near1", "t1", "t2")]},
            {"name": "main/auto/v", "functions": [{"name": "other", "size": "64"}]}]}
        snap = {"functions": 1, "code": 2, "strict_only_functions": 0, "strict_only_bytes": 0,
                "dol_sha1": "x", "head": "abc"}
        patches = [mock.patch.object(ko, "ROOT", root), mock.patch.object(ko, "BUILD", build),
                   mock.patch.object(sf, "ROOT", root), mock.patch.object(sf, "BASELINE", root / "work" / "sprint_baseline.json"),
                   mock.patch.object(ko.retail_report, "problem", return_value=None),
                   mock.patch.object(sf, "snapshot", return_value=snap),
                   mock.patch.object(sf, "behind_origin", side_effect=lambda: self.behind),
                   mock.patch.object(ko.nt, "collect", return_value=(ready, 0)),
                   mock.patch.object(ko.nt, "owned_units", side_effect=lambda rows, remote=True: self.owned),
                   mock.patch.object(ko, "worktree_summary", return_value=None),
                   mock.patch.object(ko, "plan_status", side_effect=lambda remote: plan.status(
                       plan=fixture_plan, report=fixture_report, cl=self.plan_claims, records=[])),
                   mock.patch.object(ko.plan, "claim", side_effect=lambda item: self.claimed.append(item) or item),
                   mock.patch.object(sb, "ROOT", root), mock.patch.object(sb, "EVENTS", root / "work" / "sprint_bench.jsonl"),
                   mock.patch.dict(os.environ, {"LSW1_CACHE": str(root / "cache")})]
        for p in patches:
            p.start()
            self.addCleanup(p.stop)

    def run_main(self, *argv):
        out, err = io.StringIO(), io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            code = ko.main(["--no-remote", "--sweep-dir", str(self.root / "work" / "sweep"), "--model", "m", *argv])
        return code, out.getvalue() + err.getvalue()

    def events(self):
        return [json.loads(l) for l in (self.root / "work" / "sprint_bench.jsonl").read_text().splitlines()]

    def test_start_needs_a_model(self):
        out, err = io.StringIO(), io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err), \
                mock.patch.dict(os.environ, {"LSW1_MODEL": ""}):
            code = ko.main(["--no-remote", "--sweep-dir", str(self.root / "work" / "sweep"),
                            "--model", "unknown", "--start-lane", "strict-only"])
        self.assertEqual(code, 2)
        self.assertIn("--model ID", err.getvalue())
        self.assertFalse((self.root / "work" / "sprint_bench.jsonl").exists())

    def test_new_run_does_not_inherit_the_last_runs_time(self):
        timing = self.root / "work" / "sprint_timing.json"
        timing.parent.mkdir(exist_ok=True)
        timing.write_text(json.dumps({"seconds": {"matching": 900}, "active": "paused"}))
        code, out = self.run_main("--start", "src/auto/u.c", "--off-plan", "test")
        self.assertEqual(code, 0, out)
        state = json.loads(timing.read_text())
        self.assertEqual((state["active"], sum(state["seconds"].values())), ("matching", 0))

    def test_start_is_idempotent(self):
        code, out = self.run_main("--start", "src/auto/u.c", "--off-plan", "test")
        self.assertEqual(code, 0, out)
        base = json.loads(sf.BASELINE.read_text())
        self.assertEqual(base["queue"], ["near1", "t1", "t2"])
        self.assertEqual((base["lane"], base["unit"]), ("unit", "auto/u"))
        self.assertEqual([e["kind"] for e in self.events()], ["start"])
        self.assertEqual((self.events()[0]["lane"], self.events()[0]["unit"]), ("unit", "auto/u"))
        self.assertTrue((self.root / "work" / "sprint_timing.json").exists())
        timing = self.root / "work" / "sprint_timing.json"
        timing.write_text(json.dumps({"seconds": {"matching": 900}, "active": "paused"}))
        code, out = self.run_main("--start", "auto/u", "t9", "--off-plan", "test")
        self.assertEqual(json.loads(timing.read_text())["seconds"]["matching"], 900)  # same run resumes
        self.assertEqual(code, 0, out)
        self.assertIn("baseline: kept", out)
        self.assertIn("already open", out)
        self.assertEqual(json.loads(sf.BASELINE.read_text())["queue"], ["near1", "t1", "t2", "t9"])
        self.assertEqual(len(self.events()), 1)

    def test_other_lane_needs_restart(self):
        self.assertEqual(self.run_main("--start", "auto/u", "--off-plan", "test")[0], 0)
        code, out = self.run_main("--start-lane", "near-misses", "--off-plan", "test")
        self.assertEqual(code, 2)
        self.assertIn("--restart", out)
        code, out = self.run_main("--start-lane", "near-misses", "--restart", "--off-plan", "test", "--all")
        self.assertEqual(code, 0, out)
        self.assertEqual(json.loads(sf.BASELINE.read_text())["queue"], ["near1", "other"])
        self.assertEqual(self.events()[0]["lane"], "near-misses")

    def test_refusals_behind_missing_build_and_owned(self):
        off = ("--off-plan", "test")
        self.behind = 2
        code, out = self.run_main("--start", "auto/u", *off)
        self.assertEqual(code, 2)
        self.assertIn("2 commits behind", out)
        self.behind = 0
        self.owned = {"auto/u"}
        self.assertEqual(self.run_main("--start", "auto/u", *off)[0], 2)
        self.assertEqual(self.run_main("--start", "auto/u", "--force", *off)[0], 0)
        (ko.BUILD / "report.json").unlink()
        code, out = self.run_main("--start", "auto/u", "--restart", *off)
        self.assertEqual(code, 2)
        self.assertIn("run tools/build-quiet", out)


    def test_off_plan_starts_refuse_without_reason(self):
        for argv in (("--start", "auto/u"), ("--start-lane", "near-misses"), ("--start-lane", "sweep")):
            code, out = self.run_main(*argv)
            self.assertEqual(code, 2, argv)
            self.assertIn("--off-plan", out)
            self.assertIn("next item is first", out)
        self.assertFalse(sf.BASELINE.exists())
        self.assertEqual(self.claimed, [])
        code, out = self.run_main("--start", "--item", "second")  # any item of the current stage
        self.assertEqual(code, 0, out)
        self.assertEqual(self.claimed, ["second"])
        code, out = self.run_main("--start", "--item", "later", "--restart")  # stages are a priority
        self.assertEqual(code, 0, out)
        self.assertEqual(self.claimed, ["second", "later"])
        code, out = self.run_main("--start", "auto/u", "--off-plan", "runtime evidence", "--restart")
        self.assertEqual(code, 0, out)
        self.assertEqual(json.loads(sf.BASELINE.read_text())["off_plan"], "runtime evidence")
        self.assertEqual(self.events()[0]["off_plan"], "runtime evidence")

    def test_item_start_claims_and_queues_the_item(self):
        code, out = self.run_main("--start", "--item", "first")
        self.assertEqual(code, 0, out)
        self.assertEqual(self.claimed, ["first"])
        base = json.loads(sf.BASELINE.read_text())
        self.assertEqual((base["lane"], base["item"], base["queue"]), ("plan", "first", ["t2", "t1"]))
        self.assertNotIn("off_plan", base)
        self.assertEqual((self.events()[0]["lane"], self.events()[0]["item"]), ("plan", "first"))
        self.assertTrue(out.rstrip().endswith("\n".join(ko.KEEP_GOING)), out)  # the brief ends on the stop conditions
        self.assertIn("`agent-usage` says stop", out)
        self.assertEqual(self.run_main("--start", "--item", "first")[0], 0)  # idempotent
        self.assertIn("already open", self.run_main("--start", "--item", "first")[1])
        self.plan_claims = {"items": {"first": {"by": "elsewhere", "mine": False}}, "stale": []}
        code, out = self.run_main("--start", "--item", "first", "--restart")
        self.assertEqual(code, 2)
        self.assertIn("claimed by elsewhere", out)
        code, out = self.run_main("--start", "--item", "second", "--restart")  # now the next item
        self.assertEqual(code, 0, out)

    def test_item_next_sizes_the_pick_to_the_budget(self):
        """2026-12-02: 15-minute hillclimb runs started the data item (no functions) and a single
        7,100-byte function and changed nothing. `--item next` with a short budget skips both."""
        big = {"measures": {}, "units": [
            {"name": "main/auto/u", "functions": [{"name": "t1", "size": "64"}, {"name": "t2", "size": "64"},
                                                  {"name": "near1", "size": str(0x2000)}]},
            {"name": "main/auto/v", "functions": [{"name": "other", "size": "200"}]}]}
        fixture = {"revision": 1, "stage": [
            {"id": "s0", "alongside": True, "item": [{"id": "data", "data": True}]},
            {"id": "s1", "item": [{"id": "huge", "functions": ["near1"]}]},
            {"id": "s2", "item": [{"id": "mid", "units": ["auto/v"]}, {"id": "small", "functions": ["t1", "t2"]}]}]}
        state = lambda remote: plan.status(plan=fixture, report=big, cl=self.plan_claims, records=[])
        ns = lambda minutes: argparse.Namespace(no_remote=True, budget_minutes=minutes)
        with mock.patch.object(ko, "plan_status", side_effect=state):
            self.assertEqual(ko.resolve_next(ns(60)), ("data", "the plan's next item"))
            item, why = ko.resolve_next(ns(15))
            self.assertEqual(item, "small")
            self.assertIn("the plan's next is data", why)
            self.plan_claims = {"items": {"small": {"by": "x", "mine": False}, "mid": {"by": "x", "mine": False}},
                                "stale": []}
            self.assertEqual(ko.resolve_next(ns(15))[0], "huge")  # the only free function item
            self.plan_claims = {"items": {"huge": {"by": "me", "mine": True}}, "stale": []}
            self.assertEqual(ko.resolve_next(ns(15)), ("huge", "this checkout's claim"))
            self.plan_claims = {"items": {}, "stale": []}
            code, out = self.run_main("--start", "--item", "next", "--budget-minutes", "15")
            self.assertEqual(code, 0, out)
            self.assertIn("next item: small", out)
            self.assertEqual(self.claimed, ["small"])

    def test_item_start_puts_sweep_matches_last_and_says_apply(self):
        # transposeClipPlanes (2026-11-13): the sweep had strict-matched it, kickoff queued it as hand work.
        (self.root / "work" / "sweep" / "results.json").write_text(json.dumps(
            [row("t2", "auto/u", 0x40, 16, 16, verdict="MATCH"), row("t1", "auto/u", 0x40, 10, 16)]))
        code, out = self.run_main("--start", "--item", "first")
        self.assertEqual(code, 0, out)
        self.assertEqual(json.loads(sf.BASELINE.read_text())["queue"], ["t1", "t2"])
        self.assertIn("sweep already strict-matches 1 of them (t2)", out)
        self.assertIn("python3 tools/sweep.py --unit auto/u --apply && bash build.sh", out)
        self.assertIn("score_fn.py t1 ", out)
        self.assertNotIn("score_fn.py t2 ", out)

    def test_near_miss_lane_defaults_to_the_plan_scope(self):
        rows = [row("t1", "auto/u", 0x10, 19, 20), row("near1", "auto/u", 0x80, 19, 20),
                row("other", "auto/v", 0x400, 19, 20)]
        (self.root / "work" / "sweep" / "results.json").write_text(json.dumps(rows))
        code, out = self.run_main("--start-lane", "near-misses", "--off-plan", "permuter burst")
        self.assertEqual(code, 0, out)
        self.assertEqual(json.loads(sf.BASELINE.read_text())["queue"], ["t1", "near1"])


class FinishHelperTests(unittest.TestCase):
    def test_return_type_on_previous_line(self):
        text = ("static s32\nhelper(void)\n{\n}\nvoid *\nfn_A(int a,\n    int b) {\n}\n"
                "__attribute__((noinline)) static void\nfn_B(void) {\n}\nint x;\nvoid c(void) {\n"
                "    if (x)\n    {\n    }\n}\nsize_t\n_DEFUN (strlen, (s), const char *s)\n{\n}\n")
        self.assertEqual(sf.defined_functions(text), ["helper", "fn_A", "fn_B", "c"])
        self.assertEqual(sf.global_functions(text), ["fn_A", "c"])


if __name__ == "__main__":
    unittest.main()


class ItemProfileTest(unittest.TestCase):
    def test_hard_item_warns_and_orders_cheapest_first(self):
        from tools import kickoff
        rows = [{"name": "big", "size": 3000, "closeness": 0.5}, {"name": "mid", "size": 800, "closeness": 0.6}]
        lines = kickoff.item_profile(rows, ["big", "mid"], {})
        self.assertTrue(any("HARD ITEM" in l for l in lines))
        self.assertLess(lines[0].index("mid"), lines[0].index("big"))

    def test_small_function_is_not_hard(self):
        from tools import kickoff
        lines = kickoff.item_profile([{"name": "s", "size": 64, "closeness": 0.1}], ["s"], {})
        self.assertFalse(any("HARD ITEM" in l for l in lines))

    def test_budget_sizes_hand_work_and_names_unswept(self):
        from tools import kickoff
        rows = [{"name": "a", "size": 16, "closeness": 0.5, "verdict": "MISMATCH"},
                {"name": "b", "size": 32, "closeness": 0.2, "verdict": "MISMATCH"},
                {"name": "swept", "size": 8, "closeness": 1.0, "verdict": "MATCH"}]
        lines = kickoff.item_profile(rows, ["a", "b", "swept", "missing"], {}, minutes=10, per_min=0.1)
        text = "\n".join(lines)
        self.assertIn("fits about 1 of 3", text)
        self.assertIn("Start a", text)
        self.assertIn("b, missing", text)
        self.assertIn("1 already sweep-matched", text)
        self.assertIn("no sweep draft: missing", text)
        quiet = kickoff.item_profile(rows, ["a"], {}, minutes=0, per_min=0.2)
        self.assertFalse(any(line.startswith("budget:") for line in quiet))


class FarmWinLines(unittest.TestCase):
    def test_farm_wins_skip_the_sweep_and_say_how_to_port(self):
        item = {"id": ko.plan.FARM_ID, "units": ["main/game/a"], "functions": ["fn_1"], "farm": True,
                "retry": True, "data": False, "fn_left": 1, "bytes_left": 40}
        ps = {"revision": 1, "current": "s1", "mine": None, "claims": {"stale": []}, "warnings": [],
              "next": {"item": item, "stage": "s1", "lookahead": False}}
        state = {"plan": ps, "sweep": {"state": "stale", "why": "1 commit(s)"}, "rows": None}
        with mock.patch.object(ko.plan.shared_work, "farm_dir", return_value=Path("/farm")):
            text = "\n".join(ko.plan_lines(state))
        self.assertNotIn("sweep.py", text)
        self.assertIn("permute_review.py fn_1 --root /farm", text)
        self.assertIn("verify_fn.py fn_1 --build --strict-symbols", text)
        item = {**item, "farm": False}
        state["plan"]["next"]["item"] = item
        self.assertIn("sweep.py --unit main/game/a --apply", "\n".join(ko.plan_lines(state)))


class StrictOnlyLaneTests(unittest.TestCase):
    UNITS = [{"unit": "auto/a", "functions": ["f1", "f2"], "bytes": 900},
             {"unit": "auto/b", "functions": ["g1"], "bytes": 500},
             {"unit": "auto/c", "functions": ["h1"], "bytes": 100}]

    def test_parked_table(self):
        doc = ("# x\n## Parked units\n\n| Unit | Why |\n|---|---|\n| `auto/a` | needs a .text cut |\n"
               "## Other\n| `auto/b` | not parked |\n")
        self.assertEqual(ko.strict_parked(doc), {"auto/a": "needs a .text cut"})

    DOC = ("# x\n\n## Parked units\n\nIntro.\n\n| Unit | Why |\n|---|---|\n| `auto/a` | old |\n\n"
           "## Pitfalls seen\n\n- one\n")

    def test_park_doc_appends_or_replaces_the_row(self):
        added = ko.park_doc(self.DOC, "auto/b", "needs a cut")
        self.assertEqual(ko.strict_parked(added), {"auto/a": "old", "auto/b": "needs a cut"})
        self.assertIn("| `auto/b` | needs a cut |\n\n## Pitfalls seen", added)
        replaced = ko.park_doc(added, "auto/a", "new")
        self.assertEqual(ko.strict_parked(replaced), {"auto/a": "new", "auto/b": "needs a cut"})
        self.assertEqual(replaced.count("auto/a"), 1)
        with self.assertRaises(ValueError):
            ko.park_doc("# no table\n", "auto/a", "x")

    def test_park_holds_for_other_checkouts_until_main_lists_it(self):
        with tempfile.TemporaryDirectory() as tmp:
            mine, other, parks = Path(tmp, "mine"), Path(tmp, "other"), Path(tmp, "parks")
            for tree in (mine, other):
                (tree / "docs").mkdir(parents=True)
                (tree / ko.STRICT_REL).write_text(self.DOC)
            with mock.patch.object(ko, "parks_dir", return_value=parks), \
                    mock.patch.object(ko.plan, "current_branch", return_value="t3/x"):
                ko.park_strict("auto/b", "needs a cut", mine, now=1000)
                # The other checkout's table lacks the row; the record parks it there anyway.
                self.assertNotIn("auto/b", ko.strict_parked((other / ko.STRICT_REL).read_text()))
                self.assertIn("auto/b", ko.strict_parked((mine / ko.STRICT_REL).read_text()))
                self.assertEqual(ko.pending_parks({}, other, now=2000), {"auto/b": "needs a cut"})
                row, _ = ko.strict_choose(self.UNITS, {}, {**ko.pending_parks({}, other, now=2000), "auto/a": "x"}, set())
                self.assertEqual(row["unit"], "auto/c")
                # Expired: the docs PR never landed.
                self.assertEqual(ko.pending_parks({}, other, now=1000 + 3600 * (ko.PARK_HOURS + 1)), {})
                self.assertFalse(list(parks.glob("*.json")))
                # Landed on origin/main: the record is dropped, main's table parks it.
                ko.park_strict("auto/b", "needs a cut", mine, now=1000)
                self.assertEqual(ko.pending_parks({"auto/b": "needs a cut"}, other, now=2000), {})
                self.assertFalse(list(parks.glob("*.json")))
                # Its worktree is gone.
                ko.park_strict("auto/b", "needs a cut", mine, now=1000)
                (mine / ko.STRICT_REL).unlink(); (mine / "docs").rmdir(); mine.rmdir()
                self.assertEqual(ko.pending_parks({}, other, now=2000), {})

    def test_choose_skips_parked_claimed_and_boundary(self):
        leads = {"auto/b": {"kind": "one header copy late", "proposed_start": 0x80000000}}
        row, _ = ko.strict_choose(self.UNITS, leads, {}, set())
        self.assertEqual(row["unit"], "auto/a")
        row, _ = ko.strict_choose(self.UNITS, leads, {"auto/a": "x"}, set())
        self.assertEqual((row["unit"], row["lead"]["kind"]), ("auto/b", "one header copy late"))
        row, _ = ko.strict_choose(self.UNITS, leads, {"auto/a": "x"}, set(), source_only=True)
        self.assertEqual(row["unit"], "auto/c")
        row, why = ko.strict_choose(self.UNITS, leads, {"auto/a": "x"}, {ko.strict_key("auto/c")},
                                    source_only=True)
        self.assertIsNone(row)
        self.assertIn("1 parked, 1 wrong TU start, 1 claimed", why)

    def test_named_unit(self):
        row, why = ko.strict_choose(self.UNITS, {}, {}, {ko.strict_key("auto/b")}, want="auto/b")
        self.assertIsNone(row)
        self.assertIn("claimed", why)
        row, _ = ko.strict_choose(self.UNITS, {}, {}, {ko.strict_key("auto/b")}, want="auto/b", force=True)
        self.assertEqual(row["unit"], "auto/b")
        row, why = ko.strict_choose(self.UNITS, {}, {}, set(), want="auto/z")
        self.assertIn("no strict-only functions", why)

    def test_strict_only_state_hides_empty_lane_and_does_not_offer_when_no_source_only(self):
        meta = {"f1": ["auto/a", 450, 99.0], "f2": ["auto/a", 450, 99.0],
                "g1": ["auto/b", 500, 99.0]}
        strict = {"f1", "f2", "g1"}
        # All units parked -> None (lane not offered at all)
        with mock.patch.object(ko, "_cached_boundary_rows", return_value=[]), \
                mock.patch.object(ko, "all_parked", return_value={"auto/a": "p", "auto/b": "p"}):
            self.assertIsNone(ko.strict_only_state(strict=strict, fn_meta=meta))
        # One parked, one wrong TU start -> source_only_free == 0, lane_table does NOT offer ->
        with mock.patch.object(ko, "_cached_boundary_rows", return_value=[{"unit": "auto/b"}]), \
                mock.patch.object(ko, "all_parked", return_value={"auto/a": "p"}):
            so = ko.strict_only_state(strict=strict, fn_meta=meta)
            self.assertIsNotNone(so)
            self.assertEqual(so["source_only_free"], 0)
            st = {"rows": ROWS, "ready": {"a"}, "owned": set(), "sweep_dir": Path("work/sweep"),
                  "sweep": {"state": "fresh", "why": "ok", "age_hours": 1.0}, "ready_error": None,
                  "units": [], "blockers": None, "worktrees": "ok", "strict_only": so}
            so_line = next(l for l in ko.lane_table(st)[0] if "strict-only" in l)
            self.assertIn("none free for --source-only", so_line)
            self.assertNotIn("->", so_line)
            self.assertNotIn("strict_only_promotion.md", so_line)
        # Free source-only unit exists -> offered with only the free unit
        with mock.patch.object(ko, "_cached_boundary_rows", return_value=[]), \
                mock.patch.object(ko, "all_parked", return_value={"auto/a": "p"}):
            so = ko.strict_only_state(strict=strict, fn_meta=meta)
            self.assertEqual(so["source_only_free"], 1)
            self.assertEqual(so["source_only_units"], [("auto/b", 500)])
            st["strict_only"] = so
            so_line = next(l for l in ko.lane_table(st)[0] if "strict-only" in l)
            self.assertIn("auto/b 500", so_line)
            self.assertNotIn("auto/a", so_line)
            self.assertIn("--start-lane strict-only", so_line)


class StartBriefTests(unittest.TestCase):
    def test_start_target_brief_prints_order_seed_park_and_exact_next_command(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            draft = root / "work" / "sweep" / "fn_top" / "sweep_draft.c"
            draft.parent.mkdir(parents=True)
            draft.write_text("void fn_top(void) {}\n")
            src = root / "src" / "auto" / "u.c"
            src.parent.mkdir(parents=True)
            src.write_text("int x;\n")
            item = {"id": "demo", "stage": "s1", "units": ["auto/u"], "functions": ["fn_top", "fn_low"],
                    "reopened": ["fn_top"]}
            st = {"parked": {"fn_top": "best 45/50: spill r29; next: move cursor local"}}
            fn_meta = {"fn_top": ["auto/u", 0x80, 90.0], "fn_low": ["auto/u", 0x120, 40.0]}
            sweep_rows = [row("fn_top", "auto/u", 0x80, 45, 50)]
            with mock.patch.object(ko, "ROOT", root), mock.patch.object(plan, "ROOT", root):
                enriched = plan.item_targets(item, st, fn_meta=fn_meta, sweep_rows=sweep_rows,
                                             sweep_dir=root / "work" / "sweep", defined=set())
                lines, head, cmds = ko.start_target_brief(item, enriched, sweep_rows, 45.0, 0.2)
            text = "\n".join(lines)
            self.assertEqual(head["name"], "fn_top")
            self.assertIn("First target: fn_top (0x80 B, src/auto/u.c)", text)
            self.assertIn("sweep 45/50 (90%)", text)
            self.assertIn("hypothesis: best 45/50: spill r29", text)
            self.assertIn("next idea:  move cursor local", text)
            self.assertIn("score_fn.py fn_top src/auto/u.c --body work/sweep/fn_top/sweep_draft.c --diff-json",
                          "\n".join(cmds))

    def test_start_target_brief_extracts_ledger_seed_for_prodg_unit(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            led_file = root / "ledger.json"
            led_file.write_text(json.dumps({"sources": {"src/auto/u.c": {"text": "void fn_a(void) {}\n"}}}))
            item = {"id": "demo", "stage": "s1", "units": ["auto/u"], "functions": ["fn_a"], "reopened": []}
            st = {"parked": {"fn_a": "best 18/20: cr4 spill; next: split branch"}}
            fn_meta = {"fn_a": ["auto/u", 0x50, 90.0]}
            ledger = {"fn_a": {"exact": 18, "target": 20, "ratio": 0.9, "verdict": "MISMATCH",
                               "path": str(led_file), "unit": "auto/u", "hypothesis": "h",
                               "timestamp": "", "src_keys": ["src/auto/u.c"]}}
            with mock.patch.object(ko, "ROOT", root), mock.patch.object(plan, "ROOT", root):
                enriched = plan.item_targets(item, st, fn_meta=fn_meta, ledger_seeds=ledger, defined=set())
                lines, head, cmds = ko.start_target_brief(item, enriched, None, 45.0, 0.2)
            self.assertTrue((root / "work" / "fn_a" / "seed.c").is_file())
            self.assertIn("-> work/fn_a/seed.c", "\n".join(lines))
            self.assertIn("score_fn.py fn_a work/fn_a/seed.c --diff-json", "\n".join(cmds))


@unittest.skipUnless(shutil.which("ninja"), "retail report freshness uses Ninja")
class ReportFreshnessTests(unittest.TestCase):
    def test_stale_build_blocks_selection_until_rebuilt(self):
        root = Path(self.enterContext(tempfile.TemporaryDirectory()))
        build = root / "build/GL5E4F"
        (build / "asm").mkdir(parents=True)
        (build / "asm/test.s").touch()
        (build / "main.dol").touch()
        report = build / "report.json"
        source = root / "input.json"
        source.write_text(json.dumps({"measures": {"matched_code": 509528}, "units": [
            {"name": "main/u", "functions": [{"name": "left", "size": 4}]}]}))
        (root / "build.ninja").write_text(
            "rule report\n  command = cp $in $out\nbuild build/GL5E4F/report.json: report input.json\n")
        rebuild = ["ninja", str(report.relative_to(root))]
        subprocess.run(rebuild, cwd=root, check=True, capture_output=True)
        source.write_text(source.read_text().replace("509528", "892136"))
        os.utime(report, (1, 1))  # deterministic even on a coarse filesystem

        plan_file = root / "plan.toml"
        for module, name, value in ((ko, "ROOT", root), (ko, "BUILD", build),
                                    (ko.plan, "ROOT", root), (ko.plan, "REPORT", report),
                                    (ko.plan, "PLAN", plan_file), (sf, "ROOT", root),
                                    (sf, "BASELINE", root / "work/sprint_baseline.json")):
            self.enterContext(mock.patch.object(module, name, value))
        for module, name, value in ((ko.nt, "collect", ([], 0)), (ko, "worktree_summary", ""),
                                    (ko.sb, "compare", []), (ko.plan, "strict_only", set()),
                                    (ko.plan, "claims", {"items": {}, "stale": []})):
            self.enterContext(mock.patch.object(module, name, return_value=value))
        strict = self.enterContext(mock.patch.object(ko, "strict_only_state", return_value=None))
        claim = self.enterContext(mock.patch.object(ko.plan, "claim"))

        def kickoff(*args):
            out = io.StringIO()
            with contextlib.redirect_stdout(out), contextlib.redirect_stderr(out):
                code = ko.main(["--no-remote", *args])
            return code, out.getvalue()

        for args in ((), ("--start", "--item", "next"), ("--start", "--item", "unit"),
                     ("--start-lane", "strict-only"), ("--start", "u", "--off-plan", "test"),
                     ("--unattended", "--start", "--launched-at", "1")):
            with self.subTest(args=args):
                code, out = kickoff(*args)
                self.assertEqual(code, 2 if args else 0, out)
                self.assertIn("stale build/GL5E4F/report.json", out)
                self.assertIn("tools/build-quiet", out)
                for misleading in ("build ready", "509,528", "plan needs revision", "Recommendation:", "next item:"):
                    self.assertNotIn(misleading, out)
        with contextlib.redirect_stderr(io.StringIO()):
            self.assertEqual(sf.main(["--baseline", "--allow-behind"]), 2)
            self.assertEqual(ko.plan.main(["--validate"]), 2)
        claim.assert_not_called()
        strict.assert_not_called()
        self.assertFalse(sf.BASELINE.exists())
        self.assertFalse((root / "work/sprint_bench.jsonl").exists())

        subprocess.run(rebuild, cwd=root, check=True, capture_output=True)
        plan_file.write_text('revision = 1\n[[stage]]\nid = "s"\n[[stage.item]]\nid = "unit"\n'
                             'functions = ["left", "typo"]\n')
        code, out = kickoff()
        self.assertEqual(code, 0, out)
        self.assertIn("build ready", out)
        self.assertIn("892,136", out)
        self.assertIn("Recommendation: stage s, item unit", out)
        self.assertIn("plan needs revision: item unit names function typo", out)
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(ko.plan.main(["--validate"]), 1)


class InheritedCommitTests(unittest.TestCase):
    """A child cut from its parent's branch carries the parent's commits; kickoff refuses it."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        patch = mock.patch.object(ko, "ROOT", self.root)
        patch.start()
        self.addCleanup(patch.stop)
        env = {"GIT_AUTHOR_NAME": "t", "GIT_AUTHOR_EMAIL": "t@t", "GIT_COMMITTER_NAME": "t",
               "GIT_COMMITTER_EMAIL": "t@t", "HOME": self.tmp.name, "PATH": os.environ["PATH"]}
        self.git = lambda *a: subprocess.run(["git", *a], cwd=self.root, env=env, check=True,
                                             capture_output=True, text=True).stdout.strip()
        self.git("init", "-q", "-b", "main")
        self.commit("base")
        self.git("update-ref", "refs/remotes/origin/main", "HEAD")

    def commit(self, msg):
        self.git("commit", "-q", "--allow-empty", "-m", msg)

    def args(self):
        return argparse.Namespace(allow_stacked=False)

    def test_fresh_and_own_commits_pass(self):
        self.git("switch", "-q", "-c", "t3/child", "origin/main")
        self.assertEqual(ko.inherited_commits(), [])
        self.commit("child work")
        self.assertEqual(ko.inherited_commits(), [])

    def test_child_of_a_parent_branch_is_refused(self):
        self.git("switch", "-q", "-c", "t3/parent-park")
        self.commit("docs: park a unit")
        self.git("switch", "-q", "-c", "t3/child")
        found = ko.inherited_commits()
        self.assertEqual([(s, b) for _, s, b in found], [("docs: park a unit", ["t3/parent-park"])])
        err = io.StringIO()
        with contextlib.redirect_stderr(err):
            self.assertTrue(ko.refuse_inherited(self.args()))
        self.assertIn("t3/parent-park", err.getvalue())
        self.assertIn("--allow-stacked", err.getvalue())
        self.assertFalse(ko.refuse_inherited(argparse.Namespace(allow_stacked=True)))
        # The child's own later commit does not hide the inherited one.
        self.commit("child work")
        self.assertEqual(len(ko.inherited_commits()), 1)
