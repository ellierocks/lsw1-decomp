"""Cached globals: preserve conversions and reject writes and local sources."""
import unittest
from tools import sweep  # make tools imports available
from sweep_repairs.globals import (LOCAL_DECL, _decls, global_addresses, gx_fifo_stores,
                                   inline_globals, inline_globals_after_calls)


class GlobalsTest(unittest.TestCase):
    BODY = ("void f(void) {\n    s32 temp_r9;\n\n"
            "    temp_r9 = lbl_X;\n    use(temp_r9);\n    use(temp_r9);\n}\n")

    def test_reload_and_remove_local(self):
        out = inline_globals(self.BODY)
        self.assertNotIn("temp_r9", out)
        self.assertEqual(out.count("use(((s32) lbl_X))"), 2)
        self.assertEqual(inline_globals(out), out)

    def test_after_call_preserves_first_use(self):
        out = inline_globals_after_calls(self.BODY)
        self.assertIn("temp_r9 = lbl_X;\n    use(temp_r9);", out)
        self.assertEqual(out.count("use(((s32) lbl_X))"), 1)

    def test_cast_keeps_assignment_conversion(self):
        out = inline_globals(self.BODY.replace("= lbl_X", "= (u8) lbl_X"))
        self.assertIn("use(((s32) (u8) lbl_X))", out)

    def test_writes_and_address_taking_are_left_alone(self):
        for statement in ("temp_r9 = lbl_Y;", "temp_r9 += 1;", "++temp_r9;",
                          "temp_r9--;", "use(&temp_r9);"):
            body = self.BODY.replace("    use(temp_r9);", "    " + statement, 1)
            self.assertEqual(inline_globals(body), body, statement)

    def test_local_or_parameter_is_not_global(self):
        for body in (self.BODY.replace("void f(void)", "void f(s32 lbl_X)"),
                     self.BODY.replace("    s32 temp_r9;", "    s32 lbl_X;\n    s32 temp_r9;")):
            self.assertEqual(inline_globals(body), body)

    def test_no_intervening_call(self):
        body = self.BODY.replace("use(temp_r9);", "out = temp_r9;")
        self.assertEqual(inline_globals_after_calls(body), body)


    def test_decl_scan_matches_pattern(self):
        deep = " " * 120
        body = ("void f(void) {\n    s32 temp_r9;\n\tf32 *var_f1 ;  \n    temp_r3;\n"
                "    struct Foo\n    *temp_r4;\n    int a; s32 temp_r5;\n"
                f"{deep}temp_r3 = lbl_X;\n{deep}temp_r3 = temp_r4;\n{deep}u8 temp_r6;\n"
                "    xtemp_r7;\n    s32 temp_;\n    s32 temp_r8;")
        want = [(m.span(), m.groupdict()) for m in LOCAL_DECL.finditer(body)]
        self.assertEqual([(m.span(), m.groupdict()) for m in _decls(body)], want)
        self.assertGreaterEqual(len(want), 5)


class GlobalAddressesTest(unittest.TestCase):
    def test_struct_object_gets_address_under_byte_view(self):
        body = (
            "extern s32 lbl_vec[];\n"
            "extern s32 lbl_arr[];\n"
            "void f(void) {\n"
            "    s8 *p = (s8 *)lbl_vec;\n"
            "    f32 x = (*(f32 *)((s8 *)(lbl_vec) + (4)));\n"
            "    s8 *q = (s8 *)lbl_vec[0];\n"
            "    s8 *r = (s8 *)lbl_arr;\n"
            "}\n"
        )
        unit = "extern struct nuvec_s lbl_vec;\nextern s32 lbl_arr[4];\n"
        out = global_addresses(body, "f", "", unit)
        self.assertIn("s8 *p = (s8 *)&lbl_vec;", out)
        self.assertIn("((s8 *)(&lbl_vec) + (4))", out)
        # Subscripts and array globals stay untouched.
        self.assertIn("s8 *q = (s8 *)lbl_vec[0];", out)
        self.assertIn("s8 *r = (s8 *)lbl_arr;", out)

    def test_sda_scalar_store_to_array_writes_element_zero(self):
        body = (
            "extern u8 lbl_b;\n"
            "extern s32 lbl_w;\n"
            "void f(void) {\n"
            "    lbl_b = 1;\n"
            "    lbl_w = -1;\n"
            "}\n"
        )
        unit = "extern u8 lbl_b[1];\nextern s32 lbl_w[2];\n"
        asm = "\tstb r3, lbl_b@sda21(r0)\n\tstw r4, lbl_w@sda21(r0)\n"
        out = global_addresses(body, "f", asm, unit)
        self.assertIn("    lbl_b[0] = 1;", out)
        self.assertIn("    lbl_w[0] = -1;", out)
        # Mismatched store width in asm is rejected.
        self.assertEqual(global_addresses(body, "f", "\tsth r3, lbl_b@sda21(r0)\n", unit), body)

    def test_word_typed_pointer_and_fn_pointer_globals(self):
        body = (
            "extern s32 *lbl_ptr;\n"
            "extern u8 (*lbl_cb)(s32 *);\n"
            "void f(s32 *p, s32 x) {\n"
            "    *lbl_ptr = x * lbl_ptr;\n"
            "    x = lbl_cb(p);\n"
            "}\n"
        )
        unit = "extern s32 lbl_ptr;\nextern s32 lbl_cb;\n"
        asm = "\tlwz r0, lbl_cb@sda21(r0)\n\tmtlr r0\n\tblrl\n"
        out = global_addresses(body, "f", asm, unit)
        self.assertIn("*(s32 *)lbl_ptr = x * lbl_ptr;", out)
        self.assertIn("x = ((u8 (*)(s32 *))lbl_cb)(p);", out)
        # Without blrl/bctrl in asm, do not cast indirect call.
        out_no_blrl = global_addresses(body, "f", "", unit)
        self.assertIn("x = lbl_cb(p);", out_no_blrl)


class GxFifoStoresTest(unittest.TestCase):
    def test_recovers_mixed_widths_and_gpr_word_constant(self):
        body = (
            "extern f32 lbl_c[];\n"
            "void f(f32 farg0) {\n"
            "    f32 temp_r30;\n"
            "    s8 col;\n"
            "    temp_r30 = lbl_c[0];\n"
            "    *(void *)0xCC008000 = farg0;\n"
            "    *(void *)0xCC008000 = temp_r30;\n"
            "    *(void *)0xCC008000 = col;\n"
            "    *(void *)0xCC008000 = -1;\n"
            "}\n"
        )
        asm = (
            "\tlis r9, 0xcc01\n"
            "\tlwz r30, lbl_c@l(r10)\n"
            "\tstfs f1, -0x8000(r9)\n"
            "\tstw r30, -0x8000(r9)\n"
            "\tstb r3, -0x8000(r9)\n"
            "\tstb r4, -0x8000(r9)\n"
        )
        out = gx_fifo_stores(body, "f", asm, "")
        self.assertIn("extern u32 lbl_c[];", out)
        self.assertIn("u32 temp_r30;", out)
        self.assertIn("*(volatile f32 *)0xCC008000 = farg0;", out)
        self.assertIn("*(volatile u32 *)0xCC008000 = temp_r30;", out)
        self.assertIn("*(volatile u8 *)0xCC008000 = col;", out)
        self.assertIn("*(volatile u8 *)0xCC008000 = -1;", out)
        # Count mismatch or wrong store width must leave body unchanged.
        self.assertEqual(gx_fifo_stores(body, "f", asm.replace("stfs", "stb"), ""), body)
        self.assertEqual(gx_fifo_stores(body, "f", asm.rsplit("\n", 2)[0], ""), body)


if __name__ == "__main__":
    unittest.main()
