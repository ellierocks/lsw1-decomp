# Matching feedback loop

This plan covers the work to raise newly retail-verified and promoted bytes per active
hour. Each milestone names its commands, the outcome it measured and what it cannot show.
The [workflow metrics](workflow_metrics.md) define the event fields used here.

## Starting point

Two earlier Astra runs (2026-12-11):

- 4,968 strict / 3,164 counted bytes in 29m53.
- 1,428 strict and counted bytes in 29m58.

Neither run promoted a complete unit. The second run's log had 6 score events and a null
first match, despite 3 wins and 178 replay hypotheses on one parked function. Replay
recovered 5 of 9 failed seeds but produced no fresh automatic win.

## M1. Instrumentation

Status: done (this branch).

- **Fix.** `score_fn.py --no-queue` had suppressed the bench event as well as the queue
  write. Every automatic caller passes that flag: replay, variant and order search, sweep,
  retry triage, permuter setup and the kickoff probes. Logging is now separate from the
  queue (`--no-bench` and `LSW1_BENCH_OFF` turn it off).
- **New fields.** Events carry an id, a source hash, compiler, phases, lineage (seed,
  parent, transform, origin), exit code and error stage. Sweep cache hits log `cache`
  events. `sprint_finish.py` logs a `verify` event with provenance for each function.
  Hillclimb's no-candidate path logs too.
- **Run summary.** It dedupes by id. It counts compiler calls apart from cache hits, gives
  the first match with its source and transform, and has a per-function table with
  abandoned time. Tokens read `unknown` unless provider usage was imported.
- **Reconciliation.** `sprint_bench.py reconcile` pairs the log with replay `report.json`
  hashes and hillclimb ledger hashes.

Outcome, from the same command (`replay_candidates.py fn_8000606C auto/nucore/nufpar
--limit 4`) under an open run:

| | Attempts in report.json | Score events | Reconcile |
|---|---|---|---|
| Before | 3 | 0 | n/a |
| After | 3 | 3 (1 MISMATCH 87/91, 2 compile errors) | 3/3 paired |

The tests also caught three test modules that wrote into an open run once `--no-queue`
stopped hiding them. They now set `LSW1_BENCH_OFF`.

Limitations:

- Logs before 2026-12-12 stay incomplete.
- Active time is attributed to the function whose event ends a gap. Reading, thinking and
  tool work between scores are charged to the next score.
- Concurrent appends rely on `flock`. Tested with 4 processes × 200 events.

## M2. PPC mismatch classification

Status: done (#428).

`tools/mismatch_classify.py` aligns target and candidate instructions and finds the first
meaningful divergence. It names one class: scheduling, register, width/signedness, operand
order, branch shape, constant, stack, ABI or semantic/unknown. It abstains when evidence
conflicts. `score_fn.py` adds the class to each score event as `mismatch_class`. The class
is diagnosis only; acceptance stays with the strict verifier. The hand check is in
[C matching](code_matching_workflow.md#mismatch-classes): 10 right, 0 wrong, 2 abstentions.

## M3. Class-driven transforms

Status: done; no conversions yet (see M5).

`tools/class_rules.py` compiles a full-unit candidate once with ProDG `-gstabs`, verifies
and classifies it, and maps the candidate side of the first two windows to source lines.
Each class selects deterministic rewrites of those lines, their neighbours or the locals
used on them:

- statement swaps and moves
- declaration swaps
- block flattening and initializer splits
- operand swaps and mirrored relations
- sign flips and casts
- `!x` against `x == 0`
- shift against multiply

Each rule yields at most 8 rewrites and a step at most 32. ABI, relocation and
semantic/unknown windows get no rule and are recorded as such. Diagnoses are cached under
`work/replay/.diagnose-cache`, keyed by text, unit path and the hashes of the classifier,
verifier, stabs reader and rule tools.

`replay_candidates.py --rules class` runs a beam over the scored seeds: depth 3, the two
best children per level that are no worse than their parent. `--rules both` then runs the
baseline variants with what budget is left; `baseline` (the default) is the old one-level
expansion. Each attempt carries its rule, class and parent, and the bench event carries
`rule_class`. `report.json` adds `rule_stats`: attempts, compiler calls, errors,
improvements, wins and seconds for each rule and for the diagnosis compiles. Nothing is
applied: `best.c` is a candidate for `score_fn.py --apply` and strict verification.

    python3 tools/class_rules.py NAME UNIT --seed FILE     # diagnosis and rewrites, no scoring
    python3 tools/replay_candidates.py NAME UNIT --seed FILE --rules class --limit 64

## M4. Selection

`next_target.py --rank yield` ranks by expected verified bytes per minute, using measured
conversion by class and size. `tools/promotion_deps.py` lists what each unit still needs
before it can promote.

## M5. Evaluation

### Seeds

Each seed is a hillclimb ledger's full-unit text, not a body spliced into today's unit. A
splice loses the ledger's helper edits: the nufpar seeds fell from 89 and 291 to 87 and
288, and two others stopped compiling. Every seed reproduces its ledger exact count.
Hashes are the first 16 hex digits of SHA-256.

| Set | Function | Unit | Hash | Seed |
|---|---|---|---|---:|
| dev | fn_8000606C | nucore/nufpar | eeea8ba2ba49911f | 89/91 |
| dev | fn_80006398 | nucore/nufpar | e6125e5a02ee4ddd | 291/294 |
| dev | HitPoly | gamelib/terrain | 04463c23fe0dc80b | 454/455 |
| dev | InitWorldInfo | game/levels_3 | 17146ff7d1cb91ec | 284/287 |
| held-out | NuGCutSceneSysPostBackgroundLoad | gamelib/gcutscn | 2389da904552a25a | 18/19 |
| held-out | fn_8003A878 | gamelib/gcutscn | 2af2b106b8c9e3e3 | 133/135 |
| held-out | NuSpecialFind | nu3d/nuspecial | 2dbe93fdd859faf2 | 100/101 |
| held-out | fn_80012C44 | nu3d/nuspecial | 2dbe93fdd859faf2 | 45/47 |
| held-out | fn_800456D8 | nusound3/ngc/NGCSound | 8d02361795802b15 | 62/63 |
| held-out | APIObjectCollision | characters/apiobject | 98532c792080caa4 | 350/351 |
| held-out | fn_8010859C | game/obstacle | 5f65b8435fc6899f | 87/89 |

The held-out units share no unit or family with the dev set. GameTiming was dropped
because `game/levels` is the dev unit's family. fn_80012C44, APIObjectCollision and fn_8010859C
have since matched in `src/`. Their seeds predate those solutions, and the rules read only
the seed, so these three measure conversion against a known answer.

### Equal-budget comparison

Budget: 64 scored texts per function. ProDG 3.9.3 in process, about 40 ms per compile.
Diagnosis cache cleared before each set.

| Set | Rules | Scored | Diagnosis compiles | Seconds | Exact gains | Strict matches |
|---|---|---:|---:|---:|---:|---:|
| dev | baseline | 4 | 0 | 1.0 | 0 | 0 |
| dev | class | 192 | 19 | 35.4 | 0 | 0 |
| held-out | baseline | 7 | 0 | 1.7 | 0 | 0 |
| held-out | class | 95 | 14 | 13.6 | 0 | 0 |

The baseline variants generate nothing for any of these 11 seeds; each run scores only the
seed. The class beam runs 1 to 64 rewrites per seed, with no compile errors. Two of its
rewrites reduce a score without raising an exact count, both on InitWorldInfo: `move statement 10134 by +2` fixes the first of its two windows
(score `[1, 6, 0, -284, 0]` to `[1, 5, 0, -284, 0]`).

| Rule | Attempts | Improvements | Seconds |
|---|---:|---:|---:|
| move statement | 124 | 2 | 20.4 |
| swap statements | 97 | 0 | 13.7 |
| swap declarations | 26 | 0 | 3.9 |
| swap operands | 27 | 0 | 2.0 |
| flatten block | 1 | 0 | 0.0 |
| split initializer | 1 | 0 | 0.0 |

### What the misses show

- **nufpar** (fn_8000606C, fn_80006398): the target tests the `NuFileRead` result
  (`cmpwi r3, 0`) before the two buffer stores. The ledger helper delays it. The older
  spliced helper puts it early only because the sum reuses r3. Rewriting the block, the
  test's position, a flag, a comma expression or an unsigned `read` gave no gain.
- **HitPoly**: `li r29, 1` is hoisted eight places. A helper returning 1, `|=`, and
  an assignment inside the `unk35` store each place it as early or earlier (453/455 at
  best by hand). The target places it after the volatile `norm.z` store.
- **InitWorldInfo**: after the rule fix, the remaining window orders `mr r3, r31` before the
  `lbl_80409080` store. A 180 s permuter burst on the rule's best candidate scored 240
  against the base's 420 by removing the `var_r29 = 0` default on one path. That changes
  behaviour, so it was rejected. Next hypothesis: the case `0x7C` default-store placement.
- **Solved held-out seeds**: the known answers are semantic or structural.
  - fn_80012C44 needs 3 missing constant arguments to an inlined call; the classifier
    abstains on its window.
  - APIObjectCollision needs a dot-product restructure.
  - fn_8010859C needs `register asm("r3")` and an `asm` barrier.

  No bounded local rewrite reaches any of them.

Confounds: 11 seeds, all parked after earlier search, so they are the plateau cases. Rule
development used the dev seeds. The baseline has no generator for them, so the comparison
shows coverage, not a conversion-rate difference.

### Fresh sprint

`auto/nu3d/nudlist_2` was chosen off plan: the plan's next free item was game-bss data
work, and this unit shares no unit or family with the seed sets. Its drafts came from
PR 141 and were parked at the scores below. The sprint ran with the tools on `main` at
2a140bb6, one operator (claude-opus-5-5) and no delegates. Bench run
`feat-matching-feedback--26ebf9c9ce7daa49-1797135418`.

| Step | Wall clock |
|---|---|
| Build | 3 s |
| Full sweep | timed out at 590 s, no result |
| Sweep with `--max-size 0x400 -j 14` | 84 s, 253 targets |
| Kickoff `--start` to `sprint_finish` | 797 s active (no idle excluded) |
| Setup start to finish record | 25.9 min |

| Function | Size | Plan park | Sweep | Final | Path to the match |
|---|---:|---:|---:|---|---|
| fn_800128B0 | 208 | 40/52 | 40/52 | VERIFIED | typed state struct; first score |
| fn_80012A1C | 152 | 21/38 | 15/38 | VERIFIED, strict-only | hand 27, class beam `swap statements` 30, 8-byte struct copy 32, 3-store order 38 |
| fn_80012980 | 156 | 25/39 | 25/39 | VERIFIED | macro 31, static view struct 38, pointer arithmetic 39 |
| fn_8001280C | 164 | 22/41 | 25/41 | VERIFIED | typed state struct |
| fn_8000F200 | 184 | 28/46 | 28/46 | VERIFIED | `i < ref->skin->count` loop, weight before the int argument |
| fn_8000F8A8 | 340 | 60/85 | 60/85 | VERIFIED | split rounding temp 75, buffer typing 83, store order 85 |
| fn_8000F094 | 364 | 62/91 | 58/91 | VERIFIED | callee signature 87, 90; f32 before the trailing int 91 |
| NuTexSetTextureStates | 460 | 86/115 | 86/115 | VERIFIED | fn_800127D8's reset order, literal `-1` |
| fn_8000FF20 | 216 | 29/54 | 29/54 | VERIFIED | inline command helper 47; permuter hoisted the `lbl_80407B90` load (54) |
| fn_80012514 | 248 | 10/62 | no C | parked 44/62 | 59 vs 62 instructions after 24 variants |

Plan park is the best recorded in PR 141. Sweep is the score of the source at kickoff; it
differs where the checked-in draft is not the parked best.

| Measure | Result |
|---|---|
| Functions strict-verified | 9 |
| Strict bytes | 2,244 B |
| Newly counted by objdiff | 8 functions, 2,092 B |
| Strict-only | 14 to 15 functions; fn_80012A1C at 99.87% |
| Promoted | none; the unit is not code-complete |
| Matched-code metric | 55.618626% to 55.748380% |
| Data % | unchanged; no data work |
| DOL | byte-identical |
| Rate over 797 s active | 40.6 functions/h, 10,135 strict B/h |
| Rate over 25.9 min wall | 20.9 functions/h, 5,199 strict B/h |
| Plan's finished retry runs, for comparison | 4,022 B/h |
| Time to first win | about 40 s after kickoff: fn_800128B0 on its first score; first strict verify at 20:19 |
| Tokens | not measurable; no provider usage imported |

Provenance. Seven matches are hand rewrites guided by `score_fn.py --diff`. One rewrite
came from the class beam: +3 on fn_80012A1C, from 4 replay runs at 0.2 to 1.5 s each.
One came from a 180 s permuter burst on fn_8000FF20. The classifier abstained on the
store-order window in fn_80012A1C. It labelled fn_8000F8A8 branch-shape because a short
store run shifts every later branch offset.

Conversion: 9 of 10 attempted functions matched. The 7 deferred functions have no C
draft yet and were not started. Compiler cost per attempt stayed under a second for
scoring and replay. The permuter burst and the timed-out sweep dominate the machine time.

**Hardest insight.** In a unit with several partial drafts, each match recovers facts
the drafts share: struct layouts, helper bodies, store orders. NuTexSetTextureStates
needed the reset order fn_800127D8 already had, the third inlined copy of it. fn_8000FF20
needed the same 8-byte command record as fn_80012A1C. The cost of later functions falls
as these facts accumulate. The local rewrite rules carry no fact from one function to
the next.

**Top 3 opportunities.**

1. **Sibling fact transfer.** When a function matches, offer its store orders, struct
   fields and inline helpers as rewrites on unmatched siblings in the unit. Three of the
   nine matches here came from such a fact.
2. **Rule families the misses ask for.** Exhaustive order of a run of up to three
   statements; struct copy for paired word copies; f32/int parameter order; a global
   load hoisted into a local, the change the permuter needed 180 s to find; split
   temporary reassignment; literal versus variable constants.
3. **Sweep and queue defaults.** The unbounded sweep timed out with no result: cap it
   by size and stream partial rows. `replay_candidates.py` takes a unit name but
   rejects a source path. Queue accounting stops the finish on undrafted functions;
   run `draft_fn.py` on asm-only queue entries at kickoff so they start with a score.

Confounds:
- One unit, one operator, one run.
- The drafts were PR 141 parks with known best scores, so the unit was a near-miss
  pool picked with the sweep.
- Unit facts compound, so the per-function rate depends on order.
- Part of the session went to the class-rules cache-key fix, which this sprint
  exposed: the key lacked the function name, so two functions in one unit text shared
  an entry.
- The comparison rate covers the plan's finished retry runs, with other units and
  operators.

Raw logs, seeds, run reports and permuter outputs stay in `~/.cache/lsw1/feedback-loop/`
and `work/`.
