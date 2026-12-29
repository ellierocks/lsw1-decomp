# C matching

Reference for the ProDG/MWCC toolchains, coding conventions, search tools,
ProDG idioms, strict verification semantics and unit promotion gates. For the
normal matching loop, read [matching quickstart](matching_quickstart.md).

A function can be **VERIFIED** without its unit being **PROMOTED**. Symbol
names and partial instruction scores do not measure promoted code.

## Toolchain

LSW1 GC game and Nu2 code use **SN Systems ProDG (GCC)**. The linked Dolphin
SDK libraries use CodeWarrior **GC/1.2.5n** compiled with dolsdk2004 release
flags (`tools/sdk_probe.py`, `score_fn.py --compiler sdk`). CrashWOC uses
CodeWarrior: its algorithms and types are donor evidence, but its compiler
flags and register allocation do not transfer.

`tools/prodg_cc.py` drives preprocessing, ProDG `cc1`, `powerpc-eabi-as` and
DTK ELF fixup. Configure a comparison object in `configure.py` with the pinned
`PRODG_VERSION` and `cflags_prodg`:

```py
Object(NonMatching, "numath/foo.c", compiler="prodg", compiler_version=PRODG_VERSION, cflags=cflags_prodg)
```

`NonMatching` compiles for comparison while keeping the retail split object
linked; files under `work/` are not compiled automatically. `Matching` selects
the compiled object for the final link.

### Compiler audit and RTL diagnostics

The compiler audit, RTL dump instructions and SN GCC v1.79 evaluation live in
[compiler evaluation](compiler_evaluation.md). The pin stays ProDG 3.9.3
(`cc1.exe`, v1.76).

### Per-TU flag investigations

Treat a flag difference as a hypothesis until equivalent drafts strictly match
and existing matches in the same unit remain matches. Scheduling changes order;
optimization changes instruction selection and frames; frame-pointer use needs
a stack-derived base, not merely `r31` accesses. Calls returning state in CR0
or an inherited private register may identify assembly instead. Common-data and
SDA hypotheses also require declarations, sections and relocations.

Use `tools/compare_prodg_cc.py` for isolated flag searches:

```sh
python3 tools/compare_prodg_cc.py --source path/to/probe.c --out work/flags-run \
  --variant 'nosched:flag=-fno-schedule-insns;flag=-fno-schedule-insns2'
```

Both `compare_prodg_cc.py` and `score_fn.py` default to shared `-O2` and do not
inherit per-unit overrides automatically; pass candidate options explicitly and
use the configured ninja object for acceptance. Inspect the wrapper's actual
`cc1` arguments, especially `-G` routing.

Once confirmed, install a replacement per-object `cflags` list in
`configure.py`, regenerate, strict-verify every changed and previously matched
function (`verify_fn.py NAME --unit UNIT --build --strict-symbols`), confirm
unrelated units' compile commands/objects did not change, and run the full
build, linked-range/DOL check and progress report. Keep `NonMatching` until
promotion gates pass. Record rejected flag searches in an evidence note rather
than a speculative override. See
[podrace results and override wiring](build_config.md#per-tu-prodg-flags).

## Coding conventions

- Function names: `Nu{Subsystem}{Verb}` (engine), `Action_*`/`Condition_*`
  (dispatch).
- Struct tags: `nu{name}_s` (engine), `NU{NAME}_s` (game).
- Fields: `camelCase`; error strings: `str_FunctionName_Description`.
- Four-space C indentation; follow surrounding code.
- No comments in decomp source unless explaining a subtle match constraint.

## Select and prepare

See [matching quickstart](matching_quickstart.md#2-draft-and-inspect)
for task-pack and draft commands. Donor evidence rules:

- **OpenSaga / CrashWOC / Mac:** `ls1_task_pack.py` writes
  `work/NAME/donor_evidence.md`. Inspect listed source leads and relevant
  callees/keywords against GC before drafting. The first game/Nu2 hillclimb
  attempt requires `--donor-note` (inherited for that donor revision; when
  OpenSaga has no hit, `hillclimb.py` records that limit itself; SDK units are
  exempt). Carry conclusions into the PR or plateau handoff and record reusable
  GC facts in headers/evidence docs. See
  [OpenSaga workflow](symbol_donors/opensaga_matching.md#end-to-end-workflow).
- **Japanese PC build (`jp_x86.s`, `jp_ghidra.c`):** 32-bit MSVC x86 from the
  shared `cache-pc` batch ([PC builds](research.md#pc-builds)). Useful for
  branch-heavy code, switches, unknown globals/constants and suspected inlines;
  skip for straight-line leaves and never transfer types, offsets, frames,
  calling convention or register use. Check the pair's audit header first:
  `weak` or inferred pairs need call/constant checks against GC (and have no
  `jp_ghidra.c`). In `--donor-note`, record the x86 address, pairing method,
  GC-confirmed facts and differences (or `"JP pair not read"`).

## Measure and iterate

### Hillclimb ledger

```sh
python3 tools/hillclimb.py try NAME --unit UNIT \
  --source src/UNIT.c --source src/UNIT.h \
  --hypothesis 'one falsifiable change' \
  --donor-note '<inspected paths; GC-confirmed facts; differences or lookup limit>'
python3 tools/hillclimb.py status NAME --unit UNIT
```

- `--source` snapshots edited files; it does not choose what is compiled. Use
  `--candidate scratch.c` (full unit) or `--body work/NAME/body.c` (single
  definition spliced into a temporary copy of the unit) to score and record an
  unapplied experiment without editing `src/`. Include edited headers with
  `--source`.
- Records are immutable numbered JSON files under `work/hillclimb/<identity>/`
  (identity includes function, unit and optional `--compiled-symbol`). Confirm
  no writer is active before clearing a stale `.lock`.
- Lexicographic ranking favors strict matches, fewer differences, smaller
  instruction-count deltas, more exact instructions and fewer unverified
  references. Defaults: `--max-attempts 40`, `--patience 8`, `--timeout 120` s
  (errors and timeouts count). `PARK` marks exhaustion under those settings;
  adjust budgets on the same ledger when further search is warranted.
- Config, symbol/split or verifier hash changes block new attempts on an old
  ledger; start a new `--ledger` when verification context changes.

### Draft and preprocessing caveats

Interactive drafts and sweeps share assembly preprocessing and macro repairs
(default condition-bit aliases qualified for m2c, floating `cror` preserved,
absolute `@ha/@l` globals arrayized with byte offsets). Still verify m2c's
pointer strides, access widths and call arguments against target assembly: a
guessed pointer type can scale `p += 4`, and a guessed prototype can invent an
argument. Indirect calls use unspecified arguments only when every call site
has a nearby `crclr`/`crset cr1eq`; mixed sites need manual review. For
recurring ProDG code shapes (such as store-in-both-arms vs hoisted temporaries
and `const` `.rodata` externs), see [ProDG source idioms](#prodg-source-idioms).

### Mismatch classes

```sh
python3 tools/mismatch_classify.py NAME src/UNIT.c [--body work/NAME/try.c] [--json]
```

Classifies the first divergent verifier window as `scheduling` (check
independent statement order), `register` (check live ranges), `abi` (check
argument setup and return use) or `abstain` (unresolved mappings, competing
explanations or unsupported instructions). `--json` includes every window, two
rows of context on each side and a register-ignoring alignment (zero-based,
end-exclusive bounds). Acceptance still requires
[strict verification](#verifying-a-candidate).

### Store and load order search

When only the order of independent stores or loads differs, search orderings
with `order_search.py`. Either use `--auto` (detects runs of two or more plain
assignments at any brace depth, stopping at calls, updates, scalar dependencies
and repeated lvalues; check memory aliasing manually) or mark blocks in a
scratch file or `--body` draft:

```c
void fn_800127D8(struct fn_800127D8_outer* o)
{
    struct fn_800127D8_inner* p = o->inner;
    /* order: decl */
    /* order: begin */
    p->f8 = 0;
    p->f14 = -1;
    p->f20 = -1;
    /* order: end */
}
```

```sh
python3 tools/order_search.py NAME src/UNIT.c --body work/NAME/try.c --auto
python3 tools/order_search.py NAME work/NAME/order.c --const-locals
python3 tools/order_search.py NAME work/NAME/climb.c --climb --budget 1500
```

- Exhaustive search permutes each `begin`/`end` block independently, stops on
  the first strict `MATCH`, and refuses spaces above `--limit` (default 5040 =
  7!; `--dry-run` prints the count). With `--auto`, a product over `--limit`
  keeps the run nearest the first mismatch.
- `--const-locals` (exhaustive only) tries one shared `s32` local per constant
  assigned as a whole RHS twice or more, declared at `/* order: decl */` (or
  the enclosing brace).
- `--climb` handles blocks over 7 statements by hill-climbing single-statement
  moves with random restarts (default `--budget 2000`, `--seed` varies
  restarts, never rescores an order).
- Output goes to `work/order_search/NAME/best.c` (with `--body` or `--auto`,
  just the definition plus the body's own externs, ready for
  `score_fn.py --body best.c --apply`).
- `order_search.py`, `variant_search.py` and `sweep.py` compile stripped units
  without other functions' bodies (`tools/fast_unit.py`) after verifying parity
  on the seed; every match and the best variant are rescored on the full unit
  (`LSW1_FULL_UNIT=1` disables stripping).

### Variant search

```sh
python3 tools/variant_search.py NAME src/UNIT.c [--body work/NAME/try.c] [--dry-run] [--max-changes 2]
```

Tries cheap rewrites fewest-changes first without markers: leading local
declaration order, `x = c ? a : b;` vs `if`/`else`, signed/unsigned integer
widths (`s32`/`u32`, 16- and 8-bit) on parameters and locals, extra `case K:`
arms on `default:` for switch-tree balance, wrapping braced `if` statements in
`do { ... } while (0)` (adds loop notes that shift register choice and load
placement), and `volatile` on address-taken locals.

Spaces over `--limit` (default 2000) truncate to the fewest-change variants.
Single-option rewrites run before declaration permutations, and individually
failing rewrites are dropped from combinations. Output goes to
`work/variant_search/NAME/best.c`; port and accept with
`verify_fn.py --build --strict-symbols`.

### Pattern library

Look up which C produces an unfamiliar ProDG instruction shape in already
matched code from two corpora:

- **re4**: matched RE4 GameCube decomp (~15,700 functions, C++ game code + SN
  newlib C, `-O0` sound units skipped), cloned at `~/.cache/lsw1/donors/re4`
  (override with `LSW1_RE4`).
- **lsw1**: this project's 100%-objdiff ProDG functions (MWCC SDK excluded).

`build` compiles both corpora with the pinned v1.76 `cc1`/`cc1plus` plus
`-gstabs` (verified not to alter instructions) and disassembles with `dtk`.
Rebuild the `lsw1` corpus after sprints add matches. Keep donor sources and
index local.

```sh
python3 tools/pattern_library.py build
python3 tools/pattern_library.py similar NAME --source
python3 tools/pattern_library.py window NAME --at 0x80138F04
python3 tools/pattern_library.py window --seq "lwz;cmpwi;beq;lbz;extsb"
python3 tools/pattern_library.py show re4:game/cam_ctrl.cpp:IsChangeCamera__13CameraControl
```

- `similar` ranks whole functions by mnemonic 3-gram overlap and operand-shape
  similarity (useful for control-flow skeletons).
- `window` finds the longest corpus runs matching `--len` instructions around
  `--at` (typically the first mismatch address) and prints their source lines.
  Hits are idioms to test, not identity evidence; RE4 matched on native v1.79
  `cc1plus`, so a few `-mfast-cast` conversions differ by a dead `mr`.

### ProDG source idioms

Confirmed ProDG 3.9.3 codegen shapes:

- **Store in both branches:** `v = A; if (f()) v = B; g = v;` hoists `A` into a
  callee-saved register across the call; retail usually writes
  `if (f()) g = B; else g = A;`. Storing through a local pointer vs directly to
  a global can also swap `r9`/`r11` on a merged final store.
- **Two-state locals:** `if (...) a = 1; else a = 0;` differs from initializing
  `a = 0;` and setting `a = 1;` in one branch (which can emit `srwi` sign-bit
  code).
- **Rodata `const` and CSE:** declare `.rodata` float externs `const` when
  retail hoists a load out of a loop or across stores/calls (`extern const f32 lbl_X[]`),
  and plain `extern f32` when retail reloads after stores. For mixed behavior
  in one block, use a block-local `f32 zero = lbl_X[0];`.
- **Callee-saved constants and early loads:** a constant kept in a callee-saved
  register across a call is a local (assigned after the call for floats, before
  for ints, or initialized at declaration). Preloading operands into locals
  before a branch moves loads earlier.
- **Float barriers:** `asm("" : "+f"(x));` after a float assignment stops ProDG
  from folding or moving it.
- **Store order:** write independent stores in target order (retail sometimes
  stores `v[1]` before `v[0]` or `s[2], s[1], s[0]`). Two adjacent independent
  stores can also emit reversed relative to source order; swap them when
  relocations are swapped.
- **Empty function with a frame:** `stwu r1, -N(r1); addi; blr` comes from an
  unused `volatile s32 pad[(N - 8) / 4];`.
- **Struct/member-array indexing vs base+offset:** `mulli` + `add` +
  `lha 0x14(rN)` comes from `((T *)base)[i].field`; raw `base + i*K + off`
  folds the offset into the address. Taking an element pointer first
  (`T *p = &arr[i]; p->field`) gives `add` + `lbz off(rX)`, whereas direct
  `arr[i].field` gives `lbzx`. An embedded struct base `addi rX, rBASE, 0xN`
  followed by `0x0(rX)` comes from reading through a pointer to that sub-struct.
- **Globals and pointer locals:** naming a global directly at each use avoids
  caching it in a callee-saved register across calls and gives CSE'd
  base+offset constants. Block-scoped pointer locals (`{ s32 *sp = lbl_X; }`)
  reproduce `addi r31, r9, lbl_X@l; mr r3, r31`. Occasionally an otherwise dead
  pointer assignment at the start of a block (`fo = lbl_X;`) reproduces an
  early address copy.
- **Index loops vs walking pointers:** indexed `arr[i]` loops give signed
  `cmpw` / `lwzx` + `subic.` countdowns where walking pointers do not.
- **Operand order and call-result locals:** swapping the operands of a
  local-plus-global addition can change allocation and scheduling. A separate
  local for a call result (`m = f(obj);`) adds a callee-saved register.
  Splitting `if (a && b && d < r*r)` into a nested `r = ...; if (d < r*r)`
  adjusts compare placement.
- **Prototypes, variadic calls and float arg position:** a wrong callee return
  type (`void` vs `s32`) shifts caller scheduling; check the callee epilogue.
  m2c omits unread arguments (`pad_signature` in `sweep.py` pads missing GPR/FPR
  args separately). `crclr`/`crset cr1eq` before `bl` means an unprototyped or
  variadic call (`memset();`, `sprintf(char *, const char *, ...)`, or casting
  through `T (*)()` if a header prototypes it). An unexplained `mr r4, r5`
  before a call can mean a hidden extra int argument. Float parameter position
  among int parameters changes evaluation order and scheduling (`float_blocks`
  in `sweep.py`).
- **Packed bitfields:** `mfcr` + `extrwi` after `lbz` + `andi.` comes from a
  `u32` bitfield in `__attribute__((packed))`; a plain `u8` test emits `xori`
  + `extrwi`.
- **Signed byte ranges:** `x >= 5 && x <= 8` on `s8` compiles to `addi; cmplwi`
  without `extsb`.
- **Float compare without `cror`:** `if (!(a < b))` emits `bge`/`ble` without
  `cror`; `if (a >= b)` emits `cror` + `bso`.
- **Volatile callbacks and out-params:** reloading a callback after a `NULL`
  test needs a `volatile` function-pointer member. An out-parameter passed by
  address to several calls stays in a callee-saved register if typed as a 4/8 B
  scalar, but recomputes `addi rN, r1, 8` when declared at its real struct size
  (e.g., 12-byte `NuSpecialFind` result).
- **Short-lived load then callee-saved copy (`mr r30, r4`):** give the initial
  load its own local and assign the long-lived variable inside the branch.
- **Inline helpers and control flow:** a `static inline` helper evaluates
  arguments before its body (reproducing early `lis`/`addi` pairs) and can
  introduce a second stack slot for its own local (read `tmp.x` directly rather
  than via pointer). Returning `end - 1` from an inline helper and adding `+ 1`
  in the caller preserves a `subi; addi` pair. Early `if (...) { call(x); return 1; }`
  chains cross-jump into one tail differently from a `goto`; a `goto` after
  `return 1;` places a `return 0;` block out of line. Duplicating an `else`
  assignment in a nested `if` can preserve a re-`lis` that `a && b` merges.
- **Paired-single asm:** use `NuVecAddPS`/`NuVecSubPS` from `numath/nuvec_ps.h`
  (numeric register syntax inside `asm volatile`).
- **Data placement:** explicit `= 0` globals land in `.sdata` (≤8 B) or `.data`
  (>8 B); unreferenced statics are emitted in definition order; top-level
  `__asm__` aliases can export `lbl_` names when `symbols.txt` keeps them.

### decomp-permuter

```sh
python3 tools/permute_setup.py NAME [--source FILE | --body FILE] [--force]
python3 tools/permute_setup.py NAME --run -- --stop-on-zero --best-only
```

`bootstrap.sh` fetches the pinned permuter (`DECOMP_PERMUTER` overrides).
`permute_setup.py` writes `work/permute/NAME/` with preprocessed `base.c` (best
hillclimb snapshot or unit source), `target.o`, `compile.sh`, `settings.toml`
and `permute.json`. `--run` compiles and scores in-process
(`tools/permuter_shim/lsw1_in_process.py`) when parity with `score_fn.py`
holds; `compile.sh` + `tools/permute_objdump.py` are the fallback. Score 0
means `score_fn.py` reports a strict `MATCH`.

**Focus the search:** keep existing markers in `--source`/`--body`:

```c
/* permute: begin */      /* randomize these lines only */
...
/* permute: end */
/* permute: lineswap */   /* reorder whole lines only */
...
/* permute: end */
```

With no markers, setup locates the innermost compound statement containing the
first mismatch using `cc1 -gstabs` (only when words match `-O2`) and wraps it.
`settings.toml` lowers `perm_temp_for_expr = 5` to curb junk temporaries.
Fix structural mismatches (instruction count, <90% exact) and clean up m2c
names (`temp_r3`, `var_f31`) before running. Use `order_search.py --climb` for
pure statement-order blocks.

Minimise winning `work/permute/NAME/output-*` diffs by hand, port into
`src/UNIT.c`, and accept only with `verify_fn.py NAME --build --strict-symbols`.

**Persistent queues (only when Ellie asks):**

```sh
tools/permute_long.sh [--unit NAME] [--total HOURS] SLOTS HOURS_PER_TARGET TARGET...
python3 tools/permwatch.py [--farm] [--once --details] [--targets NAME]
python3 tools/permute_review.py NAME [OUTPUT_DIR]
```

`permute_long.sh` starts a `systemd-run --user` unit (`lsw1-permute`) with a
`sleep:idle` inhibitor (never use `setsid`/`nohup`). Targets go to
`work/permute/backlog.txt` (`--add` appends to a running queue; `--dry-run`
previews; `--rerun` retries `output-0*`). `systemctl --user stop <unit>` stops
jobs cleanly, writes `queue_summary.txt` and preserves unstarted targets.
`permute_backlog.py --slots S --hours H --per P` sizes the backlog from
`work/sweep/results.json`. `permute_review.py` diffs body and top-level
declarations (a prototype return-type change alone can be a real match) and
flags `void *` arithmetic, dropped `volatile` and uninitialized reads.

**Opt-in model suggestions for plateaued farm targets:**

```sh
export LSW1_FARM_SUGGEST_CMD='claude -p --bare --model haiku --tools ""'
python3 tools/farm_suggest.py NAME --farm "$(python3 tools/shared_work.py)/permute-farm"
```

Never runs unless `--model-cmd` or `LSW1_FARM_SUGGEST_CMD` is set. The command
reads the prompt on stdin and prints `--candidates` replacement definitions
(default 8, max 10; whole files with `--whole-file`) delimited by
`===CANDIDATE n===` and `===END===`. Improving candidates are saved under
`NAME/suggest/bases/` and `output-SCORE-N`; rounds, prompt size and timeout are
bounded.

## Verifying a candidate

Prerequisite: `bash tools/bootstrap.sh` and `bash build.sh` once.

```sh
python3 tools/verify_fn.py NuRandInt --strict-symbols
python3 tools/verify_fn.py NuVecScale --unit numath/nuvec --build --strict-symbols
python3 tools/verify_fn.py Foo --object work/Foo/source.o
python3 tools/verify_fn.py Foo --json
```

Pass `--compiled-symbol <name>` when the compiled symbol differs from the
target name. Always use `--strict-symbols` for acceptance.

Per instruction, `verify_fn.py` checks the 32-bit word (relocation fields
masked) plus each relocation's type, symbol and addend. Branches leaving the
function without a relocation are resolved to symbols. Target object bytes are
checked against the retail DOL, and referenced `.rodata`/`.sdata2` constants
are compared against retail bytes at the instruction's load/store width.

Exit codes: `0` match, `1` mismatch, `2` error (missing/stale object, build
failure, inconsistent target), `3` unverified references (`--strict-symbols`).

| Verdict | Meaning |
|---|---|
| `MATCH` | Code identical; every reference verified by name, `symbols.txt` address or data bytes. |
| `MATCH (unverified references)` | Code identical, but some referenced symbols could only be mapped by consistency (swapped unit-local `.bss` symbols still `MISMATCH`). |
| `MISMATCH` | Any word, relocation, length or constant differs. |

Without `--object`, `ninja -n` checks freshness (`--build` rebuilds;
`--allow-stale` skips).

Limitations (what `MATCH` does not prove):

- Only the named function's code and relocation-referenced data (at the width
  of the first load/store, ≤8 B) are checked; section layout, alignment,
  section choice (`.sbss` vs `.sdata`) and linker ordering are not.
- Two separate candidate literals sharing one retail symbol fail (mapping is
  one-to-one).
- Address-taken data (`addi rX, sym@l`, SDA21 `li`) and `.bss` have no load
  width or retail bytes and stay unverified unless proven at unit/object level.
- Post-link properties (SDA bases, final addresses) are verified by objdiff and
  the relinked DOL.

Regressions: `tests/test_verify_fn.py`.

## Promotion

1. Rebuild and run `verify_fn.py --build --strict-symbols` (or
   `verify_unit.py UNIT --build --functions`) for **every function in the unit**.
   Resolve unverified names with address, type and data evidence.
2. Verify raw bytes of every owned section and all relocation offsets, types,
   addends and section-relative targets against the DTK target object (data
   placement, initializers, alignment, visibility).
3. For a partial assembly replacement, plan the split with
   `python3 tools/asm_function_slice.py <name>` (`--write` emits slices only;
   review and wire `splits.txt` deliberately, only with binary evidence).
4. Mark the unit `Matching` in `configure.py` and run `bash build.sh`, which
   verifies linked units via `dol_compare.py --linked-units`. Confirm no
   regressions in the report or whole-image comparison.
5. Record target addresses, verification commands, promoted bytes/functions,
   report delta and remaining limits in the PR.

A unit's compiler version is identified, not tuned: a per-unit `mw_version`
override requires codegen no source reproduces under the default, keeps all
existing strict matches in the unit, matches how the library shipped, and
records the versions tested (see
[HVQM4 override](sdk_import.md#per-unit-compiler-override-gc125)).

### SDK complete-section gate

Run `python3 tools/verify_unit.py UNIT --build` alongside strict verification
of every retained function. It compares all allocated section extents,
nonrelocated bytes, canonical relocations (local targets via split bases,
external via unique symbols), retail bytes and encoded destinations. `.bss` /
`.sbss` is proved by layout ([BSS layout policy](build_config.md#bss-layout-policy));
unexplained gaps or extra symbols fail closed.

`verify_fn.py` uses the same proof for address-taken local tables, or falls
back to per-object verification when mine's sized `STT_OBJECT` symbol matches
`symbols.txt`'s size and retail bytes (including `R_PPC_ADDR32` pointer tables
whose pointees verify the same way). See [SDK import](sdk_import.md).

### Object and linked-range checks

```sh
build/binutils/powerpc-eabi-objcopy -O binary -j .text build/GL5E4F/obj/UNIT.o /tmp/target.bin
build/binutils/powerpc-eabi-objcopy -O binary -j .text build/GL5E4F/src/UNIT.o /tmp/source.bin
cmp /tmp/target.bin /tmp/source.bin
build/binutils/powerpc-eabi-readelf -r build/GL5E4F/obj/UNIT.o
build/binutils/powerpc-eabi-readelf -r build/GL5E4F/src/UNIT.o
python3 tools/dol_compare.py build/GL5E4F/main.dol orig/GL5E4F/sys/main.dol --linked-units
```

Repeat `objcopy`/`cmp` for `.sdata` and every other owned section; compare
resolved section-relative relocation targets. `--linked-units` reads complete
units from `objdiff.json` and ranges from `splits.txt`
(`tests/test_dol_compare.py`).

## Remaining link differences

The current linked image built with the retail SN ProDG linker and explicit
section/SDA bases has **zero differing bytes** ([SDK import](sdk_import.md)).
Do not silently substitute `mwldeppc` for the SN linker: `mwldeppc` previously
retargeted `.sdata2` references to `r2` instead of retail `r13` (`0x8040FA40`)
and emitted different `__start` `r2`/`.sbss` constants. `build.sh` requests
`main.dol` explicitly; see [build configuration](build_config.md) for CFA and
startup relocation constraints.

## Discovery tools

- `next_target.py`: ranks unmatched functions in split units (claimed item by
  default; `--all` for global).
- `ls1_task_pack.py NAME --out-dir work`: assembly, context and donor evidence.
  Archived packs in [docs/history/task_packs](history/task_packs/index.md) may
  have stale names; resolve by address in `symbols.txt`.
- `crashwoc_code_queue.py /path/to/crashwoc-decomp --include-norm`: donor queue
  from `symbol_donors/nu2_fn_matches.tsv` (normalized hits require full
  verification).
- `sdk_probe.py --sdk /path/to/dolsdk2004 --all --tsv work/sdk_probe.tsv`:
  compiles dolsdk2004 units with MWCC 1.2.5n, anchors to retail and classifies
  each function (`MATCH`, `UNVERIFIED`, `CODE_SAME`, `MISMATCH`, `NO_ANCHOR`,
  `ERROR`).
- `matching_progress.py`: objdiff report (`functionRelocDiffs=all`, strict
  relocation checking).
- [Research](research.md): symbol lookup, donor provenance, Ghidra/REA and RAM
  dumps.
