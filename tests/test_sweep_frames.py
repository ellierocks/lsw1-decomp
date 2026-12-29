"""Regression tests for stack-object frame recovery in tools/sweep_repairs/frames.py."""

import textwrap
import unittest

from tools import sweep  # noqa: F401
from sweep_repairs.frames import frame_stack_objects, stack_objects


def _asm(*insns: str) -> str:
    return "\n".join(f"/* 80000000 00000000  00 00 00 00 */\t{i}" for i in insns) + "\n"


class StackObjectsTests(unittest.TestCase):
    def test_reunites_address_taken_and_inlined_float_vectors(self):
        asm = _asm(
            "stwu r1, -0x58(r1)",
            "stmw r29, 0x4c(r1)",
            "addi r3, r1, 0x8",
            "stfs f1, 0x28(r1)",
            "stfs f2, 0x2c(r1)",
            "stfs f3, 0x30(r1)",
            "stfd f0, 0x40(r1)",
            "blr",
        )
        body = textwrap.dedent("""\
            void f(f32 a, f32 b, f32 c) {
                f32 sp8;
                f32 spC;
                f32 sp10;
                f32 sp28;
                f32 sp2C;
                f32 sp30;

                g(&sp8);
                sp28 = a + sp8;
                sp2C = b + spC;
                sp30 = c + sp10;
                h(sp28, sp2C, sp30);
            }
            """)
        repaired = frame_stack_objects(body, asm)
        self.assertIn("    f32 sp8[3];\n", repaired)
        self.assertIn("    f32 sp28[3];\n", repaired)
        self.assertNotIn("spC", repaired)
        self.assertNotIn("sp2C", repaired)
        self.assertIn("g(&sp8[0]);", repaired)
        self.assertIn("sp28[0] = a + sp8[0];", repaired)
        self.assertIn("sp28[1] = b + sp8[1];", repaired)
        self.assertIn("sp28[2] = c + sp8[2];", repaired)
        self.assertIn("h(sp28[0], sp28[1], sp28[2]);", repaired)

    def test_absorbs_trailing_scalar_into_partial_array(self):
        asm = _asm(
            "stwu r1, -0x30(r1)",
            "stmw r30, 0x28(r1)",
            "addi r3, r1, 0x8",
            "blr",
        )
        body = textwrap.dedent("""\
            void f(void) {
                f32 sp8[2];
                f32 sp10;

                g(sp8);
                h(sp8[0], sp8[1], sp10);
            }
            """)
        repaired = frame_stack_objects(body, asm)
        self.assertIn("    f32 sp8[3];\n", repaired)
        self.assertNotIn("sp10", repaired)
        self.assertIn("h(sp8[0], sp8[1], sp8[2]);", repaired)

    def test_integer_vector_requires_alignment_gap_to_avoid_grouping_spills(self):
        asm = _asm(
            "stwu r1, -0x68(r1)",
            "stmw r30, 0x60(r1)",
            "stw r3, 0x10(r1)",
            "stw r4, 0x14(r1)",
            "stw r5, 0x18(r1)",
            "stw r6, 0x30(r1)",
            "stw r7, 0x34(r1)",
            "stw r8, 0x38(r1)",
            "stw r9, 0x3c(r1)",
            "blr",
        )
        # sp10..sp18 has a 4-byte gap at 0x1C (padded 12-byte copy); sp30..sp3C is contiguous spills.
        body = textwrap.dedent("""\
            void f(s32 a, s32 b, s32 c, s32 d) {
                s32 sp10;
                s32 sp14;
                s32 sp18;
                s32 sp30;
                s32 sp34;
                s32 sp38;
                s32 sp3C;

                sp10 = a;
                sp14 = b;
                sp18 = c;
                sp30 = a;
                sp34 = b;
                sp38 = c;
                sp3C = d;
            }
            """)
        repaired = frame_stack_objects(body, asm)
        self.assertIn("    s32 sp10[3];\n", repaired)
        self.assertIn("    s32 sp30;\n", repaired)
        self.assertIn("    s32 sp34;\n", repaired)
        self.assertIn("    s32 sp38;\n", repaired)
        self.assertIn("    s32 sp3C;\n", repaired)

    def test_volatile_local_widens_and_drops_volatile_qualifier(self):
        # LoadWorldInfo: volatile_locals marked sp108 volatile before stack_objects ran.
        asm = _asm(
            "stwu r1, -0x158(r1)",
            "stmw r27, 0x144(r1)",
            "addi r3, r1, 0x8",
            "addi r3, r1, 0x108",
            "addi r4, r1, 0x128",
            "addi r3, r1, 0x130",
            "blr",
        )
        body = textwrap.dedent("""\
            void f(void) {
                char sp8[0x100];
                volatile s32 sp108;
                s32 sp128;
                s32 sp130;

                sprintf(&sp108, "%d", 1);
                g(&sp128, &sp130, sp8, &sp108);
            }
            """)
        alts = stack_objects(body, "f", asm, "")
        # First alternative bounds the open-ended sp130 (no direct retail accesses) and widens sp108.
        # Second alternative also extends sp130 to the saved-register ceiling.
        self.assertEqual(len(alts), 2)
        self.assertIn("    s32 sp108[8];\n", alts[0])
        self.assertNotIn("volatile", alts[0])
        self.assertIn("    s32 sp130;\n", alts[0])
        self.assertIn("sprintf(&sp108[0],", alts[0])
        self.assertIn("    s32 sp108[8];\n", alts[1])
        self.assertIn("    s32 sp130[4];\n", alts[1])

    def test_last_buffer_bounded_by_double_slot_and_retail_accesses(self):
        # Conversion temporary at 0x58 bounds sp48; direct access at 0x48 only leaves it scalar in
        # the bounded alternative and 4 words in the extended alternative.
        asm = _asm(
            "stwu r1, -0x88(r1)",
            "stmw r25, 0x64(r1)",
            "ble .L_1",
            "addi r3, r1, 0x8",
            "addi r4, r1, 0x48",
            "lwz r5, 0x48(r1)",
            "stfd f0, 0x58(r1)",
            "blr",
        )
        body = textwrap.dedent("""\
            void f(void) {
                s32 sp8;
                s32 sp48;

                g(&sp8, &sp48);
                h(sp48);
            }
            """)
        alts = stack_objects(body, "f", asm, "")
        self.assertEqual(len(alts), 2)
        self.assertIn("    s32 sp8[16];\n", alts[0])
        self.assertIn("    s32 sp48;\n", alts[0])
        self.assertIn("    s32 sp8[16];\n", alts[1])
        self.assertIn("    s32 sp48[4];\n", alts[1])

    def test_last_buffer_access_extent_recovers_three_word_vector(self):
        asm = _asm(
            "stwu r1, -0x40(r1)",
            "stmw r28, 0x20(r1)",
            "addi r3, r1, 0x8",
            "lfs f1, 0x8(r1)",
            "lfs f2, 0xc(r1)",
            "lfs f3, 0x10(r1)",
            "blr",
        )
        body = textwrap.dedent("""\
            void f(void) {
                f32 sp8;

                g(&sp8);
            }
            """)
        alts = stack_objects(body, "f", asm, "")
        self.assertEqual(len(alts), 2)
        self.assertIn("    f32 sp8[3];\n", alts[0])
        self.assertIn("    f32 sp8[6];\n", alts[1])

    def test_argument_sizes_override_open_ceiling_and_partial_parts(self):
        asm = _asm(
            "stwu r1, -0x80(r1)",
            "stmw r28, 0x60(r1)",
            "addi r3, r1, 0x8",
            "blr",
        )
        unit = "void NuMtxSetIdentity(struct numtx_s *m);\n"
        body = textwrap.dedent("""\
            void f(void) {
                f32 sp8;
                f32 spC;

                NuMtxSetIdentity(&sp8);
                g(sp8, spC);
            }
            """)
        alts = stack_objects(body, "f", asm, unit)
        self.assertEqual(len(alts), 1)
        self.assertIn("    f32 sp8[16];\n", alts[0])
        self.assertNotIn("spC", alts[0])
        self.assertIn("g(sp8[0], sp8[1]);", alts[0])

    def test_splits_folded_indexed_tail_in_place_without_corrupting_declaration(self):
        # stack_arrays folds (&spC18[0])[i] into s32 sp618[385]; split it back out cleanly.
        asm = _asm(
            "stwu r1, -0x1888(r1)",
            "stmw r25, 0x1840(r1)",
            "addi r3, r1, 0x618",
            "addi r4, r1, 0xc18",
            "addi r5, r1, 0x1218",
            "blr",
        )
        body = textwrap.dedent("""\
            void f(s32 i, s32 off) {
                s32 sp618[385];
                s32 sp1218;

                *(f32 *)(&sp618[384] + off) = 1.0f;
                g(sp618, (&sp618[384])[i], &sp1218);
            }
            """)
        repaired = frame_stack_objects(body, asm)
        self.assertIn("    s32 sp618[384];\n    s32 spC18[384];\n", repaired)
        self.assertIn("*(f32 *)((s8 *) spC18 + off) = 1.0f;", repaired)
        self.assertIn("g(sp618, spC18[i], &sp1218);", repaired)
        self.assertNotIn("spC18[0];", repaired)

    def test_pointer_locals_skipped_in_frame_stage_and_handled_in_final_stage(self):
        asm = _asm(
            "stwu r1, -0x70(r1)",
            "stmw r28, 0x50(r1)",
            "addi r3, r1, 0x8",
            "addi r4, r1, 0x18",
            "blr",
        )
        body = textwrap.dedent("""\
            void f(void) {
                s32 *sp8;
                s32 sp18;

                g(&sp8, &sp18);
            }
            """)
        self.assertEqual(frame_stack_objects(body, asm), body)
        alts = stack_objects(body, "f", asm, "")
        self.assertTrue(any("    s32 *sp8[4];\n" in alt for alt in alts))

    def test_trims_overlapping_frame_buffer_to_next_named_slot(self):
        asm = _asm(
            "stwu r1, -0x60(r1)",
            "stmw r28, 0x40(r1)",
            "addi r3, r1, 0x8",
            "addi r4, r1, 0x18",
            "blr",
        )
        body = textwrap.dedent("""\
            void f(void) {
                char sp8[0x38];
                s32 sp18;

                g(sp8, &sp18);
            }
            """)
        repaired = frame_stack_objects(body, asm)
        self.assertIn("    char sp8[16];\n", repaired)

    def test_no_frame_returns_unchanged(self):
        body = "void f(void) {\n    s32 sp8;\n    g(&sp8);\n}\n"
        self.assertEqual(frame_stack_objects(body, _asm("blr")), body)
        self.assertEqual(stack_objects(body, "f", _asm("blr"), ""), [])


if __name__ == "__main__":
    unittest.main()
