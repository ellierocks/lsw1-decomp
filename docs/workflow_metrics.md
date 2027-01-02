# Workflow metrics

Workflow changes have moved matching speed, so each change is measured: one number before
it and one after. `tools/workflow_metrics.py` computes eight metrics from the bench event
logs that matching already writes. [Improve the workflow as you
go](sprint_workflow.md#improve-the-workflow-as-you-go) says how a fix records its before
and after numbers; [workflow gaps](workflow_gaps.md) ranks the open gaps by the metric
each one moves.

![Structural brief vs short passes: matched bytes per child-hour 374 → 14,481 B/h (39×), exact-instruction gain 324 → 1,397 insn/h (4.3×), compile-error rate 69.4% → 4.1% (17×)](img/workflow_metrics.svg)

## Commands

```sh
python3 tools/workflow_metrics.py report                  # one row per discovered run
python3 tools/workflow_metrics.py report --since 2026-11-12T18:00-08:00 --json
python3 tools/workflow_metrics.py cohorts                 # cohorts in config/workflow_metrics.toml
python3 tools/workflow_metrics.py compare --svg docs/img/workflow_metrics.svg
python3 tools/workflow_metrics.py archive                 # keep logs past worktree cleanup
```

Logs are discovered in this checkout, every listed worktree, the sibling directories of
the worktree parent and `<bench cache>/events/` (`~/.cache/lsw1/bench/events/`). When
the same run id turns up in several places, the longest log is used.
`sprint_bench.py finish` archives the run's log there. `archive` copies every log it
finds, so run it before a cleanup day.

A **cohort** in [`config/workflow_metrics.toml`](../config/workflow_metrics.toml) is a
list of run segments. A segment is one run id, cut to an optional `[since, until]`
window when one checkout's log holds several agents' work, for example a child replaced
mid-run. A **comparison** names a before cohort and an after cohort, plus the metrics
to show.

## Sources

| Event | Written by | Fields |
|---|---|---|
| `start` | `sprint_bench.py start` (via `kickoff.py --start`) | `run_id`, `model`, `item`, `lane` |
| `score` | `score_fn.py` on every attempt, while a run is open, with or without `--no-queue` (from 2026-12-12) | `name`, `verdict` (MATCH, MISMATCH, ERROR), `exact`, `target`; from 2026-11-13 also `source`, `seconds`, `codegen`; from 2026-12-12 also `id`, `src`, `compiler`, `queue`, `phases`, `score`, `exit`, `stage`, lineage and `mismatch_class` |
| `cache` | `sweep.py` when it reuses a cached score verdict (no compiler call) | `name`, `verdict`, `exact`, `target`, `source` |
| `time` | `sprint_bench.py time LABEL -- CMD`, the finish build | `label`, `seconds` |
| `verify` | `sprint_finish.py`, one per queued function (from 2026-12-12) | `name`, `ok`, `bytes`, `provenance` (pre-existing, automated, manual, unlogged, failed) |
| `finish` | `sprint_finish.py` | `verified`, `new_verified(_bytes)` ([gap 10](workflow_gaps.md#10-verification-counts-were-mistaken-for-new-progress)), `parked`, `active_seconds`; from 2026-11-13 also `parked_names`, `deferred_names` |

The `score` fields work as follows:

- `source` is `manual` unless a tool set `LSW1_BENCH_SOURCE`: `variant_search`,
  `order_search`, `replay_candidates`, `sweep`, `sweep_report`, `retry_triage`,
  `permuter`, `hillclimb`, `kickoff_resume` and `float_probe`. Hand-written candidates
  (`manual`, `hillclimb`) make a win **manual**; every other source makes it **automated**.
- `seconds` is `score_fn.py`'s wall time; `phases` splits it into `compile` and `verify`.
- `codegen` is the first 12 hex digits of the SHA-1 of the compiled function's bytes.
  Two candidates with the same hash are one hypothesis to the compiler.
- `id` is a random 12-hex attempt id. Summaries and `workflow_metrics.py` count an id once,
  so a log merged from copies does not double-count.
- `src` is the first 16 hex digits of the SHA-256 of the exact compiled text. Replay
  reports and hillclimb ledgers store the full hash, which is what `reconcile` matches.
- `seed`, `parent`, `transform` and `origin` come from `LSW1_BENCH_SEED`, `_PARENT`,
  `_TRANSFORM` and `_ORIGIN`; `replay_candidates.py` sets them for each candidate.
- `stage` is `compile` or `verify` on an ERROR; `mismatch_class` is the first
  divergence's class from `tools/mismatch_classify.py`, or absent when it abstains.
- `--no-bench` skips logging for one call, and `LSW1_BENCH_OFF=1` turns logging off for
  a process tree (unit tests that drive the real scorers set it).

The events have limits:

- A score event with `target` 0 and no ERROR is a unit-test stub. It is not counted.
- Before 2026-12-12 `--no-queue` also suppressed the event, so replay, sweep, retry and
  permuter attempts are missing from older logs. The 2026-12-11 replay run logged 6 of
  at least 184 attempts, and its first match read null despite 3 wins.
- Permuter runs are not read beyond their base score.
- Farm model-suggestion rounds are not bench events. `tools/farm_suggest.py` appends
  `suggest` lines to the farm `yield.log`, and `farm_yield.history` reads them. Park
  recovery moves when a later run matches one of those functions; the `suggest` line
  is the before/after record for that hook. The unattended farm does not write them.
- An event's `MATCH` is `score_fn.py`'s strict verdict at the time. The `verify` event
  is the final `sprint_finish.py` verification.
- Tokens are reported only from imported provider usage (`sprint_finish.py --usage`).
  Without it the summary says `unknown`.

Metrics that need a field older logs lack read as **unknown**. Logs written before
2026-11-13 lack those fields, and the tool never estimates the value.

## Run summary and reconciliation

`sprint_bench.py report` (and the summary `finish` saves) gives `compiler_calls`,
`cache_hits`, `duplicate_attempts`, `by_source`, `score_phase_seconds`, `first_match`
(name, source and transform), `first_verified_seconds`, `verified_without_logged_match`,
`abandoned_seconds` and a `functions` table. That table lists each function's first and
best score, attempts, calls, errors, distinct sources and codegen, first match, provenance,
and active or abandoned seconds. Active time goes to the function whose event ends each
capped gap.

`sprint_bench.py reconcile --replay work/replay/*/report.json --ledger LEDGER_DIR` checks
the log against those independent records within the run's time window. It exits 1 and
lists the hashes or names it cannot pair.

## Metrics

**Active time** in a segment is the sum of the gaps between consecutive events,
counted from `since` (or the start event). Each gap is capped at the 15-minute sprint
idle cap. A function is **converted** when its first score in the segment was not
MATCH and a later one was. A function first scored as MATCH is a reverification, not
new work. Function **bytes** are the target's instruction count × 4. A promotion is
converted too: `sprint_finish.py` records the run's own functions that the report newly
counts (objdiff 100%, absent at kickoff) with their sizes in the finish event's `counted`.

| Metric | Definition and computation | Why it is actionable | Better |
|---|---|---|---|
| Matched bytes per child-hour | Bytes of converted functions ÷ active hours, summed over the cohort | The outcome. Every other metric is a cause of it | higher |
| Exact-instruction gain per child-hour | Σ over functions (best exact − first exact) ÷ active hours | Shows progress on functions that did not match yet, so a short run still has a signal | higher |
| Compile-error rate | ERROR scores ÷ all scores, split by `source` | An ERROR candidate tests no hypothesis. A high rate means a search was seeded with source that does not compile, or the types are missing | lower |
| Distinct candidates per unfinished function | Median over unmatched functions of distinct `codegen` hashes. Older logs use distinct exact counts, a labelled lower bound | Says whether a park is credible. The floor is 25 distinct compiled candidates | higher |
| Start to first compiling score | Median of (first non-ERROR score − segment origin) | Measures setup: build, task pack, draft, types | lower |
| Park recovery rate | Unmatched functions left by the cohort that any later run matched ÷ unmatched functions | Measures premature parks. A function a later pass matched quickly was not a plateau | lower |
| `score_fn` latency | Median `seconds` of score events | The cost of each hypothesis | lower |
| Build latency | Median of `time` events whose label contains `build` | The cost of finishing | lower |

Park recovery depends on what has happened since, so it can rise as later runs match
more functions. Compare it only across cohorts measured on the same day.

## Baseline, 2026-11-12

`python3 tools/workflow_metrics.py cohorts` gives:

| Metric | recent-2026-11-11 (17 runs, 7.86 h) | sol-short-2026-11-12 (8 segments, 1.35 h) | opus-brief-2026-11-12 (2 segments, 0.67 h) |
|---|---:|---:|---:|
| Matched bytes per child-hour | 5,784 B/h (117 fn, 45,456 B) | 374 B/h (3 fn, 504 B) | 14,481 B/h (7 fn, 9,744 B) |
| Exact-instruction gain per child-hour | 411 insn/h | 324 insn/h | 1,397 insn/h |
| Compile-error rate | 47.1% (23,053 / 48,978) | 69.4% (727 / 1,048) | 4.1% (12 / 291) |
| Distinct candidates per unfinished function (proxy) | 1 | 2 | none unfinished |
| Start to first compiling score | 100 s | 88 s | 26 s |
| Park recovery rate | 2.1% (3 / 144) | 52.9% (9 / 17) | none unfinished |
| `score_fn` latency | unknown | unknown | unknown |
| Build latency | 0.9 s | 0.8 s | unknown |

The per-run `report` gives a few more figures:

- The runs that relied on variant search had compile-error rates of 91–94%: hvqm4,
  nutexanm, the first nucamera pass and nuportal. In nuportal, `NuAnimCurveEval` alone
  had 684 ERROR scores out of 724.
- The median distinct-candidate count for unfinished functions is 1–10 in every run,
  far below the floor of 25.

### Structural brief vs short passes

The comparison covers the same checkouts on the same day, nucamera and nuhgobj.

- **Before:** Codex Sol children ran 10–13-minute passes with the generic brief.
- **After:** Opus children ran 17–25-minute passes with the structural-recovery brief:
  recover struct and pointer layout from the target assembly, diff by asm block, and
  try at least 25 distinct hypotheses before a plateau.

| Metric | Before → after | Change |
|---|---|---|
| New matched bytes per child-hour | 374 B/h → **14,481 B/h** | 39× |
| Exact-instruction gain per child-hour | 324 insn/h → **1,397 insn/h** | 4.3× |
| Compile-error rate of scored attempts | 69.4% → **4.1%** | 17× |

Caveats:

- The change is confounded. The model, the brief and the pass length all changed, and
  the Opus children started from the Sol children's partial drafts.
- The thread reported 6 matches and 928 B for the Sol batch. Three of those functions
  were already MATCH on their first scored attempt in the log, so they count as
  reverifications here. On the thread's figure, the before value is about 688 B/h and
  the change is about 21×.
- Start to first compiling score (88 s → 26 s) is left off the card. The Opus children
  resumed checkouts that already had builds and drafts.

The Opus fixes came from recovering types and layout, not from tuning registers:

- the size of a local `struct nuvec_s`
- a scales pointer formed from `&m`
- float reuse
- literal floats instead of rodata labels
- the donor's argument order

The 52.9% park recovery shows the Sol parks were premature.

### Search error guard and park floor

[Gap 11](workflow_gaps.md#11-search-attempts-mostly-fail-to-compile) and [gap
12](workflow_gaps.md#12-functions-are-parked-before-25-distinct-hypotheses) were fixed on
2026-11-12. Their before numbers are a replay of the logged attempts, not a new cohort:
compile errors 47.1% → 4.1% for the 2026-11-11 runs and 69.4% → 30.0% for the Sol
passes; all 9 recovered Sol leftovers were under the park floor.

The first cohort that used them is `opus-gapfix-2026-11-13`: an Opus parent and two
Opus children on apiobject, each in its own worktree and bench run (1.28 active hours).

| Metric | sol-short-2026-11-12 → opus-gapfix | opus-brief-2026-11-12 → opus-gapfix |
|---|---|---|
| New matched bytes per child-hour | 374 → **5,312 B/h** (14×) | 14,481 → **5,312 B/h** (0.4×) |
| Exact-instruction gain per child-hour | 324 → **345 insn/h** (1.1×) | 1,397 → **345 insn/h** (0.2×) |
| Compile-error rate of scored attempts | 69.4% → **0.5%** (139×) | 4.1% → **0.5%** (8.2×) |

Other cohort figures:

- 8 new functions, 6,808 B: `APILoadCharacterModels` 3,048 B, `APIObjectCollision2D`, `APICharacterSysInit`,
  `InitGameDebris`, `QuickNewRayCast`, `AISysCharacterSetPath`, `CheckAIMessage` and `AISysFindRoute`.
- Distinct candidates per unfinished function: median 48 (25, 48, 125), all three parks at
  the floor, plus one `--short-park` for an unattempted 0xC04-byte function.
- `score_fn` latency: 0.13 s median, the first baseline. Finish build 0.9 s.
- Start to first compiling score: 81 s.

What the numbers show:

- **The compile-error fix holds.** It came in below both replay predictions (4.1% and
  30.0%). Search sources failed 1 time in 5,036 attempts; the remaining errors are hand
  edits (9.9%).
- **Throughput is not comparable across these cohorts.** The yield metrics are lower than
  the structural brief's, but the cohorts differ in more than the tools:
  - Unit: apiobject here, nucamera and nuhgobj there. The opus-brief children resumed Sol
    drafts that were already close.
  - Pass length and shape: a parent that orchestrated, merged and verified (0.67 h), plus
    children of 0.42 h and 0.20 h. The parent's active time includes merge and finish
    work.
  - Starting drafts: exact gain counts from the first scored draft. `APILoadCharacterModels`
    started at 745/762 from a donor-shaped draft, so its 3,048 B match adds only 17
    instructions.
  - Model: Opus here and in opus-brief; Sol in sol-short.
- **The park floor cost little.** One refusal (`APIObjectLOSChecks` at 23) cost two more
  candidates with no gain. Whether these parks are real plateaus shows only when a later
  pass tries them (park recovery 0% so far).

Two fixes during the run changed the figures above:

- `workflow_metrics.py` counted functions with only ERROR scores in a segment as
  unfinished with 0 candidates; the median went 25 → 48.
- Two sol-short segments had no `until`, so later work in those worktrees (22:58–23:01)
  leaked in: 413 B/h and 28.1% instead of the documented 374 B/h and 69.4%. They are now
  cut at 19:30 like the others. Sol park recovery is now 64.7% (11 / 17), up from 52.9%,
  because later passes matched two more leftovers.

## Pointer-array byte cursor repair

The aisys-2 controlled replay holds both captured drafts, the surrounding source,
and ProDG 3.9.3 fixed. Only the speculative pointer-array repair changes. Cohorts
`aisys-array-before-2026-11-13` and `aisys-array-after-2026-11-13` contain two scores
each, with narrow timestamp windows excluding manual matching work.

| Measure | Before → after |
|---|---|
| Exact instructions, two drafts | 240 → 248 |
| Compile-error rate of scored attempts | 0% → **0%** |
| New strict matches | 0 → 0 |

The individual scores are 97 → 104/201 (`AISysCreatureInteraction3D`) and 143 → 144/273
(`LEGO_AISysCreatureInteraction2D`). The affected sweep was rerun; it produced no strict matches.
The sweep retained the repaired alternative for `AISysCreatureInteraction3D`; its score ordering
preferred a different alternative for `LEGO_AISysCreatureInteraction2D`. Eight more exact instruction
positions in mismatching drafts are not matching progress. Fixed-candidate replays
do not measure matching throughput. The source additions elsewhere in the unit
also changed the broad sweep comparison, so that comparison is not the controlled
measurement. See [gap 28](workflow_gaps.md#28-pointer-array-cursors-retained-byte-displacements).

## Automatic order dependency barriers

Aisys-2b replayed three captured drafts against the same source and ProDG 3.9.3,
with unchanged search budgets of 250/200/200. Cohorts
`aisys-order-before-2026-11-14` and `aisys-order-after-2026-11-14` exclude the
manual matching and intermediate guard implementation.

| Measure | Before → after |
|---|---|
| Wrong-result native allocation variants | 12/24 → 0/2 |
| Real target variants scored | 650 → 650 |
| Compile-error rate of scored attempts | 0% → **0%** |
| score_fn latency (median) | 0.4 s → **0.5 s** |
| New strict matches from replay | 0 → 0 |

The native fixture is retained in `tests/test_order_search_dependencies.py` and
executes generated C. The old automatic block builder fails its allocation-order
regression. This measures removal of a demonstrated invalid search class, not a
matching-throughput gain. Search concurrency differed: the earlier path-loader
run was separate from the other two; all three ran together afterward. The
latency increase therefore is not attributable to the guard alone.

The three lexicographically best search results have exact counts
704/504/367 → 699/505/375. Some earlier winners violated dependencies; the lower
path-loader score is not a matching regression. None is accepted source, and
memory aliasing remains a manual review obligation. See
[gap 29](workflow_gaps.md#29-automatic-ordering-crossed-dependencies).

## Automatic literal placement

`rodata_promote.py place` replays three hand-matched strict-only promotions from their
parent commits. Each replay reverts the PR's `src` and `config` changes, builds, runs
`place --write`, rebuilds and gates against the parent report.

| Unit (PR) | Hand-edited hunks in the PR → `place` | Gate | Newly counted |
|---|---|---|---|
| ngc_mtl (#399) | 3 → **0** | exit 0 | 228 B |
| cut (#397) | 5 → **0** | exit 0 | 920 B |
| podrace_5 (#395) | 1 → **0** | exit 0 | 536 B |

`place` itself takes 1–11 s per unit, about 40 ms per candidate (a 0.15 s unit compile and a
24 ms objdiff). The podrace_5 run also reports the parked alias function `UpdatePodRaceMines` as
below 100% (exit 2), as #395 left it. See
[gap 9](workflow_gaps.md#9-strict-only-functions-wait-on-rodata-layout).

## Automatic TU split and promotion

`rodata_promote.py split UNIT --promote` runs the split, per-piece literal passes, build and
gates with rollback. Both parked header-copy units promote from a clean checkout with no hand
edits; before, each needed a manual split plus per-piece `order`, placeholder and include edits.

| Unit | Hand edits → `--promote` | Gate | Newly counted | Run time |
|---|---|---|---|---|
| socksys (3 pieces) | manual split + placeholders → **0** | exit 0 | `UpdateAnimTimer`, 556 B | 14 s after the base build |
| nufmvmtl (2 pieces) | manual split + include + placeholders → **0** | exit 0 | `fn_800485EC`, 384 B | 8 s after the base build |
| nuqfnt_ngc_2 + nudlistngc + nuqfnt_ngc (merge) | — | not run | — | — |

2 of 3 targets clear (+940 B). The merge stays parked on boundary evidence (see the
[parked table](strict_only_promotion.md)). A failing run restores every file and the DOL;
tested on an earlier nufmvmtl failure. Tests: `tests/test_rodata_place.py`.

## Automatic alias repair

`rodata_promote.py place` now repairs the alias-blocked class: retail names an interior label
`TY` that the build reaches as `BY+K`, and other sources spell `TY`. It tries per-use spellings:
base offset, pointer local, separate extern, overlay read and rebase. It keeps one only when
objdiff rises, no function falls and the function strict-verifies. The metric is the rows of
the parked alias table that clear their gate.

| Row | Spellings tried | Result |
|---|---|---|
| creature `fn_800AB534` | 3 | **cleared**: use 3 as base offset from `lbl_8040907F`, gate exit 0, +620 B |
| nucamera `fn_80023628` | 1 | **cleared**: use 1 as base offset from `lbl_803132B4`, 100% |
| podrace_5 `UpdatePodRaceMines` | 16 | 156/158 strict at best (one `lis` scheduled late) |
| main, nurndr, saveload, levels_3, ngc_video, obstacle_2 | 6–264 | the schedule changes |

Before: 0/9 rows cleared automatically. After: **2/9**. A dry run takes 25–150 s per row
(0.15 s compile, about 25 ms objdiff and 1 s strict verify per candidate). The seven
remaining rows need scheduling changes beyond spelling; podrace_5 is a permuter candidate.
Tests: `tests/test_rodata_place.py`.

## Sweep rerun cost

`tools/sweep.py --all` over 488 targets, shared `~/.cache/lsw1/sweep`, 16 cores, 2026-12-03.
The acceptance bar is a rerun with no relevant change in under 2 min at a 90% or higher
score-cache hit rate.

| Run | Before (threads) | After (worker processes) | Score cache |
|---|---|---|---|
| First sweep in a new worktree | 300 s | — | 87% hit |
| Unchanged rerun | 235 s | **38 s**, identical rows | 100% hit |
| After merging a one-unit re-split | — | 41 s | 99% hit |
| One stale unit (`--all --unit auto/game/obstacle_5`) | 47 s at `-j 1` | 7 s | 100% hit |

kickoff's sweep command now covers the stale targets: `--all --unit U` per changed unit,
`--all` after a header or sweep tool change. Before, it printed a plan-only sweep that
covered 0 targets in stage s7-data. Tests: `tests/test_kickoff.py`, `tests/test_sweep.py`.

## Near-miss sweep repairs (stopped)

The two hand fixes behind the 2026-12-03 near-miss wins became sweep `variants` repairs
(`tools/sweep_repairs/near_misses.py`):
- `float_barriers` adds `asm("" : "+f"(x))` after a float assignment, as in #403;
- `embedded_bases` reads `((s8 *)q + N + k)` through `t = q + N`, as in #402.

The metric is the near-miss count of a full `sweep.py --all` (488 targets, 1f0e472e).

| Metric | Before | After |
|---|---|---|
| strict MATCH | 0 | 0 |
| near misses ≥90% | 1 fn, 76 B | 1 fn, 76 B |
| drafts ≥80% | 18 fn, 15,372 B | 18 fn, 15,372 B |
| exact instructions, MISMATCH rows | 56,507 | 56,512 (+5) |
| sweep time | 97 s | 211 s (first run; the new variants were not cached) |

`float_barriers` applied to 9 of the 18 drafts that get variants and was kept in 2:
- obstacle_5 `JetPackCode`, 477 → 478/573;
- ngc_mtl `fn_800303D8`, 83 → 87/102.

`embedded_bases` applied to none of them. With context, m2c writes those reads as typed
fields, not casts. On the real pre-#402 draft of `fn_8000F488` it moved 110 → 111/117; the
rest of #402 was typing the embedded struct.

The item stopped here because the near-miss count did not move. The sweep's near misses
are down to one, and the two wins were structural typing rather than text rewrites. The
fixes now reach children through the task-pack prompt (`tools/ls1_task_pack.py`) and the
[matching brief](sprint_workflow.md#matching-brief). Tests: `tests/test_sweep_repairs.py`.

## Promotion yield

Strict-only promotions verify nothing new, so `new_verified_bytes` read 0 for them. The bench
cache's two strict-only runs (`debris`, `cut`) showed 0 B/h, and `cut` had model `unknown`
because the AGENTS.md command passed no `--model`. Now (2026-12-03):

- `sprint_finish.py` records `counted_bytes`: this run's functions that the report counts
  and the kickoff snapshot did not. That is the report delta attributed to the PR's own
  functions, without main drift.
- `yield_bytes` (new strict matches ∪ newly counted) feeds kickoff's lane rates,
  `sprint_bench` `yield_bytes_per_active_hour` and this page's matched bytes.
- A manual `kickoff.py --start` refuses a missing model.

Before → after:

- On the real report, the `creature` and `nucamera` promotions: 0 B → 1,576 B (620 + 956).
- Parked `obstacle_2` `MakeMapPacket`, still strict-only, stays out.
- Runs recorded with model `unknown` → refused at start.

## Game `.bss` promotion

`tools/bss_promote.py --all --apply` gives each game unit its retail `.bss` range from the
`bss_owners.py` runs. For each unit it builds, proves the layout with
`verify_unit.py --sections .bss`, checks DOL identity and that no function score falls, and
rolls back otherwise. The metric is matched data bytes (objdiff `matched_data`), with matched
code unchanged as the guard.

| Step, 2026-12-03 | Units with `.bss` | Matched data | Code |
|---|---:|---:|---:|
| main 162ed247 | 0 | 175,782 | 889,108 |
| NGCSound pilot (hand, with a `symbols.txt` merge) | 1 | 269,990 | 889,108 |
| Script, contiguous single-owner runs only | 18 | 364,934 | 889,108 |
| Definitions where the first `extern` stood (ProDG emits earlier-declared variables first) | 22 | 446,310 | 889,108 |
| Largest block per unit, bridging shared or unnamed runs between its own | **25** | **890,202** | 889,108 |

The net gain is **+714,420 B of data, 0 B of code**. A full `--all --apply` pass takes
26–65 s.

The 14 units it rolls back each name the next manual step:

| Reason | Units |
|---|---|
| Unaligned boundary at `0x802D4EF7` (needs an interior-label merge) | socksys, main |
| Size off by alignment | levels_3, ngc_mtl, terrain |
| dtk link-order cycle (ownership contradicts `.text` order) | NGCStreaming2, HVQM4PlayerEx |
| Type declared after the first `extern`, or extern of an incomplete type | obstacle_5, nuportal_gen_5, saveload |
| Only block-scope `extern`s | nufile_1, NGCStreaming, nufile_ngc_2 |
| Multi-name declaration | nuportal_gen_3 |

Tests: `tests/test_bss_promote.py`, `tests/test_verify_unit.py`.

### NuFile header declarations

The first revision 17 game-BSS batch replayed the same two units on `b47dfc3f`.
Before the header lookup, both stopped before the build. After it, the tool kept
one of two ranges. Matched data went from **890,202 to 894,330 B (+4,128 B)**.
The 79 s from batch kickoff through development, focused tests, both attempts,
rollback and final retail proof gives **188,111 B/h**. The plan investigation,
full portable suite and hosted CI are outside this timed window.

| Unit | Retail range | Outcome |
|---|---|---|
| `auto/nucore/nufile_1` | `0x802005A8..0x802015C8` | The included header declares `struct nufilebuffer_s[]`. Four 0x408-byte elements tile the whole single-owner range. Section proof passed. |
| `auto/nucore/ngc/nufile_ngc_2` | `0x80207D20..0x80207DC0` | Header lookup succeeded. DTK rejected the link order. The earlier text unit `nufile_ngc_1` owns BSS starting at `0x80207DCC`. This range needs independent allocating-TU evidence. Rolled back, 0 B. |

Reproduce with `python3 tools/bss_promote.py auto/nucore/nufile_1 auto/nucore/ngc/nufile_ngc_2 --apply`
on the pre-batch splits with the updated tool. `verify_unit.py auto/nucore/nufile_1 --sections .bss`
passed on the final build. The DOL had zero differing bytes and all 4,318 function scores
held (889,108 matched code B). Thirteen original rollback candidates remain, totalling
186,961 B. This two-unit rate applies to the header fix. The remaining classes have separate gates.

## Yield plan and full sweep coverage

On `fbae95e3`, revision 16 left 30 unmatched functions in nine units outside every item.
Revision 17 reduces that to zero and assigns all 533 functions (723,172 B) and all
1,727,524 remaining data bytes exactly once. All 460 park records retain their diagnostic
fields. The claim audit released 68 expired local records. This planning change promoted 0 B.

On the same build, the classifier's omitted-target lookup returned 0 rows through the
current plan item. Asking for the global ready queue returned 492 rows, including four
no-source targets (4,436 B). The full sweep scored the other 488. Restricting the refreshed
class totals to uncounted report functions puts 148,516 B in the smaller-frame class and
90,812 B in symbol+offset, with 21,200 B in both. The plan attributes overlapping bytes
once. Reproduce with the [refresh commands](strategy.md#revising-the-plan).

## Recording a change

1. Before changing the workflow, find the runs it will affect and note the current value
   of the metric the change should move (`report`, or a cohort).
2. After the change, add a cohort for the runs that used it and a `[[comparison]]` to
   `config/workflow_metrics.toml`.
3. Put `compare`'s Markdown row in the PR. Regenerate the card when the comparison is the
   headline one.
4. State what changed besides the workflow (model, units, starting drafts). If a change
   moved the wrong metric, record that too.

### NuMtlRender declaration parser repair

The same compiling `nugscn` source and body were replayed with ProDG, eight jobs
and a 300-candidate limit, changing only declaration recognition. The old parser
included `count = NuFileReadInt(fh);` in declaration permutations; the corrected
parser searches only the four actual declarations.

| Metric | Before → after | Change |
|---|---|---|
| Compile-error rate of scored attempts | 34.4% → **0%** | 96/279 → 0/183 errors |

`workflow_metrics.py compare` reports the row above from the
`nugscn-decl-before-2026-11-13` and `nugscn-decl-after-2026-11-13` cohorts.
Best exact score stays 81/93, so the fix restores valid hypotheses without a
matching-byte claim. See [gap 27](workflow_gaps.md#27-declaration-search-permuted-assignments).
