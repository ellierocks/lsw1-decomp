"""Handoff line and the strict-gap cache.

`--strict-gap` used to re-run the verifier on every candidate on every call. A hillclimb
run calls it several times; the second call must not check again.
"""
import json
import tempfile
import unittest
from pathlib import Path

from tools import matching_progress


class HandoffLineTests(unittest.TestCase):
    def test_delta_uses_the_baseline_percent_and_adds_strict_only(self):
        line = matching_progress.hillclimb_line(
            {"matched_code_percent": 38.081474, "matched_functions": 3686},
            203,
            {"code_percent": 38.003574},
        )
        self.assertEqual(line, '--metric "38.003574% → 38.081474%" --score 3889')

    def test_missing_baseline_percent_is_the_current_figure_only(self):
        line = matching_progress.hillclimb_line(
            {"matched_code_percent": 38.0, "matched_functions": 10},
            2,
            {},
        )
        self.assertEqual(line, '--metric "38.000000%" --score 12')

    def test_finish_record_matches_the_handoff_line(self):
        from tools import sprint_finish
        line = sprint_finish.hillclimb_record(
            {"code_percent": 10.0, "functions": 1, "strict_only_functions": 0},
            {"code_percent": 11.5, "functions": 4, "strict_only_functions": 1},
        )
        self.assertEqual(line, '--metric "10.000000% → 11.500000%" --score 5')


class StrictGapCacheTests(unittest.TestCase):
    def test_second_call_does_not_recheck(self):
        report = {"units": [{"name": "main/u", "functions": [
            {"name": "gap", "size": "8", "fuzzy_match_percent": 99.0},
            {"name": "full", "size": "8", "fuzzy_match_percent": 100.0},
        ]}]}
        calls = []

        def check(name):
            calls.append(name)
            return True

        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "report.json"
            path.write_text(json.dumps(report))
            first = matching_progress.strict_only_gap(path, check=check)
            second = matching_progress.strict_only_gap(path, check=check)
        self.assertEqual(first, {"functions": 1, "bytes": 8})
        self.assertEqual(second, first)
        self.assertEqual(calls, ["gap"])


class CompactOutputTests(unittest.TestCase):
    def test_compact_includes_baseline_delta(self):
        import io, contextlib
        from unittest import mock
        matching = {
            "matched_code": 1000, "total_code": 2000, "matched_code_percent": 50.0,
            "matched_functions": 12, "total_functions": 20,
            "matched_data": 500, "total_data": 1000, "matched_data_percent": 50.0,
        }
        with tempfile.TemporaryDirectory() as td:
            base = Path(td) / "sprint_baseline.json"
            base.write_text(json.dumps({"code": 900, "functions": 10, "data": 400}))
            out = io.StringIO()
            with mock.patch.object(matching_progress, "BASELINE", base), \
                    mock.patch.object(matching_progress.progress, "read_report", return_value=matching), \
                    mock.patch.object(matching_progress, "source_backed_unit_count", return_value=1), \
                    mock.patch.object(matching_progress, "decompiled_source_count", return_value=1), \
                    mock.patch.object(matching_progress, "split_file_has_objects", return_value=True), \
                    mock.patch("sys.argv", ["matching_progress.py", "--compact"]), \
                    contextlib.redirect_stdout(out):
                matching_progress.main()
        text = out.getvalue()
        self.assertIn("code 50.0000%", text)
        self.assertIn("delta: code +100 B (+2 fn), data +100 B", text)


if __name__ == "__main__":
    unittest.main()
