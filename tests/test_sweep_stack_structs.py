"""`--stack-structs` is a second cached m2c draft, kept only when it scores better."""
import subprocess
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools import sweep


class StackStructDraftTests(unittest.TestCase):
    def test_command_carries_the_flag_into_the_cache_key(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            asm, ctx = root / "a.s", root / "c.i"
            asm.write_text("blr\n")
            ctx.write_text("int x;\n")
            body = "void f(void) {}\n"
            plain = sweep.m2c_cmd(ctx)
            stacked = sweep.m2c_cmd(ctx, stack_structs=True)
            self.assertNotIn("--stack-structs", plain)
            self.assertIn("--stack-structs", stacked)
            with mock.patch.object(sweep, "CACHE_ROOT", root / "cache"), \
                    mock.patch.object(sweep, "m2c_version", return_value="v1"), \
                    mock.patch.object(sweep, "run_m2c", return_value=body) as run:
                self.assertEqual(sweep.m2c_output(plain, asm, ctx), body)
                self.assertEqual(sweep.m2c_output(stacked, asm, ctx), body)
                self.assertEqual(run.call_count, 2)
                self.assertEqual(sweep.m2c_output(stacked, asm, ctx), body)
                self.assertEqual(run.call_count, 2)

    def test_draft_passes_the_flag_and_reports_an_m2c_error(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            asm = root / "f.s"
            asm.write_text("glabel f\nblr\n")
            (root / "out" / "f").mkdir(parents=True)
            body = "s32 f(void) {\n    return 1;\n}\n"
            with mock.patch.object(sweep, "OUT", root / "out"), \
                    mock.patch.object(sweep.pack_asm, "ensure_asm", return_value=asm), \
                    mock.patch.object(sweep, "m2c_output", return_value=body) as run:
                status, text = sweep.draft("f", None, stack_structs=True)
            self.assertEqual(status, "ok")
            self.assertIn("return 1;", text)
            self.assertIn("--stack-structs", run.call_args.args[0])
            with mock.patch.object(sweep, "OUT", root / "out"), \
                    mock.patch.object(sweep.pack_asm, "ensure_asm", return_value=asm), \
                    mock.patch.object(sweep, "m2c_output", return_value=""):
                self.assertEqual(sweep.draft("f", None, stack_structs=True), ("m2c-failed", ""))

    def test_error_and_duplicate_text_leave_the_queued_drafts(self):
        plain = (None, ("ok", "int f(void) { return 1; }\n"), False)
        fresh = ("ok", "int f(void) { return 2; }\n")
        ctx = Path("context.i")
        prepared = (Path("prepared.s"), "blr\n")
        for stacked in [("m2c-failed", ""), plain[1], fresh]:
            with self.subTest(stacked=stacked), mock.patch.object(sweep, "STACK_STRUCTS", True), \
                    mock.patch.object(sweep, "draft", side_effect=[plain[1]] * 4 + [stacked]) as draft:
                drafts = sweep.draft_candidates("f", ctx, prepared)
                self.assertEqual(next(drafts), plain)
                draft.assert_called_once_with("f", None, sized=False, prepared=prepared)
                self.assertEqual(list(drafts), [(ctx, fresh, True)] if stacked == fresh else [])
                self.assertEqual(draft.call_args, mock.call("f", ctx, stack_structs=True, prepared=prepared))

    def test_equal_exact_count_does_not_replace_the_existing_draft(self):
        current = {"verdict": "MISMATCH", "exact": 4}
        self.assertFalse(sweep.better({"verdict": "MISMATCH", "exact": 4}, current))
        self.assertTrue(sweep.better({"verdict": "MISMATCH", "exact": 5}, current))
        self.assertFalse(sweep.better({"verdict": "M2C-FAILED"}, current))


class IncludeDefinedTests(unittest.TestCase):
    def test_collects_definitions_in_the_unit(self):
        symbols = [("Kept", 0x80000000, 16), ("Elsewhere", 0x80000100, 16), ("Huge", 0x80000200, 0x200)]
        rows = [{"name": "Kept", "unit": "auto/game/config", "size": 16, "source": "src/auto/game/config.c"}]

        def lookup(addr, _splits):
            return "auto/game/config" if addr == 0x80000000 else "auto/other"

        with mock.patch("next_target.read_symbols", return_value=symbols), \
                mock.patch("next_target.defined_in_src", return_value={"Kept", "Huge"}), \
                mock.patch("verify_fn.text_split_ranges", return_value=()), \
                mock.patch("verify_fn.lookup_unit", side_effect=lookup), \
                mock.patch("next_target.collect", return_value=(rows, 0)) as collect:
            got = sweep.include_defined_targets("auto/game/config", 0x100)
        self.assertEqual(got, rows)
        self.assertEqual(collect.call_args.kwargs["names"], {"Kept"})


class StackStructM2CTests(unittest.TestCase):
    ASM = """.fn f, global
\tstwu r1, -0x20(r1)
\tstw r3, 0x8(r1)
\tlwz r3, 0x8(r1)
\taddi r1, r1, 0x20
\tblr
.endfn f
"""

    def test_flag_emits_the_frame_struct(self):
        import sys
        from tools import draft_fn
        m2c = draft_fn.m2c_dir() / "m2c.py"
        if not m2c.is_file():
            self.skipTest("m2c not fetched")
        with tempfile.TemporaryDirectory() as tmp:
            asm, ctx = Path(tmp) / "f.s", Path(tmp) / "context.i"
            asm.write_text(self.ASM)
            ctx.write_text("int f(int arg);\n")
            cmd = [sys.executable, str(m2c), "-t", draft_fn.TARGET, "--valid-syntax", "--context", str(ctx)]
            plain = subprocess.run(cmd + [str(asm)], capture_output=True, text=True, check=True).stdout
            stacked = subprocess.run(cmd + ["--stack-structs", str(asm)],
                                     capture_output=True, text=True, check=True).stdout
            self.assertEqual(sweep.run_m2c(cmd + [str(asm)], ctx, sized=False), plain)
            self.assertEqual(sweep.run_m2c(cmd + ["--stack-structs", str(asm)], ctx, sized=False), stacked)
            self.assertEqual(sweep.run_m2c(cmd + [str(asm)], ctx, sized=False), plain)
        self.assertNotIn("struct _m2c_stack_f", plain)
        self.assertIn("struct _m2c_stack_f", stacked)
        self.assertIn("s32 sp8;", stacked)
