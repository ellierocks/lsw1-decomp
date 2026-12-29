"""Exercise the permuter work-dir generator and the verifier-backed objdump scorer."""
import hashlib
import json
import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest import mock

from tools import permute_objdump as po
from tools import permute_setup as ps

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools" / "permuter_shim"))
import toml  # noqa: E402


def ref(desc):
    return SimpleNamespace(describe=lambda verbose: desc)


class SetupTests(unittest.TestCase):
    def test_compile_script_runs_cc1_as_and_fixup_directly(self):
        text = ps.compile_script("fn_8000A64C")
        self.assertTrue(text.startswith("#!/usr/bin/env bash\n"))
        self.assertIn('cc1.exe -quiet -O2 "$src" -o "$tmp/c.s"', text)
        self.assertIn('powerpc-eabi-as -mgekko -o "$3" "$tmp/c.s"', text)
        self.assertIn('dtk_patched elf fixup "$3" "$3"', text)
        self.assertIn("PERM_RANDOMIZE", text)
        self.assertIn("strip_perm_macros", text)

    def test_fallback_script_wraps_score_fn_compile_only(self):
        text = ps.score_compile_script("fn_8000A64C")
        self.assertIn('score_fn.py fn_8000A64C "$src" --compile-only -o "$3"', text)
        self.assertIn("strip_perm_macros", text)

    def test_focus_markers_become_perm_macros_or_vanish(self):
        src = ("void f(int *p) {\n/* permute: begin */\np[0] = 1;\n/* permute: lineswap */\n"
               "p[1] = 2;\np[2] = 3;\n/* permute: end */\n/* permute: end */\n}\n")
        marked, n = ps.focus(src, keep=True)
        self.assertEqual(n, 2)
        self.assertIn("PERM_RANDOMIZE(\np[0] = 1;\nPERM_LINESWAP(\np[1] = 2;", marked)
        self.assertEqual(marked.count(")\n"), 2)
        plain, _ = ps.focus(src, keep=False)
        self.assertNotIn("PERM_", plain)
        self.assertNotIn("permute:", plain)

    def test_unbalanced_focus_markers_are_rejected(self):
        for bad in ("/* permute: begin */ x;", "x; /* permute: end */"):
            with self.assertRaises(ps.vf.ToolError):
                ps.focus(bad, keep=True)

    def test_m2c_names_only_counts_the_target_function(self):
        text = "int g(void) { int temp_r3 = 0; return temp_r3; }\n" \
               "int f(int var_r31) { int temp_r4 = var_r31; f32 var_f1; return temp_r4; }\n"
        self.assertEqual(ps.m2c_names(text, "f"), ["temp_r4", "var_f1", "var_r31"])
        self.assertEqual(ps.m2c_names(text, "missing"), [])

    def test_warnings_flag_structural_diffs_m2c_names_and_no_focus(self):
        rep = {"verdict": "MISMATCH", "target_insns": 100, "mine_insns": 98, "exact_insns": 95}
        meta = {"m2c_names": ["temp_r3"], "focus_regions": 0, "fast_compile": True}
        got = " | ".join(ps.warnings(rep, meta))
        self.assertIn("structural diff", got)
        self.assertIn("m2c names", got)
        self.assertIn("no /* permute", got)
        near = {"verdict": "MISMATCH", "target_insns": 100, "mine_insns": 100, "exact_insns": 98}
        self.assertEqual(ps.warnings(near, {"m2c_names": [], "focus_regions": 1, "fast_compile": True}), [])

    def test_settings_parse_with_shim_and_point_at_dumper(self):
        settings = toml.loads(ps.settings_toml("NuFdiv", Path("/w/permute/NuFdiv")))
        self.assertEqual(settings["func_name"], "NuFdiv")
        self.assertEqual(settings["compiler_type"], "gcc")
        self.assertTrue(settings["objdump_command"].endswith("permute_objdump.py --dir /w/permute/NuFdiv"))
        self.assertEqual(settings["weight_overrides"]["perm_temp_for_expr"], ps.PERM_TEMP_FOR_EXPR)
        self.assertLess(settings["weight_overrides"]["perm_temp_for_expr"], 100)

    def test_body_is_spliced_into_unit_source_with_focus_markers(self):
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            unit = tmp / "u.c"
            unit.write_text("int g(void);\nint f(int a)\n{\n    return a;\n}\nint h(void) { return 1; }\n")
            body = tmp / "try.c"
            body.write_text("int f(int a)\n{\n    /* permute: begin */\n    return a + 1;\n"
                            "    /* permute: end */\n}\n")
            target = tmp / "t.o"
            target.write_bytes(b"")
            seen = {}

            def fake_preprocess(src, out, include_dir):
                seen[out.name] = src.read_text()
                out.write_text(src.read_text())
                return None

            entry = SimpleNamespace(addr=0x80000000, size=4)
            with mock.patch.object(ps.vf, "SymbolTable", return_value=mock.Mock(function=lambda n: entry)), \
                    mock.patch.object(ps.vf, "lookup_unit", return_value="u"), \
                    mock.patch.object(ps.vf, "find_target_object", return_value=target), \
                    mock.patch.object(ps.vf, "source_for_unit", return_value=unit), \
                    mock.patch.object(ps, "ROOT", tmp), \
                    mock.patch.object(ps, "preprocess", side_effect=fake_preprocess), \
                    mock.patch.object(ps, "in_process_agrees", return_value=False), \
                    mock.patch.object(ps, "fast_compile_agrees", return_value=True):
                meta = ps.setup("f", tmp / "out", None, None, tmp / "ledger", False, body)
            self.assertEqual(meta["focus_regions"], 1)
            self.assertIn("--body try.c", meta["base_source"])
            self.assertIn("PERM_RANDOMIZE", seen["base.c"])
            self.assertIn("return a + 1;", seen["base_plain.c"])
            self.assertIn("int h(void)", seen["base_plain.c"])
            self.assertNotIn("return a;", seen["base_plain.c"])

    def test_ledger_best_takes_lowest_score_with_source_snapshot(self):
        with tempfile.TemporaryDirectory() as tmp:
            ledger = Path(tmp)
            key = hashlib.sha256(json.dumps({"function": "f", "unit": "u", "compiled_symbol": None},
                                            sort_keys=True).encode()).hexdigest()[:20]
            (ledger / key).mkdir()
            recs = [{"score": [1, 3], "sources": {"src/u.c": {"text": "a"}}},
                    {"score": [1, 1], "sources": {"src/u.c": {"text": "b"}}},
                    {"score": [0, 0], "sources": {}},
                    {"score": None, "sources": {"src/u.c": {"text": "c"}}}]
            for i, rec in enumerate(recs):
                (ledger / key / f"{i:04d}.json").write_text(json.dumps(rec))
            with mock.patch.object(ps, "ROOT", ledger):
                text, prov = ps.ledger_best("f", "u", None, "src/u.c", ledger)
            self.assertEqual(text, "b")
            self.assertIn("score [1, 1]", prov)

    def test_focus_insertion_wraps_the_inner_block_only(self):
        text = ("void f(int a)\n"
                "{\n"
                "    if (a) {\n"
                "        a = 1;\n"
                "        a = 2;\n"
                "    }\n"
                "    return a;\n"
                "}\n")
        span = ps.innermost_block(text, "f", 4)
        self.assertIsNotNone(span)
        marked = ps.insert_focus_markers(text, *span)
        self.assertIn("/* permute: begin */\n        a = 1;\n        a = 2;\n/* permute: end */\n", marked)
        self.assertNotIn("return a;\n/* permute: end */", marked)
        self.assertIsNone(ps.innermost_block(text, "f", 7))
        self.assertIsNone(ps.innermost_block(text, "f", None))
        self.assertIsNone(ps.innermost_block(text, "missing", 4))

    def test_strip_perm_macros_leaves_a_compilable_body(self):
        src = ("void f(int *p) {\n/* permute: begin */\np[0] = 1;\n/* permute: lineswap */\n"
               "p[1] = 2;\np[2] = 3;\n/* permute: end */\n/* permute: end */\n}\n")
        marked, n = ps.focus(src, keep=True)
        self.assertEqual(n, 2)
        plain = ps.strip_perm_macros(marked)
        self.assertNotIn("PERM_", plain)
        self.assertIn("p[0] = 1;", plain)
        self.assertIn("p[1] = 2;", plain)
        self.assertEqual(ps.strip_perm_macros("int x;\n"), "int x;\n")

    def test_mismatch_index_is_the_first_diff_row(self):
        rows = [(0, 0, "ok", ""), (1, 1, "mapped", ""), (2, 2, "operand", "")]
        self.assertEqual(ps._mismatch_mine_index(rows), 2)
        self.assertEqual(ps._mismatch_mine_index([(0, 0, "ok", ""), (1, None, "length", "")]), 0)
        self.assertIsNone(ps._mismatch_mine_index([(0, 0, "ok", "")]))


class RunSummaryTests(unittest.TestCase):
    def _make_fake_permuter(self, root: Path, script: str) -> Path:
        checkout = root / "fake_permuter"
        checkout.mkdir(parents=True, exist_ok=True)
        (checkout / "permuter.py").write_text(script)
        return checkout

    def _make_work_dir(self, root: Path, name: str = "fn_test") -> Path:
        out = root / "work" / "permute" / name
        out.mkdir(parents=True, exist_ok=True)
        (out / "base.c").write_text(f"int {name}(int a) {{\n    return a;\n}}\n")
        (out / "settings.toml").write_text(f'func_name = "{name}"\n')
        (out / "permute.json").write_text(json.dumps({"name": name, "compiled_symbol": None}) + "\n")
        return out

    def test_parse_permuter_log_extracts_stats_and_improvements(self):
        raw = (b"Loading...\n[fn] base score = 500\n"
               b"iteration 1, 0 errors, score = 600\r"
               b"[fn] found new best score! (300 vs 500)\n"
               b"wrote to /tmp/output-300-1\n"
               b"iteration 40, 2 errors, score = inf\b\b\b\r"
               b"[fn] found new best score! (0 vs 500)\n"
               b"wrote to /tmp/output-0-1\n"
               b"iteration 50, 5 errors, score = 0\n"
               b"Found zero score! Exiting.\n")
        parsed = ps.parse_permuter_log(raw)
        self.assertEqual(parsed["base_score"], 500)
        self.assertEqual(parsed["iterations"], 50)
        self.assertEqual(parsed["errors"], 5)
        self.assertEqual(parsed["improvements"], [300, 0])
        self.assertTrue(parsed["found_zero"])

    def test_build_permuter_args_defaults_and_overrides(self):
        with mock.patch.object(ps.shared_jobs, "default_jobs", return_value=4):
            got = ps.build_permuter_args([], None, stream=False)
            self.assertEqual(got, ["-j", "4", "--stop-on-zero", "--best-only", "--better-only"])
            custom = ps.build_permuter_args(["-j", "2", "--better-only"], None, stream=False)
            self.assertEqual(custom, ["-j", "2", "--better-only", "--stop-on-zero"])
            streamed = ps.build_permuter_args(["-j", "2", "--stop-on-zero", "--best-only"], None, stream=True)
            self.assertEqual(streamed, ["-j", "2", "--stop-on-zero", "--best-only"])

    def test_run_permuter_logs_raw_output_and_prints_summary_with_strict_diff(self):
        import contextlib
        import io

        script = """import pathlib, sys
out = pathlib.Path(sys.argv[1])
print("[fn_test] base score = 200", flush=True)
print("iteration 1, 0 errors, score = 300", flush=True)
print("[fn_test] found new best score! (0 vs 200)", flush=True)
d = out / "output-0-1"
d.mkdir()
(d / "source.c").write_text("int fn_test(int a) {\\n    return a + 1;\\n}\\n")
(d / "score.txt").write_text("0\\n")
print("iteration 10, 1 errors, score = 0", flush=True)
print("Found zero score! Exiting.", flush=True)
"""
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            checkout = self._make_fake_permuter(root, script)
            out = self._make_work_dir(root)
            strict = {"verdict": "MATCH", "score": [0, 0, 0, -2, 0], "exact_insns": 2,
                      "target_insns": 2, "mine_insns": 2, "returncode": 0}
            buf = io.StringIO()
            with mock.patch.object(ps, "ROOT", root), \
                    mock.patch.object(ps, "permuter_checkout", return_value=checkout), \
                    mock.patch.object(ps, "strict_score_candidate", return_value=(strict, None)), \
                    contextlib.redirect_stdout(buf):
                rc = ps.run_permuter(out, [], jobs=2, timeout=30, stall=10, poll_interval=0.05)
            self.assertEqual(rc, 0)
            text = buf.getvalue()
            self.assertIn("base=200", text)
            self.assertIn("best=0", text)
            self.assertIn("improvements=1 (0)", text)
            self.assertIn("iters=10", text)
            self.assertIn("errors=1 (10.0%)", text)
            self.assertIn("stopped=matched (score 0)", text)
            self.assertIn("work/permute/fn_test/permuter.log", text)
            self.assertIn("work/permute/fn_test/output-0-1/source.c", text)
            self.assertIn("strict: MATCH", text)
            self.assertIn("+  return a + 1;", text)
            self.assertNotIn("iteration 1, 0 errors", text)
            self.assertIn("iteration 10, 1 errors", (out / "permuter.log").read_text())

    def test_run_permuter_stops_on_stall_and_timeout_cleanly(self):
        import contextlib
        import io

        script = """import signal, sys, time
signal.signal(signal.SIGINT, lambda *a: (print("Exiting.", flush=True), sys.exit(0)))
print("[fn_test] base score = 300", flush=True)
i = 0
while True:
    i += 1
    print(f"iteration {i}, 0 errors, score = 300", flush=True)
    time.sleep(0.05)
"""
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            checkout = self._make_fake_permuter(root, script)
            out = self._make_work_dir(root)
            for label, kwargs, expect in (
                ("stall", {"timeout": 10.0, "stall": 0.25}, "stopped=stalled"),
                ("timeout", {"timeout": 0.25, "stall": 0.0}, "stopped=timeout"),
            ):
                buf = io.StringIO()
                with mock.patch.object(ps, "ROOT", root), \
                        mock.patch.object(ps, "permuter_checkout", return_value=checkout), \
                        contextlib.redirect_stdout(buf):
                    rc = ps.run_permuter(out, [], jobs=1, poll_interval=0.05, **kwargs)
                self.assertEqual(rc, 0, label)
                self.assertIn(expect, buf.getvalue(), label)
                self.assertIn("output: none", buf.getvalue(), label)

    def test_run_permuter_propagates_permuter_error_exit_code(self):
        import contextlib
        import io

        script = """import sys
print("Unable to compile base.c", file=sys.stderr)
sys.exit(1)
"""
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            checkout = self._make_fake_permuter(root, script)
            out = self._make_work_dir(root)
            out_buf, err_buf = io.StringIO(), io.StringIO()
            with mock.patch.object(ps, "ROOT", root), \
                    mock.patch.object(ps, "permuter_checkout", return_value=checkout), \
                    contextlib.redirect_stdout(out_buf), contextlib.redirect_stderr(err_buf):
                rc = ps.run_permuter(out, [], jobs=1, timeout=10, stall=10, poll_interval=0.05)
            self.assertEqual(rc, 1)
            self.assertIn("stopped=permuter error (exit 1)", out_buf.getvalue())
            self.assertIn("Unable to compile base.c", err_buf.getvalue())

    def test_main_one_command_body_and_run_replaces_existing_dir(self):
        import contextlib
        import io

        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            out = self._make_work_dir(root)
            body = root / "try.c"
            body.write_text("int fn_test(int a) { return a; }\n")
            seen = {}

            def fake_setup(name, out_dir, source, compiled_symbol, ledger, force, body=None):
                seen["force"] = force
                seen["body"] = body
                return {"name": name, "base_source": "u.c + --body try.c", "target_object": "t.o",
                        "focus": "function", "focus_regions": 0, "m2c_names": [], "fast_compile": True}

            rep = {"verdict": "MISMATCH", "score": [1, 1, 0, -1, 0], "exact_insns": 1,
                   "target_insns": 2, "mine_insns": 2}
            with mock.patch.object(ps, "ROOT", root), \
                    mock.patch.object(ps.score_fn, "missing_toolchain", return_value=[]), \
                    mock.patch.object(ps, "setup", side_effect=fake_setup), \
                    mock.patch.object(ps, "base_score", return_value=rep), \
                    mock.patch.object(ps, "run_permuter", return_value=0) as run_mock, \
                    contextlib.redirect_stdout(io.StringIO()):
                rc = ps.main(["fn_test", "--body", str(body), "--out", str(out), "--run"])
            self.assertEqual(rc, 0)
            self.assertTrue(seen["force"])
            self.assertEqual(seen["body"], body)
            run_mock.assert_called_once()


class ObjdumpTests(unittest.TestCase):
    def test_accepted_requires_verified_mappings(self):
        mine = SimpleNamespace(insns=[SimpleNamespace(ref=ref(".rodata+0x8"))])
        rep = SimpleNamespace(mappings=[(".rodata+0x8 -> lbl_8018F150", "verified bytes")])
        self.assertTrue(po.accepted(rep, (0, 0, "ok", ""), None, mine))
        self.assertTrue(po.accepted(rep, (0, 0, "mapped", ""), None, mine))
        rep.mappings.append((".rodata+0x8 -> lbl_8018F154", "unverified"))
        self.assertFalse(po.accepted(rep, (0, 0, "mapped", ""), None, mine))
        self.assertFalse(po.accepted(rep, (0, 0, "operand", ""), None, mine))
        self.assertFalse(po.accepted(rep, (None, 0, "length", ""), None, mine))

    def test_lines_use_function_relative_offsets(self):
        text = po.lines(["lwz r0, 0x34(r31)", "blr"])
        self.assertEqual(text, "\n00000000 <func>:\n       0:\t00 00 00 00 \tlwz r0, 0x34(r31)\n"
                               "       4:\t00 00 00 00 \tblr\n")

    def test_sentinel_only_when_not_strict_match(self):
        meta = {"name": "f", "compiled_symbol": None}
        with mock.patch.object(po, "candidate_rows", return_value=(["blr"], "MATCH")):
            self.assertNotIn(po.SENTINEL, po.dump(meta, Path("c.o"), False))
        with mock.patch.object(po, "candidate_rows", return_value=(["blr"], "MATCH (unverified references)")):
            self.assertIn("verify_fn MATCH_(unverified_references)", po.dump(meta, Path("c.o"), False))


class KeepOutputs(unittest.TestCase):
    def test_earlier_outputs_survive_a_replaced_directory(self):
        with tempfile.TemporaryDirectory() as tmp:
            out = Path(tmp) / "permute" / "fn"
            for n in (1, 2):
                (out / "output-5-1").mkdir(parents=True)
                (out / "output-5-1" / "source.c").write_text(f"run {n}")
                (out / "base.c").write_text("base")
                kept = ps.keep_outputs("fn", out)
                self.assertEqual((kept / "output-5-1" / "source.c").read_text(), f"run {n}")
                self.assertTrue((kept / "base.c").is_file())
            self.assertEqual(len(list(kept.parent.iterdir())), 2)
            self.assertIsNone(ps.keep_outputs("fn", out))


if __name__ == "__main__":
    unittest.main()
