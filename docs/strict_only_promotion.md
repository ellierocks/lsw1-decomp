# Strict-only promotion

A **strict-only** function passes `verify_fn.py --strict-symbols` but scores
below 100% in objdiff because its literals do not sit at their retail
section-relative `.rodata` offsets. Fixing the unit's `.rodata` layout counts
every strict-only function in that unit at once without matching new code.
Use the [yield plan](strategy.md) to rank free units; the
[parked table](#parked-units) records blocked units and the evidence needed to
reopen them.

## Promotion dependencies

```sh
python3 tools/promotion_deps.py
python3 tools/promotion_deps.py --unit auto/nu3d/ngc/nuqfnt_ngc_2 --json
```

After `tools/build-quiet`, inspect all named splits or one unit (unlinked units
first, ordered by fewest uncounted bytes then most counted bytes; source-linked
units follow; generated gap units are excluded). Totals include strict-only
functions once and charge the full size of each uncounted data section.

Unmatched functions show the
[best known score](sprint_workflow.md#target-selection-by-expected-yield).
Strict-only rows compare literal offsets with `rodata_layout.py` (when offsets
do not explain the gap, inspect aliases and relocation targets). The report
includes the first `verify_unit.py` refusal and checks retail DOL ranges and
BSS addresses for linked sources. Zero remaining bytes can still leave
relocation or link work; run [promotion checks](code_matching_workflow.md#promotion)
before accepting a unit.

## Loop

Try the automatic route first. It does steps 3 to 7 (layout, build and every gate),
undoes its own edits if any gate fails, and prints the PR evidence:

```sh
python3 tools/promotion_deps.py --data --source-only          # what is left, and why
python3 tools/rodata_promote.py promote UNIT --markdown       # --dry-run to preview
```

Work through the steps by hand only when it reports a blocker.

1. **Start.** Run `python3 tools/kickoff.py --start-lane strict-only --model MODEL`
   (`--unit UNIT` picks one explicitly). It selects the largest unparked,
   unclaimed strict-only unit, claims it, saves the baseline report to
   `work/report-before-LEAF.json` and prints the unit's commands. Rebuild with
   `bash build.sh` first if sources or configs are newer than the report.
   `rodata_layout.py gap` and `rodata_promote.py boundaries` list the full
   ranking.
2. **Fix TU boundaries first (`boundaries` / `split`).** A ProDG TU's `.rodata`
   is 8-aligned and opens with a `VuMath.h` header copy (`0x4C` bytes).
   Move boundaries only on this retail evidence:
   - *One header copy late* (start is 4 mod 8 with a copy immediately before):
     move `.rodata` start back to the copy and carry it via placeholder or
     `#include "numath/VuMath.h"`.
   - *Head belongs to previous TU* (no copy at start, first copy inside range):
     move `.text` and `.rodata` to the copy and move the head functions into
     the previous unit or a new unit.
   - *Several TUs in one unit* (internal `VuMath.h` copies): inspect with
     `python3 tools/rodata_promote.py split UNIT` and apply with `--write`
     (rewrites `splits.txt`, `configure.py`, `symbols.txt` and sources; pieces
     are `UNIT`, `UNIT_2`, ...; add `--head-unit` when appending the head to
     the previous unit causes declaration clashes, though prefer appending if
     the head uses doubles since a standalone 4-mod-8 head shifts doubles by 4
     bytes). Pieces with no C definitions get no source file (empty objects
     fail `dtk elf fixup`). Run `split` against target objects built from the
     original splits.
   - `split UNIT --promote` runs the whole pass (base build, `--write`,
     resplit, drop old placeholders, `order`, `literals`, `asm-pools`,
     `place --write`, build and `gate` every piece) and rolls back cleanly
     unless every gate passes and at least one function is newly counted.
3. **Retail `.text` order.** Run `python3 tools/rodata_promote.py order UNIT --write`.
   Pools emit in definition order; placeholder chunks stay attached to the
   following definition.
4. **Deferred inline functions.** If a run of functions emits strings at its
   definitions but code and float pools at the end of the file, mark them
   public `inline` (`order UNIT --inline FN... --write`), define each after all
   direct callers, and declare prototypes in retail `.text` order
   ([deferred inline functions](build_config.md#deferred-inline-functions)).
5. **Literals, placeholders and placement.**
   - `python3 tools/rodata_promote.py literals UNIT --write` replaces `lbl[0]`
     float/double and bare string labels with literals from retail bytes and
     lists untouched uses.
   - `python3 tools/rodata_layout.py placeholders UNIT LO HI` generates
     `static const unk_<ADDR>` placeholders for stripped/asm-only pools;
     `python3 tools/rodata_promote.py asm-pools UNIT --write` automates this
     for pools used only by asm functions. A string emitted between a
     function's strings and its float pool goes in a function-scope
     `static const char[]` at the end of the body. Iterate with
     `python3 tools/rodata_layout.py diff UNIT`.
   - `python3 tools/rodata_promote.py place UNIT [FN...] --write` automates
     placeholder splitting/function moves, defining `.rodata` labels over
     stubs, dead initializers for float-pool order, forcing ≤8 B constants out
     of `.sdata2`, merging unreferenced interior labels, and per-use alias
     spellings (base offset, pointer local, separate extern, overlay, rebase;
     expanding macros first) while keeping every edit only if no score drops
     and strict verification holds. Use `rodata_promote.py words UNIT [LO HI] [--runs]`
     and `objdiff UNIT [FN]` to inspect what remains.
6. **Symbols.** When a string symbol spans several strings (`MATCH (unverified references)`),
   shrink it to the string's own size with `data:string` and add symbols for
   the following strings.
7. **Gate.** Run `bash build.sh`, then
   `python3 tools/rodata_promote.py gate UNIT --base work/report-before.json --markdown`.
   Verifies byte-identical DOL, zero score regressions, strict verification of
   every source function (existing below-100% mismatches are listed without
   blocking) and prints newly counted functions and the PR evidence block. Ship
   only on exit 0.
8. **Ship or park.** Open one PR per unit and add a row to gap 9 in
   [workflow gaps](workflow_gaps.md#9-strict-only-functions-wait-on-rodata-layout).
   Finish with `python3 tools/sprint_finish.py FN... --unit UNIT --merge`
   naming the newly counted functions. If the unit will not gate, revert and
   run `python3 tools/kickoff.py --park-strict UNIT "blocker; next: idea"` to
   update the parked table below and write a shared park record immediately.

## Unattended runs

Unattended runs pass `--source-only` to skip units requiring `splits.txt` or
`symbols.txt` boundary moves (which wait for human review, one unit per PR).
A unit needing only a `symbols.txt` string split can still ship for review.
Work one unit per PR until no unit is free, then take the plan's next item.

## Parked units

The lane skips these units, origin/main's rows and pending `--park-strict` records as well as
this checkout's. Remove a row when its blocker is gone.

| Unit | Blocker and next idea |
|---|---|
| `sn/libc/stdlib/sn_stdlib` | Retail's pool double sits at section offset `0x204`. An 8-aligned ProDG object puts it at `0x200`, and GNU `as` cannot align at link time ([gap 9](workflow_gaps.md#9-strict-only-functions-wait-on-rodata-layout)). |
| `auto/nu3d/ngc/nugscn` | Its `.rodata` references interleave with `nufont_ngc` and `nuhgobj`. It needs three `.text` cuts that have retail evidence, but the reference-less stubs between them have none ([gap 9](workflow_gaps.md#9-strict-only-functions-wait-on-rodata-layout)). |
| `auto/nu3d/ngc/nufont_ngc` | The same `.text` cuts as `nugscn`. |
| `auto/game/obstacle_2` | `fn_800E2770` (92 B) MATCHes only on `lbl_8040B0D8.b`; retail names that address `lbl_8040B0DC`, and every spelling of the alias tried (`u8[]`, `s8[2]`, `u8[4]`, swapped stores) schedules its `stb` before the `sth`. The other `obstacle` pieces count every strict function. Next: a base-pointer macro (`(u8 *)lbl_8040B0DC - 4`) addressing both fields. The automatic alias repair (2026-12-03) tried 16 spellings; each that names the label changes the schedule. |
| `auto/game/main` | `fn_8009FB78` (1,832 B) is strict MATCH at 99.978%: retail loads `gPlayerPointers` at two sites, and the source names it at the first (three uses) but must keep `gPlayer1Pointer[1]` at the second, where the `gPlayerPointers` spelling costs the `r28` base and falls to 99.55%. All 64 spellings of the six uses were scored. Next: give the second site its own local (`struct main_player_s *p = gPlayerPointers[0];`) or a split declaration so it keeps the r28 schedule. The automatic alias repair (2026-12-03) tried 128 spellings; each that names the label changes the schedule. |
| `auto/nu3d/ngc/nurndr` | `fn_80024F68` is strict MATCH at 97.648%: retail cuts `lbl_803378CC` at `lbl_80337928` and `lbl_8033792C`. Merging the labels (size 0x71C0) breaks `nucamera` `fn_8002303C`, which names `lbl_80337924`; f32 stride arrays and a base-offset macro change the schedule. Next: declare the two cut words as their own externs in `nurndr` only and reorder the loads. The automatic alias repair (2026-12-03) tried 264 spellings, including one base-offset use per label for both labels; each that names the label changes the schedule. |
| `auto/gamelib/ngc/saveload` | `fn_800414F8` is strict MATCH at 99.895%: retail loads `lbl_8040A48C` and `lbl_8040A47C`, the low halves of two `u64` serials. Word assigns, a shifted `u64` and a union all move the `r9:r10` pair. Next: a `struct { u32 hi, lo; }` overlay read in retail order. The automatic alias repair (2026-12-03) tried 16 spellings; each that names the label changes the schedule. |
| `auto/game/podrace_5` | `fn_8014D7C8` is strict MATCH at 99.937%: retail names `lbl_80407300` inside `lbl_804072F4`, which C names. Next: a separate `extern` for the +0xC field with the store order kept. The automatic alias repair (2026-12-03) tried 16 spellings; the best, `ent = lbl_80407300` with `unk70C` rebased on it, reaches 156/158 with one `lis r23` scheduled late; each that names the label changes the schedule. |
| `auto/game/levels_3` | `KaminoEReset` is strict MATCH at 99.933%: retail loads `lbl_802DA6EC` inside `lbl_802DA6D8`; naming it in C drops the schedule to 126/150. Next: a pointer local to the +0x14 field. The automatic alias repair (2026-12-03) tried 77 spellings through the expanded `KAM` macro; each that names the label changes the schedule. |
| `auto/nu3d/ngc/ngc_video` | `fn_800350B8` is strict MATCH at 99.979%: retail loads `lbl_80407F8E`, the second half of the C-named `lbl_80407F8C`. Next: a separate `u16` extern for the half-word. The automatic alias repair (2026-12-03) tried 6 spellings; each that names the label changes the schedule. |
| `auto/nu3d/ngc/nuqfnt_ngc_2` | Four functions (732 B) are strict MATCH at 98.857–99.821%; their literals belong to one TU with `nudlistngc` and `nuqfnt_ngc`. Evidence: `lbl_80191CA4` is used by `nuqfnt_ngc` but sits inside `nudlistngc`'s data; the `0x80191D74` and `0x80191DD4` starts are 4 mod 8 while the range holds doubles at `DE8` and `E28`; a `VuMath.h` copy sits at `0x80191BBC`. Next: merge the three units into one TU over `.rodata` `0x80191BB0..0x80191E50` (the merged unit keeps asm `fn_8002B54C` and `fn_8002B978`). `split --promote` (2026-12-03) did not take it: `nudlistngc` and `nuqfnt_ngc` own no `.rodata`, `0x80191AC4..0x80191DD4` has no owner, and a TU start at `0x80191BB0` conflicts with the header copy at `0x80191BBC` (4 mod 8) while the range holds doubles, so the boundary needs retail evidence (a symbol map or the PC build's object order) first. |
| `auto/game/levels_7` | `split` cut `levels` at its six `VuMath.h` copies; `levels` … `levels_6` now match retail `.rodata` byte for byte. `levels_7` lacks 0x124 B of stripped data after its header; its only source function already matches, so no counted bytes wait on it. Next: a placeholder for the stripped words if a later function needs them. |

## Pitfalls seen

- **Preprocessor directives and local macros:** leave `#define`/`#undef` in
  place when hoisting (`order` warns on `#undef` before `#define`, and moving
  a function below another function's local `#define` can break `@sda21` loads;
  put `#undef` right after the owning function). A `#define` used once moves
  with hoisted declarations (keep `_STDARG_H` above `#include "va-ppc.h"`).
- **Public `inline` functions:** defined before a caller, they get inlined even
  with `__attribute__((noinline))` (`order --inline` reports such callers).
- **4-mod-8 ranges with doubles:** never pad around them; the boundary is
  wrong.
- **Short constants (≤8 B):** ProDG routes them to `.sdata2`; force them into
  `.rodata` with `__attribute__((section(".rodata")))`.
- **Placeholders and `literals`:** replace legacy filler stubs
  (`unk_ADDR_stub`) with retail words or real strings (check the first word;
  names can be 4 B off). Running `literals` when placeholders already cover C
  pools duplicates pools—trim/cut placeholders from a word-level diff instead.
  `literals` reads `build/GL5E4F/obj/UNIT.o` and refuses after a boundary move
  until `bash build.sh` rebuilds it.
- **Cross-piece prototypes and K&R calls:** `split` emits prototypes for calls
  across pieces (without one, implicit `int` changes `u32` return conversions)
  and keeps duplicate-form declarations (like K&R `memset();` for `crclr cr1eq`)
  in place. `order` hoists shared/forward declarations and adds missing
  callback prototypes.
- **Asm-only pools and extern-read words:** code at 100% that references an
  asm-only function's pool still needs a placeholder at the asm function's
  `.text` position (move `asm-pools` output if another function's strings sit
  between them). Words C reads via `extern f32 lbl_ADDR[]` stay in `asm-pools`
  because C does not emit them.
- **Strings emitted ahead of pools:** retail can emit file-level strings or a
  later function's string ahead of earlier pools; reproduce with named
  file-scope `static const char` arrays at those positions and shrink covering
  `symbols.txt` string symbols.
- **Per-function pool ordering:** a dead local initializer (e.g. `f32 x = 0.0f;`
  at function top) can emit a constant earlier in the pool. If GCC still emits
  pool entries out of order, or if switching from an extern label to a literal
  changes hoisting across a loop, keep the `extern const f32 lbl_X[]` for code
  uses and place a `section(".rodata")` definition (with `__asm__("lbl_X")`
  when needed) at the retail offset.
