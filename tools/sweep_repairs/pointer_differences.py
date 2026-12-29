"""Recover integer byte differences before m2c's reciprocal multiplication."""
from __future__ import annotations

import re

from . import repair

POINTER = re.compile(r"^\s+(?:void|[su](?:8|16|32|64)|f(?:32|64))\s*\*\s*(\w+)\s*;", re.M)


@repair("final", 45)
def pointer_byte_differences(body: str, name="", asm="", unit="") -> str:
    """Cast a pointer-valued subtraction's left operand to the GC address width.

    m2c sometimes infers `pointer - integer_base` as a pointer, then multiplies
    it by a reciprocal to recover an element index. C rejects that multiply.
    Only repair a parenthesized subtraction immediately multiplied by a hex
    constant, with a declared local pointer on the left. Keep ordinary pointer
    arithmetic and valid pointer-pointer differences untouched.
    """
    pointers = set(POINTER.findall(body))
    pattern = re.compile(r"\((?P<left>\w+) - (?P<right>\(\*\(s32 \*\))")
    edits = []
    for match in pattern.finditer(body):
        if match["left"] not in pointers:
            continue
        depth = 1
        end = match.start() + 1
        while end < len(body) and depth:
            depth += (body[end] == "(") - (body[end] == ")")
            end += 1
        if depth or not re.match(r"\s*\*\s*0x[0-9A-Fa-f]+\b", body[end:]):
            continue
        edits.append(match.start("left"))
    for pos in reversed(edits):
        body = body[:pos] + "(u32) " + body[pos:]
    return body


@repair("final", 47)
def byte_address_math(body: str, name: str, asm: str, unit: str) -> str:
    """Recover 32-bit byte addresses in alignment and cursor arithmetic.

    C scales pointer addition by the pointee size and rejects integer minus
    pointer. Keep the address calculation in the GC's unsigned word domain.
    Only handle complete m2c expressions with a matching retail operation.
    """
    if " & 0x" not in body and " - " not in body:
        return body
    ptrs = set(re.findall(r"\b(?:void|[us]8) \*(\w+)\b", body))
    words = set(re.findall(r"\b[su]32 (\w+)(?=[;,)])", body))
    if "clrrwi " in asm:
        ptrs.update("*" + v for v in re.findall(r"\bvoid \*\*(\w+)\b", body))
        alloc = set(re.findall(r"^(?:extern\s+)?void \*(\w+)\(", body + "\n" + unit, re.M))

        def align(m):
            lead, addr, add, mask, base = m.groups()
            if bool(lead) != bool(base):
                return m[0]
            if addr not in ptrs and addr.partition("(")[0] not in alloc:
                return m[0]
            bits = 0x100000000 - int(mask, 16)
            if not bits or bits & (bits - 1) or not re.search(rf"\bclrrwi r\d+, r\d+, {bits.bit_length() - 1}\b", asm):
                return m[0]
            if base and base != addr:
                return m[0]
            value = f"((u32) {addr} + {add}) & {mask}"
            return f"({value}) - (u32) {base};" if base else f"{value};"

        body = re.sub(r"(?<= = )(\(\(s32\) )?\((\*?\w+(?:\(\w+\))?) \+ (0x[\dA-F]+|\d+)\) & "
                      r"(0x[\dA-F]{8})(?:\) - (\w+))?;", align, body)
    if "subf " in asm:
        body = re.sub(r"(?<= = )(\w+) - (\w+);",
                      lambda m: f"(u32) {m[1]} - (u32) {m[2]};" if m[1] in words and m[2] in ptrs else m[0], body)
        body = re.sub(r"(?<= \+ )\((\w+) - (\w+)\);",
                      lambda m: f"((u32) {m[1]} - {m[2]});" if m[1] in ptrs and m[2] in words else m[0], body)
    return body
