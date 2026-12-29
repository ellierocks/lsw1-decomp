"""Human score output uses strict rows and retains only the best candidate's object."""
import contextlib
import io
from pathlib import Path
import tempfile
import unittest
from unittest import mock

from tools import score_fn as sf


class ListingTests(unittest.TestCase):
    def listing(self, rows, target, mine, full=False):
        report = sf.vf.Report("fn", rows=rows)
        with mock.patch.object(sf.vf, "disassemble", side_effect=[target, mine]):
            return "\n".join(sf._verifier_listing(report, None, None, None, None, full))

    def test_alignment_labels_and_operands_survive_context_selection(self):
        rows = [(0, 0, "mapped", ""), (1, 1, "ok", ""), (None, 2, "length", ""),
                (2, 3, "ok", ""), (3, 4, "ok", "")]
        callee = "bl FunctionWithANameLongerThanTheOldColumnWidth"
        target = ["beq loc_8", "stw r3, 0x54(r1)", callee, "blr"]
        mine = ["beq loc_C", target[1], "mr r3, r4", callee, "blr"]
        result = self.listing(rows, target, mine)
        self.assertIn("0x54(r1)", result)
        self.assertIn("!! -", result)
        self.assertIn("0008 mr r3, r4", result)
        self.assertIn("loc_8: " + callee, result)
        self.assertIn("loc_C: " + callee, result)
        self.assertNotIn("beq", result)
        self.assertIn("omitted 2 rows (0 mismatches)", result)
        self.assertIn("~  0000 beq loc_8", self.listing(rows, target, mine, True))

    def test_dense_listing_is_bounded_with_an_exact_omission_count(self):
        rows = [(i, i, "operand", "") for i in range(300)]
        target, mine = ["mr r3, r4"] * 300, ["mr r3, r5"] * 300
        result = self.listing(rows, target, mine)
        self.assertLessEqual(len(result.encode()) + 1, sf.DIFF_BYTES)
        self.assertIn("!! 0000 mr r3, r4", result)
        omitted = len(rows) - result.count("!!")
        self.assertIn(f"omitted {omitted} rows ({omitted} mismatches)", result)
        self.assertIn("--full-diff", result)
        self.assertEqual(self.listing(rows, target, mine, True).count("!!"), len(rows))


class BatchTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        root = Path(tmp.name)
        self.source = root / "unit.c"
        self.source.write_text("extern int n;\nint fn(void) { return n; }\n")
        self.args = ["fn", str(self.source), "--no-queue", "--diff"]
        for i in range(3):
            body = root / f"{i}.c"
            body.write_text(f"extern int n;\nint fn(void) {{ return {i}; }}\n")
            self.args.extend(["--body", str(body)])

    def test_error_then_winner_then_tie_keeps_first_winner(self):
        def compile_body(source, obj, *unused):
            text = source.read_text()
            if "return 0" in text:
                return "compiler error\nsyntax error"
            obj.write_text(text)

        def listing(report, target, mine, target_path, obj, full):
            self.assertIn("return 1", obj.read_text())
            return ["!! first winner"]

        report = sf.vf.Report("fn", "MISMATCH", 1, target_insns=2, mine_insns=3,
                              diffs=[sf.vf.Diff("length", None, 2, "only in mine")])
        verified = report, None, None, None, None, None, None, False
        out, err = io.StringIO(), io.StringIO()
        with mock.patch.object(sf, "missing_toolchain", return_value=[]), \
             mock.patch.object(sf, "compile_source", side_effect=compile_body), \
             mock.patch.object(sf.vf, "verify", return_value=verified), \
             mock.patch.object(sf, "_verifier_listing", side_effect=listing) as render, \
             mock.patch.object(sf, "bench_note") as bench, \
             contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            self.assertEqual(sf.main(self.args), 1)
        render.assert_called_once()
        self.assertEqual(bench.call_count, 3)
        self.assertIn("0.c: ERROR syntax error", out.getvalue())
        self.assertEqual(out.getvalue().count("MISMATCH"), 2)
        self.assertIn(f"best: {self.source.parent}/1.c  first: length @mine 2", out.getvalue())
        self.assertEqual(err.getvalue().count("reused SOURCE declarations"), 1)
        self.assertIn("return n", self.source.read_text())

    def test_all_failures_return_error_and_no_winner(self):
        out = io.StringIO()
        with mock.patch.object(sf, "missing_toolchain", return_value=[]), \
             mock.patch.object(sf, "compile_source", return_value="bad source"), \
             contextlib.redirect_stdout(out), contextlib.redirect_stderr(io.StringIO()):
            self.assertEqual(sf.main(self.args + ["--no-bench"]), 2)
        self.assertEqual(out.getvalue().count("ERROR"), 3)
        self.assertNotIn("best:", out.getvalue())

    def test_rejects_ambiguous_outputs_before_compiling(self):
        with contextlib.redirect_stderr(io.StringIO()), mock.patch.object(sf, "compile_source") as compile_body:
            for option in (["--apply"], ["--json"], ["-o", "obj.o"], ["--diagnostics-dir", "dump"]):
                with self.assertRaises(SystemExit):
                    sf.main(self.args + option)
            compile_body.assert_not_called()
