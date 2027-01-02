# Tooling survey

2026-11-30. Research only: no tool or compiler change. Ranked by the
[ranking rule](workflow_gaps.md#ranking-rule): distance of the metric from its
target, times the share of child time the change touches, then cheaper work.
Matched bytes are the outcome. A change `workflow_metrics.py` does not read
sits below the logged metrics. Figures below were read from this machine's
shared sweep, the main checkout's `build/GL5E4F/report.json` and
`build/pc_analysis/gc_pc_anchors.tsv`, and the shared permuter farm. Nothing
there was modified.

## What the evidence says now

The open-gap table still leads with 131 functions (131,080 B) that had no C
file on 2026-11-12 ([sweep blockers](sweep_blockers.md), sweep of `4edd1ea`).
That cause is stale. The ten units named there all have C now. In the current
objdiff report, 36 of their functions match (9,688 B). 73 still score 0%
(108,592 B), almost all of it `auto/game/config` (17 functions, 57,012 B) and
`auto/game/force` (40 functions, 31,796 B). `nugraph_2` and `HVQM4PlayerEx` are
fully matched. The shared `work/sweep/results.json` is the 2026-11-10 run
(1,449 rows, mtime 2026-11-10): it has no `config` or `force` row, so those
units have never been drafted by the sweep that [kickoff](sprint_workflow.md#kickoff)
treats as current.

Gap 9's baseline was 203 strict-only functions (54,460 B). A fresh
`matching_progress.py --strict-gap` on this build is 432 functions (214,732 B).
The report's 99–100% band is 405 functions (209,440 B). That band is an upper
bound: it includes near misses and the strict-only formatter cores.

`score_fn` latency is already 0.1 s median in `opus-gapfix-2026-11-13`,
`opus-batch-2026-11-13` and `sol-batch-2026-11-13`
([workflow metrics](workflow_metrics.md)). Gap 13's own note stands: hypothesis
quality limits a pass. The best logged yields are 14,481 B/h (structural brief)
and 13,781 B/h (`sol-batch-2026-11-13`), against 374 B/h for the short passes.

The permuter farm (`tools/shared_work.py`, 90 function directories, one queue
log) has finished 212 runs and 79.3 slot-hours. 11 runs reached permuter score
0 (4,516 B of symbol size, starting scores 120–510). 48 of 50 scored functions
improved, median drop 350 among the 37 that improved without matching, and 181
of 212 finishes hit the stall gate at about 20 minutes (`rc=125`). No unfinished
farm function has a best score under 100; 16 sit between 105 and 200.
`workflow_metrics.py` does not read these logs.

Of 990 PC pairs, 497 audit as `supported`. 292 of those are still at objdiff 0%
(337,356 B). Held-out string pairs re-derive at 441/444
([PC builds](research.md#pc-builds)). PC struct offsets stay on the PC side.

## Ranked changes

| Rank | Change | Metric | Evidence of gain | Cost | Risk | Tokens |
|---:|---|---|---|---|---|---|
| 1 | Sweep the units missing from the 2026-11-10 results, `config` and `force` first | matched bytes (sweep), gap 8 | 73 functions / 108,592 B at 0% now have C and a typed context; the first sweep matched 183 functions / 13,608 B in under ten minutes ([sweep history](phase3_batches.md#sweep-history)). The 2026-11-10 rerun, on units already swept, added 2 matches | S | low: same oracle and split boundaries; a cold sweep is about 1,000 s (gap 7) | no |
| 2 | Put the supported JP PC decompile in the task pack | matched bytes per child-hour | 292 supported pairs / 337,356 B at 0%. Pairing audit is in [research](research.md#pc-builds). Packs now copy `jp_ghidra.c` from one `cache-pc` pass; weak and missing pairs add nothing | M | a supported pair can still be the wrong body; offsets must not be copied | yes, when a child reads the decompile |
| 3 | Finish `.rodata` literals the way `float_literals` finished floats | promoted bytes, gap 9 | Done as a repair, not a promotion. `float_literals` now rewrites strings and doubles that `carve` confirms. nustring's pool order is file-scope strings, then `fn_800077E8`, then stripped pools; the range starts 4 mod 8, so the double lands 4 bytes late and the trial was reverted. Promoted: 0 functions / 0 B. Fresh strict-only count: 432 functions / 214,732 B. The 99–100% band is 405 functions / 209,440 B | M | a mis-classified pool byte would move a literal; `rodata_layout.py` classifications are leads | no |
| 4 | Score an m2c `--stack-structs` draft and keep it only when it scores higher | exact-instruction gain | Sweep uses `--valid-syntax` and `--context` only (`tools/sweep.py`, target `ppc-gcc-c`). The pinned m2c (`c632946`) already has the flag. Same keep-the-better pattern as sized derefs, which improved 186 drafts and worsened 49. Blocker class `draft:sp-local`: 478 functions / 467,688 B, of which 9,620 B are already ≥80% | S | a stack struct whose size misses the frame makes m2c error; the unsized draft remains | no |
| 5 | On the farm, cut `perm_temp_for_expr` and focus the first differing block | matched bytes, unlogged | Done in `permute_setup.py`. GCC's default `perm_temp_for_expr` is 100 of 273; on the pinned permuter (`8556c81`) that pass was 0.49–0.55 of successful mutations on three farm bases (250 trials). The override is 5, which measured 0.05–0.08 on the same bases. Setup wraps the first block `score_fn.py --diff` disagrees on, or leaves the whole function when that block cannot be located. The 16 functions in the 105–200 band were re-measured with short bursts; see the note below | S | a real ProDG match may need a temporary, or a fix outside the focused block | no |
| 6 | Narrow the sweep score key to declarations the body can see | sweep latency, gap 7 | Opt-in `--narrow-cache`. On five `levels` functions an unrelated body edit rescores 5/5 under the whole-unit key (6.25 s) and hits 5/5 under the narrow key (0.28 s), with the same verdicts as `--no-cache`. A neighbour that does not compile still changes every verdict, so the default key stays the whole unit (gap 7) | M | a key that misses a visible declaration, or a neighbour body the compiler still has to compile, serves a stale score | no |
| 7 | Optional `objdiff-cli diff --format json` beside `score_fn.py --diff` | exact-instruction gain | Done. `score_fn.py --diff-json` prints the strict first `!!` row, then ranges from objdiff JSON. On 15 near misses the listing was 77,247 B and the compact text 10,281 B; the first `!!` row agreed 15/15. Wall time rose from 5.15 s to 8.39 s. See the note | S | an objdiff percent can pass while the strict verifier fails, which is gap 9; the flag does not replace `verify_fn.py --strict-symbols` | fewer on a long listing (about 19k → 2.6k tokens here) |

## Notes on each change

**1. Resweep.** No new scaffolder. `src/auto/game/config.c` defines 21 functions
and `src/auto/game/force.c` is 1,472 lines; both are wired as ProDG objects.
Kickoff already flags a stale sweep. Run `python3 tools/sweep.py` for those
units, then `sweep_report.py --json` against the 2026-11-10 results. Record
new strict matches as the before → after for gap 8.

**2. PC decompiles in the pack.** Generation is one `ghidra_decompile.py cache-pc`
pass for pairs whose audit column is `supported` (497 of 990); packs copy
`jp_ghidra.c` from that shared cache and do not decompile on their own. The pack
carries the x86 control flow and the strings. The matching brief already says PC
offsets do not transfer, and the pack header repeats that only control flow,
constants and strings are evidence. Mizuchi's published loop (m2c, then compile, then
objdiff, then permuter, then a sandboxed model) matched about 74% of a 60-function
GBA/N64 sample and got extra N64 matches from the permuter on model output
([Mizuchi](https://github.com/Graine25/mizuchi),
[the 60-function run](https://gambiconf.substack.com/p/can-llms-really-do-matching-decompilation)).
This repo already has that loop. The paired body for those 337,356 B is the
`cache-pc` decompile in the pack. A second Ghidra MCP would repeat the
REA server, which stays opt-in because its tool list costs every session
thousands of tokens ([Ghidra and REA](research.md#ghidra-and-rea)).

**3. Literals.** Extended `float_literals` to strings and doubles that
`rodata_layout.carve` classifies with no relocation hint, and confirmed
`nustring` before widening. The placeholder step was not widened: the confirmed
order needed the `0x8018D840` range start (applied 2026-12-01), and the other surveyed units are
not code-complete or disagree with retail `.text` order. `dtk dol diff` is
already the linked-ELF check in the ninja rule (`tools/project.py`); it does not
order a TU's pool. Result: [gap 9](workflow_gaps.md#9-strict-only-functions-wait-on-rodata-layout).

**4. Stack structs.** One extra m2c invocation per target, cached like the sized
deref draft, kept only on a better exact count. Measure with
`sweep_report.py --compare` on `draft:sp-local` and on frame classes. The ≥80%
slice is 9,620 B, so the expected yield is draft quality on that slice.
It leaves the 108,592 B of 0% code for the resweep and the PC packs.

**5. Farm weights and focus.** `permute_setup.py` writes `[weight_overrides]
perm_temp_for_expr = 5` (GCC's default is 100) and inserts `/* permute: begin */`
around the first block `score_fn.py --diff` disagrees on. The line map is a
`cc1 -gstabs` compile whose instruction words must match the plain `-O2` object;
otherwise the region stays the whole function. `compile.sh` strips `PERM_RANDOMIZE`
and `PERM_LINESWAP` when a focused `base.c` is compiled directly, which is how
`farm_suggest.py` scores a seed. The model-suggestion step itself is unchanged.
Farm bytes stay out of `workflow_metrics.py` until a cohort reads `queue*.log`.

The weight was measured on the pinned permuter, not chosen to match the 0.5 used
for IDO-only passes. At weight 100, `perm_temp_for_expr` was 0.552, 0.492 and
0.520 of 250 successful mutations on `fn_800A1EE8`, `fn_80006398` and
`NuPPLoadBuffer`. Weights 8 and 6 were still 0.06–0.10. Weight 5 was 0.076, 0.052
and 0.052. The 16 functions stuck at 105–200 after the stall gate were re-run
from those farm bases in temporary directories, 45 s and `-j 2`, with the old
settings and again with weight 5 plus focus. The permuter score did not move
in any burst. Iterations rose from 7,366 to 8,409 (+14%), and from 5,288 to
6,237 (+18%) on the 11 functions whose first disagreement sat in a nested
block. The other five stayed whole-function searches. `block` is a nested
compound statement; `function` is the fallback.

| Function | Focus | Score before | Score after | Iterations | it/s before | it/s after |
|---|---|---:|---:|---:|---:|---:|
| `NuGCutSceneSysPostBackgroundLoad` | block | 105 | 105 | 554 → 591 | 12.3 | 13.1 |
| `fn_8011C090` | block | 105 | 105 | 515 → 569 | 11.4 | 12.6 |
| `NuSpecialFind` | block | 110 | 110 | 418 → 580 | 9.3 | 12.9 |
| `DecStackHeight` | block | 110 | 110 | 523 → 593 | 11.6 | 13.2 |
| `NuFParGetWord` | block | 115 | 115 | 502 → 590 | 11.2 | 13.1 |
| `fn_800FC72C` | function | 115 | 115 | 349 → 317 | 7.8 | 7.0 |
| `fn_80126584` | function | 120 | 120 | 533 → 526 | 11.8 | 11.7 |
| `fn_80006398` | block | 135 | 135 | 458 → 551 | 10.2 | 12.2 |
| `GameObjectOrigin` | function | 135 | 135 | 285 → 337 | 6.3 | 7.5 |
| `fn_80107A6C` | block | 135 | 135 | 379 → 403 | 8.4 | 9.0 |
| `UpdateGameCameraShake` | block | 140 | 140 | 336 → 408 | 7.5 | 9.1 |
| `NuPPLoadBuffer` | function | 145 | 145 | 540 → 576 | 12.0 | 12.8 |
| `SetGadgetOn` | function | 145 | 145 | 371 → 416 | 8.2 | 9.2 |
| `PartStolen_Coin` | block | 155 | 155 | 524 → 667 | 11.6 | 14.8 |
| `fn_800A1EE8` | block | 160 | 160 | 670 → 783 | 14.9 | 17.4 |
| `Action_SnapToSockPosition` | block | 185 | 185 | 409 → 502 | 9.1 | 11.2 |

**6. Cache key.** Implemented as `sweep.py --narrow-cache`, not the default.
The whole-unit key still changes when any neighbour body changes, which is what
a direct `score_fn.py` run does if that body fails to compile. The narrow key
matches the direct score for a compiling edit, a visible declaration, an inline
body, and neighbour rodata on the five-function check in
[gap 7](workflow_gaps.md#7-sweep-runtime-and-cache-invalidation). It keeps a
stale MISMATCH when the neighbour body does not compile. Latency only; ranked
under bytes.

**7. JSON diffs.** `score_fn.py --diff-json` runs `objdiff-cli diff --format json`
([objdiff CLI](https://github.com/encounter/objdiff), pinned 3.6.1) on the retail
object and the candidate, then prints the strict verifier's first `!!` row and a
compact summary: mismatch ranges, a kind (opcode, register, immediate, branch,
relocation, symbol, insert or delete) and the first differing block. At most eight
ranges are printed. The raw JSON is the whole unit and is not shown. If objdiff-cli
is missing or fails, the flag says so and prints the `--diff` listing. Acceptance
stays `verify_fn.py --strict-symbols`. `permute_setup.py` and `farm_suggest.py`
still read that listing, because a focus region and a model prompt need every
strict row, and objdiff's alignment can pair a different mine instruction than the
`!!` row.

The 2026-11-10 sweep's 200 rows at ≥80% exact all strict-match on current source,
so they have no listing left to shrink. The sample is seven functions that the
current objdiff report scores at 80–99% and that `verify_fn.py` still calls
MISMATCH, plus eight farm bases whose best permuter score is 105–200. Farm
sources were the saved `source.c` files, read and compiled here with `--no-queue`.
Nothing under the shared farm or sweep directory was written. Bytes are the
listing or the compact text, not the score line. Tokens are those bytes divided
by 4. Times are one `score_fn.py` invocation each and include the compile.

| Function | Band | listing | compact | listing time | compact time | First `!!` |
|---|---|---:|---:|---:|---:|---|
| `fn_80012C44` | report 93% | 847 B | 573 B | 0.34 s | 0.41 s | same |
| `__cvt_fp2unsigned` | report 94% | 512 B | 584 B | 0.28 s | 0.34 s | same |
| `clipPortal` | report 95% | 8,306 B | 893 B | 0.35 s | 0.47 s | same |
| `NuFilePakLoadKey` | report 84% | 11,241 B | 806 B | 0.33 s | 0.43 s | same |
| `NuAnimCurve2CalcVal` | report 86% | 28,869 B | 868 B | 0.47 s | 0.62 s | same |
| `NuFileOpen` | report 92% | 11,791 B | 959 B | 0.45 s | 0.53 s | same |
| `NuFntPrintChar` | report 91% | 5,705 B | 927 B | 0.30 s | 0.41 s | same |
| `NuFParGetWord` | farm 115 | 764 B | 500 B | 0.28 s | 0.36 s | same |
| `fn_80006398` | farm 135 | 2,298 B | 803 B | 0.31 s | 0.39 s | same |
| `fn_8011C090` | farm 105 | 510 B | 412 B | 0.30 s | 0.45 s | same |
| `DecStackHeight` | farm 110 | 937 B | 541 B | 0.33 s | 0.50 s | same |
| `fn_800FC72C` | farm 115 | 1,430 B | 596 B | 0.48 s | 2.23 s | same |
| `fn_800A1EE8` | farm 160 | 681 B | 474 B | 0.34 s | 0.49 s | same |
| `NuSpecialFind` | farm 110 | 863 B | 500 B | 0.30 s | 0.36 s | same |
| `PartStolen_Coin` | farm 155 | 2,493 B | 845 B | 0.29 s | 0.40 s | same |
| **15 functions** | | **77,247 B** | **10,281 B** | **5.15 s** | **8.39 s** | **15/15** |

`__cvt_fp2unsigned` is the one compact text that grew: the listing is two
mismatched instructions, and the header is longer than the rows it replaces.
`fn_800FC72C`'s object is large, and one-shot JSON includes every symbol, which
is why that call took 2.23 s. A strict code match with unverified references
(`InitPickups`, exit 3) has no `!!` row; compact was 543 B against a 499 B
listing, so the brief keeps `--diff` for a short listing. The matching brief
uses `--diff-json` where the listing is the long one.

[decomp.me](https://decomp.me) scratches stay unwritten for ProDG units: `tools/project.py`
leaves the scratch block empty because that compiler has no preset. MWCC SDK
units can already emit one.

## Agent front-door review (2026-12-08)

Ellie asked for a fast-decomp-like tool for agents. fast-decomp is x86-64/arm64 only and
emits non-matching C, so the review covered the closer toolkits:
[Kintoun](https://github.com/thebabyhippo303/kintoun) and
[zkit-gcnx](https://github.com/zeroz41/zkit-gcnx), both GPL-3: ideas only, no code
copied. decomp.wtf is CodeWarrior-only and archived. The resulting
[agent session](agent_session.md) took:

- From zkit: one query layer behind both the CLI and MCP, a refresh on every request, and
  exact-shape twins (matched versus unmatched functions with the same instruction skeleton).
  It also took a "says / does not say" line for every answer.
- From Kintoun: the one-call function brief (`lookup`) and n-gram similarity for near
  twins.
- From fast-decomp: a resident session, a token on every answer with `changes_since`, and
  a generated agent brief.
- New: an append-only fact store with `proven`, `likely` and `asserted` statuses and
  required evidence.

Not adopted:

- Kintoun's compiler presets and objdiff loop. It has no ProDG GCC preset, and `score_fn.py`
  and `verify_fn.py` are already the oracle.
- zkit's SQLite index and link assumptions. Its CodeWarrior link model does not hold for
  ProDG, and an in-memory load is 3.1 s.
- Kintoun's mismatch classifier. The sweep blocker classes already cover it.

Twins were measured before being recommended: 1 exact (104 B) and 4 near (2,236 B) of 528
unmatched functions.

## Left out

- fast-decomp: x86-64 and non-matching, so it cannot move a strict-match metric.
- A model inside the permuter farm: in progress elsewhere. The 60-function
  Mizuchi run is the published evidence for that design, and it is not repeated
  here.
- [mwdiff](https://github.com/999sian/mwdiff): its mutation families target MWCC.
  Game code is ProDG GCC (`ppc-gcc-c`). The same limit as CrashWOC's CodeWarrior
  output.
- Loading [GhidraMCP](https://github.com/LaurieWired/GhidraMCP) or the REA MCP
  for every child. Headless `ghidra_decompile.py` already decompiles and lists
  xrefs. The MCP tool list is the cost research.md declined.
- Tuning `score_fn` past 0.1 s. At 4,790 variant scores the compile time is about
  ten minutes (gap 13), and the structural-brief yield came from types and
  layout.
