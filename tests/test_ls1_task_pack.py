"""Tests for ls1_task_pack fast lookup, annotated asm, touched context, siblings, drafts and bounds."""
import contextlib
import hashlib
import io
import json
import struct
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools import ls1_task_pack as tp


def _make_dol(sections: list[tuple[int, bytes]]) -> bytes:
    """Build a minimal valid GameCube DOL placing each (vma, data) in a data section."""
    hdr = bytearray(0x100)
    body = bytearray()
    for idx, (vma, data) in enumerate(sections):
        # Data sections start at slot 7
        slot = 7 + idx
        off = 0x100 + len(body)
        struct.pack_into(">I", hdr, slot * 4, off)
        struct.pack_into(">I", hdr, 0x48 + slot * 4, vma)
        struct.pack_into(">I", hdr, 0x90 + slot * 4, len(data))
        body += data
    return bytes(hdr) + bytes(body)


FIXTURE_SYMBOLS = """\
TargetFn = .text:0x80010000; // type:function size:0x40 scope:global
HelperInOther = .text:0x80020000; // type:function size:0x20 scope:global
SiblingFn = .text:0x80010040; // type:function size:0x30 scope:global
UnrelatedFn = .text:0x80010080; // type:function size:0x20 scope:global
lbl_801A0000 = .rodata:0x801A0000; // type:object size:0x4
lbl_801A0010 = .rodata:0x801A0010; // type:object size:0x10
lbl_80400000 = .sdata:0x80400000; // type:object size:0x4
lbl_80300000 = .bss:0x80300000; // type:object size:0x40
lbl_80300100 = .bss:0x80300100; // type:object size:0x20
"""

FIXTURE_SPLITS = """\
Sections:
\t.text       type:code align:4

auto/unit_a.c:
\t.text       start:0x80010000 end:0x80010100

auto/unit_b.c:
\t.text       start:0x80020000 end:0x80020100
"""

FIXTURE_HEADER = """\
#ifndef UNIT_A_H
#define UNIT_A_H
#include "types.h"

struct touched_s {
    s32 count;
    f32 scale;
    u8 pad8[0x8];
    s16 mode;
};

struct unused_s {
    s32 never_referenced;
};

extern struct touched_s lbl_80300000[];
#endif
"""

FIXTURE_UNIT_A = """\
#include "unit_a.h"

extern s32 lbl_80400000;
extern s32 untouched_global;

void UnusedProto(int x);

void SiblingFn(struct touched_s *s) {
    if (lbl_80400000 != 0) {
        s->count += 1;
        s->scale = 2.5f;
        HelperInOther(s, lbl_80300000[0].mode);
    }
}

void UnrelatedFn(void) {
    untouched_global = 0;
}
"""

FIXTURE_UNIT_B = """\
#include "types.h"

s32 HelperInOther(void *ptr, s16 mode) {
    return (ptr != 0) ? (s32)mode : 0;
}
"""

FIXTURE_ASM = """\
.fn TargetFn, global
/* 80010000 0000D000  94 21 FF F0 */\tstwu r1, -0x10(r1)
/* 80010004 0000D004  7C 08 02 A6 */\tmflr r0
/* 80010008 0000D008  90 01 00 14 */\tstw r0, 0x14(r1)
.L_8001000C:
.L_8001000C_dup:
/* 8001000C 0000D00C  80 6D 00 00 */\tlwz r3, lbl_80400000@sda21(r0)
/* 80010010 0000D010  2C 03 00 00 */\tcmpwi r3, 0x0
/* 80010014 0000D014  41 82 00 18 */\tbeq .L_8001002C
/* 80010018 0000D018  3C 80 80 1A */\tlis r4, lbl_801A0000@ha
/* 8001001C 0000D01C  C0 24 00 00 */\tlfs f1, lbl_801A0000@l(r4)
/* 80010020 0000D020  3C A0 80 1A */\tlis r5, lbl_801A0010@ha
/* 80010024 0000D024  38 A5 00 10 */\taddi r5, r5, lbl_801A0010@l
/* 80010028 0000D028  3C C0 80 30 */\tlis r6, lbl_80300000@ha
/* 8001002C 0000D02C  38 C6 00 00 */\taddi r6, r6, lbl_80300000@l
/* 80010030 0000D030  3C E0 80 30 */\tlis r7, lbl_80300100@ha
/* 80010034 0000D034  38 E7 01 00 */\taddi r7, r7, lbl_80300100@l
/* 80010038 0000D038  48 00 FF C9 */\tbl HelperInOther
.L_8001002C:
/* 8001003C 0000D03C  80 01 00 14 */\tlwz r0, 0x14(r1)
/* 80010040 0000D040  7C 08 03 A6 */\tmtlr r0
/* 80010044 0000D044  38 21 00 10 */\taddi r1, r1, 0x10
/* 80010048 0000D048  4E 80 00 20 */\tblr
/* 8001004C 0000D04C  60 00 00 00 */\tnop
/* 80010050 0000D050  00 00 00 00 */\t.4byte 0x00000000
.endfn TargetFn
"""


class TaskPackBriefTest(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        (self.root / "config/GL5E4F").mkdir(parents=True)
        (self.root / "config/GL5E4F/symbols.txt").write_text(FIXTURE_SYMBOLS)
        (self.root / "config/GL5E4F/splits.txt").write_text(FIXTURE_SPLITS)
        (self.root / "config/plan.toml").write_text("")
        (self.root / "build/GL5E4F/asm/auto").mkdir(parents=True)
        (self.root / "build/GL5E4F/asm/auto/unit_a.s").write_text(FIXTURE_ASM)
        (self.root / "build/GL5E4F/config.json").write_text(json.dumps({"units": [
            {"object": "build/GL5E4F/obj/auto/unit_a.o", "name": "auto/unit_a.c"},
            {"object": "build/GL5E4F/obj/auto/unit_b.o", "name": "auto/unit_b.c"},
        ]}))
        (self.root / "build/GL5E4F/report.json").write_text(json.dumps({"units": [
            {"name": "main/auto/unit_a", "functions": [
                {"name": "SiblingFn", "fuzzy_match_percent": 100.0},
            ]},
        ]}))
        (self.root / "src/auto").mkdir(parents=True)
        (self.root / "src/auto/unit_a.c").write_text(FIXTURE_UNIT_A)
        (self.root / "src/auto/unit_b.c").write_text(FIXTURE_UNIT_B)
        (self.root / "include").mkdir(parents=True)
        (self.root / "include/unit_a.h").write_text(FIXTURE_HEADER)
        (self.root / "orig/GL5E4F/sys").mkdir(parents=True)
        dol_bytes = _make_dol([
            (0x801A0000, struct.pack(">f", 1.5)),
            (0x801A0010, b"hello_world\x00\x00\x00\x00\x00"),
            (0x80400000, struct.pack(">I", 0x2A)),
        ])
        (self.root / "orig/GL5E4F/sys/main.dol").write_bytes(dol_bytes)

        self.stack = contextlib.ExitStack()
        self.addCleanup(self.stack.close)
        for p in (
            mock.patch.object(tp, "ROOT", self.root),
            mock.patch.object(tp, "ASM_FILE", self.root / "build/GL5E4F/asm/auto_01_text.s"),
            mock.patch.object(tp, "SYMTAB", self.root / "config/GL5E4F/symbols.txt"),
            mock.patch.object(tp, "SPLITS", self.root / "config/GL5E4F/splits.txt"),
            mock.patch.object(tp, "CALLGRAPH", self.root / "missing_cg.tsv"),
            mock.patch.object(tp, "MAC_TSVS", []),
            mock.patch.dict(tp._SYMTAB_CACHE, clear=True),
            mock.patch.dict(tp._SPLITS_CACHE, clear=True),
            mock.patch.dict(tp._ASM_INDEX, clear=True),
            mock.patch.dict(tp._DOL_CACHE, clear=True),
            mock.patch.dict(tp._REPORT_CACHE, clear=True),
            mock.patch.dict(tp._C_FILE_CACHE, clear=True),
            mock.patch.dict(tp._JP_ANCHORS_CACHE, clear=True),
            mock.patch.dict(tp._SWEEP_RESULTS_CACHE, clear=True),
        ):
            self.stack.enter_context(p)

    def test_locate_asm_uses_splits_direct_path_without_full_index(self):
        with mock.patch.object(tp, "asm_index", side_effect=AssertionError("scanned all asm")):
            text, path = tp.locate_asm(0x80010000, 0x40, "TargetFn")
        self.assertIsNotNone(text)
        self.assertEqual(path, self.root / "build/GL5E4F/asm/auto/unit_a.s")

    def test_annotated_asm_strips_padding_dedups_labels_and_annotates_dol_constants(self):
        info = tp._parse_and_annotate_asm(FIXTURE_ASM, 0x80010000, "TargetFn", max_asm=100)
        rendered = info["text"]
        # No raw address/bytes comment column, no trailing nop or .4byte 0x0 padding
        self.assertNotIn("/* 80010000", rendered)
        self.assertNotIn("nop", rendered)
        self.assertNotIn(".4byte", rendered)
        # Unreferenced duplicate labels dropped; referenced branch label kept once
        self.assertNotIn(".L_8001000C:", rendered)
        self.assertNotIn(".L_8001000C_dup:", rendered)
        self.assertEqual(rendered.count(".L_8001002C:"), 1)
        # Inline float32, string, and sdata annotations from DOL
        self.assertIn("# 1.5f", rendered)
        self.assertIn('# "hello_world"', rendered)
        self.assertIn("# .sdata 4B = 0x2a", rendered)

    def test_brief_extracts_only_touched_types_protos_externs_and_siblings(self):
        with mock.patch.object(tp, "_opensaga_summary", return_value="OpenSaga `no-name-hit`"):
            brief = tp.build_brief(
                "TargetFn", 0x80010000, 0x40, "text", FIXTURE_ASM,
                self.root / "build/GL5E4F/asm/auto/unit_a.s", self.root / "work",
                run_score=False,
            )
        text = brief["brief"]
        # Touched callee prototype resolved across unit_b.c
        self.assertIn("s32 HelperInOther(void *ptr, s16 mode);", text)
        self.assertNotIn("UnusedProto", text)
        # Touched externs + undeclared @ha/@l array hint; untouched global omitted
        self.assertIn("extern s32 lbl_80400000;", text)
        self.assertIn("extern struct touched_s lbl_80300000[];", text)
        self.assertIn("lbl_80300100", text)
        self.assertIn("array [] (@ha/@l)", text)
        self.assertNotIn("untouched_global", text)
        # Touched struct included; unused struct omitted
        self.assertIn("struct touched_s", text)
        self.assertNotIn("struct unused_s", text)
        # Sibling function sharing touched_s / lbl_80400000 / HelperInOther included; UnrelatedFn omitted
        self.assertIn("SiblingFn", text)
        self.assertNotIn("UnrelatedFn", text)

    def test_hillclimb_best_draft_and_first_diff(self):
        ledger = self.root / "work/hillclimb"
        ident = {"function": "TargetFn", "unit": "auto/unit_a", "compiled_symbol": None}
        key = hashlib.sha256(json.dumps(ident, sort_keys=True).encode()).hexdigest()[:20]
        bucket = ledger / key
        bucket.mkdir(parents=True)
        (bucket / "0001.json").write_text(json.dumps({
            "function": "TargetFn",
            "unit": "auto/unit_a",
            "attempt": 1,
            "hypothesis": "try pointer cast",
            "score": [1, 2, 1, -14, 0],
            "sources": {"src/auto/unit_a.c": {"text": "void TargetFn(void) {\n    HelperInOther(0, 0);\n}\n"}},
            "report": {
                "verdict": "MISMATCH",
                "target_insns": 16,
                "mine_insns": 17,
                "exact_insns": 14,
                "score": [1, 2, 1, -14, 0],
                "differences": [
                    {"kind": "operand", "index_t": 5, "index_m": 5, "detail": "41820018 vs 4182001C"},
                    {"kind": "opcode", "index_t": 7, "index_m": 7, "detail": "C0240000 vs 38600000"},
                ],
            },
        }))
        fake_sw = mock.Mock(shared_work=lambda: self.root / "work", ledger_dir=lambda: ledger)
        with mock.patch.object(tp, "_mod", return_value=fake_sw), \
             mock.patch.object(tp, "_opensaga_summary", return_value="OpenSaga `no-name-hit`"):
            brief = tp.build_brief(
                "TargetFn", 0x80010000, 0x40, "text", FIXTURE_ASM,
                self.root / "build/GL5E4F/asm/auto/unit_a.s", self.root / "work",
                run_score=False, write_files=True,
            )
        self.assertIn("exact=14/16", brief["brief"])
        self.assertIn("first diff (2 total): operand at target#5", brief["brief"])
        self.assertIn("first structural diff: opcode at target#7", brief["brief"])
        self.assertIn("try pointer cast", brief["brief"])
        self.assertTrue((self.root / "work/TargetFn/best_hillclimb.c").is_file())

    def test_brief_respects_max_bytes_and_cli_preserves_existing_files(self):
        task_dir = self.root / "work/TargetFn"
        task_dir.mkdir(parents=True)
        (task_dir / "candidate.c").write_text("/* hand written */\n")
        fake_sw = mock.Mock(shared_work=lambda: self.root / "work", ledger_dir=lambda: self.root / "work/hillclimb")
        out = io.StringIO()
        with mock.patch.object(tp, "_mod", return_value=fake_sw), \
             mock.patch.object(tp, "write_donor_evidence"), \
             mock.patch.object(tp, "_opensaga_summary", return_value="OpenSaga `no-name-hit`"), \
             contextlib.redirect_stdout(out):
            tp.main(["TargetFn", "--out-dir", "work", "--no-score", "--max-bytes", "900"])
        printed = out.getvalue()
        self.assertLessEqual(len(printed), 900)
        self.assertIn("TargetFn", printed)
        self.assertIn("budget", printed.lower())
        self.assertIn("work/TargetFn/asm.s", printed)
        # Hand-written file untouched, missing asm.s created
        self.assertEqual((task_dir / "candidate.c").read_text(), "/* hand written */\n")
        self.assertTrue((task_dir / "asm.s").is_file())

    def test_cli_brief_only_writes_nothing_and_json_is_valid(self):
        fake_sw = mock.Mock(shared_work=lambda: self.root / "work", ledger_dir=lambda: self.root / "work/hillclimb")
        out = io.StringIO()
        with mock.patch.object(tp, "_mod", return_value=fake_sw), \
             mock.patch.object(tp, "_opensaga_summary", return_value="OpenSaga `no-name-hit`"), \
             contextlib.redirect_stdout(out):
            tp.main(["TargetFn", "--out-dir", "work", "--brief-only", "--no-score", "--json"])
        data = json.loads(out.getvalue())
        self.assertEqual(data["name"], "TargetFn")
        self.assertIn("HelperInOther", data["callees"])
        self.assertFalse((self.root / "work/TargetFn").exists())


if __name__ == "__main__":
    unittest.main()
