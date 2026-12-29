import io
import json
import os
import tempfile
import unittest
from unittest import mock
from pathlib import Path

from tools import lsw1_facts, lsw1_session

SYMBOLS = """\
Alpha = .text:0x80003100; // type:function size:0x40 scope:global
Beta = .text:0x80003140; // type:function size:0x40 scope:global
Gamma = .text:0x80003180; // type:function size:0x40 scope:global
lbl_80400000 = .data:0x80400000; // type:object size:0x8
gTable = .data:0x80400008; // type:object size:0x4
"""

SPLITS = """\
Sections:
\t.text       type:code align:4

auto/a.c:
\t.text       start:0x80003100 end:0x80003180

auto/b.c:
\t.text       start:0x80003180 end:0x800031C0
"""


def body(start: int, call: str | None, ref: str | None, imm: int) -> list[str]:
    lines = []
    texts = [f"stwu r1, -0x{imm:x}(r1)", "mflr r0", f"stw r0, 0x{imm + 4:x}(r1)"]
    texts.append(f"lis r3, {ref}@ha" if ref else "li r3, 0")
    texts.append(f"addi r3, r3, {ref}@l" if ref else "li r4, 0")
    texts.append(f"bl {call}" if call else "nop")
    texts += ["lwz r0, 0x14(r1)", "mtlr r0", "addi r1, r1, 0x10", "li r5, 1", "li r6, 2", "li r7, 3",
              "li r8, 4", "li r9, 5", "li r10, 6", "blr"]
    for i, t in enumerate(texts):
        a = start + 4 * i
        lines.append(f"/* {a:08X} {a - 0x80003000:08X}  60 00 00 00 */\t{t}")
    return lines


def asm(gamma_imm: int = 0x10) -> str:
    out = [".include \"macros.inc\"", ".section .text, \"ax\"", ""]
    for name, start, call, ref, imm in (("Alpha", 0x80003100, "Beta", "lbl_80400000", 0x10),
                                        ("Beta", 0x80003140, None, None, 0x20),
                                        ("Gamma", 0x80003180, "Alpha", "lbl_80400000", gamma_imm)):
        out.append(f".fn {name}, global")
        out += body(start, call, ref, imm)
        out += [f".endfn {name}", ""]
    out += [".section .data, \"wa\"", ".obj gTable, global", "\t.4byte Gamma", ".endobj gTable", ""]
    return "\n".join(out)


def report(gamma: float = 50.0) -> dict:
    fns = lambda rows: [{"name": n, "size": "64", "fuzzy_match_percent": p,
                         "metadata": {"virtual_address": str(a)}} for n, a, p in rows]
    return {"units": [{"name": "main/auto/a", "functions": fns([("Alpha", 0x80003100, 100.0),
                                                                 ("Beta", 0x80003140, 100.0)])},
                      {"name": "main/auto/b", "functions": fns([("Gamma", 0x80003180, gamma)])}]}


class Fixture(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)
        (self.root / "config/GL5E4F").mkdir(parents=True)
        (self.root / "config/GL5E4F/symbols.txt").write_text(SYMBOLS)
        (self.root / "config/GL5E4F/splits.txt").write_text(SPLITS)
        (self.root / "build/GL5E4F/asm/auto").mkdir(parents=True)
        (self.root / "build/GL5E4F/asm/auto/all.s").write_text(asm())
        (self.root / "build/GL5E4F/report.json").write_text(json.dumps(report()))
        (self.root / "src/auto").mkdir(parents=True)
        (self.root / "src/auto/a.c").write_text("void Beta(void) {\n}\n\nint Alpha(int x) {\n    Beta();\n    return x;\n}\n")
        self.s = lsw1_session.Session(self.root)

    def tearDown(self):
        self.tmp.cleanup()

    def call(self, op, **params):
        resp = lsw1_session.answer(self.s, {"op": op, **params})
        self.assertTrue(resp["ok"], resp.get("error"))
        return resp["result"]

    def bump(self, path: Path, text: str):
        path.write_text(text)
        st = path.stat()
        os.utime(path, ns=(st.st_atime_ns, st.st_mtime_ns + 1_000_000_000))


class SessionTest(Fixture):
    def test_lookup_by_name_and_inner_address(self):
        r = self.call("lookup", function="Alpha")
        self.assertEqual(r["unit"], "auto/a.c")
        self.assertEqual(r["callees"], ["Beta"])
        self.assertEqual(r["callers"], ["Gamma"])
        self.assertEqual(r["data_refs"], ["lbl_80400000"])
        self.assertEqual(r["status"]["c_definition"], "src/auto/a.c")
        self.assertEqual(self.call("lookup", function="0x80003148")["name"], "Beta")
        self.assertEqual(self.call("lookup", function="Gamma")["pointed_to_by_data"], ["gTable"])

    def test_unknown_names_offer_candidates(self):
        resp = lsw1_session.answer(self.s, {"op": "lookup", "function": "Alpah"})
        self.assertFalse(resp["ok"])
        self.assertEqual(resp["error"]["code"], "not-found")
        self.assertIn("Alpha", resp["error"]["candidates"])
        resp = lsw1_session.answer(self.s, {"op": "lookup", "function": "Alpha", "bogus": 1})
        self.assertEqual(resp["error"]["code"], "bad-request")

    def test_graph_xrefs_and_listing(self):
        self.assertEqual([r["name"] for r in self.call("callers", function="Beta", depth=2)["callers"]],
                         ["Alpha", "Gamma"])
        self.assertEqual([u["name"] for u in self.call("xrefs", symbol="lbl_80400000")["users"]],
                         ["Alpha", "Gamma"])
        self.assertEqual([r["name"] for r in self.call("functions", status="unmatched")["rows"]], ["Gamma"])
        self.assertEqual([r["name"] for r in self.call("functions", status="undefined")["rows"]], ["Gamma"])
        page = self.call("functions", limit=2)
        self.assertEqual(page["next"], 2)
        self.assertIn("/* 80003100", self.call("asm", function="Alpha")["text"])

    def test_twins_ignore_immediates(self):
        fam = self.call("twins")["families"]
        self.assertEqual(len(fam), 1)
        self.assertEqual([t["name"] for t in fam[0]["templates"]], ["Alpha"])
        self.assertEqual([u["name"] for u in fam[0]["unmatched"]], ["Gamma"])
        near = self.call("twins", function="Gamma", near=True)["near"]
        self.assertEqual(near[0]["name"], "Alpha")
        self.assertEqual(near[0]["score"], 1.0)

    def test_the_saved_load_answers_like_a_fresh_one(self):
        def ask(s):
            return [lsw1_session.answer(s, {"op": op, **params}) for op, params in (
                ("lookup", {"function": "Gamma"}), ("asm", {"function": "Alpha"}), ("twins", {}),
                ("twins", {"function": "Gamma", "near": True}), ("callers", {"function": "Beta"}))]

        first = ask(self.s)
        with mock.patch.object(lsw1_session.Session, "refresh", side_effect=AssertionError("parsed again")):
            saved = lsw1_session.Session(self.root)
        self.assertEqual(ask(saved), first)
        self.assertEqual(saved.digests, self.s.digests)

        self.bump(self.root / "build/GL5E4F/report.json", json.dumps(report(gamma=75.0)))
        with mock.patch.object(lsw1_session.Session, "_load_asm", side_effect=AssertionError("parsed again")):
            percent = lsw1_session.answer(lsw1_session.Session(self.root), {"op": "lookup", "function": "Gamma"})
        self.assertNotEqual(percent, first[0])

        (self.root / "build/GL5E4F" / lsw1_session.CACHE_NAME).write_bytes(b"cut short")
        self.assertEqual(lsw1_session.answer(lsw1_session.Session(self.root),
                                             {"op": "lookup", "function": "Gamma"}), percent)

    def test_a_new_attempt_in_an_old_ledger_folder_is_seen(self):
        ledger = self.root / "work/hillclimb"
        (ledger / "Gamma").mkdir(parents=True)
        with mock.patch.object(lsw1_session.Session, "_ledger_dir", return_value=ledger):
            lsw1_session.Session(self.root)
            (ledger / "Gamma/1.json").write_text(json.dumps({"function": "Gamma", "returncode": 0}))
            self.assertEqual(lsw1_session.Session(self.root).ledger["Gamma"], {"attempts": 1, "verified": True})

    def test_changes_since_names_the_changed_functions(self):
        t0 = self.call("info")["token"]
        self.bump(self.root / "build/GL5E4F/report.json", json.dumps(report(gamma=100.0)))
        changes = self.call("changes_since", token=t0)
        self.assertEqual([r["name"] for r in changes["rows"]], ["Gamma"])
        self.assertIn("report", changes["rows"][0]["inputs"])
        t1 = self.s.token
        self.assertGreater(t1, t0)
        self.assertEqual(self.call("changes_since", token=t1)["rows"], [])
        self.bump(self.root / "src/auto/b.c", "void Gamma(void) {\n}\n")
        self.assertEqual([r["name"] for r in self.call("changes_since", token=t1)["rows"]], ["Gamma"])

    def test_annotate_and_retract(self):
        t0 = self.s.token
        fact = self.call("annotate", function="Beta", kind="note", value="leaf", status="proven",
                         evidence="no bl in 0x80003140..0x80003180", by="test")["fact"]
        self.assertEqual(self.call("lookup", function="Beta")["facts"][0]["id"], fact["id"])
        self.assertEqual([r["name"] for r in self.call("changes_since", token=t0)["rows"]], ["Beta"])
        self.call("retract", fact=fact["id"], reason="test", by="test")
        self.assertEqual(self.call("lookup", function="Beta")["facts"], [])
        resp = lsw1_session.answer(self.s, {"op": "annotate", "function": "Beta", "kind": "name",
                                            "value": "x y", "status": "likely", "evidence": "e"})
        self.assertEqual(resp["error"]["code"], "invalid-fact")

    def test_serve_and_mcp_framing(self):
        out = io.StringIO()
        lsw1_session.serve(self.s, io.StringIO('{"id":7,"op":"lookup","function":"Beta"}\nnot json\n'), out, io.StringIO())
        rows = [json.loads(line) for line in out.getvalue().splitlines()]
        self.assertEqual((rows[0]["id"], rows[0]["ok"]), (7, True))
        self.assertEqual(rows[1]["error"]["code"], "bad-json")

        msgs = [{"jsonrpc": "2.0", "id": 1, "method": "initialize",
                 "params": {"protocolVersion": "2025-06-18", "capabilities": {}}},
                {"jsonrpc": "2.0", "method": "notifications/initialized"},
                {"jsonrpc": "2.0", "id": 2, "method": "tools/list"},
                {"jsonrpc": "2.0", "id": 3, "method": "tools/call",
                 "params": {"name": "lookup", "arguments": {"function": "Alpha"}}},
                {"jsonrpc": "2.0", "id": 4, "method": "tools/call",
                 "params": {"name": "lookup", "arguments": {"function": "Nope"}}},
                {"jsonrpc": "2.0", "id": 5, "method": "nope"}]
        out = io.StringIO()
        lsw1_session.mcp(self.s, io.StringIO("".join(json.dumps(m) + "\n" for m in msgs)), out)
        rows = {r["id"]: r for r in map(json.loads, out.getvalue().splitlines())}
        self.assertEqual(sorted(rows), [1, 2, 3, 4, 5])
        self.assertEqual(rows[1]["result"]["protocolVersion"], "2025-06-18")
        tools = {t["name"]: t for t in rows[2]["result"]["tools"]}
        self.assertFalse(tools["verify"]["annotations"]["readOnlyHint"])
        self.assertTrue(tools["lookup"]["annotations"]["readOnlyHint"])
        self.assertEqual(tools["lookup"]["inputSchema"]["required"], ["function"])
        self.assertIn("Does not say", tools["lookup"]["description"])
        self.assertFalse(rows[3]["result"]["isError"])
        self.assertEqual(json.loads(rows[3]["result"]["content"][0]["text"])["name"], "Alpha")
        self.assertTrue(rows[4]["result"]["isError"])
        self.assertEqual(rows[5]["error"]["code"], -32601)

    def test_every_required_param_exists(self):
        for name, req in lsw1_session.REQUIRED.items():
            self.assertTrue(set(req) <= set(lsw1_session.OPS[name].params), name)

    def test_brief_uses_this_build(self):
        text = lsw1_session.brief(self.s)
        self.assertIn('"op":"lookup","function":"Gamma"', text)
        self.assertIn("Alpha", text)

    def test_incremental_src_refresh_only_reads_changed_files(self):
        # Populate second C file and verify unchanged file isn't re-read on bump
        b_path = self.root / "src/auto/b.c"
        self.bump(b_path, "void Gamma(void) {\n}\n")
        self.s.refresh()
        self.assertEqual(self.s.defs["Gamma"][0], "src/auto/b.c")
        self.assertEqual(self.s.defs["Alpha"][0], "src/auto/a.c")
        orig_read = Path.read_text
        read_paths = []
        def tracking_read(p, *a, **kw):
            read_paths.append(p)
            return orig_read(p, *a, **kw)
        self.bump(b_path, "void Gamma(void) {\n    int y = 1;\n}\n")
        with mock.patch.object(Path, "read_text", tracking_read):
            self.s.refresh()
        self.assertIn(b_path, read_paths)
        self.assertNotIn(self.root / "src/auto/a.c", read_paths)

    def test_context_op_returns_bounded_brief(self):
        from tools import ls1_task_pack as tp
        with mock.patch.object(tp, "ROOT", self.root), \
             mock.patch.object(tp, "SYMTAB", self.root / "config/GL5E4F/symbols.txt"), \
             mock.patch.object(tp, "SPLITS", self.root / "config/GL5E4F/splits.txt"), \
             mock.patch.object(tp, "ASM_FILE", self.root / "build/GL5E4F/asm/auto/all.s"), \
             mock.patch.object(tp, "CALLGRAPH", self.root / "missing_cg.tsv"), \
             mock.patch.object(tp, "MAC_TSVS", []), \
             mock.patch.object(tp, "_opensaga_summary", return_value="OpenSaga `no-name-hit`"), \
             mock.patch.dict(tp._SYMTAB_CACHE, clear=True), \
             mock.patch.dict(tp._SPLITS_CACHE, clear=True), \
             mock.patch.dict(tp._ASM_INDEX, clear=True):
            res = self.call("context", function="Gamma", score=False)
        self.assertEqual(res["name"], "Gamma")
        self.assertIn("Gamma @ 0x80003180", res["text"])
        self.assertIn("Alpha", res["callees"])


class FactsTest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.path = Path(self.tmp.name) / "facts.jsonl"

    def tearDown(self):
        self.tmp.cleanup()

    def test_add_is_idempotent_and_checked(self):
        store = lsw1_facts.FactStore(self.path)
        a = store.add(0x80003100, "note", "x", "likely", "lead", "t")
        b = store.add(0x80003100, "note", "x", "likely", "lead", "t")
        self.assertEqual(a.id, b.id)
        self.assertEqual(len(self.path.read_text().splitlines()), 1)
        store.retract(a.id, "wrong", "t")
        with self.assertRaises(lsw1_facts.FactError):
            store.add(0x80003100, "note", "x", "likely", "lead", "t")
        self.assertEqual(lsw1_facts.FactStore(self.path).errors, [])

    def test_validation(self):
        store = lsw1_facts.FactStore(self.path)
        for args in (("note", "x", "proven", ""), ("name", "1bad", "likely", "e"), ("field", "0x1C timer", "likely", "e"),
                     ("note", "a\nb", "likely", "e"), ("kind", "x", "likely", "e"), ("note", "x", "sure", "e")):
            with self.assertRaises(lsw1_facts.FactError, msg=args):
                store.add(0x80003100, *args)
        with self.assertRaises(lsw1_facts.FactError):
            store.add(0x80003100, "name", "Old", "likely", "e", rejected={0x80003100: {"Old"}})
        self.assertEqual(lsw1_facts.parse_addr("fn_80003100"), 0x80003100)

    def test_tampered_records_are_errors(self):
        store = lsw1_facts.FactStore(self.path)
        store.add(0x80003100, "note", "x", "likely", "lead", "t")
        self.path.write_text(self.path.read_text().replace('"x"', '"y"') + "garbage\n"
                             + json.dumps({"retract": "nope"}) + "\n")
        errors = lsw1_facts.FactStore(self.path).errors
        self.assertEqual(len(errors), 3, errors)


if __name__ == "__main__":
    unittest.main()
