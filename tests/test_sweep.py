"""The unattended m2c sweep's text rewrites: macro expansion, cror folding, derefs, decls."""
import sys
import unittest
from unittest import mock

from tools import sweep


_bench_off = None


def setUpModule():
    """Keep this module's real scorer calls out of the checkout's open bench run."""
    global _bench_off
    _bench_off = mock.patch.dict("os.environ", {"LSW1_BENCH_OFF": "1"})
    _bench_off.start()


def tearDownModule():
    _bench_off.stop()


# Module state the tests patch lives in the repair module that sweep.py re-exports from.
stores = sys.modules[sweep.const_rodata.__module__]
prototypes = sys.modules[sweep.fix_prototypes.__module__]


class SweepRewriteTest(unittest.TestCase):
    def test_split_args_nests(self):
        args, end = sweep.split_args("M(a, f(b, c), (d))x", 1)
        self.assertEqual(args, ["a", "f(b, c)", "(d)"])
        self.assertEqual(end, 18)

    def test_expand_macros(self):
        out = sweep.expand_macros("M2C_UNK32 x = M2C_FIELD(M2C_FIELD(p, s8 **, 4), s32 *, 0x10);")
        self.assertEqual(out, "s32 x = (*(s32 *)((s8 *)((*(s8 **)((s8 *)(p) + (4)))) + (0x10)));")

    def test_expand_bitwise_struct_local(self):
        out = sweep.expand_macros("void f(void) {\n    struct nuvec_s sp8;\n    s32 r;\n"
                                  "    g(M2C_BITWISE(f32, sp8), M2C_BITWISE(f32, r));\n}\n")
        self.assertIn("g((*(f32 *)&(sp8)), ((f32)(r)));", out)

    def test_better_prefers_match_then_exact(self):
        self.assertTrue(sweep.better({"verdict": "MATCH", "exact": 3}, {"verdict": "MISMATCH", "exact": 9}))
        self.assertTrue(sweep.better({"verdict": "MISMATCH", "exact": 9}, {"verdict": "MISMATCH", "exact": 8}))
        self.assertFalse(sweep.better({"verdict": "COMPILE-ERROR"}, {"verdict": "UNHANDLED"}))

    def test_store_in_arms(self):
        body = ("void f(void) {\n    s32 var_r0;\n\n    var_r0 = 0xA;\n    if (g() != 0) {\n"
                "        var_r0 = 8;\n    }\n    lbl_X = var_r0;\n}\n")
        self.assertEqual(sweep.store_in_arms(body),
                         "void f(void) {\n\n    if (g() != 0) {\n        lbl_X = 8;\n    } else {\n"
                         "        lbl_X = 0xA;\n    }\n}\n")
        self.assertEqual(sweep.store_in_arms("x = 1;\n"), "x = 1;\n")

    def test_switch_chain(self):
        body = ("void f(s32 a) {\n    switch (a) {                  /* irregular */\n    case 1:\n"
                "        g(1);\n        return;\n    case 2:\n    case 4:\n        g(2);\n        break;\n"
                "    default:\n        g(3);\n    }\n    h();\n}\n")
        self.assertEqual(sweep.switch_chain(body),
                         "void f(s32 a) {\n    if (a == 1) {\n        g(1);\n        return;\n"
                         "    } else if (a == 2 || a == 4) {\n        g(2);\n    } else {\n        g(3);\n"
                         "    }\n    h();\n}\n")

    def test_switch_chain_refuses_fallthrough_and_calls(self):
        fall = "    switch (a) {\n    case 1:\n        g(1);\n    case 2:\n        g(2);\n    }\n"
        self.assertEqual(sweep.switch_chain(fall), fall)
        call = "    switch (k()) {\n    case 1:\n        g(1);\n        break;\n    case 2:\n        g(2);\n    }\n"
        self.assertEqual(sweep.switch_chain(call), call)
        nested = ("    switch (a) {\n    case 1:\n        if (b) {\n        default:\n            g(1);\n"
                  "        }\n        break;\n    case 2:\n        g(2);\n    }\n")
        self.assertEqual(sweep.switch_chain(nested), nested)

    def test_void_callees(self):
        body = ("s32 g(s32, s32, f32);\ns32 h(s32);\nextern s32 e(void);\n\n"
                "void f(void) {\n    g(0xB00, 0, lbl_X[0]);\n    if (h(1) != 0) {\n        e();\n    }\n}\n")
        self.assertEqual(sweep.void_callees(body),
                         body.replace("s32 g(s32, s32, f32);", "void g(s32, s32, f32);"))

    def test_volatile_locals(self):
        body = "void f(void) {\n    s32 sp8;\n    s32 spC;\n    s32 x;\n\n    g(&spC, &sp8, x);\n}\n"
        self.assertEqual(sweep.volatile_locals(body),
                         [body.replace("    s32 sp8;", "    volatile s32 sp8;"),
                          body.replace("    s32 spC;", "    volatile s32 spC;")])

    def test_const_rodata(self):
        stores._RODATA = {"lbl_801A4C2C"}
        try:
            out = sweep.const_rodata("extern f32 lbl_801A4C2C[];\nextern f32 lbl_8040A6BC[];\n"
                                     "extern const f32 lbl_801A4C2C[];\n")
        finally:
            stores._RODATA = None
        self.assertEqual(out, "extern const f32 lbl_801A4C2C[];\nextern f32 lbl_8040A6BC[];\n"
                              "extern const f32 lbl_801A4C2C[];\n")

    def test_fold_cror(self):
        asm = ("\tfcmpu cr0, f0, f31\n\tcror un, eq, lt\n\tbns .L_1\n"
               "\tfcmpu cr0, f1, f2\n\tcror un, eq, gt\n\tbsolr\n")
        out = sweep.fold_cror(asm)
        self.assertIn("cror cr0un, cr0eq, cr0lt", out)
        self.assertIn("\tbns .L_1\n", out)
        self.assertIn("\tbsolr\n", out)

    def test_fold_cror_leaves_other_patterns(self):
        asm = "\tcror un, eq, lt\n\tmfcr r0\n\tbns .L_1\n"
        self.assertEqual(sweep.fold_cror(asm), asm.replace("un, eq, lt", "cr0un, cr0eq, cr0lt"))

    def test_type_derefs(self):
        out = sweep.type_derefs("x = *(a + 4); y = (*(s32 *)(b)); z = a * (b);")
        self.assertEqual(out, "x = *(s32 *)(a + 4); y = (*(s32 *)(b)); z = a * (b);")
        self.assertEqual(sweep.type_derefs("f((s32 *(*)[]) p);"), "f((s32 *(*)[]) p);")

    def test_drop_decl(self):
        body = "void g(s32);\nextern s32 lbl_X;\nvoid f(void) {\n    g(lbl_X);\n}\n"
        self.assertEqual(sweep.drop_decl(body, "g", "f"), "extern s32 lbl_X;\nvoid f(void) {\n    g(lbl_X);\n}\n")
        self.assertIsNone(sweep.drop_decl(body, "f", "f"))
        self.assertIsNone(sweep.drop_decl(body, "h", "f"))

    def test_stack_arrays(self):
        body = "void f(void) {\n    f32 sp8;\n\n    g(&sp8);\n    h(sp8 + spC + sp10);\n}\n"
        self.assertEqual(sweep.stack_arrays(body),
                         "void f(void) {\n    f32 sp8[3];\n\n    g(sp8);\n    h(sp8[0] + sp8[1] + sp8[2]);\n}\n")

    def test_variadic_calls(self):
        asm = "\taddi r3, r1, 0x8\n/* x */\tcrclr cr1eq\n/* y */\tbl sprintf\n\tbl g\n"
        self.assertEqual(sweep.variadic_calls(asm), {"sprintf"})

    def test_gx_matrix_array_prototypes_use_pointers(self):
        # GXTransform.h: these used to become f32 and fail on ngc_mtl drafts.
        self.assertEqual(sweep.plain_type("const f32 mtx[3][4]", True), "void *")
        self.assertEqual(sweep.plain_type("const f32 mtx[][4]", True), "void *")
        self.assertEqual(sweep.parse_proto("void", "const f32 mtx[3][4], u32 id"),
                         ("void", ["void *", "u32"]))

    def test_float_pointer_call_arguments_use_gprs(self):
        # m2c guessed GXInitLightAttn's first coefficient as a float pointer.
        # It must stay in the integer class when reordering the guessed call.
        args = ["obj", "coefficient", "a0", "a1"]
        kinds = ["void *", "f32 *", "f32", "f32"]
        self.assertEqual(sweep.place_args(args, kinds,
                         ["void *", "f32", "f32", "void *"], ""),
                         (["obj", "a0", "a1", "coefficient"], None))

    def test_float_constant_casts_follow_known_scalar_prototype(self):
        body = ("void g(void *, f32, f32);\nextern f32 lbl_C[];\n"
                "void f(void) {\n    g(obj, ((f32 *)(lbl_C[0])), ((f32)(lbl_C)));\n}\n")
        old = prototypes._PROTOS
        prototypes._PROTOS = {"g": ("void", ["void *", "f32", "f32"])}
        try:
            out = sweep.fix_prototypes(body, "f", "\tbl g\n", "")
            self.assertIn("g(obj, lbl_C[0], lbl_C[0]);", out)
            self.assertIn("g(obj, ((f32 *)(other[0])),", sweep.fix_prototypes(
                body.replace("lbl_C[0]", "other[0]"), "f", "", ""))
            prototypes._PROTOS = {"g": ("void", ["void *", "void *", "f32"])}
            self.assertIn("g(obj, ((f32 *)(lbl_C[0])),", sweep.fix_prototypes(
                body.replace("void g(void *, f32, f32);",
                             "void g(void *, void *, f32);"), "f", "", ""))
        finally:
            prototypes._PROTOS = old

    def test_plain_type(self):
        self.assertEqual(sweep.plain_type("struct nuvec_s* dest", True), "void *")
        self.assertEqual(sweep.plain_type("const u16 n", True), "u16")
        self.assertIsNone(sweep.plain_type("struct nuvec_s v", True))

    def test_fix_prototypes(self):
        body = ("s32 g(s32, s32);\ns32 sprintf(s32 *, s32);\nextern f32 lbl_K[];\n\n"
                "void f(void) {\n    g(1, 2);\n    g(3);\n    sprintf(0, 1);\n    k(lbl_K);\n}\n")
        old = prototypes._PROTOS
        prototypes._PROTOS = {"g": ("s32", ["s32"]), "k": ("void", ["f32"])}
        try:
            out = sweep.fix_prototypes(body.replace("extern f32", "void k(f32);\nextern f32"), "f",
                                       "\tcrclr cr1eq\n\tbl sprintf\n", "")
        finally:
            prototypes._PROTOS = old
        self.assertIn("s32 g(s32);\n", out)
        self.assertIn("s32 sprintf();\n", out)
        self.assertIn("    g(1);\n    g(3);\n", out)
        self.assertIn("    k(lbl_K[0]);\n", out)

    def test_fix_prototypes_places_args_by_class(self):
        # m2c lists r3..r10 then f1..; the real prototype interleaves them and passes a ninth
        # integer on the stack, which m2c leaves as `sp8 = x;` (fn_80077038 calling fn_8007B298).
        body = ("s32 g(s32 *, s32, s32, s32, s32, s32, s32, s32, f32, f32);\n\n"
                "void f(void) {\n    s32 sp8;\n\n    sp8 = lbl_A;\n"
                "    g(&b, 1, 2, 3, 4, 5, 6, 7, x, y);\n}\n")
        old = prototypes._PROTOS
        prototypes._PROTOS = {"g": ("void", ["void *", "f32", "s32", "s32", "s32", "s32", "f32",
                                        "s32", "s32", "s32", "s32"])}
        try:
            out = sweep.fix_prototypes(body, "f", "\tbl g\n", "")
        finally:
            prototypes._PROTOS = old
        self.assertIn("    g(&b, x, 1, 2, 3, 4, y, 5, 6, 7, lbl_A);\n", out)
        self.assertNotIn("sp8 = lbl_A", out)

    def test_fix_prototypes_passes_unwritten_args_through(self):
        # A thin wrapper leaves r3/r4 as its own arguments and sets only r5: m2c and the
        # arity repair fill the untouched registers with 0 (fn_80064A04 calling fn_800631DC).
        body = "s32 g(s32, s32);\n\nvoid f(void) {\n    g(0, 0);\n}\n"
        asm = ("/* 0 */\tstwu r1, -0x8(r1)\n/* 4 */\tmflr r0\n/* 8 */\tstw r0, 0xc(r1)\n"
               "/* c */\tli r5, 0x0\n/* 10 */\tbl g\n")
        out = sweep.fix_prototypes(body, "f", asm, "s32 g(void *, s8, s32);\n")
        self.assertIn("void f(void *arg0, s8 arg1) {\n    g(arg0, arg1, 0);\n", out)

    def test_fix_prototypes_spreads_compacted_args_by_register(self):
        # m2c lists only the registers it saw written: a call setting r6..r8 reads as
        # g(0, 0, arg3), and one setting r10 plus two stack words as g(0x1000) after the
        # stores (fn_80063E14, fn_8005A3F8).
        body = "s32 g(s32, s32, s32);\n\nvoid f(s32 arg3) {\n    g(0, 0, arg3);\n}\n"
        asm = "\tmr r8, r6\n\tli r7, 0x0\n\tli r6, 0x0\n\tbl g\n"
        out = sweep.fix_prototypes(body, "f", asm, "s32 g(void *, s32, void *, void *, void *, s32);\n")
        self.assertIn("void f(void *arg0, s32 arg1, void *arg2, s32 arg3) {\n"
                      "    g(arg0, arg1, arg2, 0, 0, arg3);\n", out)
        body = ("s32 h(s32);\n\nvoid f(void) {\n    s32 sp8;\n    s32 spC;\n\n"
                "    sp8 = 0xC00;\n    spC = 0x100;\n    h(0x1000);\n}\n")
        asm = ("\tli r0, 0xc00\n\tli r11, 0x100\n\tstw r0, 0x8(r1)\n\tli r10, 0x1000\n"
               "\tstw r11, 0xc(r1)\n\tbl h\n")
        out = sweep.fix_prototypes(body, "f", asm, "s32 h(" + ", ".join(["s32"] * 10) + ");\n")
        self.assertIn("    h(arg0, arg1, arg2, arg3, arg4, arg5, arg6, 0x1000, 0xC00, 0x100);\n", out)
        self.assertNotIn("sp8 = 0xC00", out)

    def test_passthrough_needs_the_first_call(self):
        self.assertIsNone(sweep.passthrough_regs("\tbl h\n\tbl g\n", "g"))
        gprs, fprs = sweep.passthrough_regs("\tli r4, 0x0\n\tfmr f1, f2\n\tstw r3, 0x8(r1)\n\tbl g\n", "g")
        self.assertEqual((gprs, fprs), ({0, 2, 3, 4, 5, 6, 7}, {1, 2, 3, 4, 5, 6, 7}))
        body = "void g(s32, f32);\n\nvoid f(s32 arg1) {\n    g(0, 0);\n}\n"
        out = sweep.fix_prototypes(body, "f", "\tli r3, 0x0\n\tbl g\n", "void g(s32, f32);\n")
        self.assertIn("void f(s32 pad0, s32 arg1, f32 farg0) {\n    g(0, farg0);\n", out)

    def test_place_args_needs_the_stack_store(self):
        self.assertIsNone(sweep.place_args(["a"] * 8, ["s32"] * 8, ["s32"] * 9, "    x = 1;\n    "))

    def test_fix_prototypes_alias_takes_unit_params(self):
        # alias_decl kept m2c's guessed parameter for a callee the unit defines as (void):
        # the call must lose the argument (fn_800ABEB0 calling fn_800B9ED4).
        body = ("#define h ((s32 (*)(f32 *))h)\nextern const f32 lbl_K[];\n\n"
                "void f(void) {\n    x = h(lbl_K);\n}\n#undef h\n")
        out = sweep.fix_prototypes(body, "f", "\tbl h\n", "u16 h(void) {\n    return 1;\n}\n")
        self.assertIn("#define h ((s32(*)(void))h)\n", out)
        self.assertIn("    x = h();\n", out)

    def test_fix_prototypes_alias_places_args_by_class(self):
        # An aliased callee keeps m2c's class-sorted parameters in the `#define`; the call's
        # arguments must still move to the unit's interleaved order (fn_80077340).
        body = ("#define g ((s32 (*)(s32 *, s32, f32))g)\n\n"
                "void f(void) {\n    g(&b, 1, x);\n}\n#undef g\n")
        out = sweep.fix_prototypes(body, "f", "\tbl g\n", "void g(void *, f32, s32) {\n}\n")
        self.assertIn("    g(&b, x, 1);\n", out)

    def test_sorted_stores(self):
        # GCC schedules float stores first; the source wrote the fields in layout order
        # (fn_80064860).
        f = "(*(%s *)((s8 *)(p) + (%s))) = %s;"
        body = "    " + "\n    ".join([f % ("f32", "0x264", "b"), f % ("s16", "0x25C", "x"),
                                       f % ("f32", "0x260", "a")]) + "\n    q = 1;\n"
        self.assertEqual(sweep.sorted_stores(body), "    " + "\n    ".join(
            [f % ("s16", "0x25C", "x"), f % ("f32", "0x260", "a"), f % ("f32", "0x264", "b")]) + "\n    q = 1;\n")
        dep = "    " + f % ("s32", "8", "1") + "\n    " + f % ("s32", "4", "(*(s32 *)((s8 *)(p) + (8)))") + "\n"
        self.assertEqual(sweep.sorted_stores(dep), dep)

    def test_loop_guard(self):
        # GCC keeps a for loop's entry test as `cmpw i, n` (fn_80064B40).
        body = ("    var_r30 = 0;\n    if ((s32) lbl_N > 0) {\nloop_2:\n        var_r30 += 1;\n"
                "        if (var_r30 >= (s32) lbl_N) {\n")
        self.assertIn("    if (var_r30 < (s32) lbl_N) {\n", sweep.loop_guard(body))
        unrelated = body.replace("var_r30 >= (s32) lbl_N", "var_r30 >= (s32) lbl_M")
        self.assertEqual(sweep.loop_guard(unrelated), unrelated)

    def test_byte_strides(self):
        body = ("s32 f(void) {\n    s32 *p;\n    p = lbl;\n"
                "    (*(u8 *)((s8 *)(p) + (0x8B))) = 0U;\n    p += 0x9C;\n}\n")
        self.assertIn("    void *p;\n", sweep.byte_strides(body))
        deref = "void f(void) {\n    s32 *p;\n    p += 0xC;\n    *p = 1;\n}\n"
        self.assertEqual(sweep.byte_strides(deref), deref.replace("p += 0xC;", "p += 3;"))
        odd = "void f(void) {\n    s32 *p;\n    p += 6;\n    *p = 1;\n}\n"
        self.assertEqual(sweep.byte_strides(odd), odd)
        indexed = "void f(void) {\n    s16 *p;\n    p += 2;\n    p[1] = 1;\n}\n"
        self.assertIn("p += 1;", sweep.byte_strides(indexed))

    def test_float_ge_bare_return(self):
        self.assertEqual(sweep.float_ge("    return (t == lbl_1[0]) || (t > lbl_1[0]);"), "    return (t >= lbl_1[0]);")
        self.assertEqual(sweep.float_ge("if (((a == f(b)) || (a < f(b))) != 0)"), "if ((a <= f(b)))")

    def test_swap_stores(self):
        body = "void f(s32 *p) {\n    *(s32 *)(p + 1) = 0;\n    p->a = 2;\n    x = p->a;\n    p->b = p->a;\n}\n"
        self.assertEqual(sweep.swap_stores(body),
                         ["void f(s32 *p) {\n    p->a = 2;\n    *(s32 *)(p + 1) = 0;\n    x = p->a;\n    p->b = p->a;\n}\n"])

    def test_swap_stores_extern_globals_and_rotations(self):
        body = ("extern s32 ga;\nextern s32 gb;\nextern s32 gc;\nvoid f(void) {\n"
                "    ga = 0;\n    gb = 1;\n    gc = 0;\n}\n")
        outs = sweep.swap_stores(body)
        self.assertIn(body.replace("    ga = 0;\n    gb = 1;\n    gc = 0;", "    gc = 0;\n    ga = 0;\n    gb = 1;"), outs)
        self.assertIn(body.replace("    ga = 0;\n    gb = 1;", "    gb = 1;\n    ga = 0;"), outs)
        local = "void f(void) {\n    s32 x;\n    x = 0;\n    y = 1;\n}\n"
        self.assertEqual(sweep.swap_stores(local), [])

    def test_index_loops_pointer_bound(self):
        body = ("void f(u32 arg0) {\n    void *var_r31;\n\n    var_r31 = lbl_A;\n    do {\n"
                "        g(var_r31);\n        var_r31 += 0xC;\n"
                "    } while (var_r31 <= (void *) (((s8 *)lbl_A) + 0x18));\n}\n")
        self.assertEqual(sweep.index_loops(body),
                         "void f(u32 arg0) {\n    s32 i_var_r31;\n    void *var_r31;\n\n    i_var_r31 = 0;\n"
                         "    do {\n        var_r31 = (void *) ((s8 *) (lbl_A) + i_var_r31 * 12);\n"
                         "        g(var_r31);\n        i_var_r31 += 1;\n    } while (i_var_r31 <= 2);\n}\n")

    def test_index_loops_counter(self):
        body = ("void f(void) {\n    void *p;\n    s32 c;\n\n    c = 0;\n    if (n > 0) {\n"
                "        p = lbl_A;\n        do {\n            g(p);\n            c += 1;\n"
                "            p += 0xC;\n        } while (c < n);\n    }\n}\n")
        out = sweep.index_loops(body)
        self.assertIn("            p = (void *) ((s8 *) (lbl_A) + c * 12);\n            g(p);\n", out)
        self.assertNotIn("p = lbl_A;", out)
        self.assertNotIn("p += 0xC", out)
        used_after = body.replace("    }\n}\n", "    }\n    h(p);\n}\n")
        self.assertEqual(sweep.index_loops(used_after), used_after)

    def test_countdown_loops(self):
        body = ("void f(s32 arg3, s32 arg4) {\n    s32 var_r28;\n    s32 var_r29;\n    s8 *p;\n\n"
                "    if (arg4 > 0) {\n        var_r28 = arg4;\n        var_r29 = 0;\n        p = lbl_A;\n"
                "        do {\n            g(*(s32 *)(var_r29 + arg3), p);\n            var_r29 += 4;\n"
                "            p += 0xC;\n            var_r28 -= 1;\n        } while (var_r28 != 0);\n    }\n}\n")
        self.assertEqual(sweep.countdown_loops(body),
                         "void f(s32 arg3, s32 arg4) {\n    s32 var_r28;\n    s32 var_r29;\n    s8 *p;\n\n"
                         "    for (var_r28 = 0; var_r28 < arg4; var_r28++) {\n        var_r29 = var_r28 * 4;\n"
                         "        p = (void *) ((s8 *) (lbl_A) + var_r28 * 12);\n"
                         "        g(*(s32 *)(var_r29 + arg3), p);\n    }\n}\n")
        used = body.replace("    }\n}\n", "    }\n    h(p);\n}\n")
        self.assertEqual(sweep.countdown_loops(used), used)

    def test_empty_frame(self):
        asm = ("/* 0 0  94 21 FF E8 */\tstwu r1, -0x18(r1)\n/* 4 4  38 21 00 18 */\taddi r1, r1, 0x18\n"
               "/* 8 8  4E 80 00 20 */\tblr\n")
        self.assertEqual(sweep.empty_frame("void f(void) {\n\n}\n", asm),
                         "void f(void) {\n    volatile s32 pad[4];\n}\n")
        self.assertEqual(sweep.empty_frame("void f(void) {\n    g = 1;\n}\n", asm), "void f(void) {\n    g = 1;\n}\n")
        self.assertEqual(sweep.empty_frame("void f(void) {\n}\n", "/* 0 0  4E 80 00 20 */\tblr\n"), "void f(void) {\n}\n")

    def test_int_callees(self):
        body = "void g(s32);\nvoid h(void);\nvoid f(void) {\n    g(1);\n    h();\n}\n"
        self.assertEqual(sweep.int_callees(body), [
            "s32 g(s32);\nvoid h(void);\nvoid f(void) {\n    g(1);\n    h();\n}\n",
            "void g(s32);\ns32 h(void);\nvoid f(void) {\n    g(1);\n    h();\n}\n"])
        self.assertEqual(sweep.int_callees("void f(void) {\n}\n"), [])

    def test_float_blocks(self):
        body = ("void g(s32, s32, u32 *, f32, f32);\nvoid f(u32 *c, f32 x) {\n"
                "    g(1, h(2, 3), c, x, x * 2.0f);\n}\n")
        self.assertEqual(sweep.float_blocks(body), [
            "void g(s32, s32, f32, f32, u32 *);\nvoid f(u32 *c, f32 x) {\n"
            "    g(1, h(2, 3), x, x * 2.0f, c);\n}\n",
            "void g(s32, f32, f32, s32, u32 *);\nvoid f(u32 *c, f32 x) {\n"
            "    g(1, x, x * 2.0f, h(2, 3), c);\n}\n",
            "void g(f32, f32, s32, s32, u32 *);\nvoid f(u32 *c, f32 x) {\n"
            "    g(x, x * 2.0f, 1, h(2, 3), c);\n}\n"])
        two = ("void g(s32, s32, f32);\nvoid h(s32, f32);\nvoid f(f32 x) {\n"
               "    g(1, 2, x);\n    h(3, x);\n}\n")
        self.assertEqual(sweep.float_blocks(two)[0],
                         "void g(s32, f32, s32);\nvoid h(f32, s32);\nvoid f(f32 x) {\n"
                         "    g(1, x, 2);\n    h(x, 3);\n}\n")
        self.assertEqual(sweep.float_blocks("void g(f32, s32);\nvoid f(void) {\n    g(1.0f, 2);\n}\n"), [])
        self.assertEqual(sweep.float_blocks("void g(s32 *, f32 *);\nvoid f(void) {\n    g(0, 0);\n}\n"), [])

    def test_frame_buffer(self):
        asm = ("/* 0 0  94 21 FE F0 */\tstwu r1, -0x110(r1)\n/* 4 4  7C 08 02 A6 */\tmflr r0\n"
               "/* 8 8  93 E1 01 0C */\tstw r31, 0x10c(r1)\n/* c c  90 01 01 14 */\tstw r0, 0x114(r1)\n")
        body = "void f(void *a) {\n    s32 sp8;\n\n    sprintf(&sp8, fmt, a);\n    g((s32 *)&sp8);\n}\n"
        self.assertEqual(sweep.frame_buffer(body, asm),
                         "void f(void *a) {\n    char sp8[0x100];\n\n    sprintf(sp8, fmt, a);\n    g(sp8);\n}\n")
        small = asm.replace("FE F0", "FF E8").replace("-0x110", "-0x18").replace("0x10c", "0x14")
        self.assertEqual(sweep.frame_buffer(body, small), body)
        self.assertEqual(sweep.frame_buffer("void f(void) {\n    s32 sp8;\n    sp8 = 1;\n}\n", asm),
                         "void f(void) {\n    s32 sp8;\n    sp8 = 1;\n}\n")

    def test_frame_gap_buffer(self):
        body = ("void f(void) {\n    s32 sp8;\n    s32 sp108;\n\n"
                "    g(&sp108, &sp8);\n    sp8 = 1;\n}\n")
        self.assertEqual(sweep.frame_gap_buffer(body, ""),
                         "void f(void) {\n    char sp8[0x100];\n    s32 sp108;\n\n"
                         "    g(&sp108, sp8);\n    *(s32 *)sp8 = 1;\n}\n")
        # an 8-byte gap is a pair of words, not a buffer
        near = body.replace("sp108", "sp10")
        self.assertEqual(sweep.frame_gap_buffer(near, ""), near)
        # nothing names a slot above the lowest address-taken local
        self.assertEqual(sweep.frame_gap_buffer("void f(void) {\n    s32 sp8;\n    g(&sp8);\n}\n", ""),
                         "void f(void) {\n    s32 sp8;\n    g(&sp8);\n}\n")

    def test_base_pointer(self):
        body = ("void f(void) {\n    if (x) {\n"
                "        (*(s8 *)((s8 *)(MenuHeader) + (0x174))) = -1;\n"
                "        (*(f32 *)((s8 *)(MenuHeader) + (0x138))) = 0.0f;\n    }\n"
                "    (*(s8 *)((s8 *)(Other) + (0x4))) = 1;\n}\n")
        out = sweep.base_pointer(body)
        self.assertIn("        {\n            s8 *MenuHeader_p = (s8 *)MenuHeader;\n"
                      "            (*(s8 *)(MenuHeader_p + (0x174))) = -1;\n", out)
        self.assertIn("    (*(s8 *)((s8 *)(Other) + (0x4))) = 1;\n", out)  # a single access stays

    def test_float_positions(self):
        body = ("s32 g(u8, s32, s32, f32, f32);\n\nvoid f(void) {\n"
                "    g(a, b, -1, x, y);\n}\n")
        outs = sweep.float_positions(body)
        self.assertEqual(len(outs), 9)  # C(5,2) placements minus the trailing one
        self.assertIn("s32 g(u8, f32, s32, f32, s32);\n\nvoid f(void) {\n    g(a, x, b, y, -1);\n}\n", outs)
        self.assertEqual(sweep.float_positions(body.replace("f32, f32", "s32, s32")), [])
        self.assertEqual(len(sweep.float_positions(body, limit=3)), 3)

    def test_switch_pivots(self):
        body = ("void f(void) {\n    switch (x) {\n    case 0:\n        a();\n        break;\n"
                "    case 1:\n        b();\n        break;\n    case 2:\n        break;\n    }\n}\n")
        outs = sweep.switch_pivots(body)
        self.assertEqual(len(outs), 2)
        self.assertIn("    case 3:\n        break;\n    }\n}\n", outs[0])
        self.assertIn("    case -1:\n        break;\n    }\n}\n", outs[1])
        self.assertEqual(sweep.switch_pivots(body.replace("    case 2:\n        break;\n", "")), [])

    def test_positive_guards(self):
        body = ("s32 f(void) {\n    if (((s32) x != 0x1C) || (y == 0) || !(a > b) || !((c) < (d - e))) {\n"
                "        return 0;\n    }\n    return 1;\n}\n")
        self.assertEqual(sweep.positive_guards(body),
                         "s32 f(void) {\n    if ((s32) x == 0x1C && y != 0 && a > b && (c) < (d - e)) {\n"
                         "        return 1;\n    }\n    return 0;\n}\n")
        # A lone conjunction, or a float comparison without `!`, is not flipped unsafely.
        same = body.replace("((s32) x != 0x1C) || (y == 0) || !(a > b) || !((c) < (d - e))", "(a && b)")
        self.assertEqual(sweep.positive_guards(same), same)
        self.assertEqual(sweep.negate("a < b"), "!(a < b)")
        self.assertEqual(sweep.negate("!(a) && b"), "!(!(a) && b)")


class WideReturnTests(unittest.TestCase):
    def test_wide_return(self):
        body = "extern void *g;\n\nu8 f(void) {\n    if (g != NULL) {\n        return *(u8 *)g;\n    }\n    return -1U;\n}\n"
        out = sweep.wide_return(body)
        self.assertIn("s32 f(void) {", out)
        self.assertIn("return -1;", out)
        self.assertEqual(sweep.wide_return(body.replace("-1U", "0")), body.replace("-1U", "0"))


class RepairDraftTest(unittest.TestCase):
    ASM = ("/* 0 0  94 21 FF B8 */\tstwu r1, -0x48(r1)\n/* 4 4  7C 08 02 A6 */\tmflr r0\n"
           "/* 8 8  93 E1 00 40 */\tstw r31, 0x40(r1)\n")
    BODY = "void f(void) {\n    f32 sp8;\n\n    g(&sp8);\n    sp8 = 1.0f;\n}\n"

    def repair(self, compiles):
        from unittest import mock
        scored = []

        def fake_score(name, source, body, apply=False):
            scored.append(body)
            if compiles(body):
                return {"verdict": "MISMATCH", "exact": int(compiles(body)), "target": 9}
            return {"verdict": "COMPILE-ERROR", "error": "u.c:3: incompatible types"}

        stages = {"frame": (sweep.frame_buffer,), "scored": ()}
        with mock.patch.object(sweep, "score", side_effect=fake_score), \
                mock.patch.object(sweep.sweep_repairs, "stage", side_effect=stages.__getitem__), \
                mock.patch.object(sweep, "fix_prototypes",
                                  side_effect=lambda b, *a: b if a[-1] is True else "void g(f32 *);\n" + b), \
                mock.patch.object(sweep, "pad_signature", side_effect=lambda b, n: b), \
                mock.patch.object(sweep, "adopt_own_prototype", side_effect=lambda b, *a: b), \
                mock.patch.object(sweep.mac_protos, "pad_params", side_effect=lambda b, n: b):
            return sweep.repair_draft("f", "u.c", self.BODY, self.ASM, ""), scored

    def test_failing_repair_does_not_hide_a_later_fix(self):
        # frame_buffer turns `f32 sp8` into `char sp8[0x38]` on a draft that fails anyway; the
        # prototype fix alone would compile the original, but not with `*(s32 *)sp8 = 1.0f`.
        (res, body), _ = self.repair(lambda b: "void g(" in b and "char sp8" not in b)
        self.assertEqual(res["verdict"], "MISMATCH")
        self.assertTrue(res["prototypes"])
        self.assertNotIn("frame_buffer", res)
        self.assertEqual(body, "void g(f32 *);\n" + self.BODY)

    def test_accumulated_repairs_still_win(self):
        # Both repairs are needed: the accumulating path still wins after retry.
        (res, body), scored = self.repair(lambda b: "void g(" in b and "char sp8" in b)
        self.assertEqual(res["verdict"], "MISMATCH")
        self.assertTrue(res["frame_buffer"] and res["prototypes"])
        self.assertIn("char sp8[0x38];", body)
        self.assertEqual(len(scored), 4)

    def test_compiling_accumulation_does_not_hide_better_checkpoint(self):
        (res, body), _ = self.repair(
            lambda b: (3 if "char sp8" in b else 7) if "void g(" in b else 0)
        self.assertEqual(res["exact"], 7)
        self.assertNotIn("frame_buffer", res)
        self.assertEqual(body, "void g(f32 *);\n" + self.BODY)

    def test_final_repairs_start_from_completed_pipeline(self):
        from unittest import mock
        def first(body, *args):
            return [body, body + "first"]
        def second(body, *args):
            return [body + "first", body + "second"]
        scores = {"basefirst": 6, "basesecond": 8}
        with mock.patch.object(sweep.sweep_repairs, "stage", return_value=(first, second)), \
                mock.patch.object(sweep, "score_draft", side_effect=lambda n, s, b:
                                  ({"verdict": "MISMATCH", "exact": scores[b], "target": 10}, b)) as score, \
                mock.patch.object(sweep, "try_variants", side_effect=lambda n, s, r, b: (r, b)):
            result, body = sweep.final_repairs("f", "u.c",
                {"verdict": "MISMATCH", "exact": 7, "target": 10}, "base", "", "")
        self.assertEqual(result["exact"], 8)
        self.assertEqual(body, "basesecond")
        self.assertTrue(result["second"])
        self.assertEqual(score.call_args_list, [mock.call("f", "u.c", alt) for alt in scores])

    def test_strip_tmp(self):
        res = sweep.strip_tmp({"verdict": "COMPILE-ERROR",
                               "error": "Z:/tmp/score_fn_w1otsbmy/levels.c:5363: parse error before `*'"})
        self.assertEqual(res["error"], "levels.c:5363: parse error before `*'")


class SweepCacheTest(unittest.TestCase):
    def test_score_reuses_disk_cache_across_runs(self):
        import tempfile
        from pathlib import Path
        from unittest import mock
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "src").mkdir()
            (root / "src" / "u.c").write_text("void f(void) {}\n")
            obj = root / "build/GL5E4F/obj/u.o"
            obj.parent.mkdir(parents=True)
            obj.write_bytes(b"elf1")
            (root / "f").mkdir()
            (root / "f" / "asm.s").write_text("blr\n")
            ctx = root / "u.i"
            ctx.write_text("typedef int s32;\n")
            calls = []

            def fake(name, source, body, apply=False):
                calls.append(body)
                return {"verdict": "MISMATCH", "exact": 1, "target": 2}

            with mock.patch.object(sweep, "ROOT", root), mock.patch.object(sweep, "OUT", root), \
                    mock.patch.object(sweep, "CACHE_ROOT", root / "cache"), \
                    mock.patch.object(sweep, "NARROW_CACHE", True), \
                    mock.patch.object(sweep, "score_preprocessed", side_effect=lambda source: ctx.read_text()), \
                    mock.patch.object(sweep, "_score", side_effect=fake), \
                    mock.patch.dict(sweep._SCORES, clear=True), \
                    mock.patch.dict(sweep._PREFIX_CACHE, clear=True):
                first = sweep.score("f", "src/u.c", "body")
                sweep._SCORES.clear()  # a later run, or another checkout
                self.assertEqual(sweep.score("f", "src/u.c", "body"), first)
                self.assertEqual(calls, ["body"])
                ctx.write_text("typedef long s32;\n")  # a header change invalidates the verdict
                sweep._SCORES.clear()
                sweep.score("f", "src/u.c", "body")
                self.assertEqual(calls, ["body", "body"])
                obj.write_bytes(b"elf2")  # so does a re-split target object (data, relocations)
                sweep._SCORES.clear()
                sweep.score("f", "src/u.c", "body")
                self.assertEqual(len(calls), 3)

    def test_score_tools_cover_score_fn_imports(self):
        """Every tools/ module score_fn.py imports is a cache-key input."""
        import ast
        from pathlib import Path
        tools = Path(sweep.__file__).resolve().parent
        seen, todo = set(), ["score_fn.py"]
        while todo:
            name = todo.pop()
            if name in seen:
                continue
            seen.add(name)
            for node in ast.walk(ast.parse((tools / name).read_text())):
                if isinstance(node, ast.Import):
                    mods = [a.name for a in node.names]
                elif isinstance(node, ast.ImportFrom):
                    mods = [node.module] if node.module else [a.name for a in node.names]
                    if not node.module or node.level:
                        mods += [a.name for a in node.names]
                else:
                    continue
                todo += [f"{m.split('.')[-1]}.py" for m in mods
                         if m and (tools / f"{m.split('.')[-1]}.py").is_file()]
        self.assertEqual(seen, set(sweep.SCORE_TOOLS))

    def test_m2c_output_cached_by_asm_and_context_text(self):
        import subprocess
        import tempfile
        from pathlib import Path
        from unittest import mock
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            asm, ctx = root / "a.s", root / "c.i"
            asm.write_text("blr\n")
            ctx.write_text("int x;\n")
            done = subprocess.CompletedProcess([], 0, "void f(void) {}\n", "")
            with mock.patch.object(sweep, "CACHE_ROOT", root / "cache"), \
                    mock.patch.object(sweep, "m2c_version", return_value="v1"), \
                    mock.patch.object(sweep.subprocess, "run", return_value=done) as run:
                cmd = ["py", "m2c.py", "-t", "ppc", "--context", str(ctx)]
                self.assertEqual(sweep.m2c_output(cmd, asm, ctx), done.stdout)
                moved = root / "moved.i"  # same text at another checkout's path
                moved.write_text(ctx.read_text())
                self.assertEqual(sweep.m2c_output(cmd[:-1] + [str(moved)], asm, moved), done.stdout)
                self.assertEqual(run.call_count, 1)
                asm.write_text("nop\nblr\n")
                sweep.m2c_output(cmd, asm, ctx)
                self.assertEqual(run.call_count, 2)

    def test_m2c_cache_ignores_function_bodies(self):
        import subprocess
        import tempfile
        from pathlib import Path
        from unittest import mock
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            asm = root / "a.s"
            asm.write_text("blr\n")
            same = root / "same.i"
            other = root / "body.i"
            decl = root / "decl.i"
            same.write_text("typedef int s32;\nvoid other(void) { int a = 1; }\nvoid target(void) { a = 2; }\n")
            other.write_text("typedef int s32;\nvoid other(void) { int a = 9; }\nvoid target(void) { a = 3; }\n")
            decl.write_text("typedef long s32;\nvoid other(void) { int a = 1; }\nvoid target(void) { a = 2; }\n")
            done = subprocess.CompletedProcess([], 0, "void f(void) {}\n", "")
            with mock.patch.object(sweep, "CACHE_ROOT", root / "cache"), \
                    mock.patch.object(sweep, "NARROW_CACHE", True), \
                    mock.patch.object(sweep, "m2c_version", return_value="v1"), \
                    mock.patch.object(sweep.subprocess, "run", return_value=done) as run:
                cmd = ["py", "m2c.py", "-t", "ppc", "--context", str(same)]
                sweep.m2c_output(cmd, asm, same)
                sweep.m2c_output(cmd[:-1] + [str(other)], asm, other)
                self.assertEqual(run.call_count, 1)
                sweep.m2c_output(cmd[:-1] + [str(decl)], asm, decl)
                self.assertEqual(run.call_count, 2)
            # The default key still covers the function body: a neighbour that does not
            # compile changes every score_fn verdict, and m2c may fail to parse it.
            with mock.patch.object(sweep, "CACHE_ROOT", root / "wide"), \
                    mock.patch.object(sweep, "NARROW_CACHE", False), \
                    mock.patch.object(sweep, "m2c_version", return_value="v1"), \
                    mock.patch.object(sweep.subprocess, "run", return_value=done) as run:
                cmd = ["py", "m2c.py", "-t", "ppc", "--context", str(same)]
                sweep.m2c_output(cmd, asm, same)
                sweep.m2c_output(cmd[:-1] + [str(other)], asm, other)
                self.assertEqual(run.call_count, 2)

    def test_visible_context_changes_only_for_what_the_body_can_see(self):
        unit = (
            "#if 0\n"
            "typedef int hidden_if;\n"
            "#endif\n"
            "#define FLAG 1\n"
            "typedef int s32;\n"
            "static inline int twice(int x) { return x + 1; }\n"
            "void neighbour(void) {\n"
            "    int a = 1;\n"
            "#define INSIDE 3\n"
            "}\n"
            "void defined_later(int x);\n"
            "void target(void) {\n"
            "    int b = 1;\n"
            "}\n"
            "#define LATER 2\n"
            "static int invisible = 4;\n"
            "extern s32 referenced;\n"
            "struct Later { int x; };\n"
            "extern struct Later *later_ptr;\n"
            "static inline int after(int x) { return x + 1; }\n"
            "void defined_later(int x) { x = 1; }\n"
        )
        body = "s32 v = FLAG + INSIDE + referenced;\n"
        first = sweep.visible_context(unit, "target", body)

        def changed(text: str) -> str:
            return sweep.visible_context(text, "target", body)

        self.assertNotEqual(first, changed(unit.replace("typedef int s32;", "typedef long s32;")))
        self.assertNotEqual(first, changed(unit.replace("#define FLAG 1", "#define FLAG 2")))
        self.assertNotEqual(first, changed(unit.replace("#define INSIDE 3", "#define INSIDE 4")))
        self.assertNotEqual(first, changed(unit.replace("return x + 1; }\nvoid neighbour",
                                                        "return x + 9; }\nvoid neighbour")))
        self.assertNotEqual(first, changed(unit.replace("extern s32 referenced;", "extern long referenced;")))
        self.assertEqual(first, changed(unit.replace("typedef int hidden_if;", "typedef long hidden_if;")))
        self.assertEqual(first, changed(unit.replace("#define LATER 2", "#define LATER 9")))
        self.assertEqual(first, changed(unit.replace("static int invisible = 4;", "static int invisible = 5;")))
        self.assertEqual(first, changed(unit.replace("int a = 1;", "int a = 9;")))
        self.assertEqual(first, changed(unit.replace("int b = 1;", "int b = 9;")))
        self.assertEqual(first, changed(unit.replace("struct Later { int x; };", "struct Later { int y; };")))
        self.assertEqual(first, changed(unit.replace("return x + 1; }\nvoid defined_later",
                                                     "return x + 9; }\nvoid defined_later")))
        self.assertEqual(first, changed(unit.replace("x = 1;", "x = 9;")))
        # The candidate names the later inline, so that body is visible.
        calling = sweep.visible_context(unit, "target", body + "after(1);\n")
        self.assertNotEqual(calling, sweep.visible_context(
            unit.replace("static inline int after(int x) { return x + 1; }",
                         "static inline int after(int x) { return x + 9; }"),
            "target", body + "after(1);\n"))
        # A callee already declared is represented by that declaration, not its later body.
        self.assertIn("void defined_later(int x);", first)
        self.assertNotIn("x = 1", first)
        braced = 'void neighbour(void) { char *s = "brace } here"; int a = 1; }\nvoid target(void) { int b = 1; }\n'
        seen = sweep.visible_context(braced, "target", "b = 2;")
        self.assertNotIn("brace", seen)
        self.assertIn("void neighbour(void) {", seen)

    def test_score_key_tracks_the_candidate_body_not_a_neighbour(self):
        import tempfile
        from pathlib import Path
        from unittest import mock
        unit = "typedef int s32;\nvoid neighbour(void) { int a = 1; }\nvoid target(void) { int b = 1; }\n"
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "src").mkdir()
            (root / "src" / "u.c").write_text(unit)
            obj = root / "build/GL5E4F/obj/u.o"
            obj.parent.mkdir(parents=True)
            obj.write_bytes(b"elf")
            (root / "target").mkdir()
            (root / "target" / "asm.s").write_text("blr\n")
            with mock.patch.object(sweep, "ROOT", root), mock.patch.object(sweep, "OUT", root), \
                    mock.patch.object(sweep, "score_preprocessed", side_effect=lambda source: (root / source).read_text()), \
                    mock.patch.dict(sweep._PREFIX_CACHE, clear=True):
                with mock.patch.object(sweep, "NARROW_CACHE", True):
                    first = sweep.score_key("target", "src/u.c", "body")
                    (root / "src" / "u.c").write_text(unit.replace("int a = 1;", "int a = 2;"))
                    sweep._PREFIX_CACHE.clear()
                    self.assertEqual(sweep.score_key("target", "src/u.c", "body"), first)
                    self.assertNotEqual(sweep.score_key("target", "src/u.c", "body + 1"), first)
                with mock.patch.object(sweep, "NARROW_CACHE", False), \
                        mock.patch.object(sweep, "unit_context", return_value=root / "src" / "u.c"):
                    wide = sweep.score_key("target", "src/u.c", "body")
                    (root / "src" / "u.c").write_text(unit)
                    self.assertNotEqual(sweep.score_key("target", "src/u.c", "body"), wide)

    def test_preprocessed_key_ignores_a_neighbour_and_sees_a_header(self):
        import tempfile
        from pathlib import Path
        from unittest import mock
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "include").mkdir()
            (root / "src").mkdir()
            header = root / "include" / "vis.h"
            src = root / "src" / "u.c"
            header.write_text("#define FLAG 1\ntypedef int shown;\n")
            unit = ('#include "vis.h"\n'
                    "void neighbour(void) { int a = 1; }\n"
                    "void target(void) { shown b = FLAG; }\n"
                    "static int invisible = 4;\n")
            src.write_text(unit)
            obj = root / "build/GL5E4F/obj/u.o"
            obj.parent.mkdir(parents=True)
            obj.write_bytes(b"elf")
            (root / "target").mkdir()
            (root / "target" / "asm.s").write_text("blr\n")
            body = "shown x = FLAG;\n"

            def key(candidate=body):
                sweep._PREPROCESSED.clear()
                sweep._PREFIX_CACHE.clear()
                return sweep.score_key("target", "src/u.c", candidate)

            with mock.patch.object(sweep, "ROOT", root), mock.patch.object(sweep, "OUT", root), \
                    mock.patch.object(sweep, "NARROW_CACHE", True):
                first = key()
                self.assertIsNotNone(first)
                src.write_text(unit.replace("int a = 1;", "int a = 2;"))
                self.assertEqual(key(), first)
                src.write_text(unit.replace("void target(void) { shown b = FLAG; }",
                                            "void target(void) { shown b = 0; }"))
                self.assertEqual(key(), first)
                src.write_text(unit.replace("static int invisible = 4;", "static int invisible = 5;"))
                self.assertEqual(key(), first)
                header.write_text("#define FLAG 2\ntypedef int shown;\n")
                self.assertNotEqual(key(), first)
                header.write_text("#define FLAG 1\ntypedef long shown;\n")
                self.assertNotEqual(key(), first)
                self.assertNotEqual(key("shown x = FLAG + 1;\n"), first)

    def test_mwcc_key_keeps_the_whole_unit(self):
        import tempfile
        from pathlib import Path
        from unittest import mock
        unit = "void neighbour(void) { int a = 1; }\nvoid target(void) { int b = 1; }\n"
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "src").mkdir()
            (root / "src" / "u.c").write_text(unit)
            obj = root / "build/GL5E4F/obj/u.o"
            obj.parent.mkdir(parents=True)
            obj.write_bytes(b"elf")
            (root / "target").mkdir()
            (root / "target" / "asm.s").write_text("blr\n")
            ctx = root / "u.i"
            ctx.write_text(unit)
            with mock.patch.object(sweep, "ROOT", root), mock.patch.object(sweep, "OUT", root), \
                    mock.patch.object(sweep, "NARROW_CACHE", True), \
                    mock.patch.object(sweep, "inlines_across_unit", return_value=True), \
                    mock.patch.object(sweep, "unit_context", return_value=ctx):
                first = sweep.score_key("target", "src/u.c", "body")
                (root / "src" / "u.c").write_text(unit.replace("int a = 1;", "int a = 2;"))
                self.assertNotEqual(sweep.score_key("target", "src/u.c", "body"), first)


if __name__ == "__main__":
    unittest.main()


class SweepMetaTest(unittest.TestCase):
    def test_full_sweep_records_scope_and_unit_sweeps_refresh(self):
        import argparse
        import json
        import tempfile
        from pathlib import Path
        from unittest import mock

        def args(**kw):
            return argparse.Namespace(**{"unit": None, "all": False, "retry": None, "include_defined": False,
                                         "max_size": "0x100000", **kw})
        with tempfile.TemporaryDirectory() as tmp:
            out = Path(tmp)
            meta = out / "meta.json"
            with mock.patch.object(sweep, "OUT", out):
                sweep.write_meta(args(unit="u1", all=True), {})
                self.assertFalse(meta.exists())  # nothing to refresh yet
                sweep.write_meta(args(), {"MATCH": 1})
                self.assertEqual(json.loads(meta.read_text())["scope"], "plan")
                sweep.write_meta(args(all=True), {"MATCH": 1})
                self.assertEqual(json.loads(meta.read_text())["scope"], "all")
                sweep.write_meta(args(unit="u1"), {})  # plan-scoped: no record
                sweep.write_meta(args(unit="u1", all=True, retry=["f"]), {})
                self.assertNotIn("units", json.loads(meta.read_text()))
                sweep.write_meta(args(unit="u1", all=True), {})
                data = json.loads(meta.read_text())
                self.assertEqual(set(data["units"]), {"u1"})
                self.assertEqual(data["scope"], "all")


class SizedDerefsTest(unittest.TestCase):
    """tools/patches/m2c-sized-derefs.patch: `lbzx` through an int-typed sum keeps its width."""

    ASM = """.fn f, global
\tcmpwi r3, 0xff
\tbeq .L_0
\tlwz r11, tbl@sda21(r0)
\tadd r9, r3, r3
\tlbzx r3, r9, r11
\tblr
.L_0:
\tli r3, 0xff
\tblr
.endfn f
"""

    def run_m2c(self, sized: bool) -> str:
        import os
        import subprocess
        import sys
        import tempfile
        from pathlib import Path
        from tools import draft_fn
        m2c = draft_fn.m2c_dir() / "m2c.py"
        if not m2c.is_file():
            self.skipTest("m2c not fetched")
        with tempfile.TemporaryDirectory() as tmp:
            asm, ctx = Path(tmp) / "f.s", Path(tmp) / "ctx.c"
            asm.write_text(self.ASM)
            ctx.write_text("extern int tbl;\n")
            env = {**os.environ, "M2C_SIZED_DEREFS": "1"} if sized else {
                k: v for k, v in os.environ.items() if k != "M2C_SIZED_DEREFS"}
            return subprocess.run([sys.executable, str(m2c), "-t", draft_fn.TARGET, "--valid-syntax",
                                   "--no-cache", "--context", str(ctx), str(asm)],
                                  capture_output=True, text=True, env=env, check=True).stdout

    def test_sized_deref_casts_to_the_load_width(self):
        self.assertIn("*(u8 *)((", self.run_m2c(True))
        self.assertNotIn("*(u8 *)", self.run_m2c(False))


class M2CWorkerTest(unittest.TestCase):
    def _make_fake_m2c(self, root):
        pkg = root / "m2c"
        pkg.mkdir()
        (pkg / "__init__.py").write_text("")
        (pkg / "types.py").write_text("DEBUG_REPR_IDS = {}\n")
        (pkg / "c_types.py").write_text(
            "def _build_typemap(*args, **kwargs): return {}\n"
        )
        (pkg / "main.py").write_text(
            "import os, time\n"
            "from pathlib import Path\n"
            "from . import types\n"
            "class Arch: pass\n"
            "def build_typemap(paths, arch, use_cache=True):\n"
            "    return {'text': paths[0].read_text() if paths else '', 'mutated': False}\n"
            "def parse_flags(argv):\n"
            "    return list(argv)\n"
            "def run(argv):\n"
            "    mode = argv[-1]\n"
            "    if mode == 'crash':\n"
            "        os._exit(1)\n"
            "    if mode == 'hang':\n"
            "        time.sleep(30)\n"
            "    if mode == 'fail':\n"
            "        return 1\n"
            "    ctx = [Path(argv[argv.index('--context') + 1])] if '--context' in argv else []\n"
            "    tm = build_typemap(ctx, Arch(), True)\n"
            "    was_mutated = tm['mutated']\n"
            "    tm['mutated'] = True\n"
            "    types.DEBUG_REPR_IDS[object()] = len(types.DEBUG_REPR_IDS)\n"
            "    sized = os.environ.get('M2C_SIZED_DEREFS', '')\n"
            "    print(f'pid={os.getpid()} sized={sized} mut={was_mutated} dbg={len(types.DEBUG_REPR_IDS)} ctx={tm[\"text\"].strip()}')\n"
            "    return 0\n"
        )
        script = root / "m2c.py"
        script.write_text("#!/usr/bin/env python3\n")
        return script

    def tearDown(self):
        sweep._close_m2c_workers()

    def test_reuses_worker_without_leaking_state_and_reloads_changed_context(self):
        import os
        import sys
        import tempfile
        from pathlib import Path
        from unittest import mock

        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            script = self._make_fake_m2c(root)
            ctx = root / "ctx.i"
            ctx.write_text("int a;\n")
            cmd = [sys.executable, str(script), "--context", str(ctx), "ok"]
            with mock.patch.dict(os.environ, {"M2C_SIZED_DEREFS": "1"}):
                first = sweep.run_m2c(cmd, ctx, sized=False).strip()
                second = sweep.run_m2c(cmd, ctx, sized=True).strip()
                third = sweep.run_m2c(cmd, ctx, sized=False).strip()
                ctx.write_text("long b;\n")
                fourth = sweep.run_m2c(cmd, ctx, sized=False).strip()
            pids = {line.split()[0] for line in (first, second, third, fourth)}
            self.assertEqual(len(pids), 1)
            self.assertIn("sized= mut=False dbg=1 ctx=int a;", first)
            self.assertIn("sized=1 mut=False dbg=1 ctx=int a;", second)
            self.assertIn("sized= mut=False dbg=1 ctx=int a;", third)
            self.assertIn("sized= mut=False dbg=1 ctx=long b;", fourth)

    def test_crash_and_hang_fail_only_that_draft_and_respawn_worker(self):
        import sys
        import tempfile
        import time
        from pathlib import Path
        from unittest import mock

        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            script = self._make_fake_m2c(root)
            good = [sys.executable, str(script), "ok"]
            before = sweep.run_m2c(good, None, sized=False).strip()
            self.assertTrue(before.startswith("pid="))
            self.assertEqual(sweep.run_m2c([sys.executable, str(script), "crash"], None, sized=False), "")
            after_crash = sweep.run_m2c(good, None, sized=False).strip()
            self.assertTrue(after_crash.startswith("pid="))
            self.assertNotEqual(before.split()[0], after_crash.split()[0])
            t0 = time.monotonic()
            with mock.patch.object(sweep, "M2C_TIMEOUT", 0.25):
                self.assertEqual(sweep.run_m2c([sys.executable, str(script), "hang"], None, sized=False), "")
            self.assertLess(time.monotonic() - t0, 3.0)
            after_hang = sweep.run_m2c(good, None, sized=False).strip()
            self.assertTrue(after_hang.startswith("pid="))
            self.assertNotEqual(after_crash.split()[0], after_hang.split()[0])

    def test_best_draft_stops_drafting_after_strict_match(self):
        import tempfile
        from pathlib import Path
        from unittest import mock

        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            ctx = root / "ctx.i"
            ctx.write_text("int x;\n")
            prepared = (root / "asm_m2c.s", "glabel f\nblr\n")
            with mock.patch.object(sweep, "prepare_draft", return_value=prepared), \
                    mock.patch.object(sweep, "unit_context", return_value=ctx), \
                    mock.patch.object(sweep, "draft", return_value=("ok", "void f(void) {}\n")) as draft, \
                    mock.patch.object(sweep, "repair_draft",
                                      return_value=({"verdict": "MATCH", "exact": 1, "target": 1}, "void f(void) {}\n")), \
                    mock.patch.object(sweep, "try_variants", side_effect=lambda n, s, r, b: (r, b)), \
                    mock.patch.object(sweep, "final_repairs", side_effect=lambda n, s, r, b, a, u: (r, b)):
                res, body = sweep.best_draft({"name": "f", "source": "src/u.c"})
            self.assertEqual(res["verdict"], "MATCH")
            self.assertEqual(body, "void f(void) {}\n")
            draft.assert_called_once_with("f", None, sized=False, prepared=prepared)
