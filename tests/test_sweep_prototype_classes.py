import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))

import sweep  # noqa: E402

prototypes = sys.modules[sweep.fix_prototypes.__module__]


class PrototypeClassTest(unittest.TestCase):
    def fix(self, body):
        old = prototypes._PROTOS
        prototypes._PROTOS = {"g": ("void", ["void *", "s32"])}
        try:
            return sweep.fix_prototypes(body, "f", "\tbl g\n", "")
        finally:
            prototypes._PROTOS = old

    def test_used_result_keeps_value_type(self):
        # fn_8002CD7C is defined `void` but forwards r3; fn_8007BD64 stores its result.
        out = self.fix("u16 g(s32, s32);\n\nvoid f(u16 *p) {\n    *p = g(1, 0);\n}\n")
        self.assertIn("u16 g(void *, s32);\n", out)

    def test_statement_call_stays_void(self):
        out = self.fix("void g(s32, s32);\n\nvoid f(void) {\n    g(1, 0);\n}\n")
        self.assertIn("void g(void *, s32);\n", out)

    def test_own_prototype_names_by_register_class(self):
        # fn_8007BE20 declares fn_8007AC80(void *, f32 x6, s32, u8 x4); m2c names the
        # definition's parameters arg0..arg5 (r3..r8) and farg0..farg5 (f1..f6).
        body = ("void f(void *arg0, s32 arg1, u8 arg2, f32 farg0, f32 farg1) {\n"
                "    g(arg0, arg1 + arg2, farg0 + farg1);\n}\n")
        out = sweep.adopt_own_prototype(body, "f", "void f(void *, f32, f32, s32, u8, u8);\n")
        self.assertIn("void f(void *arg0, f32 farg0, f32 farg1, s32 arg1, u8 arg2, u8 pad5) {", out)

    def test_own_void_pointer_keeps_m2c_pointer_type(self):
        body = "s32 f(u8 *arg0) {\n    return *arg0;\n}\n"
        out = sweep.adopt_own_prototype(body, "f", "s32 f(void *);\n")
        self.assertIn("s32 f(void *arg0_v) {\n    u8 *arg0 = arg0_v;\n    return *arg0;", out)

    def test_own_word_param_keeps_deref_width(self):
        body = "s32 f(u8 *arg0, s32 arg1) {\n    return *arg0 + arg1 * arg0;\n}\n"
        out = sweep.adopt_own_prototype(body, "f", "s32 f(u32, s32);\n")
        self.assertIn("s32 f(u32 arg0, s32 arg1) {\n    return *(u8 *)arg0 + arg1 * arg0;", out)

    def test_own_prototype_handles_fn_ptr_param_and_prefers_last_prototyped(self):
        body = "void f(void *arg0, s32 (*arg1)(s32 *, f32), s32 arg2, f32 farg0) {\n    use(arg1);\n}\n"
        unit = (
            "void f();\n"
            "void f(s32 a, MyCb cb, void *b, f32 t);\n"
            "void caller(void) {\n"
            "    f(0, cb, ((void*)0), 1.0f);\n"
            "}\n"
        )
        out = sweep.adopt_own_prototype(body, "f", unit)
        self.assertIn("void f(s32 arg0, MyCb arg1, void *arg2, f32 farg0) {", out)

    def test_add_params_replaces_pad_placeholders(self):
        body = "void f(s32 pad0, s32 arg1, f32 fpad0, f32 farg1) {\n    g(arg0, arg1, farg0, farg1);\n}\n"
        out = sweep.add_params(body, "f", {"arg0": "void *", "farg0": "f32"})
        self.assertIn("void f(void *arg0, s32 arg1, f32 farg0, f32 farg1) {", out)
        out_partial = sweep.add_params(body, "f", {"farg0": "f32"})
        self.assertIn("void f(s32 pad0, s32 arg1, f32 farg0, f32 farg1) {", out_partial)

    def test_place_args_keeps_sp8_across_base_pointer_or_counter(self):
        before_bp = "void f(void) {\n    sp8 = x;\n    {\n        s8 *lbl_p = (s8 *)lbl;\n        "
        before_cnt = "void f(void) {\n    sp8 = x;\n    var_r28 += 1;\n    "
        params = ["s32"] * 9
        kinds = ["s32"] * 8
        args = [f"a{i}" for i in range(8)]
        for before in (before_bp, before_cnt):
            got = sweep.place_args(args, kinds, params, before)
            self.assertEqual(got, (args + ["sp8"], None))

    def test_fix_prototypes_removes_surplus_scratch_and_unwraps_shifted_float(self):
        old = prototypes._PROTOS
        prototypes._PROTOS = {"g": ("void", ["void *", "f32", "f32", "s32"])}
        try:
            body = (
                "void g(void *, s32, void *, f32, f32);\n"
                "extern f32 lbl_f[];\n"
                "void f(void *p, s32 n, void *temp_r9, f32 var_f1) {\n"
                "    g(p, n, temp_r9, var_f1, lbl_f[0]);\n"
                "    g(p, n, ((f32 *)(var_f1)), lbl_f[0]);\n"
                "}\n"
            )
            out = sweep.fix_prototypes(body, "f", "\tbl g\n", "")
            self.assertIn("void g(void *, f32, f32, s32);\n", out)
            self.assertEqual(out.count("g(p, var_f1, lbl_f[0], n);"), 2)
            # Side-effecting surplus expression must not be silently dropped by shifted placement.
            side = body.replace("temp_r9,", "side_effect(),")
            out_side = sweep.fix_prototypes(side, "f", "\tbl g\n", "")
            self.assertIn("side_effect()", out_side)
        finally:
            prototypes._PROTOS = old

    def test_fix_prototypes_unwraps_gpr_coerced_into_float_slot(self):
        old = prototypes._PROTOS
        prototypes._PROTOS = {
            "upd": ("void", ["void *", "void *", "f32", "s32"]),
            "dur": ("f32", ["s32", "s32", "f32", "f32", "s32"]),
            "lod": ("void", ["void *", "s32", "s32", "f32", "f32", "f32", "u8", "u8", "s32"]),
        }
        try:
            body_upd = (
                "void upd(void *, void *, f32, f32);\n"
                "void f(void *a, void *b, s32 arg4, f32 farg0) {\n"
                "    upd(a, b, farg0);\n"
                "    upd(a, b, ((f32)(arg4)), farg0);\n"
                "}\n"
            )
            out_upd = sweep.fix_prototypes(body_upd, "f", "\tbl other\n\tbl upd\n", "")
            self.assertIn("void upd(void *, void *, f32, s32);\n", out_upd)
            self.assertIn("upd(a, b, farg0, 0);", out_upd)
            self.assertIn("upd(a, b, farg0, arg4);", out_upd)

            body_dur = (
                "f32 dur(s16, s16, f32, f32, f32, f32);\n"
                "extern f32 lbl_f[];\n"
                "void f(s16 a, s16 b, void *temp_r9, f32 x) {\n"
                "    dur(a, b, 0.0f, x, lbl_f[0]);\n"
                "    dur(a, 0x13, 1e-45f, ((f32)(temp_r9)), lbl_f[0], lbl_f[0]);\n"
                "    dur(a, 0x12, 1e-45f, ((f32)(lbl_f)), lbl_f[0], lbl_f[0]);\n"
                "}\n"
            )
            out_dur = sweep.fix_prototypes(body_dur, "f", "\tbl other\n\tbl dur\n", "")
            self.assertIn("f32 dur(s32, s32, f32, f32, s32);\n", out_dur)
            self.assertIn("dur(a, b, x, lbl_f[0], 0);", out_dur)
            self.assertIn("dur(a, 0x13, lbl_f[0], lbl_f[0], 1);", out_dur)
            self.assertIn("dur(a, 0x12, lbl_f[0], lbl_f[0], 1);", out_dur)

            # Float constant pool address in a scratch register is dropped, not passed as an int.
            body_lod = (
                "s32 lod(s32, s32, s32, s32, s32, f32, f32, f32, f32);\n"
                "extern f32 lbl_f[];\n"
                "void f(void) {\n"
                "    lod(1, 1, 0, 0, 0, ((f32)(lbl_f)), lbl_f[0], lbl_f[0], lbl_f[0]);\n"
                "}\n"
            )
            out_lod = sweep.fix_prototypes(body_lod, "f", "\tbl other\n\tbl lod\n", "")
            self.assertIn("lod(1, 1, 0, lbl_f[0], lbl_f[0], lbl_f[0], 0, 0, 0);", out_lod)
        finally:
            prototypes._PROTOS = old

    def test_recursive_child_passes_tested_offset(self):
        from sweep_repairs.callees import recursive_child
        body = (
            "void walk(void *arg0) {\n"
            "    if ((s32) (*(s32 *)((s8 *)(arg0) + (8))) != 0) {\n"
            "        walk();\n"
            "    }\n"
            "    if ((s32) (*(s32 *)((s8 *)(arg0) + (0xC))) != 0) {\n"
            "        walk();\n"
            "    }\n"
            "}\n"
        )
        asm = (
            "/* 0 */\tlwz r3, 0x8(r31)\n"
            "/* 4 */\tcmpwi r3, 0x0\n"
            "/* 8 */\tbeq .L_1\n"
            "/* c */\tbl walk\n"
            ".L_1:\n"
            "/* 10 */\tlwz r3, 0xc(r31)\n"
            "/* 14 */\tcmpwi r3, 0x0\n"
            "/* 18 */\tbeq .L_2\n"
            "/* 1c */\tbl walk\n"
        )
        out = recursive_child(body, "walk", asm, "")
        self.assertIn("walk((*(void **)((s8 *)(arg0) + (8))));", out)
        self.assertIn("walk((*(void **)((s8 *)(arg0) + (0xC))));", out)
        # Mismatched offset must not rewrite.
        self.assertEqual(recursive_child(body, "walk", asm.replace("0xc", "0x10"), ""), body)


if __name__ == "__main__":
    unittest.main()
