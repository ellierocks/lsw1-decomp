# Workflow gaps

Review of 2026-11-10 over the session threads of 2026-10-30 to 2026-11-10, PRs #1 to
#108, CI history and the tools, extended on 2026-11-12 with the first [workflow
metrics](workflow_metrics.md) baseline. Each gap has its evidence and its state. Update
the state when a gap closes; delete the row when nothing remains to say.
Candidate fixes for the open rows are ranked in the [tooling survey](tooling_survey.md).

## Ranking rule

The November surveys ranked process fixes by distance from a metric target, share of
matching time affected and cost. Revision 17 uses the counted retail bytes a fix unlocks
and the engineering hours needed to prove them. Retain compile rate, latency and exact
instruction gains as diagnostic measurements.

## Tooling budget

The [yield plan](strategy.md) owns the current order. On `fbae95e3`, a week of
hand-matching at 3,000 B/h is 120,000 B. The opportunities below are upper bounds
before replay. A fix with more than 120,000 B of **demonstrated promotable output**
precedes hand work. Measure from first investigation through the section or function
gate, including rollbacks. The original gap numbers below retain earlier replay evidence.

| Fix or investigation | Bytes in scope | First proof that would unlock it |
|---|---:|---|
| Extend game `.bss` definitions and prove boundaries | 186,961 across 13 remaining candidates | Header lookup promoted 4,128 B. The 160 B directory array needs independent TU ownership evidence. Probe type declaration order and object extents for the remaining ranges, including stack-end labels. |
| Attribute COMMON to allocating objects | 618,186 single-reference-owner B of 1,014,716 | Inspect SHN_COMMON symbols and reproduce allocation order and alignment with the pinned ProDG link. Verify one section and one report gain before scaling. |
| Reconstruct shared and unreferenced game storage | 103,195 outside the rollback candidates | Recover inter-unit references, extents and padding before proposing a range. |
| Recover strict-only TU and alias evidence | 7,336 | Reopen a [parked unit](strict_only_promotion.md#parked-units) only when its missing evidence arrives. Run the no-regression gate on the unit. |
| Repair near misses and port sweep wins | 76 | Replay the best draft against current headers and preserve the first successful strict full-unit compile. |
| Place literal pools and recover read-only objects | 110,160 | Count newly complete sections after proving reference addends, stripped pool order and retail offsets. |
| Improve m2c type context | 184,056 | Select one [first compiler diagnostic](sweep_blockers.md#compile-error-classes). Test the shared fix, then rescore every affected draft. |
| Prove remaining SDK-region zero data | 2,636 | Check the donor version for the named unit and prove the gaps and linked addresses, including the SN objects in this address range. |
| Infer address-taken stack aggregates | 148,516 | Derive extents from retail accesses. Compare full-unit output on the entire smaller-frame class. |
| Synthesize table bases and types | 69,612 | Prove stride, offset and alias from retail relocations. Recompile all users of that base. |
| Recover missing source context, unsupported m2c shapes and saved bodies | 292,292 | Select one residual item in the plan. Use source scaffolding for missing units, control-flow recovery for unhandled drafts, or a typed seed and first-divergence search for existing bodies. |
| Type writable tables | 290,936 | Recover element bounds, owner and relocation targets on one table, then verify the whole section. |
| Reconstruct SDA objects | 14,792 | Use section-specific access widths, relocations and linker placement to verify a complete small-data section. |

The code byte estimates use exclusive lane assignments. The
[full sweep](sweep_blockers.md) gives overlapping classes for designing a cross-lane
fix. Replay against their union and count each resulting function once.

### All gaps

| # | Gap | Metric moved | State |
|---|---|---|---|
| 1 | [Stale task packs change scores](#1-stale-task-packs-change-scores) | exact-instruction gain | fixed, #111 |
| 2 | [Unfinished and parked work is invisible across worktrees](#2-unfinished-and-parked-work-is-invisible-across-worktrees) | park recovery | fixed, #110 |
| 3 | [Transient download failures turn main red](#3-transient-download-failures-turn-main-red) | none (CI) | fixed, #109 |
| 4 | [`tools/sweep.py` is one module that every sprint edits](#4-toolssweeppy-is-one-module-that-every-sprint-edits) | none (merge friction) | fixed, #109, #114 |
| 5 | [The plan document carries results, and its next lead is not done](#5-the-plan-document-carries-results-and-its-next-lead-is-not-done) | start to first compiling score | fixed, #113, #116 |
| 6 | [Smaller recurring friction](#6-smaller-recurring-friction) | mixed | partly fixed |
| 7 | [Sweep runtime and cache invalidation](#7-sweep-runtime-and-cache-invalidation) | score and build latency | partly fixed, #119; narrow score key is opt-in (`--narrow-cache`), measured 2026-11-30; worker processes and stale-scoped reruns 2026-12-03: warm `--all` 235 s → 38 s |
| 8 | [Functions without a source unit are not swept](#8-functions-without-a-source-unit-are-not-swept) | matched bytes per child-hour | closed 2026-12-01: `unswept:no-source` 131 functions / 131,080 B → 0 |
| 9 | [Strict-only functions wait on `.rodata` layout](#9-strict-only-functions-wait-on-rodata-layout) | promoted bytes | partly fixed; retail-evidenced `.rodata` and TU boundaries 2026-12-01: matched code 637,336 → 709,456 B (+72,120), strict-only 450 / 230,032 B → 294 / 157,912 B |
| 10 | [Verification counts were mistaken for new progress](#10-verification-counts-were-mistaken-for-new-progress) | matched bytes per child-hour (accounting) | accounting fixed, #163; late queue additions counted from the kickoff snapshot (2026-12-01); the structural brief is in [sprint workflow](sprint_workflow.md#matching-brief) |
| 11 | [Search attempts mostly fail to compile](#11-search-attempts-mostly-fail-to-compile) | compile-error rate | fixed: searches refuse a failing seed and stop error runs; replay 47.1% → 4.1% (11×); measured 0.5%, searches 1 / 5,036; aisys pointer drafts 4/4 → 0/4 errors |
| 12 | [Functions are parked before 25 distinct hypotheses](#12-functions-are-parked-before-25-distinct-hypotheses) | distinct candidates; park recovery | fixed: `sprint_finish.py` refuses parks under 25; measured median 48, 3 of 3 parks at the floor |
| 13 | [Score latency is not yet measured](#13-score-latency-is-not-yet-measured) | `score_fn` latency | baseline 0.13 s median score, 0.9 s finish build |
| 14 | [Bench logs were polluted and lost](#14-bench-logs-were-polluted-and-lost) | all (data quality) | fixed |
| 15 | [Strict-only functions were counted as plan work](#15-strict-only-functions-were-counted-as-plan-work) | functions left (targeting) | fixed: plan functions left 1,306 → 1,147 |
| 16 | [Children got single functions, not items](#16-children-got-single-functions-not-items) | functions per child | fixed: `plan.py --batch N` and brief rule 6 |
| 17 | [Plateaued functions kept being scored](#17-plateaued-functions-kept-being-scored) | matched bytes per child-hour | fixed: `score_fn.py` prints a PLATEAU notice |
| 18 | [Body splicing dropped declarations needed before the new use](#18-body-splicing-dropped-declarations-needed-before-the-new-use) | compile-error rate | fixed: evaluator replay 1/1 → 0/1 errors; sweep permuter seed replay 1/1 → 0/1 errors |
| 19 | [Fresh worktrees had no Ghidra project](#19-fresh-worktrees-had-no-ghidra-project) | start to first compiling score | fixed: `draft_fn.py` seeds the project; worktrees with `ghidra.c` 0 → all |
| 20 | [Drafts lost the unit's types](#20-drafts-lost-the-units-types) | compile-error rate; exact-instruction gain | fixed: drafts compile 30/60 → 54/60 |
| 21 | [Rodata float labels hide literal pools](#21-rodata-float-labels-hide-literal-pools) | exact-instruction gain (sweep) | fixed: `float_literals` repair; nuportal sweep +9 exact over 5 functions |
| 22 | [Plan items were cut to 15 functions](#22-plan-items-were-cut-to-15-functions) | functions per child | fixed: nuportal listed 15/22 → 22/22 |
| 23 | [Kickoff queued sweep matches as hand work](#23-kickoff-queued-sweep-matches-as-hand-work) | matched bytes per child-hour | fixed: sweep-matched functions handed out as hand work 1 → 0 (nuportal) |
| 24 | [`score_fn.py --apply` skipped silently](#24-score_fnpy---apply-skipped-silently) | start to first compiling score | fixed: unexplained skips 3 paths → 0; `--json` MATCH applied 0 → 1 |
| 25 | [Handoffs skipped the hypothesis floor](#25-handoffs-skipped-the-hypothesis-floor) | distinct candidates; compile-error rate | fixed: aisys-1 short handoffs accepted without a reason 7 → 0; ERROR events with a diagnostic class 0% → all new |
| 26 | [Order search needed hand markers](#26-order-search-needed-hand-markers) | distinct candidates | fixed: markers needed 1+ → 0; `--body` output 1,992-line unit → 76-line definition |
| 27 | [Declaration search permuted assignments](#27-declaration-search-permuted-assignments) | compile-error rate | fixed: same NuMtlRender seed, 96/279 errors (34.4%) → 0/183; no additional match |
| 28 | [Pointer-array cursors retained byte displacements](#28-pointer-array-cursors-retained-byte-displacements) | exact-instruction gain (draft replay) | fixed: two captured aisys drafts 240 → 248 exact, compile errors 0 → 0; no strict match |
| 29 | [Automatic ordering crossed dependencies](#29-automatic-ordering-crossed-dependencies) | usable search candidates | direct scalar/call/repeated-lvalue barriers added; native fixture wrong results 12/24 → 0/2; aliases still require review |
| 30 | [Parallel worktrees oversubscribed the cores](#30-parallel-worktrees-oversubscribed-the-cores) | score and build latency | fixed: `tools/jobs.py` shares allowed CPUs across active worktrees (minimum one worker) |
| 31 | [Finished claims blocked the next item in local sweeps](#31-finished-claims-blocked-the-next-item-in-local-sweeps) | candidates routed to the active sweep | fixed: `socksys-2` candidates 0 → 8 in the same worktree |
| 32 | [Plateaued farm targets get no structural suggestions](#32-plateaued-farm-targets-get-no-structural-suggestions) | park recovery | first live rounds 2026-12-01: `suggest` lines 0 → 3, score gains 0, `permuter-wins` 0; function-scoped prompts 2026-12-01: 56 KB sources now fit the default bound, `suggest` lines 3 → 6, score gains 0 |
| 33 | [Table and frame sweep classes are tags, not causes](#33-table-and-frame-sweep-classes-are-tags-not-causes) | new strict matches (sweep) | measured 2026-12-01: 78 + 117 functions, best 88% exact; `frame_gap_buffer` repair +8 drafts, 0 matches; type synthesis not built |
| 34 | [Short runs took items they could not finish](#34-short-runs-took-items-they-could-not-finish) | matched bytes per child-hour (short runs) | fixed: unfit 15-minute picks on the 2026-12-02 plan 3/3 → 0/3 |
| 35 | [Agents re-derived function context per question](#35-agents-re-derived-function-context-per-question) | start to first compiling score | fixed 2026-12-08: commands for a function's unit, status, callers, data and park 5 → 1; lookup 108 ms → 3.9 ms in session |
| 36 | [The plan sent short runs to a lane that had dried up](#36-the-plan-sent-short-runs-to-a-lane-that-had-dried-up) | counted bytes per hour; compile-error bytes | partly fixed 2026-12-23: plan's next item `rodata` → `compile`; compile errors 193,804 → 184,056 B; no new strict match from the repairs |
| 37 | [Weak parks took functions off the plan](#37-weak-parks-took-functions-off-the-plan) | functions on offer; park recovery | fixed 2026-12-28: plan targets 58 / 103,536 B → 262 / 376,696 B |

## 1. Stale task packs change scores

`sweep.py` and `draft_fn.py` generated `work/sweep/NAME/asm.s` only when it was missing,
and `ls1_task_pack.py` refuses to overwrite an existing pack. A pack therefore kept the
assembly of the build it was first made from. After the relocation fixes in #94 and #104,
the cleanup session of 2026-11-10 measured `BoltHitGameObjects` at 297 from the main
checkout's pack of 2026-11-07 and 246 from fresh assembly. The m2c cache added in #108 keys
on the assembly text, so it faithfully cached drafts of the stale input.

The fix found a second cause. `extract_asm` searched every `.s` under `build/GL5E4F/asm`,
and dtk leaves the assembly of earlier splits there: 30 of 306 files in the main checkout
were leftovers, searched first, and 911 functions had a different body in a leftover than
in their current unit. Of the 1,522 packs in the main checkout's `work/sweep`, 11 were
stale on 2026-11-10: 6 from leftover files and 5 from later builds.

Fix: packs carry a stamp of their source assembly and refresh `asm.s` when the build
changes, keeping hand-written files, and extraction reads only the units the current build
lists (#111). Object packs' `combined.s` is not refreshed.

## 2. Unfinished and parked work is invisible across worktrees

Each session works in its own worktree; 23 existed on 2026-11-10. `git status` and the
ignored `work/` of one are invisible from the others.

- The `t3/sweep-speed` worktree held 8 uncommitted tool files for 6 days until the cleanup
  session found them (#108). The JP PC workflow child left a commit unpushed with no PR.
  Sessions of 2026-10-30 and 2026-10-31 ("Continue Phase One", "Integrate OpenSaga",
  "Phase 3: mid-size batch A", "Find Decompilation Goldmines") each found dirty or unpushed
  sibling worktrees by accident.
- Parked notes and best candidates live in each worktree's `work/`. The plateaus of #96,
  #97 and #99 reached the repository only because #101 copied them by hand into
  [batch history](phase3_batches.md).
- `work/archive/worktrees/INDEX.md` was last rebuilt on 2026-11-03. Only
  `worktree_cleanup.py` rebuilt it, only from archived worktrees, and removal is
  deliberately batched, so the index never covered live work.

Fix: `worktree_cleanup.py --audit` reports every worktree's dirty, unpushed and unmerged
state without changing anything, and `--index-only` now reads parked notes from live
worktrees (#110). [Sprint kickoff](sprint_workflow.md#kickoff) runs both. Its first run
listed 82 parked rows, 24 from live worktrees, and two worktrees with uncommitted files.

Children cut from a parent's branch (2026-12-03): a child worktree started from its parent's
branch instead of origin/main, so its PR (#402) also shipped the parent's unmerged docs park.
`kickoff.py --start` now refuses a HEAD that carries commits another local branch holds
(`--allow-stacked` for a deliberate stack), and the [kickoff prompt](sprint_workflow.md#kickoff-prompt)
names origin/main as the base. Before → after: 7 of 97 unmerged local branches sat on another
unmerged branch, one of them shipping a parent commit unnoticed → such a start is refused
before it claims or baselines anything.

## 3. Transient download failures turn main red

`tools/download_tool.py` opened each URL once. The main push run 42476781878 (merge of
#102, 2026-11-08) and README run 42477421598 failed on `HTTP Error 504: Gateway Timeout`
while fetching binutils and wibo, so main showed a failed build and the README figures
went unpublished until the next merge. Superseded `ci/readme-progress-<sha>` branches were
also never deleted; 11 remained on `origin`.

Fix: bounded retry with backoff for transient failures, and a progress branch that main has
overtaken deletes itself (#109). The 11 existing branches are left for the next cleanup day.

## 4. `tools/sweep.py` is one module that every sprint edits

`tools/sweep.py` has about 1,750 lines and 100 top-level definitions, and 39 commits have
touched it. Sprint branches that add a repair all edit the same file: #97 and #98 both
needed conflict resolution in `sweep.py` and `variant_search.py`, and two branches each
added a module-level `SWITCH` regex, the later silently shadowing the earlier until
`test_switch_chain` failed for an unrelated reason
([batch history](phase3_batches.md#sprints-of-2026-11-0708-handoff)).

Fix so far: a test rejects a tool module that binds one top-level name twice (#109).

Fixed (#114): the repairs live in `tools/sweep_repairs/`, one module per family with
its regexes beside it, registered by stage and explicit order; a new repair is one new
file, and a taken slot or name fails at import ([how to add one](sprint_workflow.md#improve-the-workflow-as-you-go)).

## 5. The plan document carries results, and its next lead is not done

[Strategy](history/strategy_2026-11-10.md#phase-3-agent-draft-and-climb-for-game-code) says sprint results stay
in the PR, but its "Automatic progress" paragraph is a 50-line history of sweep figures
dated 2026-11-08. The first next lead of the 2026-11-08 handoff, rerunning the full sweep
above 0x100 with all merged repairs, had not been run two days and seven PRs later; the
credits sprint stopped on a rate limit with `AddSlamDebris` at 52/57.

Fixed: #113 reran the full sweep on fresh packs. #116 moved the dated figures to the
[sweep history](phase3_batches.md#sweep-history), left strategy with the method, and added
`tools/kickoff.py`, which prints the current figures and flags a stale sweep from the
commits touching its inputs since it ran.

## 6. Smaller recurring friction

- Sweep repairs accepted while both forms failed compilation could hide a later
  compiling form. Checkpoint retries recover those paths, including when the
  accumulating path eventually compiles. New repairs run as independent final
  alternatives so a locally better rewrite cannot block a better downstream path.
- Cached compile diagnostics carried a random `score_fn_*` temporary directory.
  The sweep strips it on both cache writes and reads, including older cache entries.

- `sprint_finish.py --matched-from-diff` counted a `static inline` helper (`ForceObjsReady`,
  #98). That case was already fixed; #109 fixed `inline static` and attribute-prefixed
  helpers, and #116 a return type on the line above the name.
- `Text file busy` on the shared `wibo` appeared in six sessions between 2026-10-31 and
  2026-11-04. Downloads have replaced the binary atomically since; no later session hit it.
- `AtomicToolDownload.test_replaces_running_executable_without_text_file_busy` failed
  intermittently on CI (run 46745446135). The child printed `coreutils: unknown program 'tool'`:
  rust-coreutils dispatches on the kernel's exec path, not argv[0], so the copied `sleep` named
  `tool` always exited, and the test passed only when `poll()` ran first. The stand-in is now
  a shell copy under its own name that reports `ready` before the file is replaced and exits 0
  afterwards. No retry was added: 60/60 local passes, and an in-place write still fails it
  with `Text file busy`.
- Rate limits stopped about ten sessions mid-task. This is outside the repository; short
  scoped threads and the audit in gap 2 limit what a stopped session can strand.
- Code-identical functions fail `--strict-symbols` on string-literal addresses
  (`fn_80076DF0`). The oracle is right; these wait for `.rodata` ownership (gap 9).
- The git guard blocks commits whose command runs in the main checkout. Use
  `git -C <worktree>`.
- `score_fn.py` adds every function it scores to the sprint queue, so rechecking a function
  main already matched (AIMoveInstruction, SetAIMessage and `ResetAIMessageSys` in the apiobject
  benchmark) failed `sprint_finish.py --matched-from-diff` queue accounting. The workaround,
  naming them, listed 11 matches where 8 were new. Finish now leaves functions the unit
  already defined at the merge base out of accounting with a note (3 unresolved → 0;
  record 11 → 8). Both apiobject children hit the same refusal and passed `--queue` or
  `--deferred` by hand.
- `score_fn.py --body` failed with a cc1 redefinition when the body carried a `static inline`
  helper the unit already defined (the nugscn `NuGScnAlloc`/`NuVtxSetStride` drafts after
  a first `--apply`). The body's helper now replaces the unit's copy in place: rescoring such
  a body went from a compile error to a score (1 → 0 compile errors per rescore on
  `fn_80028DAC`, 2026-11-13; `tests/test_draft_score_helpers.py`).
- `tools/quick_wins.py` reads one hard-coded split file, `auto_01_8001752C_text.s`, which a
  later split can leave behind (see gap 1). It does not feed scoring, so it was left; point
  it at the current units when next touched.

## 7. Sweep runtime and cache invalidation

Measured on 2026-11-11 over the 1,353-row sweep, one run at a time with a private
`LSW1_SWEEP_CACHE`: the #117 tools took 1,616 s cold and 837 s warm; #119 takes about
1,000 s cold and 238 s warm, with the same verdict, exact count and target on every row.

- The warm run was Python under the GIL, not compiling: the globals repair's
  declaration pattern backtracks across long indentation on every failed line, 7 s for
  one 80 KB draft. A linear precheck now picks the lines it runs on (identical matches
  over 9,900 drafts and cached m2c outputs).
- Score keys dropped `configure.py` and `config.yml`, which `score_fn.py` never reads and
  which changed in 53 of 238 main commits, and now cover every module `score_fn.py`
  imports (a test checks the closure) and the retail split object `verify_fn.py` compares.
- A missing pack is written as `asm.s` in process instead of by `ls1_task_pack.py`.
- Compile errors drop the temporary directory before the 1,500-character cut and start at
  a whole line, so error text no longer differs between runs or begins mid-name.

The default key still covers the whole unit. `--narrow-cache` keys a score on the
declarations and macro state the candidate can see (preprocessed text before the
function, inline bodies kept, later declarations the body names) and drops other
function bodies from the m2c key as well. MWCC units and a failed preprocess stay on
the whole-unit key.

Measured 2026-11-30 in this worktree, private `LSW1_SWEEP_CACHE` under `work/`, the
preserved cold sweep of `auto/game/levels` left untouched (`work/sweep/results.json`,
106 functions, 1,738 s, whole-unit key). The check after that was five functions
(`NewRumble`, `IsCatagory`, `ResetGameCamera`, `ConfigureComplexShadow`, and `TempleCAlwaysUpdate`, which
calls `exit_by_spline`). Cache-only wall time, hits, and the strict score:

| Case | Whole-unit key | `--narrow-cache` |
|---|---|---|
| Cold | 4.93 s, 0/5 hit | 4.84 s, 0/5 hit |
| Warm | 0.23 s, 5/5 hit | 0.30 s, 5/5 hit |
| After one unrelated body edit | 6.25 s, 0/5 hit | 0.28 s, 5/5 hit |

On that edit, on a visible `extern` retargeted from `s32` to `f32`, on
`exit_by_spline`'s body (`TempleCAlwaysUpdate` 49/49 MATCH → 48/49), and on a string and
four floats planted in another function, `--narrow-cache` matched `score_fn.py`
with the cache bypassed. It does not match when a neighbour body fails to compile:
`NewRumble` stayed a cached MISMATCH 13/21 while the direct score was COMPILE-ERROR,
for a broken body both before it and after it. score_fn compiles the whole
translation unit, so that verdict is real, and the narrow key stays opt-in.

**Worker processes and scoped reruns (2026-12-03).** An unchanged `--all` rerun (488
targets, shared cache) took 235 s with every score and m2c output a cache hit: the
repairs are Python text passes, and threads serialised them on the GIL. Targets now run in
forked worker processes, and each unit's prototype parse is shared across its drafts
(`unit_protos`: `auto/game/obstacle_5` at `-j 1` 47 s → 28 s). The same rerun takes 38 s
with identical rows. After a merge that re-split one unit, kickoff's rerun took 41 s at 99%
hit; one unit (`--all --unit auto/game/obstacle_5`) takes 7 s. The tools digest was not the
invalidator: 10 of the last 371 commits changed a score tool. kickoff printed
`sweep.py --apply`, which covers only the plan item (0 targets in stage s7-data) yet
marked the sweep fresh. It now prints `--all --unit U` per changed unit source, or `--all`
when a header, sweep tool, repair or patch changed. meta.json records the scope, and an
`--all --unit` sweep marks its unit rescored.

**`--stack-structs` draft (2026-11-30).** One extra m2c draft per target, cached like
the sized-deref draft and kept only when it scores strictly more exact instructions.
An m2c error leaves the drafts already queued. Private `LSW1_SWEEP_CACHE`
(`work/sweep-cache` in the worktree); results in that worktree's `work/sweep/results.json`.
The shared 2026-11-10 results were not modified. Over 307 functions the alternative was
kept **0** times. Where it compiled and lost, exact instructions were lower by 906
across 76 drafts, unchanged on 137, and it did not score on 80. The kept draft's exact
count and compile errors are the existing pipeline's. Full-sweep cold/warm times were
not remeasured. Because it never won, the draft is opt-in
(`sweep.py --stack-structs`) and a default sweep pays nothing for it.

## 8. Functions without a source unit are not swept

The blocker report records 131 unswept functions (131,080 bytes) without C source.
They need source-unit scaffolding and compiler wiring before the sweep can draft
them. This is missing coverage, not a compile-error repair; prioritize units by
expected matching yield and preserve the existing split boundaries.

**Resweep (2026-11-30).** `auto/game/config` and `auto/game/force` have C and had no
rows in the 2026-11-10 results. `--include-defined` sweeps a unit's existing
definitions as well as its undefined functions. Same private cache and results path
as the stack-struct measurement above.

| Slice | Functions | Bytes | Exact instructions | Compile errors | Strict matches |
|---|---:|---:|---|---|---|
| config + force, before | 63 | 91,180 | 0 (no rows) | 0 recorded | 0 |
| config + force, after | 20 + 43 | 58,204 + 32,976 | 2,267 + 3,579 = 5,846 | 6 + 3 = 9 (and 1 unhandled) | 6 functions, 788 B, already strict in source |
| `draft:sp-local` still undefined, before | 244 | 325,328 | 35,197 | 0 | 0 |
| `draft:sp-local` still undefined, after | 244 | 325,328 | 34,979 | 16 | 0 |

The six strict matches were not applied: `verify_fn.py --build --strict-symbols` already
passes on the current source for `fn_8010C920` (248 B), `LoadLevelConfigFile` (144 B),
`LoadForceFile` (168 B), `ResetForceLineOfSight` (96 B), `fn_80126E74` (84 B) and `ResetForceStack`
(48 B). New strict matches: **0**.

Of the 492 mismatch drafts in the 2026-11-10 `draft:sp-local` class, 246 now have C
and 2 are no longer symbols, so the resweep is the 244 that are still undefined. On
the 228 that compile both times, exact instructions rose by 2,210 (164 functions) and
fell by 316 (20). The 16 new errors dropped 2,112 exact from the old rows; those
drafts now fail against source that has changed since 2026-11-10. The stack-struct
alternative was not the body that was kept. No new strict match came from the class.

**Closed (2026-12-01).** On the full sweep of 519 targets, `unswept:no-source` is 0
functions. Every code unit has a source file. The three report units without one
(`auto_00_80003328_init`, `auto_00_8000348C_init`, `auto_01_8018CAFC_text`) hold only
linker padding (`pad_*`, 36 B), so there is nothing to scaffold. The 17
`unswept:not-in-results` targets have source and are recorded plateaus or farm targets.

## 9. Strict-only functions wait on `.rodata` layout

On 2026-11-11, 203 functions (54,460 bytes) passed `verify_fn.py --strict-symbols` but
scored below 100% in objdiff, because their units emit literals at other `.rodata`
offsets. `tools/rodata_layout.py` (`gap`, `diff UNIT`, `survey`) measures this and
classifies each byte. The cause in every affected unit is the same: retail ranges keep
the constant pools of dead-stripped functions and a `VuMath.h` string copy at each TU
start ([stripped constant pools](build_config.md#stripped-constant-pools-and-tu-starts)).
Retail-order definitions, the shared `VuMath.h` header and `rodata_layout.py
placeholders` reproduced and promoted `nutrig`, `nugraph_1`, `nugraph_3` and `nuvec`
(40 functions, 10,012 bytes).

`float_literals` now also rewrites a string or double `lbl_` when `rodata_layout.carve`
agrees with no relocation hint. A printable run shorter than eight characters stays a
label: that is the classifier's float case (0.9f reads as `?fff`). A `.double` whose
bytes carve as a string stays a label too. Tests: `tests/test_sweep_literals.py`.

**Automatic placement (2026-12-03).** `rodata_promote.py place UNIT` applies the literal
placement edits of the hand-matched promotions: placeholder split and function move, label
definition over a stub, dead initializer for pool order, `.sdata2` to `.rodata`, and the
interior-label merge. It replays ngc_mtl (#399), cut (#397) and podrace_5 (#395) from their
parents with 0 hand edits (3, 5 and 1 hunks before), and each gates exit 0
([metrics](workflow_metrics.md#automatic-literal-placement)). Tests:
`tests/test_rodata_place.py`.

**Automatic split promotion (2026-12-03).** `rodata_promote.py split UNIT --promote` splits at
the header copies, places each piece's literals, gates every piece and rolls back on any
failure. socksys (+556 B) and nufmvmtl (+384 B) promote with 0 hand edits; the
nuqfnt_ngc merge waits on boundary evidence
([metrics](workflow_metrics.md#automatic-tu-split-and-promotion)).

**Automatic alias repair (2026-12-03).** `place` spells an alias-blocked access (retail names an
interior label that other sources also name) as a base offset, pointer local, separate extern,
overlay or rebase, and keeps a spelling only when the function strict-verifies. Two of the nine
parked rows clear (creature, nucamera). The other seven change schedule with every spelling
([metrics](workflow_metrics.md#automatic-alias-repair)).

**nustring order (2026-11-30).** The referenced prefix is file-scope, not definition
order of the later functions. `__FILE__` and `NuHexStringToI: Invalid character` are
0x54 bytes, then `fn_800077E8`'s pool (`0.0f`, `1.0f`, `-1.0f`, `10.0f`, and the
`lfd` constant at `0x8018D8F0`), then stripped `NuStringTable*` strings, then
`NuStrCatW`'s `"."` and `String buff overrun.`. `nuqt.c`, `nurdpf.c` and `nurdpi.c`
follow as stripped TUs, each opened by a `VuMath.h` copy. That is the ProDG order
once dead-stripped functions sit between survivors.

**TU boundary fix (2026-12-01).** The 4-mod-8 double was a wrong boundary. The range
started at `0x8018D88C`, one `VuMath.h` copy (0x4C) after the copy at `0x8018D840` that
opens the TU, and `numem` owned the copy. Moving the `numem`/`nustring` boundary to
`0x8018D840` and the `nuanim`/`NuHGobjEval` boundary to `0x80190328` (the same copy,
at the tail of `nuanim`) made both `.rodata` ranges 8-aligned and byte-identical to retail with
`#include "numath/VuMath.h"` at the top of each source. The linked image is unchanged.
`nustring` and `NuHGobjEval` are now objdiff 100% in every function, 27/27 and 14/14.
`--strict-gap` before → after: 450 functions / 230,032 bytes → 448 / 229,080; matched
code 637,336 → 638,288 bytes (`fn_800077E8` +280, `fn_8001AF8C` +672), matched data
144,490 → 146,450. Details: [stripped constant pools](build_config.md#stripped-constant-pools-and-tu-starts).

**Survey by unit (2026-12-01).** On the build of `27fc379`, `--strict-gap` lists 450
functions / 230,032 bytes. The largest strict-only units have no `.rodata` range in
`config/GL5E4F/splits.txt`: `aisys` (58 functions, 37,576 B), `levels` (23,656 B),
`creature` (10,140 B) and `sn_vfprintf` (10,040 B). Retail-order definitions cannot
promote them until those ranges exist. Of the code-complete units that do have a range, `apisave`
(14 functions, 2,504 B) reached a byte-identical 660-byte `.rodata` in #333, and #329
carries the same unit plus the `Matching` flag. Their TU boundaries are fixed above. The rest are not code-complete (`obstacle` 79 functions left,
`debris` 16, `gameaiscript` 7, `gcutscn` 3), so their promotion follows plan items.

**Boundary pass (2026-12-01).** Policy: a `.text` or `.rodata` boundary that retail
evidence places (a TU's own `VuMath.h` copy opening its pool, the first user of its
`__FILE__` path) is a correctness fix, not a score change, and is applied when the linked
DOL stays byte-identical. Moving a boundary without such evidence stays forbidden.

| PR | Change | Matched code | Strict-only |
|---|---|---:|---:|
| baseline `27fc379` | | 637,336 B | 450 / 230,032 B |
| #329 | `apisave` Matching; retail `.rodata` order in `gameaiscript`, `chris`, `main` | +32,324 | |
| #338 | `numem`/`nustring` at `0x8018D840`, `nuanim`/`NuHGobjEval` at `0x80190328` | +952 | |
| #339 | `aiscript`/`aisys` `.text` boundary `0x80085A50`, both `.rodata` ranges | +37,576 | |
| #340 | `creature` to `0x800AC8C8`, new `gamecamera.c` to `0x800B02F0`, `.rodata` ranges for all three | +1,268 | |
| after (`f7b298b`) | | 709,456 B | 294 / 157,912 B |
| #349 | `sn_vfprintf` `.rodata` `0x801B01F0..0x801B032C`; per-instantiation string copies | +10,040 | 303 / 174,196 B → 301 / 164,156 B |
| #351 | `config`: `DrawCredits` first (retail `.text` order), placeholders for the next TU's `VuMath.h` copy and demo movie names | +1,192 | 301 / 164,156 B → 298 / 162,964 B |
| #352 | `audio`: `.rodata` starts at its `VuMath.h` copy (`0x801969F8`, was 4 mod 8), `fn_80066524`/`edobjRenderObjects`/`fn_80067294` first (retail `.text` order), interior `.bss` labels merged into `lbl_80399DAC[64]` and `lbl_8039B1AC[64]` | +3,716 | 298 / 162,964 B → 295 / 159,248 B |
| #354 | `audio`: every source definition in retail `.text` order; placeholders for the pools of asm-only `fnAudioSample`/`fn_8006A6C8` and stripped strings; `GetSfxIdN`'s `__FILE__` and message, and `fnAudioSample`'s shared `".wav"`, as named file-scope strings; literals instead of extern pool labels; `0.5f`/`15.0f` first-use order in `fn_8006B328`; retail's own `lbl_801BB464` label in `fn_8006D1BC` | +11,980 | 304 / 164,276 B → 290 / 152,296 B (main after #344) |
| #355 | `terrain`: new unit `auto/nufmv/ngc/HVQM4PlayerEx_2.c` takes `.text` `0x80049DC0..0x8004C118` and `.rodata` `0x80194C0C..0x80194C48` (terrain now starts at `ReadTerrain` and its `VuMath.h` copy, which makes every retail double 8-aligned in the object); terrain definitions in retail `.text` order; `ReadTerrain`'s strings and `__FILE__` as named file-scope strings; placeholders for asm-only and stripped pools; literals instead of extern pool labels | +9,164 | 168 / 92,268 B → 157 / 83,104 B (main after #354) |
| #356 | `apimenu`: 19 functions counted via retail `.rodata` order | +6,896 | |
| #358 | `gcutscn`: `ps2dma`/`gcutscn` `.rodata` boundary at the `VuMath.h` copy `0x80193040` (was `0x8019308C`, 4 mod 8, exactly one 0x4C copy late); definitions in retail `.text` order, with the 48 functions retail emits after `fn_8003EF38` marked `inline` so GCC defers them ([deferred inline functions](build_config.md#deferred-inline-functions)); placeholders for asm-only and stripped pools; over-sized string symbols split | +9,244 | 138 / 76,208 B → 123 / 66,964 B (main after #356) |
| #367 | `nuportal_gen`: `rodata_promote.py split` cut the unit at its `VuMath.h` copies into `nuportal_gen` (`0x8001DCEC..`, `.rodata` `0x80190928..0x80190A3C`), `nuportal_gen_2` (`fn_8001C00C`, `fn_8001C110`), `nuportal_gen_3` (camera setup and clip functions), `nuportal_gen_4` (`fn_8001D0D8`..`fn_8001DC4C`); the head (`NuAnimBuffCreate`..`fn_8001BFC4`, `Nuanimbuffer.c`'s strings) joins `NuHGobjEval`; literals instead of extern pool labels; placeholders for stripped pools and strings. The gate no longer blocks on a function below 100% before and after (`drawClippedPortal`, 132/137 instructions on main) | +6,932 | 827,240 → 834,172 B matched code |
| #368 | `nurndr`: `.rodata` starts at its `VuMath.h` copy `0x80191410` (was `0x8019145C`, 4 mod 8, one copy late; `nutex` no longer carries the copy); definitions in retail `.text` order; the file's strings as named file-scope arrays ahead of the first body, the blend-shape message before `NuTexReadBitmapMMEx`; placeholders for stripped pools and asm-only `fn_80026710`; `lbl_801914A0` split into its three strings. New `rodata_promote.py literals` (25 labels here); `order` now hoists shared declarations | +4,176 | 834,172 → 838,348 B matched code |
| #370 | `ngc_video`: `rodata_promote.py split` cut the unit at its `VuMath.h` copies into `ngc_video_2` (`.text` `0x80033FA8..0x800350B8`, `.rodata` `0x801923E0..0x801924F0`; `ngc_mtl` no longer carries the copy), `ngc_video` (`0x800350B8..0x800376AC`), `ngc_video_3` (`0x800376AC..0x80037A4C`) and `ngc_video_4` (`0x80037A4C..0x80037C1C`, with the folded `ngc_err` strings); the `fn_80037B74` cast macro removed; `VuMath.h` included; literals instead of extern pool labels; placeholders for the pools of asm-only `fn_800340E0`/`fn_80035C10`; `"GP"`, `ngc_video_cpu`/`ngc_video_fixup` kept in `.rodata` with a section attribute (8 bytes or less goes to `.sdata2`); `fn_800365E8`'s conversions after its `0.0f` stores. `fn_80037364` and `fn_800374C8` have no `.rodata` or data evidence, so they stay with the earlier piece. `fn_800350B8` stays at 99.98%: retail loads `lbl_80407F8E` directly after a 4-byte store to `lbl_80407F8C`; the source reads it through `&lbl_80407F8C + 2`, and a direct or volatile access reschedules the block | +3,708 | 838,348 → 842,056 B matched code |
| #371 | `NGCSound`, `NGCStreaming`, `NGCStreaming2`: each `.rodata` starts at its `VuMath.h` copy (`0x80194120`, `0x80194370`, `0x80194498`; each was 4 mod 8, one copy late), so the three shared boundaries move together; `lbl_80194118`, `lbl_80194330` and `lbl_80194490` shrink to their own data. `__FILE__` and `fn_8004730C`'s `"VOICE0 DROPPED\n"` are named file-scope strings ahead of the first body that uses them, because retail emits that string before `fn_80046500`'s although `fn_8004730C` is last in `.text`; placeholders for the pools of asm-only `fn_80046264`, `fn_800457D4`, `fn_80045E40`, `fn_800466E4`, `fn_800476DC` and `fn_80047978` | +1,200 | 842,056 → 843,256 B matched code |
| #372 | `apiobject`: `.rodata` starts at its `VuMath.h` copy `0x8019DDD8` (was `0x8019DE24`, 4 mod 8, one copy late; the copy sat in the unassigned gap after `aisys`); `VuMath.h` included and the local `NuErrorProlog` prototype removed; literals instead of extern pool labels, with `"\\"` written by hand (`literals` skips the backslash string `lbl_8019DF04`); a placeholder for the pool of asm-only `fn_800913BC` | +2,976 | 842,056 → 845,032 B matched code |
| #373 | `force`: `.rodata` starts at its `VuMath.h` copy `0x801ACB18` (was 4 mod 8, one copy late; `cut`'s trailing `lbl_801ACB10` shrinks to 8 bytes); `VuMath.h` included; literals instead of extern pool labels; deferred inline `LoadForceFile`/`fn_801271A0` defined first; placeholders for the pools of asm-only `SetupForceGlobalArray`, `fn_8012184C`, `fn_8012228C`, `fn_80123E98`..`ProcessForceObject` from the new `rodata_promote.py asm-pools`; `RattleForce`'s `"LegShakeL"` as a named file-scope string; a dead `0.0f` initializer in `UpdateProximityObject` for retail pool order. `fn_80123B34` (90%) keeps its own pool order: its `step` variable decides the code and puts `5.0f` first | +888 | 846,232 → 847,120 B matched code |
| #374 | `pickups`: `gameaiscript`/`pickups` boundary at the `VuMath.h` copy `0x801AEC10` (`.text` `0x8013C620`; `Action_FollowPlayer_Level` moves to the end of `gameaiscript.c` and `lbl_801AEC08` shrinks to 8 bytes); `VuMath.h` included; literals; placeholders for asm-only `fn_8013CBAC` and `ResetCoins` pools; `"LegoSingle"`, `fn_8013EF38`'s `__FILE__` and message, `MiniKitDetector`'s `"#"` and `NewPickupDebris`'s `"MK-Appear"` as named file-scope strings; `fn_8013E4DC`'s conversion double ahead of `16384.0f`; `fn_8013E34C` and `ResetPickupShadows` keep their extern labels (the address is hoisted out of the loop) and get the bytes from `__asm__`-labelled statics. `rodata_promote.py literals` now rewrites named and comma-listed externs; `asm-pools` never splits a continued `#define`; `verify_fn.py` verifies an address-taken unnamed 4- or 8-byte pool constant against retail | +1,872 | 847,120 → 848,992 B matched code |
| #375 | `levels`: `rodata_promote.py split` cut the unit at its six `VuMath.h` copies into `levels` … `levels_7` (one `.text`/`.rodata` range each, from retail header copies); `levels` … `levels_5` now build byte-identical `.rodata`. Fixes: `"title"`, `"handle_lod4"` and three filler stubs replaced by retail words; placeholders trimmed where `TitlesDraw`, `fn_800C3A24` and `FindPlayerAndSetWeapon` pools sit, `KaminoEReset` and `Menu_Unknown16_HandleSelection` back on literals, `NuHazeInit` on its extern. `split_chunks` keeps continued `#define`s and block comments whole; `cut_placeholders` cuts placeholders at piece boundaries (dropping the header copy); placeholders and filler stubs go to the piece holding their address, and `reorder` no longer hoists filler stubs (14 → 0 functions fell after the split) | +2,120 | 848,992 → 851,112 B matched code |
| #376 | `levels_6`: a side-by-side retail/built word listing with each word's referencing function showed five placeholders off by the words their neighbouring C pools supply. Trimmed the duplicated pool heads (`UpdateGameMessages`, `NuRndrGrassGobj`, `DrawPanel`), prepended the missing extern-function words (`DrawGameMessages`, `DrawStats`, `DrawTimer`), and added the 8-byte `HintAvailable`/`SetHint` pair and the 26-word tail; `.rodata` is now byte-identical | +6,936 | 851,112 → 858,048 B matched code |
| #377 | `obstacle`: `rodata_promote.py split` cut the unit at its `VuMath.h` copies into `obstacle` … `obstacle_5`. Fixes: `_chunk_kind` keeps a prototype returning a function pointer (`NuErrorProlog`) shared instead of moving it as data (obstacle_6 failed to compile); `split --join N` keeps piece N in piece N-1 for a cut the code cannot take yet, because ProDG carries loop-optimizer state between functions (`fn_80105194` fell 348 B → 0 fell). Alias relocations fixed by naming the retail symbol while keeping the code: `NewStatusRumbleBuzz` addresses its struct through `(u8 *)lbl_801DCFC8 - 0x6C`, `fn_800DF2D4` reads `gSuperkitTotal[0]`, `fn_800E283C` stores `lbl_8040A704[0]`; `Map_DrawMiniKitPanel`'s pool placeholder moved to `0x801A59EC` | +868 | 858,048 → 858,916 B matched code |
| #406 | `socksys`: `rodata_promote.py split --promote` cut the unit at its `VuMath.h` copies into `socksys_2` (`.text` `0x80092E18..0x80095BA0`), `socksys` (`0x80095BA0..0x8009CC00`) and `socksys_3` (`0x8009CC00..0x8009CD4C`) and placed each piece's literals with no hand edits; every piece gates exit 0 with the DOL unchanged. `ComplexSockPosition` stays below 100% (known) | +556 | 886,592 → 887,148 B matched code |
| #407 | `nufmvmtl`: `rodata_promote.py split --promote` cut the unit at its `VuMath.h` copy into `nufmvmtl_2` (`.text` `0x80048348..0x80048528`, `.rodata` `0x80194570..0x801945D8`) and `nufmvmtl` (`0x80048528..0x80049AFC`); `place` added the `VuMath.h` include (dropping the local `NuErrorProlog` prototype) and placeholders for the stripped words; no hand edits, both pieces gate exit 0 with the DOL unchanged | +384 | 886,592 → 886,976 B matched code |
| #409 | `creature`: the automatic alias repair (`rodata_promote.py place`, #408) spelled `fn_800AB534`'s low-byte read of `lbl_8040907C` as a base offset from `lbl_8040907F`, the label retail names, and added a placeholder for the stripped run `0x8019FF18..0x8019FF20`; 57/57 strict, DOL unchanged | +620 | 887,148 → 887,768 B matched code |
| #410 | `nucamera`: the automatic alias repair (`rodata_promote.py place`, #408) spelled `fn_80023628`'s `lbl_80313268.farclip` read as a base offset from `lbl_803132B4`, the label retail names; 31/31 strict, DOL unchanged | +956 | 887,148 → 888,104 B matched code |
| this PR | `obstacle_5`: the side-by-side word listing again located every placeholder off by a neighbouring pool. Placeholders retargeted to retail ranges (`ApplyGravity` +1 word, `UpdateTransfers`, `FindLock`, `fn_800FC4F4`, `fn_800FE2A0`…`Move_ASTROMECH`, `fn_801013FC`…`Animate_SUPERBATTLEDROID`, the `Animate_ASTROMECH` word and a 4-byte tail); `"~p00015"`/`"~p00016"`/`"00X"`/`"00Y"` filler stubs replaced by retail words; `RocketCode`, `PodBoostCode`, `Move_GEONOSIAN` back on string literals and `Animate_YODA` on the earlier pool's named strings. Motion wrappers (`fn_800FC72C`, `Move_STAP`) keep the timer-0x19 compare on the extern and load one `zero` for the 0x26 block (literal there hoists the load; extern everywhere reloads it); `fn_800FC72C` stays at the file end, where it compiles as retail. `.rodata` is byte-identical | +7,904 | 858,916 → 866,820 B matched code |
| hc-20261202 | `debris`: `fn_8005B0BC` computes `rot_y`/`rot_z` before its `0.0f` stores, so its conversion double precedes `0.0f` as in retail (same code; the `"001"` filler stub at `0x801954D0` goes); `DebFree` moves from the end of the file to its retail `.text` slot after `unk_801955E4`, trimmed to `0x801955E4..0x80195600`. `DebrisTrashableSetup` still misses one `.sdata` relocation (`lbl_8040AE80`). Parked `levels` and `obstacle`: each `.rodata` range holds six or seven retail TUs | +2,512 | 127 / 824,256 B baseline → 125 strict-only |
| this PR | `config`: `rodata_promote.py split` cut the unit at its two `VuMath.h` copies (`0x801AA320`, `0x801AA3C4`; neither `config_2` nor `config_3` holds doubles) into `config` (`.text` `0x8010C570..0x8010C920`, `.rodata` `0x801AA2E0..0x801AA320`), `config_2` (`0x8010C920..0x8010CB48`, `0x801AA320..0x801AA3C4`) and `config_3` (`0x8010CB48..0x8011A9FC`, `0x801AA3C4..0x801ABE28`); `lbl_801AA318` shrank to 8 B and `lbl_801AA3C0` to 4 B. `config_2` switched `fn_8010CA18` to literals; `config_3` reordered to retail `.text`, included `VuMath.h`, and placed retail `.rodata` placeholders around the four float-emitting functions (`ConfigureCutScene`, `ConfigureBlupUps`, `ConfigureRippleEffects`, `ConfigureTubes`), with `unk_801AA71C[4]` as a `const char *const` pointer table to `unk_801AA6CC..unk_801AA708`. All three gates exit 0 with DOL unchanged; also counts +6,820 B `.rodata` (`config` 64 B + `config_3` 6,756 B) | +9,456 | 904,648 → 914,104 B matched code |

Matched data 144,490 → 148,182 B. Every relink was byte-identical, and no function's
objdiff score fell. What remains in `creature`/`levels` waits on the literal pools of
unmatched `UpdateLocatorShadows`, `UpdateGameCameraShake` and `NuHGobjRndrMtxDwa`. `sn_vfprintf`
(10,040 B) now has its range (evidence in [SN runtime](build_config.md#sn-runtime));
the strict-only baseline at `997f500` was 303 / 174,196 B. Next step: the
same `VuMath.h`/`__FILE__` evidence pass over the remaining range-less units.

**Promotion workflow (2026-12-02).** The lane above was run by hand: a boundary was found by
reading hex dumps, definitions were reordered with throwaway scripts, and each PR's gate was
four commands (whole-image compare, `regress`, strict verification of every function, newly
counted list). `tools/rodata_promote.py` now does each step: `boundaries` lists every
wrong TU start (one `VuMath.h` copy late, or a head that belongs to the previous TU) ranked
by strict-only bytes in about 7 s; `order UNIT --write [--inline FN...]` puts definitions in
retail `.text` order and checks deferred-inline caller order; `gate UNIT --base OLD
--markdown` runs the whole gate in one command and prints the PR evidence. Before → after:
boundary leads by hand → 32 ranked rows (13 with strict-only bytes at stake); gate 4 commands → 1. `kickoff.py` lists the
strict-only lane and its top units. Playbook: [strict-only promotion](strict_only_promotion.md).
Tests: `tests/test_rodata_promote.py`.
`kickoff.py --start-lane strict-only` claims a unit (as `strict-only-UNIT`, through plan
claims) so parallel hillclimb runs cannot take the same one. It skips the playbook's parked
units, and with `--source-only` it skips wrong TU starts, whose split changes hillclimb holds
for review. It saves the before-report and prints the unit's commands. Before → after: a
strict-only unit could be started by two runs at once → one claim per unit. Tests:
`StrictOnlyLaneTests` in `tests/test_kickoff.py`.
Parks take effect before their docs PR merges (2026-12-03): the lane reads origin/main's parked
table and the shared records `kickoff.py --park-strict UNIT REASON` writes to
`<git common dir>/lsw1-strict-parks/`, not only the checkout's own table. Before → after: 4 of
6 local checkouts with the playbook missed 8–11 of origin/main's 14 parked units, and a new park
reached others only after its PR merged (median 4 min, max 11 min open → merge over the last 11
parking PRs, plus the run until the PR opens and a rebase) → 0 missed, a park holds for every
checkout as soon as it is written. A record is dropped when origin/main lists the unit, after 72 h,
or when its worktree is gone.

`tools/rodata_anchors.py` runs that pass. For every unit with strict-only functions, it
reports the unit's own reference span, its link-order neighbour bounds, the `VuMath.h`
header copy and the `__FILE__` string. It proposes a range only when no other unit's
reference falls inside the span. `regress OLD NEW` lists functions whose objdiff score
fell between two reports. When a split change moves a function to another unit, `regress`
follows it by name (if the name is unique) instead of reporting it as fallen to 0; before
this, the terrain split listed 42 moved functions as regressions, after it 0. Result at `5fa9dc0` (after #349):

- All 32 ranged units hold all of their own references. What is left there is layout
  work (`rodata_layout.py survey`), not boundaries.
- `sn_stdlib` (`strtod`, 816 B): the evidence gives `0x801AFFD4..0x801B01F0`. The strings
  are malloc/free plus the stripped realloc/calloc panic texts. The range starts 4 mod 8,
  and retail's pool double sits at section offset `0x204`. A ProDG object's 8-aligned
  `.rodata` puts it at `0x200`, the same limit as nustring in
  [tooling survey](tooling_survey.md) row 3. Parked: emitting that layout needs
  link-time alignment, which GNU `as` does not do.
- `nufont_ngc`/`nugscn`/`nuhgobj` (2,400 B): the units' `.rodata` references interleave.
  - `fn_80028138` (first in `nugscn`'s split) uses `fonts\ariel16` strings inside
    `nufont_ngc`'s TU, before the `VuMath.h` copy at `0x801917F8`.
  - `fn_800281EC`/`fn_8002823C` use `0x80191844`/`0x80191850`, a TU with no `__FILE__`
    between the copies at `0x801917F8` and `0x80191858`.
  - `nuhgobj`'s `fn_8002A4B0` uses `0x801919E0` inside `nugscn`'s pool.
  - These are retail evidence for three `.text` cuts: after `fn_80028138`, before
    `fn_800282E8`, and after `fn_8002A4B0`. The reference-less stubs
    (`fn_800282D8`–`fn_800282E4`, `fn_8002A5A0`, `fn_8002A5D8`) have no evidence for
    either side, so the cuts are not applied yet.

## 10. Verification counts were mistaken for new progress

The 2026-11-12 Nu3d continuation exposed two separate problems. Short passes
ended while useful structural hypotheses remained, and the benchmark overstated
what those passes achieved. The `nuanim` run behind PR #162 reverified four
baseline matches (2,136 bytes) while adding zero matched report bytes. Kickoff
nevertheless displayed about 11,400 verified bytes per active hour as yield.
`sprint_finish.py` counted every successful final verification, and kickoff and
plan used that total to rank progress. The same issue credited PR #159's
pre-existing `NuTexAnimEnvCreate` match as a new result.

Kickoff now records strict results for the starting queue. Finish retains total
verification counts as validation evidence and separately records new strict
matches. Yield and plan warnings use the latter. Old baselines and newly added
queue entries without a baseline result remain unknown; report byte deltas
cannot replace the strict baseline because constant-pool differences and main
changes affect them. Historical logs are preserved, not retroactively guessed.

**Later queue additions (2026-12-01).** 33 of 161 finished bench runs still read
"new matches unknown", nearly all because a verified name joined the queue after
kickoff (the 2026-11-30 and 2026-12-01 `data` runs, `levels-8`, `debris-1`,
`pickups-turret`). The kickoff snapshot now also records `matched_names`: every
function at 100% in objdiff plus the strict-only set. A later queue addition is new
when it is in neither. Only a legacy baseline without that snapshot stays unknown.
Before: a run with any late addition records unknown. After: it records a count
(`tests/test_sprint_finish.py`). Older records are not backfilled; their baselines
were deleted with their worktrees.

The benchmark logs also locate the effort problem: the second nuhgobj pass made
only 2–4 scoring calls per unfinished function, while the nuportal pass spent
724 calls on `NuAnimCurveEval` without a strict match: 684 returned ERROR
and only 40 produced compiling mismatches. Raw call counts therefore greatly
overstate the explored source shapes; a variant search needs a compiling seed
and its diagnostics inspected before treating its output as evidence of a plateau. Their recorded finish builds
took under a second, so those builds do not explain the low yield. The broad
sweep was also 58 input commits stale, limiting its value as a starting point.

Continuation should reconstruct types and control flow before tuning register
allocation. A low-scoring generated body is a draft, not a plateau; matching a
frame by adding scratch padding does not establish the target's local types.
Keep a child on its current unit while useful hypotheses remain, preserve each
measured candidate, and explain the unresolved instruction or data-layout issue
before deferring it. Do not count fresh worktrees, PRs, or reverified baseline
functions as matching gains.

## 11. Search attempts mostly fail to compile

Baseline 2026-11-12 (`workflow_metrics.py cohorts`): 23,053 of 48,978 scored attempts in
the 17 plan runs of 2026-11-11 were ERROR (47.1%). The Sol short passes reached 69.4%.
The runs that relied on `variant_search.py` reached 91–94%: hvqm4, nutexanm, the first
nucamera pass and nuportal. In nuportal, `NuAnimCurveEval` alone had 684 ERROR scores
out of 724. An ERROR attempt tests no hypothesis, but each one costs a full compile. The
Opus passes with the structural brief had 4.1%.

Search and hand-edit attempts were mixed in the log until now. Score events now carry
`source` (`manual`, `variant_search`, `order_search`), so the rate is reported per
source.

**Fix (2026-11-12).** `variant_search.py` and `order_search.py` (search and `--climb`)
now:

- score the unmodified source first and refuse to search when it does not compile,
  printing the compiler's diagnostic;
- stop after 64 consecutive ERROR variants (`--max-error-run`, 0 disables it);
- warn when more than 20% of a search's variants fail, naming the most common
  diagnostic;
- in `variant_search.py`, skip every combination that contains a rewrite which failed
  on its own.

Before → after, replayed on the logged attempts: a burst whose scores never compiled is
dropped, and any other burst is cut at its 64th consecutive ERROR.

| Cohort | Compile-error rate | Attempts |
|---|---|---|
| recent-2026-11-11 | 47.1% → 4.1% (11×) | 48,978 → 26,953 |
| sol-short-2026-11-12 | 69.4% → 30.0% (2.3×) | 1,048 → 424 |
| opus-brief-2026-11-12 | 4.1%, unchanged | 291, unchanged |

Most of the saving is two searches: `NuCameraCreate` (26,913 of 28,925 attempts ERROR)
and `IpicPlaneDec` (19,896 of 19,899). No logged match is lost. One stopped search,
`NuTexAnimProgSysInit`, would have lost an exact-count improvement from 19 to 25, without a match.
The replay cannot model the pruning, and logs written under `-j` are in completion
order, so it approximates the seed.

**Measured (2026-11-13, `opus-gapfix-2026-11-13`).** Three Opus runs on apiobject (parent
and two children, 1.28 active hours) scored 5,268 attempts, 24 of them ERROR (0.5%):

| Source | Attempts | ERROR | Rate |
|---|---:|---:|---:|
| `variant_search` | 4,790 | 1 | 0.02% |
| `order_search` | 246 | 0 | 0% |
| `manual` | 232 | 23 | 9.9% (parent 16.0%, children 5.1% and 0%) |

That is below both replay predictions (4.1% for the 2026-11-11 runs, 30.0% for the Sol
passes) and below the structural-brief Opus cohort (4.1%). The searches account for 96%
of attempts and almost none of the errors; the error-run stop never had to fire. Hand
edits now carry the errors, and at least 3 of the parent's 20 came from scoring a mid-merge file.
Confounds: Opus rather than Sol, a different unit (apiobject, with OpenSaga bodies for
most functions), and searches started from seeds that already compiled, which the seed
check now requires. The logs do not record seed refusals, so how often the refusal itself
saved a burst is unknown.

**Measured repair (2026-11-13, `aisys-1`).** m2c inferred a local pointer minus
an integer-loaded base as a pointer, then multiplied it by a reciprocal to recover
a node index. ProDG rejects that multiplication. The final-stage
`pointer_byte_differences` repair casts the left operand to the GC address width
(`u32`) only for this narrow expression shape; ordinary pointer arithmetic and
pointer-pointer differences stay unchanged.

Replaying the same four drafts against the same baseline source and compiler
reduced compile errors **4/4 → 0/4 (100% → 0%)**: `Action_GoToNodeRandom`,
`Action_GoToNode`, `Action_MoveAwayFromNode` and `Action_BlockPath`. The
`aisys-pointer-before-2026-11-13` and `aisys-pointer-after-2026-11-13` metric
cohorts select those eight events, excluding an earlier replay against changed
source declarations. The full 32-function scoped sweep improved **5 → 1 errors
(15.625% → 3.125%)**; the remaining `AIScriptProcess` draft has a malformed
callback. This repair produced no automatic matches. All four repaired functions
subsequently matched after assembly-led layout and control-flow work. Three unit
tests cover the repair, exclusions and idempotence; all 91 sweep tests passed.
Local replay evidence is `work/pointer-repair-replay.json` and
`work/aisys-repair-sweep.log`.

## 12. Functions are parked before 25 distinct hypotheses

The median number of distinct compiled candidates per unfinished function was 1 in the
2026-11-11 runs and 2 in the Sol short passes. These counts are a proxy: distinct exact
counts, a lower bound, because old events have no codegen hash. The
[brief](sprint_workflow.md#matching-brief) asks for 25. A later pass matched 9 of the 17
functions the short passes left unmatched (52.9%). Seven of those nine took the Opus
passes 17–25 minutes, so they were not plateaus.

Score events now carry `codegen`, so the count is exact for new runs.

**Fix (2026-11-12).** `sprint_finish.py` refuses to finish when a `--parked` function has
fewer than 25 distinct codegen hashes across all discovered bench logs. The refusal names
each short function and its count. List the function under `--deferred` with the
hypotheses left, or pass `--short-park REASON` when the floor does not apply (for example
a function blocked on `.rodata` layout). The finish record keeps `parked_hypotheses` and
`short_park`. A function whose logs predate codegen hashes reads as unknown and is
allowed.

Before: all 9 of the 17 Sol leftovers that a later pass matched were under the floor
(proxy count), as were 16 of the 17 leftovers. Under the rule none of the 9 could have
been parked without a stated reason.

**Measured (2026-11-13, `opus-gapfix-2026-11-13`).** Distinct codegen hashes (exact) per
unfinished function:

| Function | Best | Distinct candidates | Park |
|---|---|---:|---|
| `APIObjectCollision` | 350/351 | 125 | parked |
| `APIObjectCollisions` | 103/136 | 48 | parked |
| `APIObjectLOSChecks` | 370/380 | 25 | parked; refused at 23, two more candidates, no gain |
| `fn_800913BC` | not attempted | none | `--short-park`: 0xC04 bytes, a long donor hand climb outside the pass |

The median is 48 (Sol short passes: 2, proxy). All three parks reached the floor, and
the one refusal cost two candidates. Park recovery is 0% so far, since no later pass has
run. Re-measure it when the next apiobject pass picks these up.
`workflow_metrics.py` first reported 25 here: two functions scored only while the merged
file failed to compile counted as unfinished with 0 candidates. It now skips
functions with no compiling score in a segment (cohort median 25 → 48).

## 13. Score latency is not yet measured

`score_fn.py` is the cost of every hypothesis, but no log recorded its wall time; only
finish builds were timed (median 0.8–0.9 s). Score events now carry `seconds`. Record the
first cohort's median here, then rank latency fixes (cache hits, compiling only the
function's TU) against it.

**Baseline (2026-11-13, `opus-gapfix-2026-11-13`).** The median `score_fn` wall time is
0.13 s (per run 0.14, 0.11 and 0.14 s, over 5,268 scores). The finish build median is 0.9 s.
At that cost 4,790 variant scores take about 10 minutes of compile time. Latency is not
what limits a pass now; hypothesis quality is. Keep the gap open for the sweep (gap 7),
where builds are long.

**Score CLI replay (2026-11-30).** Across eight ProDG functions and four alternating
before/after repetitions, median CLI latency went from 184 to 177 ms for JSON scores,
246 to 192 ms for the full diff, and 301 to 198 ms for the compact diff. All 96 paired
calls returned identical output and status. Scoring skips disassembly, and both diff
formats render the initial strict comparison. In a separate profile of one JSON score,
loading the symbol table took 105 ms and compilation took 19 ms. Reusing the parsed
symbol table across candidates is the next latency improvement to measure.

**Persistent search scorers (2026-11-30).** The two search CLIs now keep scorer
processes alive for their current search. The workers reuse the parsed symbol table
only when the symbol file's text is identical. Each score reads splits and opens
target objects on the ordinary strict-verification path. Standalone scoring and the
farm's compiler entry point continue to work without a worker pool. Set
`LSW1_FRESH_SCORER=1` to run a fresh scorer for each variant.

The retail replay used three snapshots from the sprint and farm logs. In a worktree
with the release toolchain, split objects and retail DOL, run each command with and
without `LSW1_FRESH_SCORER=1`. The timed replay called the same CLI entry point,
alternated the two paths over three repetitions, and compared each candidate's
source hash, strict report, exit status and compiled function hash. Replay inputs
and raw reports stay local.

```sh
python3 tools/variant_search.py fn_8011A83C work/replay/near.c --limit 8 -j 2 -o work/replay/out.c
python3 tools/variant_search.py InitPickups work/replay/plateau.c --limit 8 -j 2 -o work/replay/out.c
python3 tools/variant_search.py DrawMeleeTargets work/replay/search.c --limit 32 -j 2 -o work/replay/out.c
```

- `near.c` is the `a738c9e017a164c2` sprint's `work/hc-gamevar-clean.c`,
  prefixed with `typedef int s32;`, `extern s32 lbl_804086E8;`,
  `extern s32 NuStrICmp(char *, char *);` and `extern void NuStrCpy(char *, char *);`,
  each on its own line. SHA-256 starts with `316e89cf4132`. Seed 75/76.
- `plateau.c` is `work/InitPickups/attempts/extern-const-array.c` from sprint
  `2e0edc7a2df8bb74`, SHA-256 `03367dde010b…`. The farm stalled this target after
  1,201 seconds on Nov 29. Replay seed 42/51.
- `search.c` is `work/variant_search/DrawMeleeTargets/best.c` from sprint
  `d491e013964442ae`, SHA-256 `cceb6f3b1b11…`. Seed 79/82, 5,781 possible variants.

| Case | Attempts / distinct codegen hashes / compile errors per run | Median search wall, fresh → pooled | Candidate median / p95, fresh → pooled |
|---|---:|---:|---:|
| Near-match | 7 / 4 / 3 | 0.562 → 0.268 s (2.10×) | 121 / 167 → 31 / 150 ms |
| Parked | 4 / 4 / 0 | 0.617 → 0.524 s (1.18×) | 216 / 253 → 171 / 254 ms |
| Large search | 32 / 4 / 0 | 13.334 → 11.345 s (1.18×) | 802 / 877 → 654 / 761 ms |

All 129 paired attempts agreed. The three commands used zero model calls and found
zero new strict-verified bytes. Historical model usage for preparing the inputs is
unknown. The replay reused existing evidence, so wall times exclude worktree setup
and original evidence gathering. The near-match sprint logged 2.2 seconds to create
its worktree and 143.8 seconds of agent startup. That startup is outside the
optimization.

A separate instrumented four-score replay put seed compilation at approximately
16, 119 and 830 ms per case. Fresh strict verification, including target lookup
and symbol parsing, took 135, 120 and 204 ms. With warm symbols it took 30, 17 and
101 ms. Parsing alone cost 104–107 ms fresh and reading the warm key cost about
2 ms. CLI setup and other scorer work inside the timed profile accounted for about
2–5 ms per seed after import. Generating the sampled variants took under 0.1 ms for
the two small cases and 11 ms for 64 large-case variants.

Keep pooling enabled on both search commands. The large case is still compile-bound.
An eight-second comparison of a local alternative scheduling 20 candidates by
rewrite option rank produced 7 distinct codegen hashes with 3 compile errors, versus
4 hashes with zero errors at the existing order. Both searches retained 79/82 and
verified zero new bytes, so the scheduling experiment stays out of the default.

**Reduced ProDG screening (2026-11-30).** `variant_search.py --screen-finalists 4`
replaces unrelated external function bodies with declarations for provisional compiles.
It retains the target, static and inline helpers, and file-scope data. The seed,
screening errors, and up to four finalists with distinct provisional reports go through
full-unit strict scoring. Only a full-unit report can determine the saved draft or
return a match. Promotion still requires the regular build and strict verifier.

Replay the prior `DrawMeleeTargets` levels snapshot as `work/replay/levels.c`. The second
snapshot, `cutscene-alt.c` in the commands below, is
`work/variant_search/fn_8003A878/best.c` from sprint `21bd695f84ea4f2f`.
The inputs have these SHA-256 hashes:

```text
cceb6f3b1b11544ba84763f7b3d5d48359cd7cbea31386cfd65404d5a6ef15a0  levels.c
bfc96a051678d742163c75f361422cf27822c06a975663e0788c3758d3725272  cutscene-alt.c
```

```sh
python3 tools/variant_search.py DrawMeleeTargets work/replay/levels.c --limit 32 -j 2 -o work/replay/out.c
python3 tools/variant_search.py fn_8003A878 work/replay/cutscene-alt.c --limit 32 -j 2 -o work/replay/out.c
```

Repeat with `--screen-finalists 4` using the pooled scorer in both modes. In the initial
eight-candidate instrumented profile on each target, the mean stage times were:

| Case | Preprocess | cc1 | Assemble | ELF fixup | Strict verification |
|---|---:|---:|---:|---:|---:|
| Levels full → reduced | 7.3 → 4.3 ms | 499 → 13 ms | 14.1 → 1.1 ms | 2.7 → 1.7 ms | 35 → 27 ms |
| Cutscene full → reduced | 2.6 → 2.2 ms | 118 → 10 ms | 3.0 → 1.0 ms | 1.7 → 1.5 ms | 13 → 8 ms |

Three alternating 32-candidate runs produced:

| Case | Median elapsed | Attempt median / p95 | Distinct full-unit codegen hashes | Distinct full-unit outputs per elapsed minute |
|---|---:|---:|---:|---:|
| Levels full → screened | 10.400 → 3.200 s | 617 / 697 → 70 / 591 ms | 4 → 4 | 23.1 → 75.0 |
| Cutscene full → screened | 2.648 → 1.138 s | 139 / 214 → 26 / 151 ms | 11 → 5 | 249.3 → 263.6 |

Attempt latency includes both provisional and full-unit attempts in screened runs.
The output metric uses the existing sprint hash of compiled function bytes. Across
the fixed lists, both paths agreed on verdict, status and score for all 64 candidates.
Levels' reported literal reference moved from `.rodata+0x28` to `.rodata+0x0` and
retained the same verified bytes and retail destination. Cutscene's successful
provisional reports had identical reference and difference lists. Its finalist
contains eight named REL24 calls and six SDA21 references. Levels had zero
compile errors. One cutscene candidate failed both paths, so screening repeated that
failure once on the full unit. Audit of candidates outside the shortlist found zero
better strict scores among 28 dropped levels candidates and 26 dropped cutscene candidates.

Under a 12-second cap (`timeout 12`), full levels scored 32 candidates in 10.68 s.
Screening covered 128 candidates in 6.40 s with four full-unit scores. Both confirmed
four distinct outputs (20 per budgeted minute). Under a four-second cap
(`timeout 4`, both `--limit 46`), both cutscene runs covered 38 candidates after pruning.
The full run took 3.08 s and confirmed eleven distinct outputs (165 per budgeted
minute). Screening took 1.26 s and confirmed five (75 per budgeted minute).
Both methods retained strict best scores of `[1,6,0,-79,0]` and `[1,14,0,-125,0]`
respectively, using zero model calls and adding zero verified bytes.

Keep screening opt-in. The levels replay gained 3.25× distinct full-unit outputs per
elapsed minute at a fixed candidate count. The cutscene replay gave up six distinct
outputs under its fixed budget, and reduced bodies can change future rankings by
changing layout or whole-object reference evidence.

## 14. Bench logs were polluted and lost

Two problems damaged the logs:

- `test_no_queue_skips_queue_mutation_after_verifying` called `score_fn.main` without
  patching `bench_note`. Each test run in a checkout with an open bench run appended
  `f MATCH 0 0` to that run's real log. The test now patches it out, and
  `workflow_metrics.py` ignores non-ERROR scores with `target` 0.
- Raw event logs lived only in `work/` of each worktree, so a cleanup day deleted the
  evidence for every metric. `sprint_bench.py finish` now copies the log to
  `~/.cache/lsw1/bench/events/`, and `workflow_metrics.py archive` copies every log it
  can find. 38 logs were archived on 2026-11-12.

Parked and deferred function names now go into the finish record, so park recovery no
longer has to be inferred from scores alone.

## 15. Strict-only functions were counted as plan work

The apiobject pass of 2026-11-13 (`opus-gapfix-2026-11-13`) left `APIObjectCollision2D` as the
item's only function. objdiff scored it 99.6%, but it already passed the strict verifier:
it waits on `.rodata` layout ([gap 9](#9-strict-only-functions-wait-on-rodata-layout)), not
on matching. Across the plan, 159 of the 162 open functions at 90% or more were strict-only.
`plan.py`, `kickoff.py` and `next_target.py` sent children to those functions, and an item
could not close.

`plan.py` now leaves strict-only functions out of an item's targets and lists them on a
`strict-only` line. `strict_gap.verified()` caches the verifier's answers in
`build/GL5E4F/strict_verified.json`, keyed on the report's mtime and size. The first call
after a build takes about 10 s; later calls take 0.2 s. `sprint_finish.py` and
`strict_gap.py` use the same cache.

Before → after: plan functions left 1,306 → 1,147 (1,005,800 → 959,992 bytes); closed
items 18 → 19 (apiobject closed).

## 16. Children got single functions, not items

The same pass matched 8 functions, against 14–25 in earlier runs. Each child received one
large function: child 2 spent its 12 minutes on `APILoadCharacterModels` alone. Once a
child finishes or parks its only function, it stops. `plan.py --next` names one item, so a
parent starting several children had no list of separate items to hand out.

`plan.py --batch N` lists up to N free items, each with its `kickoff.py --start --item`
command. It uses the current stage first, then looks ahead. Rule 6 of the [matching
brief](sprint_workflow.md#matching-brief) gives each child a whole item or queue.

Before → after: 1 item per `plan.py` call → N distinct items. Re-measure functions per
child in the next cohort.

## 17. Plateaued functions kept being scored

`APIObjectCollisions` cost the parent 9.3 minutes after its best score stopped rising. Over that
cohort's logs, `sprint_metrics.plateau()` (25 distinct compiled candidates, the last 10
without a better exact count) fires on four functions. On three it fired before
2.2–11.4 minutes of further work with no gain: `APIObjectCollisions`, `APIObjectCollision` and
`APIObjectLOSChecks`. `APILoadCharacterModels` fired at 758/762 and still matched 4.6 minutes
later. The notice is therefore advice, not a stop.

`score_fn.py` prints `PLATEAU: ...` on hand-run scores once the rule holds. Search tools
set `$LSW1_BENCH_SOURCE` and stay quiet. Brief rule 6 says what to do next: park, try a new
hypothesis class, or move on.

Before → after: no signal → a notice at the plateau. The replay shows 13.6 minutes of
no-gain work across three functions, out of about 77 child-minutes in the cohort.

## 18. Body splicing dropped declarations needed before the new use

The nuanim evaluator draft declared `lbl_80190074` and the diagnostic callback
factory. Both already had correct extern declarations below the source stub, so
`score_fn.py --body` discarded the draft declarations. The replacement then used
an undeclared array and called an implicitly declared integer as a function pointer.
The candidate never reached the strict comparison.

The splicer now forwards the source's actual types before the replacement when
its body supplies externs declared later. Literal disabled branches are masked
when deciding which declarations exist, so a parked `#if 0` declaration cannot
remove an active body extern. Existing visible declarations are retained once.

Before → after: the identical evaluator candidate goes from compile ERROR to
254/449 instructions, **1/1 → 0/1 compile errors (100% → 0%)**. The controlled
replay cohorts `nuanim-forward-extern-before` and `nuanim-forward-extern-after`
in [workflow metrics config](../config/workflow_metrics.toml) use the same unit,
compiler, model and body; only the splice implementation changes. This measures
one blocker, not population throughput. The candidate remains unmatched.

The regression tests cover the real array/callback-factory failure with a host
C89 compile, disabled later declarations and an existing visible declaration.
Two tests fail against the original scorer and all three pass after the fix.

The sweep permuter now uses the same splicer. Its separate implementation
duplicated the particle type and emitter externs when seeding `fn_8007452C`.
The same draft and ProDG build go from 1/1 compile errors to 0/1 at 108/115
exact instructions. The rerun reached the search and lowered the permuter
score from 520 to 310. The candidate remains unmatched.

## 19. Fresh worktrees had no Ghidra project

The nuanim child (PR 166) reported "the local Ghidra project was unavailable". Ghidra 12.1
is installed and a shared seed existed, but only `tools/bootstrap.sh` ran
`ghidra_decompile.py setup`. T3 worktrees run `bash build.sh`, which never did, so
`draft_fn.py` printed a note and wrote no `ghidra.c`.

`draft_fn.py` now calls `ghidra_decompile.auto_setup()` when it would write `ghidra.c` and
the project is missing. That copies the shared seed only; a full import (about a minute) is
never started implicitly, and `LSW1_NO_GHIDRA=1` still opts out. The seed key also covered
`ghidra_decompile.py` itself, so any edit to the tool orphaned the seed and forced a
re-import. It now hashes the Java scripts and an `IMPORT_KEY` string, which changes only
when the ELF layout or the import arguments change.

Before → after: a fresh worktree's first draft had no `ghidra.c` → it has one. The first draft
takes 45 s once; later drafts with Ghidra take about 7 s, and 0.5 s with `--no-ghidra`.

## 20. Drafts lost the unit's types

The same child reported that "m2c pointer-return inference still loses evaluator float
expressions". `sweep.py` already gave m2c the unit source, preprocessed, as `--context`.
`draft_fn.py`, the tool children use by hand, ran m2c with no context. Every float return
and parameter came back as `void *` and struct fields as raw offsets.
`NuAnimCurve2CalcVal` drafted as `void *NuAnimCurve2CalcVal(void **, void *, s32)` with an
unparseable `NuErrorProlog` declaration. With the unit as context it drafts as
`f32 NuAnimCurve2CalcVal(struct nuanimcurve2_s *, struct nuanimtime_s *, s32)` with named
fields.

`draft_fn.py` now passes the owning unit's preprocessed source to m2c. `draft_m2c.c` is the
typed draft. `draft_m2c_plain.c` keeps the context-free draft for comparison, and
`--no-context` makes the plain draft the only one.

Before → after, measured on 60 random unmatched functions of 0x40–0x400 bytes (seed 7), each
scored with `score_fn.py --body` in its unit:

| Draft | Compiles | Mean exact instructions (all 60) |
|---|---:|---:|
| plain (before) | 30 / 60 | 21.3% |
| typed (after) | 54 / 60 | 41.8% |

Every function whose plain draft compiled also compiled typed. Of the 30 that compiled both
ways, the typed draft scored higher on 3, the same on 26 and lower on 1.

## 21. Rodata float labels hide literal pools

ProDG writes each function's float literals into its own `.rodata` pool, and m2c drafts
them as `extern f32 lbl_X[];` loads. The label and the literal load the same value, but
GCC schedules literal-pool loads differently: the `lis` order, and whether a constant
stays in a register across calls. In the nuportal sprint (s2-nu3d, 2026-11-13) three
hand matches needed only this change once their structure was right: `buildFrustrum`
(704 B), `drawViewFrustrum` (332 B) and `NuAnimCurveEval` (172 B), which had plateaued
at 145 candidates with labels.

`tools/sweep_repairs/literals.py` adds a final-stage `float_literals` repair. It reads
every single-`.float` 4-byte `.rodata` object from the retail assembly and rewrites a
label as the shortest C literal that rounds to the same bits, but only when every use is
`label[0]`. The same repair rewrites a `.string` or `.double` label when
`rodata_layout.carve` agrees (gap 9). It produces the all-literal draft first, then each
label alone. Near `FLT_MAX`, dtk prints `3.4028235e38`, which is out of range for
`struct.pack` and makes old GCC warn, so the repair writes the truncated `3.4028234e+38f`
instead.

Before → after (same unit source, nuportal sweep, exact instructions):
`NuAnimCurveEval` 33 → 36, `NuAnimCurveSetApplyBlendToJoint2` 256 → 258,
`NuAnimData2Fixup` 86 → 89, `NuAnimData2Relocate` 98 → 99 and `drawViewFrustrum`
44 → 45. No function scored lower. Tests: `tests/test_sweep_literals.py`.

## 22. Plan items were cut to 15 functions

`next_target.py --plan nuportal` listed 15 of the item's 22 functions. `collect()` returned
all 22, but the CLI's `--limit 15` default (meant for the whole-queue view) also cut plan
items, without saying so. A child took the 15 as its work list.

`--limit` now defaults to all rows for a plan item and 15 otherwise. Whenever rows are cut,
the output says how many and that `--limit 0` lists them all.

Before → after: nuportal listed 15/22 → 22/22. Tests: `tests/test_next_target.py`
(`PlanListingTests`, three tests that fail before the fix).

## 23. Kickoff queued sweep matches as hand work

`kickoff.py` named `transposeClipPlanes` as the next hand target after the parent's sweep
had already strict-matched it. Gap 15's filter does not apply: it reverifies only functions
the report scores at 90% or more from the built source, and a sweep MATCH that has not been
applied is not in the source yet. Kickoff's plan lane built its queue from the report and
ignored the sweep's MATCH rows.

The plan lane now puts sweep MATCH rows last (they stay queued, so finish accounting still
covers them). `--start` and the plan summary print `sweep already strict-matches N of them
(...); apply, don't hand-match` with the `sweep.py --unit U --apply` command, and the
suggested first `score_fn.py` call names the first function that is not a sweep match.

Before → after: sweep-matched functions handed out as hand work 1 → 0 in the nuportal
case. Test: `tests/test_kickoff.py::test_item_start_puts_sweep_matches_last_and_says_apply`.

## 24. `score_fn.py --apply` skipped silently

`--apply` writes only a strict MATCH. On a mismatch, a compile error or a verifier ERROR it
printed nothing about the skip, so children believed a candidate was in the source. With
`--json`, the code returned before the apply step, so even a MATCH was never applied.

Every skip now prints `not applied to SOURCE:` with the reason: the verdict, score and
exact count, `the candidate does not compile`, or `the verifier returned ERROR`. `--json`
applies a MATCH and writes its apply line to stderr, which keeps stdout valid JSON.
`sweep.py` uses `--apply` or `--json`, never both, so nothing is applied twice.

Before → after: unexplained skips 3 paths → 0; `--json` MATCH applied 0 → 1. Tests:
`tests/test_score_fn_apply.py` (three tests that fail before the fix).

## 25. Handoffs skipped the hypothesis floor

The Sol cohort of 2026-11-13 (`sol-batch-2026-11-13`) handed off the aisys-1 item early:
`AIScriptResolveReferences` 3, `AIScriptInitConditions` 3, `AIScriptSetStateByName` 5, `AIScriptProcessorInit` 2,
`fn_8007EFA0` 4, `fn_8007F130` 8 and `AIScriptProcess` 3 distinct compiled candidates, all
under the 25 floor (PR 169). `sprint_finish.py` refused short parks ([gap 12](#12-functions-are-parked-before-25-distinct-hypotheses)),
but `--deferred` had no floor, and the park refusal itself suggested deferring as the way
out. Deferring was the free path.

A `--deferred` function with 1–24 distinct compiled candidates now needs
`--short-handoff REASON` (time, a rate limit, a named blocker), just as a short park
needs `--short-park`. Functions with no compiled candidate on record can still be handed
off untouched. The table shows each deferred function's count, and the finish record keeps
`deferred_hypotheses` and `short_handoff`. The refusal no longer suggests `--deferred`.
The brief's rule 3 says the same.

The compile-error rate behind the 8.7% figure: the two Sol bench runs scored 2,062
attempts with 180 ERRORs (nuanim `t3-64a20ec0-…` 154/1,663; aisys `t3-d590fc6c-…`
26/399). 142 of them are one `variant_search` burst on `NuAnimCurve2CalcVal`, the
declaration-dependency class [gap 18](#18-body-splicing-dropped-declarations-needed-before-the-new-use)
fixed. Without it the rate is 38/1,920 (2.0%). Most of the rest are m2c first drafts that
did not compile. `Action_SetViewDistance`, `Action_SetMinViewHeight`,
`Action_SetMaxViewHeight` and `Action_SetHearDistance` all had ERROR first drafts in that
run; redrafted on current main with [gap 20](#20-drafts-lost-the-units-types)'s typed
drafts, they compile 4/4 (47/105 exact each). No class remains that this pass could fix
in the drafting or scoring tools.

ERROR bench events carried no diagnostic, so classes could only be guessed from
timestamps. `score_fn.py` now records `error`, the first compiler error with its location
and quoted names removed (`X undeclared (first use in this function)`), and
`workflow_metrics.py` reports the five commonest as `error_classes`.

Before → after: aisys-1 short handoffs accepted without a reason 7 → 0 (all 7 refused
until a reason is given); ERROR events with a diagnostic class 0% → every new one. Tests:
`tests/test_sprint_finish.py::test_short_handoffs_need_a_reason`,
`tests/test_workflow_metrics.py::test_error_events_record_a_diagnostic_class`.

## 26. Order search needed hand markers

`order_search.py` searched only blocks a child had marked by hand with
`/* order: begin */` and `/* order: end */` in a scratch file. With `--body`, it wrote
the whole spliced unit to `best.c`, which then had to be cut back to the definition before
`score_fn.py --body` could take it.

`--auto` marks the blocks itself: every run of two or more plain statements (assignments
and calls on lines of their own, at any brace depth; not declarations, control flow or
labels). [Gap 29](#29-automatic-ordering-crossed-dependencies) later restricted
automatic runs to preserve calls and obvious dependencies. When runs exceed `--limit`, it keeps the one nearest the seed's
first score difference (source position against instruction position, a rough mapping),
and `--climb` searches them all. With `--body` or `--auto`, `best.c` holds the definition
plus the body file's own externs, ready for `score_fn.py NAME SOURCE --body best.c --apply`.

Before → after: markers needed 1+ → 0. On the `Action_SetViewDistance` draft, `--auto`
found 3 runs (8 variants, 0 compile errors), and `best.c` went from the 1,992-line unit to
the 76-line definition, which scores the same through `--body`. Tests: `AutoBlockTests` in
`tests/test_order_search.py`.

## 27. Declaration search permuted assignments

`variant_search.py` accepted an absent separator between a type and a local name.
For `count = NuFileReadInt(fh);` in `NuMtlRender`, regex backtracking invented type
`coun` and variable `t`. The declaration-order dimension then moved that assignment
before `struct nughgtex_s *tex;`, producing C89 parse errors from a compiling seed.

Require whitespace or a pointer star between the type and name. Two regression
tests reproduce the real texture-loader case and reject plain assignments; both
fail with the previous parser. A controlled replay of the same source, compiler,
300-candidate budget and eight jobs gives 96/279 errors (34.4%) before and 0/183
after. The valid search is smaller because it permutes four declarations rather
than four declarations and an assignment. Best score stays 81/93; no match is
attributed to this tool fix. The cohorts and comparison live in
[`config/workflow_metrics.toml`](../config/workflow_metrics.toml).

## 28. Pointer-array cursors retained byte displacements

The raw `LEGO_AISysCreatureInteraction2D` and `AISysCreatureInteraction3D` drafts inferred `void **` cursors but
retained PPC byte steps (`+= 4`) and byte offsets inside explicit word accesses.
C then scaled those displacements by another four. Ordinary pointer indexing
was already correct.

The speculative `pointer_array_bytes` final-stage repair tries a four-byte
cursor step as one element and inserts a byte-pointer cast beneath explicit
word accesses. Other step sizes and ordinary indexing stay intact. The existing
strict scorer decides whether to retain the alternative; verification is unchanged.

Before → after, replaying two captured drafts against the same source/compiler:
`AISysCreatureInteraction3D` 97 → 104/201 exact instructions; `LEGO_AISysCreatureInteraction2D` 143 → 144/273.
Combined: 240 → 248 exact, compile errors 0 → 0, strict matches 0 → 0.
The affected sweep was rerun with `--apply`: no strict matches were available.
This is draft improvement, not eight matched instructions or a throughput claim.
See the [measurement](workflow_metrics.md#pointer-array-byte-cursor-repair).

Tests: `tests/test_sweep_pointer_arrays.py` covers captured cursor/offset forms,
idempotence, decimal/hex steps, and preservation of normal indexing and unrelated
arithmetic. Disabling the repair makes the captured regression fail.

## 29. Automatic ordering crossed dependencies

Both #173 and #174 used gap 27; this follow-up uses the next free number, 28.
On aisys-2b, automatic ordering's winning ai2-loader candidate moved `result = 0`
after `result = allocate()`, erasing the allocation. Another path-loader winner
moved a backup copy before the store it consumed. Compiling successfully and
improving an instruction score did not preserve semantics. Both were rejected.

Automatic runs now stop at calls, increments/decrements, direct scalar def/use
conflicts and repeated lvalue expressions (including raw m2c pointer syntax).
Explicit markers retain their author-reviewed behavior. This is a bounded
syntactic guard: different expressions may still alias and every result still
needs target-assembly review.

A native C replay of the captured allocation pattern generated 24 candidates,
12 with the wrong return value, before; it generates two, both correct, after.
The captured regression fails with the old automatic block builder. Six tests
in `tests/test_order_search_dependencies.py` cover the allocation, reader order,
scalar dependencies, raw memory copies and execution of generated C.

The same three real drafts were replayed with unchanged budgets (250/200/200):
650 → 650 scored variants, zero compile errors and zero strict matches both ways.
The previous ai2-loader winner's scalar reset and path-loader backup inversion
are no longer candidates. The new best TestPathCnx draft scores 375/771 and is
unapplied. See the [measurement](workflow_metrics.md#automatic-order-dependency-barriers).

## 30. Parallel worktrees oversubscribed the cores

On 2026-11-23, 16 matching children ran at once on a 16-core host. Every
checkout used the old defaults: `sweep.py -j 16`, uncapped `ninja` in `build.sh` and the
tools, `sweep_report.py` at cores − 2, `pattern_library.py` at all cores, and Ghidra
at half the cores. Load averages stayed between 29 and 35. Children waited on
compiles and searches, and some added their own `work/local-bin/ninja -j 4` wrappers
before building.

Every one of those defaults now comes from `tools/jobs.py`. `LSW1_JOBS` takes
priority. Otherwise the CPUs allowed by process affinity are divided by the number of worktrees whose
`.ninja_log` changed in the last 30 minutes, with a floor of 1. Explicit flags
still override.

Before → after, for the same 17 active worktrees: the default sweep fan-out falls
from 16 jobs per checkout (272 in all) to 1 per checkout (17). A lone checkout
still gets all 16. Tests: `tests/test_jobs.py`.

## 31. Finished claims blocked the next item in local sweeps

After this worktree finished `gameai` and claimed `socksys-2`, the same
`python3 tools/next_target.py --json --no-remote --unit auto/camera/socksys/socksys`
command returned zero candidates before the fix and eight afterward. The finished
claim sorted ahead of the unfinished one and supplied the local item filter.
Processing unfinished claims first restored the next item's targets while
preserving both ownership records for sibling worktrees.

## 32. Plateaued farm targets get no structural suggestions

The farm only randomises a seed. A target can sit on one score for thousands of
iterations (`NuPPLoadBuffer` was still at permuter score 145, base score 145, after
14,340 iterations in the shared farm log). Nothing in that loop asks for a different
type, signedness, declaration order, temporary, volatile, loop shape or inline helper.

`tools/farm_suggest.py` is that step, off unless `LSW1_FARM_SUGGEST_CMD` or
`--model-cmd` is set. The unattended farm, its systemd unit and its quota do not
call it. A round appends a `suggest` line to the farm `yield.log`, which
`farm_yield.history` reads, and permwatch labels the target `model suggestions`.
Kept candidates become `output-*` seeds so the next random run starts from the best
of them. A score of 0 is the existing `permuter-wins` item.

Before: 0 `suggest` lines in the shared farm `yield.log`. After: still 0 there.
`cursor-agent`, `claude` and `codex` are installed on this machine and none was
logged in, so no live round was run and park recovery is unchanged. The measurement
is a later match of a function that has a `suggest` line, counted by the park
recovery metric.

**First live rounds (2026-12-01).** One round each with `claude -p --bare --model
sonnet --tools ""` on the three longest-plateaued targets in `farm_yield.history`:

| Target | Flat runs / runs | Farm best | Round result |
|---|---:|---:|---|
| `NuPPLoadBuffer` | 3 / 6 | 145 | 6 of 8 candidates kept at 145; none better |
| `Action_EngageOpponent` | 7 / 14 | 630 | 1 candidate at 639, equal to the seed's own rescore; installed as a smaller seed, no gain |
| `Action_SnapToSockPosition` | 3 / 6 | 185 | 1 candidate at 755; nothing kept |

`suggest` lines in the shared `yield.log`: 0 → 3. Score gains 0, `permuter-wins` items 0.
Two limits showed up. The AI script targets' farm sources are 56–58 KB, so the default
48,000-byte prompt bound refuses them; they ran with `--prompt-bytes 120000
--candidates 1 --timeout 900`, because every candidate is a whole file. And the
suggestion scorer rescored `Action_EngageOpponent`'s best output at 639, not the
permuter's 630, so "at least as good as the seed" compared against a different number.

**Function-scoped prompts and the rescore fix (2026-12-01).** Both limits are fixed
in `tools/farm_suggest.py`.

- *Rescore mismatch.* Not the base, the object or the farm tools: `permuter_score`
  built `Scorer(ign_branch_targets=False)`, the constructor default, while
  `permuter.py DIR` sets `ign_branch_targets=True` (its `--no-ignore-branch-targets`
  is a `store_false` flag, so the dataclass default and the command-line default
  disagree). Scoring the permuter's own `debug_compiled_object.o` gave 639 and 630
  with the flag off and on. After the fix `Action_EngageOpponent`'s `output-630-1`,
  `base.c` and the 9.5 KB seed from round 1 all rescore at 630, and
  `Action_SnapToSockPosition` (185) and `NuPPLoadBuffer` (145) equal the farm bests.
  Round 1's "639" candidate was therefore a 630, equal to the seed, not worse.
  The scorer settings are one constant (`PERMUTER_SCORER`) with a test that pins them and
  one that checks them against a local permuter checkout. One residual difference: the
  permuter compiles its own pretty-printed regeneration of `base.c`, `farm_suggest` the
  text as written, under a different temporary file name (cc1 records it, so the
  objects differ byte-wise). The permuter's own object, the regeneration and the raw
  text all scored 630 here.
- *Prompt size.* The prompt is the target function's own text, the declarations it
  uses (types, structs, externs, prototypes, tables, found by a token closure over
  `permute_review.parse`; the target's own name in a dispatch table is not a use, and
  another function appears as its prototype unless it is `static` or `inline`) and the
  diff. The model returns replacement definitions, which `score_fn.splice_body`
  puts into the full `base.c` (new externs are kept, redeclared ones dropped). A
  reply with no definition of the target is a recorded `parse` error. `--whole-file`
  keeps the old exchange.

| Target | Source | Prompt before | Prompt after | Round (4 candidates, Sonnet) |
|---|---:|---:|---:|---|
| `Action_EngageOpponent` | 58,063 B (round 1), 9,511 B now | 71,208 B, refused at the default 48,000 B | 22,670 B | scores 1080, 840, 640, 880 against seed 630; nothing kept |
| `Action_SnapToSockPosition` | 55,944 B | 64,133 B, refused at 48,000 B | 17,148 B | 185, 385, 390, 2435 against seed 185; one equal candidate installed |
| `NuPPLoadBuffer` | 3,315 B | 9,054 B | 6,136 B | 175, 145, 910, 145 against seed 145; two equal candidates held (permuter running) |

`suggest` lines in the shared `yield.log`: 3 → 6. Score gains 0, `permuter-wins`
items 0, no target reached 0. For Action_EngageOpponent the model gets most of its
prompt from the 11 KB diff, so the next lever there is a shorter diff, not fewer
declarations. The structural suggestions still produce equal scores at best; the
farm still needs a better hypothesis class, not a bigger prompt bound.

### Whole-job trace and retry brief (2026-11-30)

Baseline is `182fd5e` (#301 pooled scoring, #303 opt-in reduced screening,
#304 opt-in declaration-scoped sweep cache). Timings below use the same archived
seeds and default full-candidate searches as the pooled-scorer replay above.
The change is off-plan tooling to make retries cheaper across units.

| Archive event suffix and target | T3 request to run start | Launch to kickoff | Kickoff to first target score | Matching / finish | Target score events / codegen hashes / errors |
|---|---:|---:|---:|---:|---:|
| `a738c9e017a164c2`, `fn_8011A83C` | 2.1 s | 146.0 s | 11.9 s | 28.1 / 37.7 s | 3 / 2 / 0 |
| `2e0edc7a2df8bb74`, `InitPickups` | 1.7 s | 90.1 s | 13.2 s | 299.6 / 40.6 s | 3 / 2 / 0 |
| `d491e013964442ae`, `DrawMeleeTargets` | 1.6 s | 80.9 s from T3 and bench timestamps | 703.8 s | 3627.6 / 22.1 s, entire unit | 2023 / 16 / 6 |

The first two runs spent 2.2 and 1.8 s creating their worktrees. The remainder
before kickoff includes agent setup and tool calls. The near-match checked
kickoff twice and built twice after main advanced, then achieved its first
strict match 21.3 s into the sprint (304 new bytes). The parked retry read the
plan and kickoff repeatedly, consulted the existing park and target assembly,
then spent most of matching time on the anonymous literal. The first two scores
were 51/51 with unverified references, the last was 42/51, and it parked with
zero new bytes. Its farm log separately records a 1,201 s stall. Ad hoc attempts
that did not reach the bench log are outside the score-event totals.

The levels run built once in 8.9 s and reran kickoff to resolve scope after
finding an open PR on the recommended item. It delegated other unit functions.
Its `DrawMeleeTargets` scorer times sum to 1,559 s of work, which can overlap,
across 2,000 variant and 23 manual score events. The function parked at 79/82.
The unit logged 8,832 verified bytes; its new-verified attribution is unknown.
The ledger's launch-to-finish usage snapshots moved by +5 and +11 percentage
points across Codex accounts for near, +24 and +3 for plateau, and +44 for
Claude on levels. These are shared-window observations, so per-thread model
usage, turn counts and model/tool wall-time attribution are unknown. No manual
steering appears in the sampled parent runs. Human intervention in child or
out-of-band work is unknown.

For a known seed, compare the manual evidence calls against the kickoff packet:

```sh
rg -A1 '^function = "FN"$' config/plan.toml
python3 tools/score_fn.py FN work/replay/CASE.c --no-queue --diff-json
python3 tools/kickoff.py --resume-target FN work/replay/CASE.c
```

Use the three searches and exact snapshot locations above. In the manual
command substitute the literal target for FN. Local raw reports go under
`work/replay/`. The complete seed SHA-256 values are:

- near: `316e89cf41322592df177d4aa8470bfef85e9ea70dfb4695ac85e4942b10784a`
- plateau: `03367dde010bfe1bc69249ad97e840307c82f7e301c078dfbee276766d36a114`
- search: `cceb6f3b1b11544ba84763f7b3d5d48359cd7cbea31386cfd65404d5a6ef15a0`

The packet is opt-in. It invokes the existing strict scorer once per request,
without disassembly or queue writes, and reads the current park entry. The
seed path and the exact score command remain explicit. Nothing is cached:
the seed, symbols, splits and target object are read by the ordinary scorer
for each call. Retain the standard build refresh when splits change. A packet
is a point-in-time report. Acceptance still uses `verify_fn.py --strict-symbols`
and promotion still follows the unit workflow.

Nine alternating local preparations per target measured startup through the
first usable report, including packet generation. The three fixed searches
then ran once per path with a 35 s cap per search, two scorer workers, and
zero model calls.

| Case | Prep median/p95, manual → packet | Search wall, manual → packet | Attempts / hashes / errors (both) | Distinct scored hashes/min including prep, manual → packet | Best exact |
|---|---:|---:|---:|---:|---:|
| Near | 383/674 → 177/223 ms | 0.362 → 0.345 s | 7 / 4 / 3 | 322 → 460 | 75/76 |
| Plateau | 281/376 → 255/279 ms | 0.600 → 0.570 s | 4 / 4 / 0 | 272 → 291 | 42/51 |
| Broad | 2136/2351 → 796/898 ms | 12.387 → 11.750 s | 32 / 4 / 0 | 16.5 → 19.1 | 79/82 |

Candidate scorer median/p95, from the bench timestamps rounded to centiseconds,
was 20/70 → 20/50 ms for near, 110/140 → 115/130 ms for plateau, and
710/770 → 660/720 ms for broad. Search code and inputs were identical, so these
single-run differences measure timing noise rather than a scorer change.

The minute rates use median prep plus the single search wall time. The
manual path issues two evidence commands and the packet issues one. Bare
`score_fn.py --no-queue --json` medians were 136, 190 and 743 ms. The packet
adds the park and next action. It omits the compact objdiff listing, which
remains available on demand. The first prototype retained this listing and
regressed preparation on the near and parked seeds; the final packet reads
the first difference from strict JSON in-process instead.

All candidate event tuples (function codegen hash, verdict, exact and target
counts) and saved winning sources agreed on paired replay. The codegen hash
covers function bytes before relocations. It can undercount outputs that
differ only in references and cannot stand in for a strict verdict.
`score_fn.py FN work/replay/CASE-packet.c --compile-only -o work/replay/CASE.o`
followed by
`verify_fn.py FN --object work/replay/CASE.o --strict-symbols --json`
confirmed a mismatch on every best candidate. Both paths verified zero new
bytes. There is no measured change in live model turns or time to park.

The preparation savings are small against the historical run times. To check
the next bottleneck, replay the broad seed with `--limit 20 -j 2` and a 20 s
cap on both paths. The experiment orders `variant_search.combos` by
`(sum(choices), count_nonzero(choices))` before passing it to the same search.
Default order scored four codegen hashes in 8.254 s (29/min), with zero compile
errors. The experimental order scored seven in 8.618 s (49/min), with three
errors. Candidate median/p95 was 730/801 ms versus 747/864 ms. Both returned
79/82, zero verified bytes. The experiment changes which variants are tried,
so it stays out of default scheduling. Keep the packet opt-in for named
retries. These results do not establish a whole-job speedup.

### Evidence-driven scalar float probe (2026-11-30)

At baseline `d91252b`, retry packets (#306) already show the strict mismatch
and park record. Sweep's existing float repair runs late, after other alternatives.
The opt-in kickoff probe applies the same literal conversion rules to a narrower
case: a current near-match, a retail `lfs` naming a single-word float pool in
the target unit, and a matching extern whose uses in the draft are all scalar
reads. It compiles one joint replacement through the usual scorer. It keeps
the seed, retains the probe source and strict report, and does not apply changes.

**What closed the gap in previous runs.** The development case,
`drawViewFrustrum` (`daa11b5`), replaced three equivalent extern loads with
literals, exposing the register and load order seen in the retail assembly.
`NuAnimCurveEval` (`1d3f879`) also removed temporaries and moved literals to
their consuming stores. `DebrisPosOrientationMtx` (#297) needed aggregate-copy layout and
an inline helper; the target uses an address/stride pattern that a float
rewrite cannot explain. `fn_8006DA58` (#302) needed indexed halfword operand
order and a load before mask materialization, visible in the `lhzx`/mask
sequence. The case-boundary mismatch in `AddVariableShotDebrisEffectMtx3` was independently
resolved below by the existing explicit-default variant.

**Why parked candidates repeated.** `InitPickups` reached 51/51 with an
unverified reference; array variants changed address materialization and
register allocation, and a scalar literal cannot preserve the address-taking
semantics. `DrawMeleeTargets` parked at 79/82 after 2,023 scorer calls for 16
recorded function-byte hashes. Its remaining differences were load and
argument scheduling. The archived 75/76 `fn_8011A83C` snapshot is a non-float
near-match control. Neither latter seed has a confirmed scalar pool edit.

**Replay.** The reference and probe each had a ceiling of 3 compiles and
12 seconds per target, with zero model calls. The probe uses one seed
compile and at most one additional compile. The reference is the existing
variant search using one worker:

```sh
python3 tools/variant_search.py FN SOURCE [--body DRAFT] --limit 3 -j 1 -o work/first-pass/baseline.c
python3 tools/kickoff.py --resume-target FN SOURCE [--body DRAFT] --float-probe work/first-pass/probe.c
python3 tools/score_fn.py FN work/first-pass/probe.c --compile-only -o work/first-pass/probe.o
python3 tools/verify_fn.py FN --object work/first-pass/probe.o --strict-symbols
```

The first two commands are timed; the independent verification is outside
the budget. Use a new output filename for every probe. All unit sources
came from the named historical revisions, with headers and the pinned
compiler from the baseline checkout. No eventual source patch was in
the replay inputs.

- `portal-pre.c`, `portal-late.c`, and `portal-earlier.c` are
  `src/auto/nu3d/nuportal_gen.c` from `daa11b5^`, `1d3f879^`, and
  `b802716^`. SHA-256 prefixes: `c5227d7303c6`, `e00418392a7a`,
  `97b9b87063a3`.
- For the six archive cases below, use
  `work/sweep/FN/sweep_draft.c` from the primary checkout's Nov 7 sweep
  as `DRAFT`, and `git show COMMIT^:src/auto/UNIT.c` as `SOURCE`.
  Draft SHA-256 prefixes are in the table.
- The three controls use the near, plateau and search inputs and hashes
  from the whole-job trace. Raw reports and candidate source stay local
  in `work/first-pass/`.

| Target | Input or unit parent / draft hash prefix | Attempts / distinct bodies, search → probe | Search → probe wall (s) | Outcome |
|---|---|---:|---:|---|
| drawViewFrustrum (development) | portal-pre | 3 / 2 → 2 / 2 | 0.47 → 0.71 | Probe matches on compile 2, 332 B |
| NuAnimCurveEval | portal-late | 3 / 2 → 2 / 2 | 0.49 → 0.78 | Probe regresses 41/43 → 40/43, seed retained |
| drawSquare | portal-late | 1 / 1 → 1 / 1 | 0.35 → 0.25 | Seed matches on both paths |
| fn_8001D0D8 | portal-earlier | 0 / 0 → 1 / 1 | 0.12 → 0.29 | Search has no variants, seed 58/97, probe abstains |
| FinishLoop | e65357a^ game/main / 02c829d69fdb | 3 / 2 → 2 / 1 | 0.39 → 0.75 | Both 30/31 |
| fn_8006DD1C | 72350d4^ gamelib/audio / b63bf139c2db | 1 / 0 → 1 / 0 | 0.27 → 0.19 | Seed compile error on both paths |
| AddVariableShotDebrisEffectMtx3 | 3c25452^ gamelib/debris / 73235e7f78ad | 3 / 2 → 1 / 1 | 0.42 → 0.24 | Search matches on compile 2, 264 B, probe abstains |
| KashyyykBUpdate | 6e9c753^ game/levels / 7e25722928b7 | 3 / 2 → 1 / 1 | 1.85 → 0.68 | 59/64, probe abstains |
| Action_FollowPath | c39e0e7^ ai/aisys/aisys / 40a618310322 | 1 / 0 → 1 / 0 | 0.43 → 0.43 | Seed compile error on both paths |
| fn_8007452C | 598fb85^ gui/gamemenu/apimenu / a33c747ca29d | 3 / 2 → 1 / 1 | 0.51 → 0.31 | 108/115, probe abstains |
| InitPickups | plateau | 3 / 3 → 1 / 1 | 0.58 → 0.28 | 42/51, probe abstains |
| DrawMeleeTargets | search | 3 / 3 → 1 / 1 | 2.37 → 1.18 | 79/82, probe abstains |
| fn_8011A83C | near | 3 / 3 → 1 / 1 | 0.32 → 0.60 | 75/76, probe abstains |

Outside development, first-compile matches were 1/12 on either path.
Within three compiles, search matched 2/12 and the standalone probe matched
1/12. The probe abstained on seven cases, attempted two held-out edits,
and reported two input compile errors. No new park was recorded. The three
winning sources passed separate `verify_fn.py --strict-symbols` checks.
All bytes are historical replay bytes; no present-day matching progress
was booked. Distinct bodies are hashes of compiled function bytes before
relocations, not separate proof of strict verification.

**Follow-up experiment.** The missed `NuAnimCurveEval` label begins a larger
pool, so the narrow probe excluded it. An offline test substituted both
constants, inlined the single-use projection load, and tried both edits
together. None matched (40/43, 41/43, and 40/43). The branch-structure
alternative was stronger: retail `AddVariableShotDebrisEffectMtx3` branches on zero and adding
`case 0:` beside the existing default gave 66/66 from 60/66. Variant search
already generates that edit, so it needs no duplicate implementation.

Keep the float probe opt-in. It recovered a known match but failed to
improve held-out first-pass rate. The smaller budget and abstentions are
useful observations for routing, without evidence for replacing broad
search or claiming a general match-rate improvement.

## 33. Table and frame sweep classes are tags, not causes

[Strategy](strategy.md) named `reloc:symbol+offset` and `frame:smaller-same-gprs` as the
two largest blocker classes and proposed inferring array-of-struct types for the first
and testing missing locals or inlined helpers for the second. A full sweep of 519
unmatched targets on 2026-12-01 (47 min, 0 strict matches, 3 near misses ≥ 90%) gives
these sizes, with `sweep_report.py --json`:

| Class | Functions | Bytes | ≥ 80% exact | 50–80% | < 50% |
|---|---:|---:|---:|---:|---:|
| `reloc:symbol+offset` | 78 | 104,672 | 1 | 34 | 43 |
| `frame:smaller-same-gprs` | 117 | 184,964 | 1 | 37 | 79 |

The worked examples are already matched: `lbl_803D8280` is typed in `part.c` and
`apimenu.c`, and neither `fn_80075C78` nor `fn_80066498` is in the unmatched sweep.
The 78 remaining `symbol+offset` functions fold an offset into about 60 different base
symbols. The largest group is `lbl_803E0298` with 9 users, then `lbl_801DC074` with 6
and `lbl_801D68E0` with 5. Most symbols have a single user.

The best candidate, `FactoryDUpdate` (398/451 exact), has one `[reloc]` row
(`lbl_802DA750+0x18`). Its other mismatches are a reused address register that retail
rematerialises at each call (`addi r3, r31, lbl@l` each time) and a store/compare
chain order. In `levels`, `UpdateGameComplete` already has its row and entry types and stays
parked on loop and register shape. Typing a table fixes one or two instructions per
function, and none of these functions is within two instructions of a match. So
`tools/infer_table_types.py` was not built. Ten strict matches cannot come from this
class without the hand work the plan items already schedule.

Next step: count the `[reloc]` rows per function. Build type inference only when a
cluster has functions whose only differences are those rows.

**Frame class test (2026-12-01).** In 96 of the 117 `frame:smaller-same-gprs` drafts, m2c
takes the address of an `spXX` scalar, which means a stack struct or buffer typed by its
first word. `frame_buffer` already widens the topmost such slot. The new score-gated
`frame_gap_buffer` repair widens the lowest one up to the next slot the draft names.

- On the 38 class drafts at 50% or better, it raised 8 of them (LoadWorldInfo 507 → 545,
  NuHGobjEval's `NuHGobjRndrMtxDwa` 110 → 122, `fn_8000F65C` 64 → 79) and matched none.
- A unit resweep kept it for `NuHGobjRndrMtxDwa` (110 → 122 exact).
- The best class member, `fn_800456D8`, is parked at 59/63. A 0x100-byte buffer plus a
  0x20-byte request struct reproduces its frame exactly (58–59/63). What is left is
  scheduling of the buffer address and of `lbl_804082A4`'s load around
  `lbl_804082B4 = 1`, not the frame.

The frame class is a missing-local symptom that the repair now covers. Its functions stay
unmatched for the same register and control-flow reasons as the rest of their plan items.
New strict matches from both classes: **0**.

## 34. Short runs took items they could not finish

On 2026-12-02 three 15-minute hillclimb runs (hc-20261202-000209, -000433 and -000641) took
the plan's next item in turn: `data` (no functions; it advances only through the strict-only
lane, which short runs may not start), `parked-retry` (near misses that already took a full
pass) and `terrain-2` (one 7,100-byte function). All three finished no-change.

`kickoff.py --start --item next` now picks the item. With `--budget-minutes` at most
`plan.SHORT_BUDGET` (30), it takes the first of `plan.short_items()`: permuter-farm ports
first, then other items smallest unparked function first, skipping the data item and the
parked-retry lane. Longer budgets keep the plan's next item. On the same plan state, the
three picks became `obstacle-5` (412 B), `levels-6` (500 B) and `force-1` (608 B): unfit
picks 3/3 → 0/3. Hillclimb's lsw1 kickoff passes `--item next` with the run's budget.

## 35. Agents re-derived function context per question

Before drafting, a child read a function's unit from `splits.txt`, its percent from
`report.json`, its callers with a grep over `build/GL5E4F/asm`, its park from
`plan.toml` and its pair from the PC anchors: five commands with five output formats.
Nothing said which answers a rebuild had made stale, and conclusions about a function
(a field, a likely name, a ruled-out donor) lived only in PR text and handoffs.

`tools/lsw1_session.py` ([agent session](agent_session.md)) answers all of these in one
`lookup` from a resident session, with `changes_since` tokens for staleness. It also
carries an append-only fact store (`config/GL5E4F/facts.jsonl`) whose records need a
status and evidence. Measured on `74ff9ce4`: commands 5 → 1, `lookup` 108 ms (cold
`ls1_lookup_symbol.py`) → 3.9 ms, load 3.1 s. Exact-shape twins found 1 unmatched
function (104 B) with a matched template, and near twins at a score of 0.5 or more found 4
(2,236 B). The repeated code is already matched, so twins are not a matching lane.

## 36. The plan sent short runs to a lane that had dried up

The `rodata` and `compile` rates in `config/plan.toml` were pilot estimates. Once the easy
sections were counted, `plan.py` still ranked `rodata` first, and the last two runs on it
counted 2,784 B in 0.77 active hours. Three `compile` runs counted 20,116 B in 2.62 hours,
including the later promotion of their strict-only output. With both measured rates in the
plan, its next item moves from `rodata` (13,316 B left) to `compile` (192,008 B left).

Three changes give that lane better starting drafts:

- `undeclared_stack_arrays` and `buffer_reads` (`tools/sweep_repairs/`) declare the stack
  slots m2c uses without declaring, and type reads inside a recovered buffer.
- `adopt_own_prototype` takes the return type from an unprototyped `s32 f();`. It used to
  skip these, so a `void f(...)` draft failed with `conflicting types`.
- `next_target.py` drops functions that every report entry counts at 100%. Each sweep was
  redrafting 19 finished `sn/` functions (16,992 B).

Full sweep on `54903b0a`, over the 447 functions listed both times:

| Measure | Before | After |
| --- | --- | --- |
| Compile errors | 77 / 193,804 B | 67 / 184,056 B |
| First error `X undeclared` | 14 / 52,924 B | 5 / 16,376 B |
| Existing drafts with a better / worse score | | 5 / 0 |
| Strict matches | 0 | 0 |

Some of the `undeclared` drafts now stop at a later error. The ten that compile start at
22% to 64% exact, so they still need hand matching.

**Measured 2026-12-28.** The two `compile` runs after the change (both `grok-4.7`) counted
0 B in 0.54 active hours and parked 11 functions. The plan's rate is now 4,300 B/h, from the last
four runs, and `frame` (12,000 B/h measured) ranks first. The repairs stay: they made drafts
compile and no draft scored worse.

## 37. Weak parks took functions off the plan

A park removed its function from its plan item for good unless it scored at least 85%, which
the `parked-retry` lane picks up. On `124f0340` that left 58 functions (103,536 B) on offer
and held back 421, 70 of them in that lane. 274 had been parked under the 25-candidate
floor. Three of the item
`frame`'s 76 functions were still free, and on 2026-12-23 `--short-park` let two runs park
11 `compile` functions, some after one candidate.

The bench logs say those parks were not plateaus. Attempts with at least 5 new candidates:

| Prior candidates | Attempts | Matched |
| --- | ---: | ---: |
| none | 586 | 49% |
| 1–24 | 104 | 44% |
| 25–99 | 38 | 34% |
| 100+ | 13 | 23% |

Of the parks under both 25 candidates and 85%, only four ever got another attempt that
size, and three matched. `AddBolt` is a fifth case: `grok-4.7` parked it at 499/695, and `gemini-4-neon`
matched it (2,780 B) eight hours later, because the park had not merged yet.

- `plan.py --park` records `candidates`, and existing rows were backfilled from the logs and
  their own text. A park under 25 stays a target of its item for one more attempt, listed as
  `reopened`. Parking it again closes it.
- 43 parks of functions that already count were removed.
- `kickoff.py` restarts the sprint timer for a new run. A second item in the same checkout
  kept the first one's time: the 2026-12-24 `frame` run recorded 113 s for 23 minutes.

| Measure | Before | After |
| --- | ---: | ---: |
| Functions on offer | 58 | 262 |
| Bytes on offer | 103,536 | 376,696 |
| `frame` functions on offer | 3 | 36 |

This offers work; it matches nothing itself. Judge it by how many `reopened` functions the
next runs match. If fewer than one in five do after 20 attempts, lower the floor in
`plan.reopened_parks`.
