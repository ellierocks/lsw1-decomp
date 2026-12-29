import unittest
from tools import sweep
from sweep_repairs.pointer_differences import byte_address_math, pointer_byte_differences
from sweep_repairs.pointers import scalar_derefs


class PointerDifferenceTest(unittest.TestCase):
    def test_integer_base_load_before_reciprocal_multiply(self):
        body = "    void *node;\n    index = (s32) ((node - (*(s32 *)((s8 *)(path) + (0x78)))) * 0xBA2E8BA3) >> 3;"
        repaired = pointer_byte_differences(body)
        self.assertIn("((u32) node - (*(s32 *)", repaired)
        self.assertEqual(pointer_byte_differences(repaired), repaired)

    def test_leave_valid_or_ambiguous_arithmetic(self):
        for expression in (
            "(node - base) * 0xBA2E8BA3",
            "(node - (*(void **)(path + 0x78))) * 0xBA2E8BA3",
            "(node - (*(s32 *)(path + 0x78))) + 4",
            "(integer - (*(s32 *)(path + 0x78))) * 0xBA2E8BA3",
        ):
            body = "    void *node;\n    void *base;\n    index = " + expression + ";"
            self.assertEqual(pointer_byte_differences(body), body)

    def test_multiple_displacements(self):
        body = "    void *a;\n    void *b;\n    x = (a - (*(s32 *)p)) * 0x11;\n    y = (b - (*(s32 *)q)) * 0x13;"
        self.assertEqual(pointer_byte_differences(body).count("(u32) a"), 1)
        self.assertEqual(pointer_byte_differences(body).count("(u32) b"), 1)


class ByteAddressMathTest(unittest.TestCase):
    def test_aligns_pointer_and_alloc_with_matching_clrrwi(self):
        body = (
            "void *NuScratchAlloc32(s32);\n"
            "void f(void **arg1) {\n"
            "    void *p;\n"
            "    s32 a;\n"
            "    s32 b;\n"
            "    s32 c;\n"
            "    a = (*arg1 + 3) & 0xFFFFFFFC;\n"
            "    b = (NuScratchAlloc32(0xD0) + 0x1F) & 0xFFFFFFF0;\n"
            "    c = ((s32) (p + 0x1F) & 0xFFFFFFE0) - p;\n"
            "}\n"
        )
        asm = "\tclrrwi r3, r3, 2\n\tclrrwi r4, r4, 4\n\tclrrwi r5, r5, 5\n"
        out = byte_address_math(body, "f", asm, "")
        self.assertIn("a = ((u32) *arg1 + 3) & 0xFFFFFFFC;", out)
        self.assertIn("b = ((u32) NuScratchAlloc32(0xD0) + 0x1F) & 0xFFFFFFF0;", out)
        self.assertIn("c = (((u32) p + 0x1F) & 0xFFFFFFE0) - (u32) p;", out)
        self.assertEqual(byte_address_math(out, "f", asm, ""), out)

    def test_rejects_wrong_clrrwi_or_mismatched_base(self):
        body = (
            "void f(void *p, void *q) {\n"
            "    s32 a;\n"
            "    s32 b;\n"
            "    a = (p + 3) & 0xFFFFFFFC;\n"
            "    b = ((s32) (p + 0x1F) & 0xFFFFFFE0) - q;\n"
            "}\n"
        )
        self.assertEqual(byte_address_math(body, "f", "\tclrrwi r3, r3, 5\n", ""), body)

    def test_subf_cursor_math(self):
        body = (
            "void f(void *arg0) {\n"
            "    s32 sp50;\n"
            "    u32 end;\n"
            "    u8 *cur;\n"
            "    u8 *base;\n"
            "    *out = sp50 - arg0;\n"
            "    cur = base + (cur - end);\n"
            "}\n"
        )
        out = byte_address_math(body, "f", "\tsubf r0, r3, r4\n", "")
        self.assertIn("*out = (u32) sp50 - (u32) arg0;", out)
        self.assertIn("cur = base + ((u32) cur - end);", out)
        self.assertEqual(byte_address_math(body, "f", "\tadd r0, r3, r4\n", ""), body)


class ScalarDerefsTest(unittest.TestCase):
    def test_restores_unambiguous_load_and_store_width(self):
        body = (
            "void f(void) {\n"
            "    s32 temp_r28;\n"
            "    s32 var_r6;\n"
            "    s32 var_r9;\n"
            "    *temp_r28 = 1;\n"
            "    x = *var_r6;\n"
            "    *var_r9 = 0;\n"
            "}\n"
        )
        asm = "\tstw r5, 0x0(r28)\n\tlha r0, 0x0(r6)\n\tstb r8, 0x0(r9)\n\tsth r7, 0x0(r9)\n"
        out = scalar_derefs(body, "f", asm, "")
        self.assertIn("*(s32 *)temp_r28 = 1;", out)
        self.assertIn("x = *(s16 *)var_r6;", out)
        # Mixed stb/sth on r9 must not be guessed.
        self.assertIn("*var_r9 = 0;", out)
        self.assertEqual(scalar_derefs(out, "f", asm, ""), out)


if __name__ == "__main__":
    unittest.main()
