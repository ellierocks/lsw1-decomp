"""Conservative full-unit layout and contents proof for address-taken data.

All relocations are compared against the split target and independently
checked against the encoded retail destination. Unknown encodings fail closed.
"""
import re
from types import SimpleNamespace


def retail_relocation_matches(kind, address, pc, word, symbols, dol):
    """Check the independently encoded relocation, without trusting target ELF fields."""
    if kind == 1:
        return word == address
    if kind in (3, 4):
        return word & 0xffff == address & 0xffff
    if kind == 5:
        return word & 0xffff == address >> 16
    if kind == 6:
        return word & 0xffff == ((address + 0x8000) >> 16) & 0xffff
    if kind in (10, 11, 12, 13):
        bits = 26 if kind == 10 else 16
        mask = ((1 << bits) - 1) & ~3
        displacement = address - pc
        return (not word & 2 and displacement % 4 == 0
                and -(1 << (bits - 1)) <= displacement < (1 << (bits - 1))
                and word & mask == displacement & mask)
    if kind == 26:
        return word == (address - pc) & 0xffffffff
    if kind == 109:
        register = (word >> 16) & 31
        if register == 0:
            base = 0
        elif register in (2, 13):
            entry = symbols.addr('__start')
            if entry is None:
                return False
            # The retail SN startup initializes r2/r13 with lis; ori pairs.
            raw = dol.read(entry + (8 if register == 2 else 16), 8)
            if raw is None or len(raw) != 8:
                return False
            high, low = int.from_bytes(raw[:4], 'big'), int.from_bytes(raw[4:], 'big')
            if (high & 0xffff0000 != 0x3c000000 | register << 21
                    or low & 0xffff0000 != 0x60000000 | register << 21 | register << 16):
                return False
            base = ((high & 0xffff) << 16) | (low & 0xffff)
        else:
            return False
        offset = word & 0xffff
        offset = offset - 0x10000 if offset & 0x8000 else offset
        return (base + offset) & 0xffffffff == address
    return False


def split_ranges(text, unit):
    ranges = {}
    active = False
    for line in text.splitlines():
        if not line.strip() or line.lstrip().startswith('#'):
            continue
        if not line[0].isspace():
            active = line.strip().rstrip(':').rsplit('.', 1)[0] == unit
            continue
        if active:
            match = re.match(r'\s*(\.[\w.]+)\s+start:0x([\da-fA-F]+)\s+end:0x([\da-fA-F]+)', line)
            if not match or match[1] in ranges:
                return None
            start, end = int(match[2], 16), int(match[3], 16)
            if end <= start:
                return None
            ranges[match[1]] = (start, end)
    if any(a[1] > b[0] for a, b in zip(sorted(ranges.values()), sorted(ranges.values())[1:])):
        return None
    return ranges or None


MAX_ALIGN_TAIL = 32
LAST_REFUSAL = ""


def refuse(reason):
    """Record why prove_unit gave up, so the caller can say more than "did not succeed"."""
    global LAST_REFUSAL
    LAST_REFUSAL = reason
    return None
LOCAL_BRANCH_OPCODES = {10: 18, 11: 16}
STT_SECTION, STT_FILE = 3, 4
STT_NOTYPE, STB_LOCAL = 0, 0


def bss_symbols(elf, section):
    """Defined symbols of one uninitialised section as [(offset, size, name)], or None if unusable."""
    found = []
    for sym in elf.symbols:
        if sym.shndx != section.index or sym.sym_type in (STT_SECTION, STT_FILE):
            continue
        if sym.sym_type == 0 and not sym.size and sym.name.startswith("..."):
            continue  # MWCC section anchor such as `...bss.0`: marks no object
        if not sym.name or not sym.size:
            return None
        found.append((sym.value, sym.size, sym.name))
    return sorted(found)


def bss_layout_refusal(name, t, m, target, mine):
    """Why the compiled `.bss`/`.sbss` does not reproduce the retail layout, or None when it does.

    BSS has no retail bytes, so zero contents prove nothing. Proof is by layout:
    (a) the compiled section is exactly as large as the retail split range;
    (b) the split's symbols tile the range without a gap, and each compiled symbol has the
        same name and offset in the target, with the same size. Alignment padding the compiler
        left before the next object (under MAX_ALIGN_TAIL bytes, ending exactly at the next
        symbol) may be a dtk `gap_*` symbol or make the target symbol larger;
    the relocation and linked-address halves of the policy live in prove_unit and
    check_linked_bss.
    """
    if m.size != t.size:
        return f"{name}: compiled section is 0x{m.size:x} bytes, the retail split range 0x{t.size:x}"
    ts, ms = bss_symbols(target, t), bss_symbols(mine, m)
    if ts is None or ms is None:
        return f"{name}: a {'target' if ts is None else 'compiled'} symbol has no name or no size"
    if not ts or not ms:
        return f"{name}: {'target' if not ts else 'compiled'} object defines no symbol in the section"
    end = 0
    for offset, size, sym in ts:
        if offset != end:
            return (f"{name}: unexplained {'gap' if offset > end else 'overlap'} in the retail symbols "
                    f"before {sym} at +0x{offset:x} (previous symbol ends at +0x{end:x})")
        end = offset + size
    if end != t.size:
        return f"{name}: retail symbols end at +0x{end:x}, section is 0x{t.size:x} bytes"
    if len(ms) != len({offset for offset, _, _ in ms}):
        return f"{name}: two compiled symbols share an offset"
    # dtk names an unclaimed stretch `gap_NN_ADDR_section`. It is explained only as alignment
    # padding: it follows a compiled object directly, is shorter than MAX_ALIGN_TAIL and ends
    # exactly at the next compiled object (or the section end). Anything else stays a retail
    # symbol with no compiled counterpart.
    ends = {offset + size for offset, size, _ in ms}
    starts = sorted({offset for offset, _, _ in ms} | {m.size})
    ts = [(o, s, n) for o, s, n in ts
          if not (n.startswith("gap_") and o in ends and s < MAX_ALIGN_TAIL and o + s in starts)]
    retail = {offset: (size, sym) for offset, size, sym in ts}
    for index, (offset, size, sym) in enumerate(ms):
        if offset not in retail:
            return f"{name}: compiled symbol {sym} at +0x{offset:x} has no retail symbol at that offset"
        rsize, rname = retail[offset]
        if rname != sym:
            return f"{name}: compiled symbol {sym} at +0x{offset:x} is {rname} in the retail split"
        if rsize == size:
            continue
        following = ms[index + 1][0] if index + 1 < len(ms) else m.size
        if not size < rsize < size + MAX_ALIGN_TAIL or offset + rsize != following:
            return (f"{name}: {sym} at +0x{offset:x} is 0x{size:x} bytes, retail 0x{rsize:x} "
                    "(not alignment padding before the next object)")
    if len(ms) != len(ts):
        extra = sorted({o for o, _, _ in ts} - {o for o, _, _ in ms})
        return f"{name}: retail symbol at +0x{extra[0]:x} has no compiled counterpart ({len(ts) - len(ms)} missing)"
    return None


def check_linked_bss(ranges, mine, linked):
    """Return an error string unless every compiled BSS symbol sits at its retail address in the link.

    `linked` maps names to sets of linked addresses. Every relocation into the section
    from any unit resolves through these symbols, so an object at the retail address
    here means references from other units resolve to the retail address too.
    MWCC's local `...bss.0` section anchors are skipped: only the unit's own
    relocations can use them, and the section relocation proof covers those.
    """
    for section in mine.sections:
        if section.sh_type != 8 or section.name not in ranges:
            continue
        start = ranges[section.name][0]
        for sym in mine.symbols:
            if sym.shndx != section.index or sym.sym_type in (STT_SECTION, STT_FILE):
                continue
            if sym.bind == STB_LOCAL and sym.sym_type == STT_NOTYPE and sym.name.startswith('...'):
                continue
            if start + sym.value not in linked.get(sym.name, ()):
                return (f"{section.name}: {sym.name} is not linked at retail 0x{start + sym.value:08x} "
                        f"(linked at {sorted(f'0x{a:08x}' for a in linked.get(sym.name, ())) or 'nowhere'})")
    return None


def prove_unit(target, mine, ranges, symbols, dol, only=None):
    """Return proved section bases, or None. No name-only relocation matches.

    ONLY (section names) proves just those sections: a unit whose `.text` is not
    complete can still prove its `.bss` layout (the data lane, docs/strategy.md).
    """
    if only:
        missing = sorted(set(only) - set(ranges))
        if missing:
            return refuse(f"{', '.join(missing)} has no split range")
        ranges = {name: r for name, r in ranges.items() if name in only}
    if not ranges or dol is None:
        return refuse("no split ranges or no retail DOL")
    try:
        from tools.verify_fn import RELOC_TYPES, HALFWORD_TYPES, WORD_OR_HALF_TYPES
    except ModuleNotFoundError:
        from verify_fn import RELOC_TYPES, HALFWORD_TYPES, WORD_OR_HALF_TYPES
    def sections(elf):
        if any(section.sh_type == 9 for section in elf.sections):
            return refuse("SHT_REL sections are not decoded")
        result = {}
        for section in elf.sections:
            if section.flags & 2 and section.size:
                if only and section.name not in only:
                    continue
                if section.name in result or section.name not in ranges:
                    return refuse(f"{section.name} is duplicated or has no split range")
                result[section.name] = section
        if set(result) != set(ranges):
            return refuse(f"object sections {sorted(result)} differ from split ranges {sorted(ranges)}")
        return result
    ts, ms = sections(target), sections(mine)
    if ts is None or ms is None:
        return None
    # The linker places a compiled data section at its own alignment. When a split
    # range starts on a smaller boundary (dtk's "Alignment ... expected 8" warning),
    # the bytes before the aligned start are the previous object's padding.
    lead = {name: 0 if ms[name].flags & 4 or ms[name].sh_type == 8
            else -start % max(getattr(ms[name], 'align', 1), 1)
            for name, (start, _) in ranges.items()}

    def resolve(elf, rel):
        if rel.sym >= len(elf.symbols):
            return None
        sym = elf.symbols[rel.sym]
        if sym.shndx == 0:
            addr = symbols.addr(sym.name)
        elif sym.shndx < len(elf.sections):
            section = elf.sections[sym.shndx]
            selected = ts if elf is target else ms
            if section.name not in ranges or selected.get(section.name) is not section:
                return None
            start, end = ranges[section.name]
            if elf is not target:
                start += lead[section.name]
            if not 0 <= sym.value <= end - start:
                return None
            addr = start + sym.value
        else:
            return None
        return None if addr is None else addr + rel.addend

    for name, (start, end) in ranges.items():
        t, m = ts[name], ms[name]
        if t.size != end - start or t.sh_type != m.sh_type or t.flags != m.flags:
            return refuse(f"{name}: split range 0x{end - start:x}, target 0x{t.size:x}, donor 0x{m.size:x}, "
                          "or type/flags differ")
        # BSS has no retail bytes: do not infer uninitialised layout from zeroes. Prove it
        # by layout instead (size, symbol offsets and sizes); relocations into it are
        # resolved by address through the code and data sections that use them.
        if t.sh_type == 8:
            reason = bss_layout_refusal(name, t, m, target, mine)
            if reason:
                return refuse(reason)
            continue
        # The linker aligns the next object, so a donor data section may end
        # before its retail range. Only a short all-zero tail is accepted.
        head = lead[name]
        pad = t.size - m.size - head
        if pad < 0 or pad and not (0 < pad < MAX_ALIGN_TAIL and not t.flags & 4):
            return refuse(f"{name}: donor section is {pad} bytes short of the retail range")
        tb, mb, rb = bytearray(target.section_bytes(t)), bytearray(mine.section_bytes(m)), dol.read(start, t.size)
        if rb is None or len(tb) != t.size or len(mb) != m.size or len(rb) != t.size:
            return refuse(f"{name}: cannot read retail bytes")
        if any(tb[:head]) or any(rb[:head]) or any(tb[t.size - pad:]) or any(rb[t.size - pad:]):
            return refuse(f"{name}: alignment padding outside the compiled section is not zero")
        mb = bytearray(head) + mb + bytearray(pad)
        tr, mr = target.relocs.get(t.index, []), mine.relocs.get(m.index, [])
        code = bool(t.flags & 4)

        def canonical(elf, relocs):
            result = {}
            shift = 0 if elf is target else head
            for rel in relocs:
                rel = SimpleNamespace(**{**vars(rel), 'offset': rel.offset + shift}) if shift else rel
                if code:
                    if rel.rtype not in RELOC_TYPES:
                        return None
                    half = 2 if rel.rtype in HALFWORD_TYPES else 0
                    if rel.rtype in WORD_OR_HALF_TYPES and rel.offset % 4 == 2:
                        half = 2
                    if rel.offset % 4 != half:
                        return None
                    offset = rel.offset - half
                    mask = RELOC_TYPES[rel.rtype][1]
                else:
                    if rel.rtype != 1 or rel.offset % 4:
                        return None
                    offset, mask = rel.offset, 0xffffffff
                if offset < 0 or offset + 4 > t.size or offset in result:
                    return None
                address = resolve(elf, rel)
                if address is None or not 0 <= address <= 0xffffffff:
                    return None
                result[offset] = (rel.rtype, rel.addend, address, mask)
            return result

        tc, mc = canonical(target, tr), canonical(mine, mr)
        if tc is None or mc is None:
            return refuse(f"{name}: unsupported, duplicate or unresolved relocation in the "
                          f"{'target' if tc is None else 'donor'} object")
        if code:
            # DTK emits a relocation for a branch within the section (back to
            # its own function entry, or a call to a static function such as
            # fread's byte copier); the assembler resolves it. Accept it only
            # when the relative branch or call assembled in the source object
            # lands on the same address.
            for offset, (kind, addend, address, mask) in tc.items():
                if offset in mc or kind not in LOCAL_BRANCH_OPCODES:
                    continue
                word = int.from_bytes(mb[offset:offset + 4], 'big')
                if word >> 26 != LOCAL_BRANCH_OPCODES[kind] or word & 2:
                    continue
                bits = 26 if kind == 10 else 16
                disp = word & mask
                disp -= (disp & (1 << (bits - 1))) << 1
                if (start + offset + disp) & 0xffffffff == address:
                    mc[offset] = (kind, addend, address, mask)
        # The resolved address is the proof: a section symbol plus offset and a
        # named symbol with a zero addend are the same relocation target.
        if {o: (k, a, m) for o, (k, _, a, m) in tc.items()} != {o: (k, a, m) for o, (k, _, a, m) in mc.items()}:
            diff = sorted(o for o in set(tc) | set(mc) if tc.get(o) != mc.get(o))
            return refuse(f"{name}: relocations differ at +0x{diff[0]:x} (target {tc.get(diff[0])}, "
                          f"donor {mc.get(diff[0])}); {len(diff)} differing")
        clean_retail = bytearray(rb)
        for offset, (kind, _, address, mask) in tc.items():
            word = int.from_bytes(rb[offset:offset + 4], 'big')
            if not retail_relocation_matches(kind, address, start + offset, word, symbols, dol):
                return refuse(f"{name}: retail word at +0x{offset:x} does not encode relocation to 0x{address:x}")
            for body in (tb, mb, clean_retail):
                word = int.from_bytes(body[offset:offset + 4], 'big') & ~mask & 0xffffffff
                body[offset:offset + 4] = word.to_bytes(4, 'big')
        if tb != mb or tb != clean_retail:
            bad = next(i for i in range(len(tb)) if tb[i] != mb[i] or tb[i] != clean_retail[i])
            return refuse(f"{name}: bytes differ at +0x{bad:x} (target {tb[bad]:02x}, donor {mb[bad]:02x}, "
                          f"retail {clean_retail[bad]:02x})")
    return {name: start + lead[name] for name, (start, _) in ranges.items()}


def linked_symbol_addresses(elf):
    """{name: {address}} for the defined symbols of the linked image."""
    result = {}
    for sym in elf.symbols:
        if sym.shndx and sym.name and sym.sym_type not in (STT_SECTION, STT_FILE):
            result.setdefault(sym.name, set()).add(sym.value)
    return result


def verify_functions(vf, unit):
    """Strictly verify every function of the unit's object in one process.

    Returns (name, ok, verdict) rows. The object must already be fresh.
    """
    import argparse
    import struct
    rows = []
    for fn in vf.Elf(vf.SRC_OBJ_DIR / f"{unit}.o").function_symbols():
        if fn.sym_type != vf.STT_FUNC or not fn.size:
            continue
        args = argparse.Namespace(name=fn.name, unit=unit, compiled_symbol=None, object=None,
                                  target_object=None, build=False, allow_stale=True, dol=None,
                                  no_dol=False, quiet=True)
        try:
            rep = vf.verify(args)[0]
        except (vf.ToolError, struct.error, ValueError, IndexError, OSError) as exc:
            rows.append((fn.name, False, f"ERROR {str(exc).splitlines()[0]}"))
            continue
        ok = rep.exit_code == vf.EXIT_MATCH and "unverified" not in rep.verdict
        rows.append((fn.name, ok, rep.verdict))
    return rows


def normalize_unit(unit):
    """Accept UNIT, src/UNIT.c(pp), or main/UNIT; return the normalized unit id or None."""
    if unit.startswith("src/"):
        unit = unit[4:]
        for ext in (".c", ".cpp"):
            if unit.endswith(ext):
                unit = unit[:-len(ext)]
                break
    elif unit.startswith("main/"):
        unit = unit[5:]
    if not re.fullmatch(r"[A-Za-z0-9_]+(?:/[A-Za-z0-9_]+)*", unit):
        return None
    return unit


def match_percent(entry):
    """objdiff omits `fuzzy_match_percent` on 0%-matched functions and sections."""
    val = entry.get("fuzzy_match_percent")
    return 0.0 if val is None else float(val)


def report_delta(before, after, units=None, sections=()):
    """Compare two objdiff report.json dicts without assuming `fuzzy_match_percent` is present."""
    bm, am = before.get("measures") or {}, after.get("measures") or {}
    before_fns = {}
    before_secs = {}
    for u in before.get("units") or []:
        uname = u.get("name", "").removeprefix("main/")
        for f in u.get("functions") or []:
            before_fns[f["name"]] = match_percent(f)
        for s in u.get("sections") or []:
            before_secs[(uname, s["name"])] = (int(s.get("size") or 0), match_percent(s))
    after_fns = {}
    after_secs = {}
    for u in after.get("units") or []:
        uname = u.get("name", "").removeprefix("main/")
        for f in u.get("functions") or []:
            after_fns[f["name"]] = match_percent(f)
        for s in u.get("sections") or []:
            after_secs[(uname, s["name"])] = (int(s.get("size") or 0), match_percent(s))

    regressed_functions = [
        {"name": name, "before": bp, "after": after_fns[name]}
        for name, bp in sorted(before_fns.items())
        if bp >= 100.0 and name in after_fns and after_fns[name] < 100.0
    ]
    regressed_sections = [
        {"unit": uname, "section": sec, "size": after_secs[(uname, sec)][0],
         "before": bp, "after": after_secs[(uname, sec)][1]}
        for (uname, sec), (_, bp) in sorted(before_secs.items())
        if sec not in (".text", ".init") and bp >= 100.0
        and (uname, sec) in after_secs and after_secs[(uname, sec)][1] < 100.0
    ]
    want_units = [normalize_unit(u) or u for u in (units or ())]
    want_secs = set(sections)
    unit_sections = []
    for uname in want_units:
        for (u, sec), (size, ap) in sorted(after_secs.items()):
            if u != uname:
                continue
            if want_secs and sec not in want_secs:
                continue
            if not want_secs and sec in (".text", ".init"):
                continue
            bp = before_secs.get((u, sec), (size, 0.0))[1]
            unit_sections.append({"unit": u, "section": sec, "size": size,
                                  "before": bp, "after": ap})

    code_before = int(float(bm.get("matched_code") or 0))
    code_after = int(float(am.get("matched_code") or 0))
    data_before = int(float(bm.get("matched_data") or 0))
    data_after = int(float(am.get("matched_data") or 0))
    fn_before = int(bm.get("matched_functions") or 0)
    fn_after = int(am.get("matched_functions") or 0)
    return {
        "code_before": code_before, "code_after": code_after, "code_delta": code_after - code_before,
        "data_before": data_before, "data_after": data_after, "data_delta": data_after - data_before,
        "functions_before": fn_before, "functions_after": fn_after, "functions_delta": fn_after - fn_before,
        "regressed_functions": regressed_functions,
        "regressed_sections": regressed_sections,
        "unit_sections": unit_sections,
    }


def _build_targets(vf, targets):
    """Run one ninja build for all requested targets."""
    import subprocess
    if not targets:
        return
    try:
        from tools import jobs
    except ModuleNotFoundError:
        import jobs
    cmd = ["ninja", "-j", str(jobs.default_jobs()), *targets]
    res = subprocess.run(cmd, cwd=vf.ROOT, capture_output=True, text=True)
    if res.returncode != 0:
        detail = (res.stdout + "\n" + res.stderr).strip().splitlines()
        tail = "\n".join(detail[-12:]) if detail else f"exit {res.returncode}"
        raise vf.ToolError(f"ninja build failed:\n{tail}")


def _all_fresh(vf, paths):
    """True when every path exists and a single `ninja -n` reports no work to do."""
    import subprocess
    if not paths or not all(p.is_file() for p in paths):
        return False
    rels = []
    for p in paths:
        try:
            rels.append(str(p.relative_to(vf.ROOT)))
        except ValueError:
            return False
    try:
        res = subprocess.run(["ninja", "-n", *rels], cwd=vf.ROOT, capture_output=True, text=True, timeout=15)
    except (OSError, subprocess.TimeoutExpired):
        return False
    return res.returncode == 0 and res.stdout.strip() == "ninja: no work to do."


def verify_units(units, sections=(), functions=False, build=False, allow_stale=False, vf=None):
    """Prove one or more units in one process, loading the DOL, splits, symbols and linked ELF once.

    Returns a list of dicts: `{"unit", "ok", "proved", "refusal", "functions"}`.
    """
    import struct
    if vf is None:
        try:
            from tools import verify_fn as vf
        except ModuleNotFoundError:
            import verify_fn as vf

    only = [s for s in sections if s]
    normalized = []
    results = []
    for raw in units:
        norm = normalize_unit(raw)
        if norm is None:
            results.append({"unit": raw, "ok": False, "proved": None,
                            "refusal": "invalid unit path", "functions": []})
        else:
            normalized.append(norm)
    if not normalized:
        return results

    if build:
        rel_targets = []
        for unit in normalized:
            src_obj = vf.SRC_OBJ_DIR / f"{unit}.o"
            try:
                rel_targets.append(str(src_obj.relative_to(vf.ROOT)))
            except ValueError:
                rel_targets.append(str(src_obj))
        _build_targets(vf, rel_targets)

    notes = []
    dol = vf.load_dol(vf.DOL_PATH, notes)
    splits_text = vf.SPLITS.read_text()
    symbols = vf.SymbolTable()
    linked_syms = None
    linked_path = vf.ROOT / "build/GL5E4F/main.elf"

    batch_fresh = (not build and not allow_stale and len(normalized) > 1
                   and _all_fresh(vf, [vf.SRC_OBJ_DIR / f"{u}.o" for u in normalized]))

    for unit in normalized:
        target_path = vf.TARGET_OBJ_DIR / f"{unit}.o"
        source_path = vf.SRC_OBJ_DIR / f"{unit}.o"
        try:
            if not build and not allow_stale and not batch_fresh:
                vf.ensure_fresh(source_path, unit, False, False)
            ranges = split_ranges(splits_text, unit)
            mine = vf.Elf(source_path)
            proof = prove_unit(vf.Elf(target_path), mine, ranges, symbols, dol, only)
            checked_ranges = ({name: r for name, r in ranges.items() if name in only}
                              if (only and ranges) else ranges)
            refusal = LAST_REFUSAL
            if proof is not None and any(s.sh_type == 8 and s.name in proof for s in mine.sections):
                # The BSS layout is proved; the link must also have put it at the retail addresses.
                if linked_syms is None:
                    if not allow_stale:
                        vf.ensure_fresh(linked_path, unit, build, False)
                    linked_syms = linked_symbol_addresses(vf.Elf(linked_path))
                refusal = check_linked_bss(checked_ranges, mine, linked_syms)
                proof = None if refusal else proof
        except (vf.ToolError, OSError, ValueError, IndexError, TypeError, struct.error) as exc:
            results.append({"unit": unit, "ok": False, "proved": None,
                            "refusal": str(exc), "functions": []})
            continue
        if proof is None:
            results.append({"unit": unit, "ok": False, "proved": None,
                            "refusal": refusal or "full section and relocation proof did not succeed",
                            "functions": []})
            continue
        fn_rows = []
        ok = True
        if functions:
            fn_rows = verify_functions(vf, unit)
            ok = bool(fn_rows) and all(row[1] for row in fn_rows)
        results.append({"unit": unit, "ok": ok, "proved": proof, "refusal": "",
                        "functions": fn_rows})
    return results


def main(argv=None):
    import argparse
    import json
    import sys
    from pathlib import Path

    try:
        from tools import verify_fn as vf
    except ModuleNotFoundError:
        import verify_fn as vf

    parser = argparse.ArgumentParser(description="Prove one or more complete split units against retail.")
    parser.add_argument("units", nargs="+",
                        help="unit path(s) without extension, for example dolphin/gx/GXPerf")
    parser.add_argument("--build", action="store_true", help="build the source object(s) with ninja first")
    parser.add_argument("--functions", action="store_true",
                        help="also strictly verify every function in each unit (like verify_fn.py "
                             "--strict-symbols, in one process)")
    parser.add_argument("--sections", default="",
                        help="comma-separated sections to prove alone, for example .bss or .rodata "
                             "for a unit whose code is not complete yet")
    parser.add_argument("--report-diff", type=Path, metavar="BASE_REPORT",
                        help="compare build/GL5E4F/report.json against BASE_REPORT (safe when "
                             "objdiff omits fuzzy_match_percent on 0%% entries)")
    parser.add_argument("--json", action="store_true", help="emit machine-readable JSON summary")
    args = parser.parse_args(argv)
    only = [s for s in args.sections.split(",") if s]

    try:
        results = verify_units(args.units, sections=only, functions=args.functions, build=args.build, vf=vf)
    except (vf.ToolError, OSError, ValueError) as exc:
        print(f"FAIL: {exc}", file=sys.stderr)
        return 1

    delta = None
    if args.report_diff is not None:
        after_path = vf.ROOT / "build/GL5E4F/report.json"
        try:
            delta = report_delta(json.loads(args.report_diff.read_text()),
                                 json.loads(after_path.read_text()),
                                 units=[r["unit"] for r in results], sections=only)
        except (OSError, ValueError) as exc:
            print(f"FAIL: report diff: {exc}", file=sys.stderr)
            return 1

    any_failed = any(not r["ok"] for r in results) or bool(
        delta and (delta["regressed_functions"] or delta["regressed_sections"]))

    if args.json:
        payload = {
            "ok": not any_failed,
            "units": [
                {"unit": r["unit"], "ok": r["ok"], "sections": sorted(r["proved"]) if r["proved"] else [],
                 "refusal": r["refusal"],
                 "functions": [{"name": n, "ok": ok, "verdict": v} for n, ok, v in r["functions"]]}
                for r in results
            ],
        }
        if delta is not None:
            payload["report_diff"] = delta
        print(json.dumps(payload, indent=2))
        return 1 if any_failed else 0

    scope = f" ({', '.join(only)})" if only else ""
    for r in results:
        if r["proved"] is None:
            if r["refusal"] == "invalid unit path":
                print("FAIL: invalid unit path", file=sys.stderr)
            else:
                print(f"FAIL: {r['unit']}: full section and relocation proof did not succeed: {r['refusal']}")
            continue
        print(f"PASS: {r['unit']}: {len(r['proved'])} complete sections match retail{scope}")
        if args.functions:
            rows = r["functions"]
            failed = [row for row in rows if not row[1]]
            for name, ok, verdict in rows:
                print(f"  {'PASS' if ok else 'FAIL'}: {name}: {verdict}")
            print(f"{'FAIL' if failed else 'PASS'}: {r['unit']}: {len(rows) - len(failed)}/{len(rows)} functions strictly match")

    if len(results) > 1:
        passed = sum(1 for r in results if r["ok"])
        print(f"{'FAIL' if any(not r['ok'] for r in results) else 'PASS'}: {passed}/{len(results)} units verified{scope}")

    if delta is not None:
        print(f"Report delta: code {delta['code_before']:,} -> {delta['code_after']:,} ({delta['code_delta']:+,} B), "
              f"data {delta['data_before']:,} -> {delta['data_after']:,} ({delta['data_delta']:+,} B), "
              f"functions {delta['functions_before']:,} -> {delta['functions_after']:,} ({delta['functions_delta']:+d})")
        for row in delta["unit_sections"]:
            print(f"  {row['unit']} {row['section']} ({row['size']:,} B): {row['before']:.2f}% -> {row['after']:.2f}%")
        if delta["regressed_functions"]:
            names = ", ".join(f"{f['name']} ({f['before']:.1f}%->{f['after']:.1f}%)" for f in delta["regressed_functions"][:10])
            print(f"FAIL: {len(delta['regressed_functions'])} function(s) regressed: {names}", file=sys.stderr)
        if delta["regressed_sections"]:
            names = ", ".join(f"{s['unit']}:{s['section']} ({s['before']:.1f}%->{s['after']:.1f}%)" for s in delta["regressed_sections"][:10])
            print(f"FAIL: {len(delta['regressed_sections'])} section(s) regressed: {names}", file=sys.stderr)

    return 1 if any_failed else 0


if __name__ == "__main__":
    raise SystemExit(main())
