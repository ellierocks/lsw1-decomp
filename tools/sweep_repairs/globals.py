"""Global repairs: a global the draft caches in a local where retail reloads it."""

from __future__ import annotations

import re

from . import repair

# m2c reads a global once into a temp (`temp_r9 = lbl_80408DF0;`) and reuses the temp, so
# GCC keeps it in a callee-saved register across calls; retail reloads the global after
# each call (`lwz r9, lbl@sda21(r0)` again): the source named the global at every use.
LOCAL_DECL = re.compile(r"^[ \t]+(?P<type>[\w ]+?\s*\**)\s*(?P<v>\b(?:temp|var)_\w+);[ \t]*$", re.M)
ANY_DECL = re.compile(r"^[ \t]+(?:(?:const|unsigned|signed|struct|volatile|static) )*\w+[ \t*]+(\w+)(?:\[[^\]\n]*\])?;[ \t]*$", re.M)
PARAMS = re.compile(r"^[^\s#][^;{}\n]*?\b\w+\s*\((?P<params>[^;{}\n]*)\)\s*\{", re.M)
CALL = re.compile(r"\b\w+\s*\(")
KEYWORDS = {"if", "while", "for", "switch", "return", "sizeof", "do"}


# What LOCAL_DECL needs up to its `;`, checked in linear time: the word before the `;` is
# the temp, and everything before it is indentation then [\w\s*] (type, spaces, stars).
DECL_NAME = re.compile(r"(?<!\w)(?:temp|var)_\w+\Z")
DECL_HEAD = re.compile(r"[ \t][\w\s*]+")


def _decls(body: str):
    """LOCAL_DECL.finditer(BODY) without its cost: the pattern's overlapping whitespace runs
    make every failed attempt on a deeply indented line very slow, so it runs only at line
    starts that pass the necessary DECL_NAME/DECL_HEAD check. A match holds no `;` before
    the one ending it, so that `;` is the first after the line start."""
    start = 0
    while start < len(body):
        semi = body.find(";", start)
        if semi < 0:
            return
        seg = body[start:semi]
        name = DECL_NAME.search(seg)
        if name and DECL_HEAD.fullmatch(seg, 0, name.start()):
            m = LOCAL_DECL.match(body, start)
            if m:
                yield m
                start = m.end()  # mid-line: resume at the next line start
        nl = body.find("\n", start)
        if nl < 0:
            return
        start = nl + 1


def _locals(body: str) -> set[str]:
    names = {m.group(1) for m in ANY_DECL.finditer(body)}
    for m in PARAMS.finditer(body):
        names |= set(re.findall(r"(\w+)\s*(?:\[[^\]]*\])?\s*(?:,|$)", m["params"]))
    return names


TEMP = r"(?:temp|var)_\w+"
# One scan each for every temp's assignments from a bare global and its writes, instead of
# two whole-body scans per declared temp (quadratic on large drafts).
SET = re.compile(rf"^[ \t]+(?P<v>{TEMP}) = (?P<rhs>(?:\([\w ]+\**\) ?)?(?P<g>[A-Za-z_]\w*));[ \t]*\n", re.M)
WRITE = re.compile(rf"(?<![\w.>])&(?P<a>{TEMP})\b|\b(?P<b>{TEMP})\s*(?:[-+*/%&|^]|<<|>>)?=(?!=)|"
                   rf"\+\+(?P<c>{TEMP})\b|--(?P<d>{TEMP})\b|\b(?P<e>{TEMP})\s*(?:\+\+|--)")


def _cached(body: str) -> list[tuple[re.Match, str, re.Match]]:
    """(declaration, value, assignment) for each temp assigned exactly once from a bare
    global, optionally cast, and never written or address-taken otherwise."""
    local = _locals(body)
    sets: dict[str, list[re.Match]] = {}
    for m in SET.finditer(body):
        sets.setdefault(m["v"], []).append(m)
    writes: dict[str, int] = {}
    for m in WRITE.finditer(body):
        v = m["a"] or m["b"] or m["c"] or m["d"] or m["e"]
        writes[v] = writes.get(v, 0) + 1
    out = []
    for decl in _decls(body):
        found = sets.get(decl["v"], [])
        if len(found) != 1 or writes.get(decl["v"], 0) != 1 or found[0]["g"] in local or found[0]["g"] in KEYWORDS:
            continue
        g = found[0]["g"]
        if re.search(rf"\b{re.escape(g)}\s*\(", body):  # a function, not data
            continue
        out.append((decl, f"(({decl['type'].strip()}) {found[0]['rhs']})", found[0]))
    return out


def _inline(body: str, after_call: bool) -> str:
    for decl, value, assign in sorted(_cached(body), key=lambda c: -c[0].start()):
        v = decl["v"]
        if body.count(assign[0]) != 1:
            continue
        head, tail = body.split(assign[0], 1)
        if after_call:  # keep the temp up to the first call after the assignment
            call = next((m for m in CALL.finditer(tail) if m[0].rstrip("( ") not in KEYWORDS), None)
            if call is None:
                continue
            cut = tail.find("\n", call.end())
            cut = len(tail) if cut < 0 else cut + 1
            later = re.sub(rf"\b{re.escape(v)}\b", lambda _: value, tail[cut:])
            if later == tail[cut:]:
                continue
            body = head + assign[0] + tail[:cut] + later
            continue
        tail = re.sub(rf"\b{re.escape(v)}\b", lambda _: value, tail)
        head = re.sub(rf"\b{re.escape(v)}\b", lambda _: value, head.replace(decl[0] + "\n", "", 1))
        body = head + tail
    return body


@repair("final", 10)
def inline_globals(body: str, name="", asm="", unit="") -> str:
    """BODY with each local that m2c assigned once from a bare global (`temp_r9 = lbl_X;`,
    optionally cast) replaced at every use by the global read through the local's type,
    and the local's declaration and assignment dropped (fn_800D4DAC)."""
    return _inline(body, False)


@repair("final", 20)
def inline_globals_after_calls(body: str, name="", asm="", unit="") -> str:
    """inline_globals for the uses after the first call that follows the assignment only:
    retail keeps the cached value until a call clobbers its volatile register."""
    return _inline(body, True)


@repair("final", 25)
def global_addresses(body: str, name: str, asm: str, unit: str) -> str:
    """Reconcile m2c's dropped externs with the unit's declarations at the same address.

    score_fn drops externs already present in the unit. A single vector or
    matrix then needs an explicit & under the draft's byte-offset accesses;
    a scalar store to a small-data array writes its first element; and a
    pointer or function pointer typed as a 32-bit word in the unit keeps
    m2c's load width or call signature at each dereference or indirect call.
    """
    head, sep, code = body.partition(") {\n")
    if not sep:
        return body
    arrays = set(re.findall(r"^extern \w+ (\w+)\[\];", head, re.M))
    if arrays:
        objects = set(re.findall(r"^extern (?:const )?(?:struct )?\w+ (\w+);", unit, re.M))
        bases = arrays & objects
        # Only the byte view, never a value, subscript or an existing address.
        if bases:
            code = re.sub(r"(\(s8 \*\)\(?)(\w+)\b(?!\s*[\[.])",
                          lambda m: m[1] + "&" + m[2] if m[2] in bases else m[0], code)
    stores = {"stb": "8", "sth": "16", "stw": "32"}
    for op, sym in re.findall(r"\b(stb|sth|stw) r\d+, (\w+)@sda21\(r0\)", asm):
        width = stores[op]
        if (re.search(rf"^extern [su]{width} {sym};", head, re.M)
                and re.search(rf"^extern [su]{width} {sym}\[\d*\];", unit, re.M)):
            code = re.sub(rf"^([ \t]+){sym} = ", rf"\1{sym}[0] = ", code, flags=re.M)
    for typ, sym in re.findall(r"^extern ([su](?:8|16|32)|f(?:32|64)) \*(\w+);", head, re.M):
        if re.search(rf"^extern [su]32 {re.escape(sym)};", unit, re.M):
            code = re.sub(rf"(?<![\w)])\*{re.escape(sym)}\b", f"*({typ} *){sym}", code)
    if "blrl" in asm or "bctrl" in asm:
        for ret, sym, params in re.findall(r"^extern ([^;()\n]+?)\(\*(\w+)\)\(([^;\n]*)\);", head, re.M):
            if (re.search(rf"^extern (?:[su]32|void \*) {re.escape(sym)};", unit, re.M)
                    and re.search(rf"\blwz r\d+, {re.escape(sym)}@(?:sda21|l)\(", asm)):
                cast = f"(({ret.strip()} (*)({params.strip()})){sym})"
                code = re.sub(rf"(?<![\w.>]){re.escape(sym)}\s*\(", f"{cast}(", code)
    return head + sep + code


FIFO_STORE = re.compile(r"\*\((?:void|f32|u32|u8) \*\)0xCC008000 = ([^;\n]+);")


@repair("final", 26)
def gx_fifo_stores(body: str, name: str, asm: str, unit: str) -> str:
    """Recover volatile GX write-gather stores from the retail store widths.

    m2c unifies writes to the same address, even mixing float and byte stores
    or giving the whole FIFO type void. Check both the count and the value
    class at each store in case m2c has reordered or duplicated blocks.
    """
    if "0xCC008000" not in body:
        return body
    bases = set(re.findall(r"\blis (r\d+), 0xcc01\b", asm))
    ops = [op for op, reg in re.findall(r"\b(st\w+) \w+, -0x8000\((r\d+)\)", asm) if reg in bases]
    if not ops or len(ops) != body.count("0xCC008000"):
        return body
    stores = list(FIFO_STORE.finditer(body))
    if len(stores) != len(ops):
        return body
    types = {v: t for t, v in re.findall(r"^(?:extern | +)(\w+) (\w+)(?:\[\])?;", body, re.M)}
    types.update((v, t) for t, v in re.findall(r"\b(f32|f64|[su](?:8|16|32)) (\w+)(?=[,)]|$)", body.partition(") {\n")[0]))
    widths = {"stfs": "f32", "stb": "u8", "stw": "u32"}
    words = set()
    for m, op in zip(stores, ops):
        rhs = m[1]
        typ = types.get(rhs.removesuffix("[0]"))
        if op == "stfs" and (typ == "f32" or rhs.startswith(("(f32) ", "(*(f32 *)"))):
            continue
        if op == "stb" and (typ in ("s8", "u8") or re.fullmatch(r"-?\d+|0x[\dA-F]+", rhs)):
            continue
        if op == "stw" and typ in ("u32", "s32"):
            continue
        if op == "stw" and typ == "f32" and re.fullmatch(r"temp_r\d+(?:_\d+)?", rhs):
            words.add(rhs)
            continue
        return body
    # A constant copied through a GPR is already a word. Preserve its bits,
    # including NaN payloads, instead of converting a float to an integer.
    out = body
    for v in sorted(words):
        load = re.search(rf"\b{v} = (\w+)\[0\];", body)
        if (not load or not re.search(rf"\blwz r\d+, {load[1]}@l\(", asm)
                or len(re.findall(rf"\b{load[1]}\b", body)) != 2
                or len(re.findall(rf"\b{v}\b", body)) != 2 + sum(m[1] == v for m in stores)
                or f"extern f32 {load[1]}[];" not in body or load[1] in unit):
            return body
        out = out.replace(f"f32 {v};", f"u32 {v};").replace(f"extern f32 {load[1]}[];", f"extern u32 {load[1]}[];")
    it = iter(ops)
    return FIFO_STORE.sub(lambda m: f"*(volatile {widths[next(it)]} *)0xCC008000 = {m[1]};", out)
