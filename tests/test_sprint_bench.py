"""Exercise the sprint benchmark event log and summaries."""
import json
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools import sprint_bench as sb


class BenchTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.dir = Path(self.tmp.name)
        self.events = self.dir / "work" / "sprint_bench.jsonl"
        self.patches = [mock.patch.object(sb, "EVENTS", self.events),
                        mock.patch.object(sb, "ROOT", self.dir),
                        mock.patch.dict("os.environ", {"LSW1_CACHE": str(self.dir / "cache")})]
        for p in self.patches:
            p.start()

    def tearDown(self):
        for p in self.patches:
            p.stop()
        self.tmp.cleanup()

    def test_events_before_start_are_dropped(self):
        self.assertIsNone(sb.append("score", path=self.events, name="f", verdict="MATCH"))
        self.assertFalse(self.events.exists())

    def test_startup_split_and_throughput(self):
        git_file = self.dir / ".git"
        git_file.write_text("gitdir: x\n")
        import os
        os.utime(git_file, (1030, 1030))
        sb.start("model-x", "run1", launched_at=1000, now=1100)
        sb.append("time", path=self.events, now=1200, label="build", seconds=90, returncode=0)
        sb.append("score", path=self.events, now=1300, name="a", verdict="MISMATCH", exact=3, target=4)
        sb.append("score", path=self.events, now=1400, name="a", verdict="MATCH", exact=4, target=4)
        sb.append("score", path=self.events, now=1500, name="b", verdict="ERROR")
        s = sb.summarize(sb.load(self.events))
        self.assertEqual(s["startup"], {"worktree_seconds": 30.0, "agent_boot_seconds": 70.0,
                                        "launch_to_start_seconds": 100.0})
        self.assertEqual(s["steps_seconds"], {"build": 90})
        self.assertEqual((s["attempts"], s["compile_errors"], s["attempt_matches"]), (3, 1, 1))
        self.assertEqual(s["first_score_seconds"], 200.0)
        self.assertEqual(s["first_match_seconds"], 300.0)

    def test_finish_writes_a_comparable_summary(self):
        sb.start("model-x", "run2", launched_at=None, now=1000)
        out = sb.finish({"unit": "u", "verified": 6, "parked": 1, "active_seconds": 1800})
        self.assertTrue(out.is_file())
        saved = json.loads(out.read_text())
        self.assertEqual(saved["verified_per_active_hour"], 12.0)
        rows = sb.compare(out.parent)
        self.assertEqual(rows[0]["model"], "model-x")

    def test_promotion_yield_per_hour(self):
        sb.start("m", "run4", launched_at=None, now=1000, lane="strict-only", unit="u")
        out = sb.finish({"verified": 3, "verified_bytes": 920, "new_verified": 0, "new_verified_bytes": 0,
                         "counted": {"f": 920}, "counted_bytes": 920, "yield_bytes": 920, "active_seconds": 1800})
        row = sb.compare(out.parent)[0]
        self.assertEqual((row["new_verified_bytes_per_active_hour"], row["yield_bytes_per_active_hour"],
                          row["counted_bytes"]), (0, 1840, 920))

    def test_lane_bytes_and_open_run(self):
        self.assertIsNone(sb.current_start())
        sb.start("m", "run3", launched_at=None, now=1000, lane="near-misses", unit="u")
        self.assertEqual(sb.current_start()["lane"], "near-misses")
        out = sb.finish({"verified": 2, "verified_bytes": 400, "new_verified": 1, "new_verified_bytes": 100, "active_seconds": 1800})
        self.assertIsNone(sb.current_start())
        row = sb.compare(out.parent)[0]
        self.assertEqual((row["lane"], row["unit"], row["verified_bytes_per_active_hour"]), ("near-misses", "u", 800))
        self.assertEqual((row["new_verified"], row["new_verified_bytes"]), (1, 100))
        (out.parent / "old.json").write_text(json.dumps({"run_id": "old", "unit": "v", "started_at": 1}))
        (out.parent / "bad.json").write_text("{")
        rows = sb.compare(out.parent)
        self.assertEqual([r["run_id"] for r in rows], ["old", "run3"])
        self.assertIsNone(rows[0]["lane"])

    def test_finish_keeps_parked_names_and_archives_events(self):
        sb.start("m", "run4", launched_at=None, now=1000)
        out = sb.finish({"verified": 0, "parked": 1, "parked_names": ["fn_a"], "deferred_names": ["fn_b"],
                         "data_bytes_delta": 1280, "active_seconds": 60})
        saved = json.loads(out.read_text())
        self.assertEqual((saved["parked_names"], saved["deferred_names"]), (["fn_a"], ["fn_b"]))
        self.assertEqual(saved["data_bytes_delta"], 1280)
        self.assertEqual(sb.compare(out.parent)[0]["data_bytes_delta"], 1280)
        archived = self.dir / "cache" / "bench" / "events" / "run4.jsonl"
        self.assertEqual(archived.read_text(), self.events.read_text())


def _append_many(args):
    path, n, tag = args
    from tools import sprint_bench
    for i in range(n):
        sprint_bench.append("score", path=Path(path), name=f"f{tag}", verdict="MISMATCH", exact=i, target=99,
                            id=f"{tag}-{i}", src=f"{tag:0>8}{i:0>8}")


class FeedbackLoopTests(BenchTests):
    """Instrumentation for docs/matching_feedback_loop.md: dedup, provenance, reconciliation."""

    def score(self, now, name, verdict, exact, target=10, **kw):
        sb.append("score", path=self.events, now=now, name=name, verdict=verdict, exact=exact,
                  target=target, **kw)

    def test_concurrent_appends_are_whole_lines(self):
        from concurrent.futures import ProcessPoolExecutor
        sb.start("m", "conc", launched_at=None, now=1000)
        with ProcessPoolExecutor(4) as pool:
            list(pool.map(_append_many, [(str(self.events), 200, t) for t in "abcd"]))
        events = sb.load(self.events)
        self.assertEqual(len(events), 801)
        self.assertEqual(sb.summarize(events)["attempts"], 800)

    def test_torn_line_is_skipped(self):
        sb.start("m", "torn", launched_at=None, now=1000)
        with self.events.open("a") as fh:
            fh.write('{"kind": "score", "t": 10')
        self.assertEqual(len(sb.load(self.events)), 1)

    def test_duplicate_ids_count_once_and_sources_split(self):
        sb.start("m", "dup", launched_at=None, now=1000)
        self.score(1010, "a", "MISMATCH", 8, id="x1", source="manual", src="s1", phases={"compile": 1.5, "verify": 0.5})
        self.score(1010, "a", "MISMATCH", 8, id="x1", source="manual", src="s1", phases={"compile": 1.5, "verify": 0.5})
        self.score(1020, "a", "MATCH", 10, id="x2", source="replay", src="s2", transform="swap", phases={"compile": 2})
        sb.append("cache", path=self.events, now=1030, name="b", verdict="MATCH", exact=5, target=5, source="sweep")
        s = sb.summarize(sb.load(self.events))
        self.assertEqual((s["attempts"], s["compiler_calls"], s["cache_hits"]), (2, 2, 1))
        self.assertEqual(s["by_source"]["replay"]["matches"], 1)
        self.assertEqual(s["by_source"]["sweep"]["cache_hits"], 1)
        self.assertEqual(s["score_phase_seconds"], {"compile": 3.5, "verify": 0.5})
        self.assertEqual(s["first_match"], {"name": "a", "source": "replay", "transform": "swap"})
        self.assertEqual(s["first_match_seconds"], 20.0)
        f = s["functions"]["a"]
        self.assertEqual((f["first"], f["best"], f["distinct_sources"], f["provenance"]),
                         ([8, 10], [10, 10], 2, "automated"))
        self.assertEqual(s["tokens"]["coverage"], "unknown: no provider usage imported")

    def test_abandoned_time_and_verified_provenance(self):
        sb.start("m", "prov", launched_at=None, now=1000)
        self.score(1100, "won", "MATCH", 10, source="manual")
        self.score(1400, "lost", "MISMATCH", 9)
        self.score(1500, "lost", "MISMATCH", 9)
        sb.append("verify", path=self.events, now=1600, name="won", ok=True, bytes=40, provenance="manual")
        sb.append("verify", path=self.events, now=1600, name="ghost", ok=True, bytes=12, provenance="unlogged")
        s = sb.summarize(sb.load(self.events))
        self.assertEqual(s["functions"]["lost"]["abandoned_seconds"], 400.0)
        self.assertEqual(s["functions"]["won"]["abandoned_seconds"], 0.0)
        self.assertEqual(s["first_verified_seconds"], 600.0)
        self.assertEqual(s["verified_without_logged_match"], ["ghost"])

    def test_provider_usage_replaces_unknown_tokens(self):
        sb.start("m", "tok", launched_at=None, now=1000)
        usage = {"input_tokens": 5, "coverage": "1 imported runs only; other usage unknown"}
        self.assertEqual(sb.summarize(sb.load(self.events), usage)["tokens"]["input_tokens"], 5)

    def test_reconcile_against_replay_report_and_ledger(self):
        import hashlib, os
        from datetime import datetime, timezone
        sb.start("m", "rec", launched_at=None, now=1000)
        h1, h2, h3 = (hashlib.sha256(t).hexdigest() for t in (b"one", b"two", b"three"))
        self.score(1100, "fn", "MISMATCH", 8, src=h1[:16], source="replay")
        self.score(1200, "fn", "MISMATCH", 8, src=h3[:16], source="hillclimb")
        sb.append("verify", path=self.events, now=1300, name="fn", ok=True, provenance="unlogged")
        report = self.dir / "report.json"
        report.write_text(json.dumps({"name": "fn", "attempts": [{"sha256": h1}, {"sha256": h2}]}))
        os.utime(report, (1150, 1150))
        ledger = self.dir / "ledger"
        ledger.mkdir()
        stamp = datetime.fromtimestamp(1200, timezone.utc).isoformat()
        (ledger / "0001.json").write_text(json.dumps({"function": "fn", "timestamp": stamp, "returncode": 1,
                                                     "sources": {"src/u.c": {"sha256": h3}}}))
        old = datetime.fromtimestamp(10, timezone.utc).isoformat()
        (ledger / "0002.json").write_text(json.dumps({"function": "fn", "timestamp": old, "returncode": 1,
                                                     "sources": {"src/u.c": {"sha256": h2}}}))
        r = sb.reconcile(sb.load(self.events), [report], [ledger])
        self.assertEqual(r["replay"], {"expected": 2, "logged": 1, "missing": [f"fn:{h2[:16]}"]})
        self.assertEqual(r["hillclimb"], {"expected": 1, "logged": 1, "missing": []})
        self.assertEqual(r["verified_without_logged_match"], ["fn"])
        self.assertFalse(r["ok"])

    test_events_before_start_are_dropped = None
    test_startup_split_and_throughput = None
    test_finish_writes_a_comparable_summary = None
    test_promotion_yield_per_hour = None
    test_lane_bytes_and_open_run = None
    test_finish_keeps_parked_names_and_archives_events = None


if __name__ == "__main__":
    unittest.main()
