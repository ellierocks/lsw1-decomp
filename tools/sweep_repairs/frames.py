"""Frame repairs: a target frame size the draft does not reach."""

from __future__ import annotations

import re

from . import repair
from ._common import SIZES, SP_DECL, call_args
from .prototypes import raw_protos


EMPTY_FRAME = re.compile(r"\A\s*stwu r1, -(0x[0-9A-Fa-f]+)\(r1\)\s+addi r1, r1, \1\s+blr\s*\Z")
EMPTY_BODY = re.compile(r"(\)\s*\{)\s*(\})\s*\Z")


@repair("frame", 10)
def empty_frame(body: str, asm: str) -> str:
    """An empty function whose target still opens a stack frame: GCC keeps the frame for an unused
    volatile local, so give the empty body a volatile array sized to the frame (8-byte header)."""
    insns = "\n".join(m.group(1) for m in re.finditer(r"\*/\s*(.+)$", asm, re.M))
    m = EMPTY_FRAME.match(insns)
    if not m or not EMPTY_BODY.search(body):
        return body
    words = max(1, (int(m.group(1), 16) - 8) // 4)
    return EMPTY_BODY.sub(lambda b: f"{b.group(1)}\n    volatile s32 pad[{words}];\n{b.group(2)}\n", body)


FRAME = re.compile(r"\bstwu r1, -(0x[0-9A-Fa-f]+)\(r1\)")
SAVED = re.compile(r"\b(?:stw|stmw|stfd) (?:r(?:1[3-9]|2\d|3[01])|f(?:1[4-9]|2\d|3[01])), (0x[0-9A-Fa-f]+)\(r1\)")


@repair("frame", 20)
def frame_buffer(body: str, asm: str) -> str:
    """BODY with the topmost address-taken `spXX` scalar widened to a `char` array reaching
    the first callee-saved slot (or the frame top) of the target frame, rounded down to 8
    bytes: m2c types a stack buffer such as a `sprintf` target by its first word, so the
    draft's frame comes out far too small (LoadObjectFile, LoadObjectAnimFile). Unchanged
    when the target frame leaves no gap above the slot."""
    insns = "\n".join(m.group(1) for m in re.finditer(r"\*/\s*(.+)$", asm, re.M)) or asm
    frame = FRAME.search(insns)
    if not frame:
        return body
    saved = [int(m.group(1), 16) for m in SAVED.finditer(insns)]
    top = min(saved) if saved else int(frame.group(1), 16)
    taken = [m for m in SP_DECL.finditer(body)
             if f"&{m['v']}" in body and int(m["off"], 16) < top]
    if not taken:
        return body
    m = max(taken, key=lambda d: int(d["off"], 16))
    size = (top - int(m["off"], 16)) & ~7  # GCC rounds a stack array up to 8 bytes
    if size < 4 * SIZES[m["t"]] or size <= 8:
        return body
    body = body.replace(m[0], f"{m['ind']}char {m['v']}[{size:#x}];\n", 1)
    body = re.sub(rf"\(\w+ \*\)\s*&{m['v']}\b|&{m['v']}\b", m["v"], body)
    return re.sub(rf"(?<![\w&]){m['v']}\b(?!\[)(?=\s*(?:=[^=]|\+\+|--|[-+*/|&^]=))",
                  f"*(s32 *){m['v']}", body)


@repair("frame", 30)
def frame_gap_buffer(body: str, asm: str) -> str:
    """BODY with the lowest address-taken `spXX` scalar widened to a `char` array that reaches
    the next stack slot the draft names (rounded down to 4 bytes): m2c types a stack struct or
    buffer by its first word and leaves the rest of its slot unnamed, so GCC packs the next
    local into it. frame_buffer handles the topmost buffer; this one the lowest. Offline on
    2026-12-01 it raised 8 of 38 `frame:smaller-same-gprs` drafts at 50% or better
    (LoadWorldInfo 507 -> 545 exact); a unit resweep kept it for NuHGobjRndrMtxDwa
    (110 -> 122). It matched none. Unchanged when the gap is 8 bytes or
    less, or nothing names a higher slot."""
    taken = sorted((m for m in SP_DECL.finditer(body) if f"&{m['v']}" in body),
                   key=lambda d: int(d["off"], 16))
    if not taken:
        return body
    m = taken[0]
    off = int(m["off"], 16)
    higher = sorted(int(x, 16) for x in set(re.findall(r"\bsp([0-9A-F]+)\b", body)) if int(x, 16) > off)
    if not higher:
        return body
    size = (higher[0] - off) & ~3
    if size <= 8 or size < 2 * SIZES[m["t"]]:
        return body
    v = m["v"]
    body = body.replace(m[0], f"{m['ind']}char {v}[{size:#x}];\n", 1)
    body = re.sub(rf"\(\w+ \*\)\s*&{v}\b|&{v}\b", v, body)
    return re.sub(rf"(?<![\w&]){v}\b(?!\[)(?=\s*(?:=[^=]|\+\+|--|[-+*/|&^]=))", f"*(s32 *){v}", body)


# m2c may already have grouped some of the words into a short array, and earlier
# variants (`volatile_locals`) may have added `volatile` to an address-taken scalar.
LOCAL = re.compile(
    r"^(?P<ind>[ \t]+)(?P<qual>volatile )?"
    r"(?P<t>(?:(?:struct \w+|void|char|[su](?:8|16|32)|f(?:32|64))\s*\*+\s*)"
    r"|(?:(?:char|[su](?:8|16|32)|f32)[ \t]+))"
    r"(?P<v>sp(?P<off>[0-9A-F]+))(?:\[(?P<n>0x[0-9A-Fa-f]+|\d+)\])?;\n",
    re.M,
)
ADDRESS = re.compile(r"\baddi r(?!1,)\d+, r1, (0x[0-9a-fA-F]+)\b")
DOUBLE_SLOT = re.compile(r"\b(?:lfd|stfd) f\d+, (0x[0-9a-fA-F]+)\(r1\)")
STACK_ACCESS = re.compile(r"\b(lbz|stb|lhz|lha|sth|lwz|stw|lfs|stfs|lfd|stfd) [rf]\d+, (0x[0-9a-fA-F]+)\(r1\)")
ACCESS_WIDTH = {
    "lbz": 1, "stb": 1, "lhz": 2, "lha": 2, "sth": 2,
    "lwz": 4, "stw": 4, "lfs": 4, "stfs": 4, "lfd": 8, "stfd": 8,
}
OBJECT_SIZES = {"nuvec_s": 12, "numtx_s": 64, "nuhspecial_s": 12, "sockposition_s": 56}


def _argument_sizes(body: str, unit: str) -> dict[str, int]:
    """Known pointed-to objects in the unit's declarations, before sweep erases pointer types."""
    if not unit:
        return {}
    sizes = {}
    protos = raw_protos(unit)
    for call in re.finditer(r"\b(\w+)\(", body):
        params = protos.get(call[1])
        if not params or not any("struct " in p for p in params):
            continue
        parsed = call_args(body, call.end() - 1)
        if not parsed or len(parsed[0]) != len(params):
            continue
        for param, arg in zip(params, parsed[0]):
            ptr = re.fullmatch(r"(?:const )?struct (\w+)\s*\*\s*\w*", param)
            slot = re.fullmatch(r"(?:\(struct \w+ \*\) )?&?(sp[0-9A-F]+)", arg)
            if ptr and slot and ptr[1] in OBJECT_SIZES:
                sizes[slot[1]] = max(sizes.get(slot[1], 0), OBJECT_SIZES[ptr[1]])
    return sizes


def _rebuild_stack_objects(body: str, asm: str, unit: str = "", *,
                           extend_last: bool = True, allow_pointers: bool = True) -> str:
    """Rebuild stack arrays and split 3/4-word locals from retail stack addresses.

    When EXTEND_LAST is false, an open-ended buffer right below the saved-register/double-slot
    ceiling is bounded by direct retail loads and stores instead of stretching to the ceiling.
    """
    insns = "\n".join(m.group(1) for m in re.finditer(r"\*/\s*(.+)$", asm, re.M)) or asm
    frame = FRAME.search(insns)
    fields = {int(m["off"], 16): m for m in LOCAL.finditer(body)}
    if not frame or not fields:
        return body
    bases = {int(s, 16) for s in ADDRESS.findall(insns)}
    # Only prologue stores are register saves. Double slots (int/float conversion
    # temporaries or f64 locals) act as barriers rather than clobbering the whole frame.
    prologue = re.split(r"^\s*b\w*\s", insns, maxsplit=1, flags=re.M)[0]
    top_saved = min(int(x, 16) for x in [frame[1], *SAVED.findall(prologue)]) & ~7
    doubles = {int(x, 16) for x in DOUBLE_SLOT.findall(insns) if int(x, 16) < top_saved}
    barriers = bases | doubles | {top_saved}
    sizes = _argument_sizes(body, unit)
    named = {int(x, 16) for x in re.findall(r"\b(?:unk)?sp([0-9A-F]+)\b", body)}
    accesses = [(int(off, 16), ACCESS_WIDTH[op]) for op, off in STACK_ACCESS.findall(insns)]
    fstores = {int(x, 16) for x in re.findall(r"\bstfs f\d+, (0x[0-9a-fA-F]+)\(r1\)", insns)}
    istores = {int(x, 16) for x in re.findall(r"\bstw r\d+, (0x[0-9a-fA-F]+)\(r1\)", insns)}
    changes, refs = {}, {}
    splits = []
    for off, m in sorted(fields.items()):
        v = m["v"]
        kind = m["t"].strip()
        if off >= top_saved or v in changes:
            continue
        if "*" in kind and not allow_pointers:
            continue
        width = 4 if "*" in kind else SIZES.get(kind, 1)
        # `stack_arrays` folds an undeclared indexed array `(&spY[0])[i]` into the end of
        # a lower array (`T spX[N];` with `(&spX[N-1])[i]`). Split it back out in place
        # when retail takes the address of `spY`.
        if m["n"] and (count := int(m["n"], 0)) > 1:
            tail = off + (count - 1) * width
            if tail in bases and tail < top_saved and f"(&{v}[{count - 1}])[" in body:
                tail_end = min(n for n in barriers | named if n > tail)
                tail_words = (tail_end - tail) // 4
                if tail_words > 2:
                    w = f"sp{tail:X}"
                    changes[v] = f"{m['ind']}{m['t']}{v}[{count - 1}];\n{m['ind']}s32 {w}[{tail_words}];\n"
                    splits.append((v, count - 1, w))
                    continue
        # Inlined vector operations can still store all three components without
        # materialising a pointer (MovePlayer_ROTATIONAL, fn_800962B4). For integer
        # copies, require a 4-byte alignment gap at off + 12 so contiguous register
        # spills (fn_8007B298, fn_80065C14) are not grouped into an array.
        if kind == "f32":
            vector = off % 8 == 0 and {off, off + 4, off + 8} <= fstores
        else:
            vector = (width == 4 and "*" not in kind and off % 8 == 0
                      and {off, off + 4, off + 8} <= istores and (off + 12) not in named)
        if off not in bases and not vector:
            continue
        end = min(n for n in barriers if n > off)
        end_is_ceiling = end == top_saved or end in doubles
        cur_bytes = int(m["n"], 0) * width if m["n"] else width
        parts = []
        if width == 4 and "*" not in kind and cur_bytes < 16:
            for n in range(off + cur_bytes, min(end, off + 16), 4):
                if n in named:
                    if n not in fields or fields[n]["t"].strip() != kind or fields[n]["n"]:
                        break
                    parts.append(n)
        limit = min(n for n in named | {end} if n > off and n not in parts) - off
        if v in sizes and sizes[v] <= limit:
            extent = max(parts[-1] + 4 - off, sizes[v]) if parts else sizes[v]
        elif parts:
            extent = parts[-1] + 4 - off
        elif end_is_ceiling and limit == end - off:
            if f"(&{v}) + (0xC)" in body:
                extent = 16
            elif extend_last:
                extent = limit
            else:
                access_end = max((o + w for o, w in accesses if off <= o < end), default=off)
                extent = ((access_end - off + width - 1) // width) * width
        else:
            extent = limit
        if extent > limit or extent <= 8 or extent % width:
            continue
        # Trim an earlier `frame_buffer` array that overlapped a higher named slot, or
        # widen an array by at least 8 bytes (or to absorb adjacent scalar parts).
        if m["n"] and not parts and cur_bytes <= limit and extent - cur_bytes < 8:
            continue
        # Drop any `volatile` added by an earlier variant (`volatile_locals`) when turning
        # the scalar into an array so GCC places it normally and pointer types stay clean.
        changes[v] = f"{m['ind']}{m['t']}{v}[{extent // width}];\n"
        if not m["n"]:
            refs[v] = f"{v}[0]"
        for n in parts:
            x = fields[n]["v"]
            changes[x] = ""
            refs[x] = f"{v}[{(n - off) // width}]"
    if not changes:
        return body
    result = body
    for v, idx, w in splits:
        result = result.replace(f"(&{v}[{idx}])[", f"{w}[")
        result = re.sub(rf"&{v}\[{idx}\](?= \+)|(?<=\+ )&{v}\[{idx}\]", f"(s8 *) {w}", result)
        result = result.replace(f"&{v}[{idx}]", w)
        result = result.replace(f"{v}[{idx}]", f"{w}[0]")
    result = LOCAL.sub(lambda m: changes.get(m["v"], m[0]), result)
    return re.sub(r"\bsp[0-9A-F]+\b(?!\[)", lambda m: refs.get(m[0], m[0]), result)


@repair("frame", 15)
def frame_stack_objects(body: str, asm: str) -> str:
    """Recover bounded stack arrays and split vectors before `frame_buffer`/`frame_gap_buffer`
    and `scored` repairs, so downstream passes (loops, prototypes, `float_literals`) compose
    on top of the clean m2c layout."""
    return _rebuild_stack_objects(body, asm, extend_last=False, allow_pointers=False)


@repair("final", 60)
def stack_objects(body: str, name: str, asm: str, unit: str) -> list[str]:
    """Recover arrays between retail stack addresses, including split three/four-word locals.

    m2c often declares only the first word of an out-parameter, or makes each component
    an independent scalar. Rebuild all such locals together so that later addresses can
    line up, offering both a retail-access-bounded last buffer and a ceiling-extended one.
    """
    out = []
    for extend_last in (False, True):
        alt = _rebuild_stack_objects(body, asm, unit, extend_last=extend_last)
        if alt != body and alt not in out:
            out.append(alt)
    return out
