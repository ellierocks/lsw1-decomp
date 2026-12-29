"""Synthetic .rodata layouts for tools/rodata_layout.py; no retail bytes."""
import struct
import unittest

from tools import rodata_layout as rl

HDR = b"../nu2api.legogc/numath/ngc/VuMath.h\0"
MSG = b"VuMtxInitRot NOT fully implemented!\0"
BASE = 0x80100000


def f32(v):
    return struct.pack(">f", v)


def pad4(b):
    return b + bytes(-len(b) % 4)


def header_copy():
    return pad4(HDR) + pad4(MSG)


class CarveTests(unittest.TestCase):
    def test_floats_doubles_and_strings(self):
        path = b"../nu2api.legogc/numath/ngc_obj/../foo.c\0"
        data = f32(1.0) + bytes(4) + b"\x43\x30\x00\x00\x80\x00\x00\x00" + pad4(path)
        items = rl.carve(data, BASE, {0: (4, {"A"}), 8: (8, {"A"})})
        self.assertEqual([i.kind for i in items], ["f32", "zero", "f64", "path", "zero"])
        self.assertEqual(items[0].refs, ["A"])

    def test_short_printable_word_is_a_float(self):
        # 0.9f is 0x3F666666, which reads "?fff" followed by a zero byte of the next word.
        data = f32(0.9) + bytes(4)
        items = rl.carve(data, BASE, {0: (4, {"A"})})
        self.assertEqual(items[0].kind, "f32")

    def test_header_copy_marks_both_strings(self):
        items = rl.carve(header_copy(), BASE)
        self.assertEqual([i.kind for i in items if i.kind != "zero"], ["header", "header"])

    def test_dol_refs(self):
        data = f32(1.0) + f32(2.0)
        items = rl.carve(data, BASE, {0: (4, {"A"})}, reached={0})
        self.assertEqual([i.dol_refs for i in items], [1, 0])


class ClassifyTests(unittest.TestCase):
    def test_stripped_literal_is_not_wrong_order(self):
        # Retail: used 1.0f, stripped 1.0f, used 0.0f. The build lacks the stripped word.
        retail = rl.carve(f32(1.0) + f32(1.0) + f32(0.0), BASE,
                          {0: (4, {"A"}), 8: (4, {"B"})}, reached={0, 8})
        built = rl.carve(f32(1.0) + f32(0.0), BASE, {0: (4, {"A"}), 4: (4, {"B"})})
        d = rl.classify(retail, built, BASE, "numath/foo")
        self.assertEqual(d["first_divergence"], 4)
        self.assertEqual(d["bytes_by_class"], {"stripped": 4})

    def test_extra_header_copy_is_extra_tu(self):
        data = f32(1.0) + header_copy() + f32(2.0) + header_copy()
        retail = rl.carve(data, BASE, {0: (4, {"A"})}, reached={0})
        d = rl.classify(retail, rl.carve(f32(1.0), BASE, {0: (4, {"A"})}), BASE)
        self.assertEqual(d["header_copies"], 2)
        self.assertIn("header copy", d["bytes_by_class"])
        self.assertIn("extra TU", d["bytes_by_class"])

    def test_identical_layout(self):
        data = f32(1.0) + f32(0.0)
        refs = {0: (4, {"A"}), 4: (4, {"A"})}
        d = rl.classify(rl.carve(data, BASE, refs), rl.carve(data, BASE, refs), BASE)
        self.assertIsNone(d["first_divergence"])
        self.assertEqual(d["mismatches"], [])


class SegmentTests(unittest.TestCase):
    def test_cut_at_padding_before_header(self):
        data = f32(1.0) + bytes(4) + header_copy() + f32(2.0)
        items = rl.carve(data, BASE, {0: (4, {"A"}), len(data) - 4: (4, {"B"})})
        segs = rl.tu_segments(items)
        self.assertEqual([(s["start"], s["functions"], s["header"]) for s in segs],
                         [(0, ["A"], False), (4, ["B"], True)])

    def test_function_offsets(self):
        rows = rl.function_offsets({"A": [0, 4], "B": [8]}, {"A": [0, 4], "B": [4]})
        self.assertEqual({r["function"]: r["aligned"] for r in rows}, {"A": True, "B": False})


class PlaceholderTests(unittest.TestCase):
    def test_words_strings_and_section_attribute(self):
        data = f32(1.0) + pad4(b"../x/foo.c\0") + f32(1.0) + f32(2.0) + f32(3.0)
        decls = rl.placeholder_decls(data, BASE, 0, len(data))
        self.assertEqual(decls, [
            'static const u32 unk_80100000[1] __attribute__((section(".rodata"))) = { 0x3F800000 };',
            'static const char unk_80100004[] = "../x/foo.c";',
            "static const u32 unk_80100010[3] = { 0x3F800000, 0x40000000, 0x40400000 };",
        ])

    def test_rejects_nonzero_string_padding(self):
        data = b"abcdefghi\0\x01\x00"
        with self.assertRaises(ValueError):
            rl.placeholder_decls(data, BASE, 0, len(data))

    def test_escapes(self):
        self.assertEqual(rl._c_string(b'a"b\\c\n'), '"a\\"b\\\\c\\n"')


class CompactDiffTests(unittest.TestCase):
    def test_all_split_ranges_parses_multiple_units(self):
        txt = (
            "Sections:\n\t.text type:code\n\n"
            "auto/a.c:\n\t.text start:0x80001000 end:0x80001100\n\t.rodata start:0x80100000 end:0x80100040\n\n"
            "auto/b.c:\n\t.rodata start:0x80100040 end:0x80100080\n"
        )
        got = rl.all_split_ranges(txt)
        self.assertEqual(got["auto/a"][".rodata"], (0x80100000, 0x80100040))
        self.assertEqual(got["auto/b"][".rodata"], (0x80100040, 0x80100080))

    def test_collapse_mismatches_omits_before_first_diff_and_merges_runs(self):
        mismatches = [
            {"offset": 0x00, "size": 4, "side": "retail", "cls": "missing", "value": "1.0f", "refs": ["a"]},
            {"offset": 0x10, "size": 4, "side": "built", "cls": "wrong order", "value": "2.0f", "refs": ["f"]},
            {"offset": 0x14, "size": 4, "side": "built", "cls": "wrong order", "value": "3.0f", "refs": ["f"]},
            {"offset": 0x18, "size": 4, "side": "retail", "cls": "stripped", "value": "4.0f", "refs": []},
        ]
        runs, omitted = rl.collapse_mismatches(mismatches, 0x10)
        self.assertEqual(omitted, 1)
        self.assertEqual(len(runs), 2)
        self.assertEqual((runs[0]["start"], runs[0]["end"], runs[0]["count"], runs[0]["refs"]),
                         (0x10, 0x18, 2, ["f"]))
        self.assertEqual((runs[1]["start"], runs[1]["end"], runs[1]["count"]), (0x18, 0x1C, 1))
        # Exact byte match omits all placeholder diffs
        runs_eq, omitted_eq = rl.collapse_mismatches(mismatches, None)
        self.assertEqual((runs_eq, omitted_eq), ([], 4))

    def test_compact_diff_prints_truncation_notice_and_next_step(self):
        import contextlib, io
        d = {
            "unit": "auto/game/u",
            "rodata": [0x80100000, 0x80100100],
            "segments": [{"start": 0, "end": 0x100, "header": True, "stripped_bytes": 0,
                          "paths": [], "functions": [f"fn_{i}" for i in range(20)]}],
            "built": [],
            "first_divergence": 0x100,
            "retail_size": 0x100,
            "built_size": 0x110,
            "bytes_by_class": {"wrong order": 0x10},
            "header_copies": 1,
            "text_order": {"same": True},
            "functions": [{"function": "fn_0", "retail": [0], "built": [0x100], "aligned": False}],
            "mismatches": [
                {"offset": 0x0, "size": 4, "side": "retail", "cls": "missing", "value": "1.0f", "refs": ["a"]},
                {"offset": 0x100, "size": 4, "side": "built", "cls": "wrong order", "value": "1.0f", "refs": ["fn_0"]},
                {"offset": 0x104, "size": 4, "side": "built", "cls": "wrong order", "value": "2.0f", "refs": ["fn_0"]},
            ],
        }
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rl._print_diff(d, full=False)
        out = buf.getvalue()
        self.assertIn("pass --full to see all 3 items", out)
        self.assertIn("+0x100..+0x108", out)
        self.assertIn("next: python3 tools/rodata_promote.py promote auto/game/u", out)
        self.assertNotIn("fn_19", out)

        buf_full = io.StringIO()
        with contextlib.redirect_stdout(buf_full):
            rl._print_diff(d, full=True)
        self.assertIn("fn_19", buf_full.getvalue())

    def test_next_step_prioritizes_exact_match_and_4mod8(self):
        exact = {"unit": "u", "rodata": [0x80100000, 0x80100020], "built": [], "first_divergence": None,
                 "built_size": 0x20, "retail_size": 0x20, "header_copies": 2}
        self.assertIn("verify_unit.py u --sections .rodata", rl.next_step(exact))
        misaligned = {"unit": "u", "rodata": [0x80100004, 0x80100020], "built": [], "first_divergence": 0,
                      "built_size": 0x10, "retail_size": 0x1C, "header_copies": 0}
        self.assertIn("rodata_promote.py boundaries", rl.next_step(misaligned))


if __name__ == "__main__":
    unittest.main()
