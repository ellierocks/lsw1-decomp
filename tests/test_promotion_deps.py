import unittest
from unittest import mock

from tools import promotion_deps as deps


class PromotionTests(unittest.TestCase):
    def test_split_inventory_counts_strict_and_whole_sections_once(self):
        unit = dict(name="main/test", measures=dict(matched_code="40", matched_data="8"),
                    functions=[dict(name="done", size="40", fuzzy_match_percent=100),
                               dict(name="missing", size="16"),
                               dict(name="draft", size="20", fuzzy_match_percent=25),
                               dict(name="literal", size="64", fuzzy_match_percent=98)],
                    sections=[dict(name=".text", size="140", fuzzy_match_percent=80),
                              dict(name=".data", size="8", fuzzy_match_percent=100),
                              dict(name=".rodata", size="32", fuzzy_match_percent=99),
                              dict(name=".bss", size="12")])
        scores = {"missing": deps.target_scores.Score(16, "test"),
                  "draft": deps.target_scores.Score(20, "test", .75, "ledger")}
        row = deps.dependencies(unit, scores, {"literal": ".rodata reloc"}, {"literal", "draft"})
        self.assertEqual(row["unit"], "test")
        self.assertEqual(row["remaining_bytes"], 144)
        self.assertEqual(row["matched_bytes"], 48)
        self.assertEqual([f["state"] for f in row["functions"]], ["missing", "unmatched"])
        self.assertEqual(row["functions"][1]["ratio"], .75)
        self.assertEqual(row["strict_only"][0]["note"], ".rodata reloc")
        self.assertEqual([s["section"] for s in row["data"]], [".rodata", ".bss"])

    def test_fewest_remaining_then_most_done_then_linked(self):
        rows = [dict(unit=u, remaining_bytes=left, matched_bytes=done, linked=linked)
                for u, left, done, linked in (("a", 80, 400, False), ("b", 40, 10, False),
                                               ("c", 40, 80, False), ("d", 0, 128, True))]
        self.assertEqual([r["unit"] for r in deps.ranking(rows)], list("cbad"))

    def test_zero_bytes_still_needs_relocation_and_linked_range_proof(self):
        build = object.__new__(deps.Build)
        build.splits = "test.c:\n  .text start:0x1000 end:0x1010\n"
        build.built = build.retail = mock.Mock(data=b"")
        build.diffs = [0x1004, 0x1010]
        build.symbols = build.dol = build.linked = None
        with mock.patch.object(deps.vf, "Elf"), mock.patch.object(deps.Path, "is_file", return_value=True), \
             mock.patch.object(deps.verify_unit, "prove_unit", return_value=None), \
             mock.patch.object(deps.verify_unit, "LAST_REFUSAL", ".text: relocations differ"), \
             mock.patch.object(deps.verify_unit, "check_linked_bss", return_value="wrong .bss address"):
            row = build.inspect(dict(name="test", metadata=dict(complete=True)), {}, {})
        self.assertEqual(row["remaining_bytes"], 0)
        self.assertEqual(row["blockers"], ["1 linked bytes differ, first at 0x00001004",
                                          ".text: relocations differ", "wrong .bss address"])


class DataSectionRankingTests(unittest.TestCase):
    def test_ranks_all_uncounted_data_sections_with_blockers_and_next_commands(self):
        import tempfile
        from pathlib import Path
        report = {"units": [
            {"name": "main/auto_03_801B0640_data", "metadata": {"auto_generated": True},
             "sections": [{"name": ".data", "size": "2000", "fuzzy_match_percent": 0.0}]},
            {"name": "main/auto/game/levels_3", "metadata": {"complete": False},
             "sections": [{"name": ".rodata", "size": "1000", "fuzzy_match_percent": 99.8},
                          {"name": ".bss", "size": "500", "fuzzy_match_percent": 100.0},
                          {"name": ".text", "size": "5000", "fuzzy_match_percent": 64.0}]},
            {"name": "main/dolphin/os/OSFont", "metadata": {"complete": True},
             "sections": [{"name": ".data", "size": "200", "fuzzy_match_percent": 99.9}]},
            {"name": "main/auto/nu3d/ngc/nuqfnt_ngc_2", "metadata": {"complete": False},
             "sections": [{"name": ".rodata", "size": "124", "fuzzy_match_percent": 74.5}]},
            {"name": "main/auto_04_80310000_bss", "metadata": {"auto_generated": True},
             "sections": [{"name": ".bss", "size": "512", "fuzzy_match_percent": 0.0}]},
            {"name": "main/auto_02_80190000_rodata", "metadata": {"auto_generated": True},
             "sections": [{"name": ".rodata", "size": "300", "fuzzy_match_percent": 0.0}]},
        ]}
        splits = (
            "auto/game/levels_3.c:\n\t.rodata start:0x801A1A18 end:0x801A1E00\n\n"
            "dolphin/os/OSFont.c:\n\t.data start:0x801E3000 end:0x801E30C8\n\n"
            "auto/nu3d/ngc/nuqfnt_ngc_2.c:\n\t.rodata start:0x80191DD4 end:0x80191E50\n"
        )
        parked = {
            "auto/game/levels_3": "`KaminoEReset` is strict MATCH at 99.933%. Next: local.",
            "auto/nu3d/ngc/nuqfnt_ngc_2": "Four functions (732 B) are strict MATCH at 98.8%.",
        }
        elf_map = {
            ("obj", "auto/game/levels_3", ".rodata"): {"size": 1000, "bytes": b"\x01" * 1000, "syms": []},
            ("src", "auto/game/levels_3", ".rodata"): {"size": 1048, "bytes": b"\x01" * 1000 + b"\x02" * 48, "syms": []},
            ("obj", "dolphin/os/OSFont", ".data"): {"size": 200, "bytes": b"\x00" * 200, "syms": ["a"]},
            ("src", "dolphin/os/OSFont", ".data"): {"size": 194, "bytes": b"\x00" * 194, "syms": ["a"]},
            ("obj", "auto/nu3d/ngc/nuqfnt_ngc_2", ".rodata"): {"size": 124, "bytes": b"\x00" * 124, "syms": []},
            ("src", "auto/nu3d/ngc/nuqfnt_ngc_2", ".rodata"): {"size": 80, "bytes": b"\x00" * 80, "syms": []},
        }
        def fake_info(path, sec):
            side = "obj" if "/obj/" in str(path) else "src"
            for (s, u, sc), val in elf_map.items():
                if s == side and str(path).endswith(f"{u}.o") and sc == sec:
                    return val
            return None

        with tempfile.TemporaryDirectory() as td:
            src_dir = Path(td) / "src"
            for u in ("auto/game/levels_3", "dolphin/os/OSFont", "auto/nu3d/ngc/nuqfnt_ngc_2"):
                p = src_dir / f"{u}.c"
                p.parent.mkdir(parents=True, exist_ok=True)
                p.write_text("")
            with mock.patch.object(deps, "_elf_section_info", side_effect=fake_info):
                rows = deps.uncounted_data_sections(
                    report, splits, parked=parked, build_dir=Path(td) / "build",
                    src_dir=src_dir, dol_reached={0x80190004: {"auto/foo"}},
                )
        self.assertEqual([r["unit"] for r in rows], [
            "auto_03_801B0640_data", "auto/game/levels_3", "auto_04_80310000_bss",
            "auto_02_80190000_rodata", "dolphin/os/OSFont", "auto/nu3d/ngc/nuqfnt_ngc_2",
        ])
        by_u = {r["unit"]: r for r in rows}
        self.assertTrue(by_u["auto/game/levels_3"]["actionable"])
        self.assertIn("extra +0x30 B trailing pool", by_u["auto/game/levels_3"]["blocker"])
        self.assertEqual(by_u["auto/game/levels_3"]["next"],
                         "python3 tools/rodata_promote.py promote auto/game/levels_3")
        self.assertFalse(by_u["dolphin/os/OSFont"]["actionable"])
        self.assertIn("trailing pad", by_u["dolphin/os/OSFont"]["blocker"])
        self.assertFalse(by_u["auto/nu3d/ngc/nuqfnt_ngc_2"]["actionable"])
        self.assertIn("parked:", by_u["auto/nu3d/ngc/nuqfnt_ngc_2"]["blocker"])
        self.assertIn("98.8%", by_u["auto/nu3d/ngc/nuqfnt_ngc_2"]["blocker"])
        self.assertTrue(by_u["auto_04_80310000_bss"]["actionable"])
        self.assertIn("common_promote.py", by_u["auto_04_80310000_bss"]["next"])
        self.assertIn("auto/foo", by_u["auto_02_80190000_rodata"]["blocker"])
        summary = deps.data_summary(rows)
        self.assertEqual(summary["total_sections"], 6)
        self.assertEqual(summary["total_bytes"], 4136)
        self.assertEqual(summary["actionable_sections"], 2)


if __name__ == "__main__":
    unittest.main()
