# Sprint workflow

Reference for matching coordination, claim ownership, queue accounting, named
retries, workflow improvements and PR records. For the normal single-session
matching path, read [matching quickstart](matching_quickstart.md) instead;
[strategy](strategy.md) describes current lanes and priorities.

## Scope

- **Build before sweeping a fresh checkout.** Run `bash build.sh` (or
  `tools/build-quiet`) to completion when the checkout has no generated target
  assembly. Bootstrap supplies tools and retail input, not the split DOL. Do
  not overlap an initial build with scoring: rebuilding the shared `wibo`
  executable can make compiler launches fail with `Text file busy`. A sweep
  with `NO-ASM` rows is incomplete; build and rerun affected units before using
  its ranking.
- **Parallel checkouts share the cores.** `build.sh`, `sweep.py`,
  `sweep_permute.py`, `sweep_report.py`, `pattern_library.py`, the `ninja`
  calls in `match.py`, `verify_fn.py` and `sdk_import_unit.py`, and Ghidra
  `--max-cpu` default to `tools/jobs.py`: `LSW1_JOBS` when set, else allowed
  CPUs divided by active worktrees whose `.ninja_log` changed in the last 30
  minutes (minimum 1). Explicit `-j`/`--jobs` flags override; do not wrap
  `ninja` by hand.
- **Automatic sweep and cache.** `sweep.py --apply` drafts and strict-scores
  ready targets; `sweep_permute.py --apply` searches near misses.
  `work/sweep/results.json` ranks opportunities; `work/sweep/NAME/sweep_draft.c`
  holds drafts, with `asm.s` refreshed from the current build
  (`tools/pack_asm.py`). Automatic scoring uses `--no-queue`; interactive
  scoring adds targets to an open queue unless given `--no-queue`. Both log to
  an open bench run ([sources](workflow_metrics.md#sources)).
  m2c drafts and score verdicts are cached in `~/.cache/lsw1/sweep` (override
  with `LSW1_SWEEP_CACHE`), keyed on `SCORE_TOOLS`, the whole unit source, its
  preprocessed context, the target's split object and assembly, and the body.
  `--narrow-cache` keys visible declarations/macros instead of the whole unit
  (opt-in: misses a compile error introduced by a neighbour). Without
  `--apply`, `sweep_permute.py` can run in the background while you draft;
  `--apply-saved` applies its confirmed matches later.
- **Plan items and ownership.** `next_target.py`, `sweep_permute.py` and
  `hillclimb.py` default to the checkout's claimed plan item, else the plan's
  next item ([strategy](strategy.md#rule)); `--all` restores global order and
  `--off-plan "REASON"` starts or records work outside the plan. Run
  `python3 tools/git_origin.py fetch origin` before checking ownership. An item
  is claimed by:
  - a record under `<git common dir>/lsw1-plan-claims/` (shared by all local
    worktrees; expires when its worktree or branch is gone, post-claim commits
    merge into `origin/main`, it is 3 hours old unfinished, or `sprint_finish.py`
    marked it finished and its branch has no open PR, up to 6 hours),
  - an unmerged local or `origin` `t3/plan-<item>` branch, or
  - an open PR of that name (`gh`; `--no-remote` skips the remote check).
  `python3 tools/plan.py` lists claims; `--release ID` drops a record. Legacy
  `t3/sprint-<unit-leaf>` branches own their unit and items listing it
  (`next_target.py --all --by-unit` skips those units). Inspect other branch
  names directly before editing. `work/` markers are local to each worktree.
- **Shared types and promotion.** Confirm shared struct fields against target
  accesses and consumers; leave unknown layout as padding or local views. Check
  all owned data sections before counting on a promotion path.

## Target selection by expected yield

```sh
python3 tools/next_target.py --rank yield
python3 tools/next_target.py --rank yield --all --max-size 0x10000 --limit 30 --json
python3 tools/yield_backtest.py --top 5
```

The default order ranks by direct callee count then size. Opt-in `--rank yield`
ranks by expected strict bytes per active minute using the same scope and size
limits (`--all` inspects global candidates including parks; read-only).

The ratio is the best known exact instruction fraction for that retail size
across bench scores, shared hillclimb records, named sweep results and the
committed sweep summary (an asterisk marks an objdiff fallback when exact
evidence is missing). Each [discovered run](workflow_metrics.md#sources)
contributes one observation per attempted function (first-score `MATCH`
reverifications are skipped). Starting ratio bands (unknown, <50%, 50–75%,
75–90%, ≥90%) are crossed with first-score class and size (≤256 B, ≤1,024 B,
larger), smoothed with a Beta prior of eight observations at the global
conversion rate (50% with no history). Active time uses inter-event gaps capped
at 15 minutes through the first `MATCH`, falling back by size band, all
conversions, then 15 minutes. Expected B/min is `P × bytes / max(1, minutes)`.
Parked functions take a 0.25 multiplier, relaxed to 0.75 when a score or matching
tool changed after the park date (stale parks still need a new hypothesis).

## Improve the workflow as you go

Improve the tools as part of matching rather than repeatedly repairing their
output by hand. Drafting fixes, m2c patches, sweep repairs and new search
dimensions unlock whole classes of functions.

### Choose by metric, record before and after

Track changes against [workflow metrics](workflow_metrics.md): matched bytes
per child-hour, exact-instruction gain per child-hour, compile-error rate,
distinct candidates per unfinished function, time to first compiling score,
park recovery rate, and score/build latency. [Workflow gaps](workflow_gaps.md)
ranks open gaps by the metric each moves.

Record one before and one after measurement for every workflow fix: run
`python3 tools/workflow_metrics.py report` (or a cohort) before, add a cohort
and `[[comparison]]` to [`config/workflow_metrics.toml`](../config/workflow_metrics.toml)
after, include `workflow_metrics.py compare`'s row in the PR, update the gap
table, and note any other variables that changed (model, units, starting
drafts). Record zero-effect or negative results too. For sweep blockers, measure
with `sweep_report.py --json` before and `--compare` after, and regenerate
[sweep blockers](sweep_blockers.md) with `python3 tools/sweep_report.py --write`.

### Matching brief

Rules for every matching agent and child sprint:

1. **Recover structure from target assembly first.** Read base registers,
   offsets, access widths, local struct sizes, `&local` pointers, reused
   floats, literal vs `.rodata` labels and argument order before tuning C. Fix
   types and layout; do not tune registers or pad frames with scratch locals.
   Register order is last. On near misses, check embedded struct base pointers
   (`addi rX, rBASE, 0xN` + `0x0(rX)`) and float barriers
   (`asm("" : "+f"(x));`); the sweep also tries both as `embedded_bases` and
   `float_barriers`.
2. **Diff by asm block.** Use `score_fn.py --diff-json` and walk the first
   differing block; use `--diff` for short listings or when `objdiff-cli` is
   unavailable. Acceptance is `verify_fn.py --strict-symbols`, not objdiff
   percent.
3. **A plateau needs 25 distinct compiled candidates.** Count distinct `codegen`
   hashes in the bench log, not raw calls. Under 25, keep testing structural
   hypotheses. `sprint_finish.py` refuses `--parked` under 25 without
   `--short-park REASON`, and `--deferred` on an attempted function under 25
   without `--short-handoff REASON` (name what stopped the pass and list
   remaining hypotheses in the PR).
4. **Seed searches with compiling source.** `variant_search.py`,
   `order_search.py` and the permuter refuse non-compiling seeds, stop after 64
   consecutive `ERROR`s and warn above 20% `ERROR`; `variant_search.py` drops
   individually failing rewrites from combinations. Fix the seed or types on a
   warning or stop before searching again.
5. **Count only new work.** A function already `MATCH` on its first score is a
   reverification; report `new_verified`
   ([gap 10](workflow_gaps.md#10-verification-counts-were-mistaken-for-new-progress)).
6. **Work a queue, not one function.** Assign a whole plan item or at least
   five functions per child. `python3 tools/plan.py --batch N` lists N free
   items with claim commands. Work the queue until every function is matched,
   parked at the floor or handed off. On a plateau signal, park or switch
   hypothesis classes and move to the next function
   ([gaps 16–17](workflow_gaps.md#16-children-got-single-functions-not-items)).
   Strict-only functions are handled separately via
   [strict-only promotion](strict_only_promotion.md).
7. **Keep child concurrency small and ramp providers separately.** Start with
   **1 child per provider**, wait for a verified checkpoint before adding at
   most one more, and stay at **1–2 concurrent children per provider** unless
   Ellie asks for more. On the first provider rate-limit error, stop launching
   on that provider immediately, preserve worktrees and recover strict matches
   and plateau notes before retrying with a smaller batch. Checkpoint verified
   work during the item.

### Tooling patches and sweep repairs

- Keep fixes reproducible and tested. Put m2c patches in
  `tools/patches/m2c-*.patch` (applied by `tools/fetch_m2c.sh`). Experiment in
  an isolated `M2C` checkout so the shared cache is not silently modified.
- Rerun improved tools on affected targets and collect strict matches. Never
  weaken verification, compiler pins or split boundaries.
- To add a sweep repair, create one new module under `tools/sweep_repairs/`
  without editing shared files, decorate with `@repair(stage, order)` (stages
  and signatures are in `tools/sweep_repairs/__init__.py`), pick an unused
  order slot, keep regexes in the module, and add a dedicated test file. Use
  the `final` stage for new speculative repairs so earlier greedy stages are
  not disturbed.

## Kickoff

See [matching quickstart](matching_quickstart.md#1-prepare-and-start-an-item)
for the normal start path. Extra options and details:

- Off-plan starts: `python3 tools/kickoff.py --start UNIT [FN ...] --off-plan "REASON"`
  or `--start-lane sweep|near-misses --off-plan "REASON"`.
- `kickoff.py --start` refuses when HEAD is behind `origin/main`, when HEAD
  carries commits from another local branch (`--allow-stacked` for a deliberate
  stack), or when `build/` is missing/stale. It never rebuilds.
- `build.sh` copies `build/GL5E4F` from a saved build with identical inputs, if there is
  one (`~/.cache/lsw1/builds`, last four); set `LSW1_NO_SEED=1` to build from scratch.
- To inspect work a sibling already parked, run
  `python3 tools/worktree_cleanup.py --index-only` and check
  `work/archive/worktrees/INDEX.md` in the main checkout.
- For Ghidra reference decompiles, `python3 tools/ghidra_decompile.py decompile FN ...`
  writes `work/FN/ghidra.c`; run `setup` once if `status` says the project is
  missing, and `xrefs NAME` for global readers/writers
  ([Ghidra and REA](research.md#ghidra-and-rea)). `draft_fn.py` declares
  `@ha/@l` globals as arrays read with `sym[0]` because ProDG places scalar
  externs in small data.
- Budget and auto-commit: `--budget-minutes N` (default `$LSW1_BUDGET_MINUTES`
  or 45; `0` hides it) tracks remaining time. `score_fn.py --apply` commits a
  strict match when a sprint baseline exists; set `LSW1_NO_COMMIT=1` to commit
  manually.
- **Stop rule and reopened parks:** at 30 minutes without a strict match, stop
  starting new large functions, park tried functions with `plan.py --park`,
  commit, and move to the next item. A park recorded under 25 distinct
  candidates stays in its item for one more attempt (`reopened`); re-parking a
  parked function marks it `retried:` and closes it. Even a zero-match run
  ships its `config/plan.toml` plateau notes in a small PR so the next run does
  not repeat the same shapes.

## Queue accounting

`sprint_finish.py` rejects queue entries that are neither matched, parked nor
deferred. With a baseline active, `score_fn.py` appends scored functions to the
saved queue; `sprint_finish.py --queue-add FN ...` adds entries manually. Pass
`--deferred FN ...` for unattempted or unfinished functions, keeping them
distinct from `--parked` plateaus (which require best score, remaining mismatch
and next hypothesis). For a baseline without a saved queue, supply `--queue`.

### Optional measurement

Timing and provider usage are optional; `sprint_finish.py` does not require
them.

- `sprint_finish.py --phase setup|matching|tooling|finish|paused` switches the
  timer (`--baseline` moves `setup` to `matching`); `--timing` reports it.
  Inter-event gaps count up to the idle cap (15 min; `--idle-cap SECONDS` or
  `LSW1_IDLE_CAP`). Interrupted runs resume their timer.
- `tools/sprint_bench.py` (`start --model MODEL --launched-at EPOCH`,
  `time LABEL -- CMD`, `mark LABEL`, `report`, `compare`) logs wall time and
  `score_fn.py` attempts (`source`, `seconds`, `codegen`) to
  `~/.cache/lsw1/bench/`. Finish archives the raw log to
  `~/.cache/lsw1/bench/events/` for `tools/workflow_metrics.py`.
- `sprint_finish.py --usage work/provider-usage.json` imports provider-reported
  per-run totals (`cached_input_tokens` is a subset of `input_tokens`;
  reasoning tokens are already in `output_tokens`; `cost_usd` is provider
  reported or `null`, never estimated; never import thread-lifetime totals):

  ```json
  {"run_id":"provider-run-id","model":"exact-provider-model","source":"provider export reference",
   "input_tokens":1000,"cached_input_tokens":800,"output_tokens":200,"cost_usd":null}
  ```

## Per-function search

For the normal score/search loop, see
[matching quickstart](matching_quickstart.md#3-score-candidates). For detailed
tool flags and ProDG idioms, see
[C matching](code_matching_workflow.md#measure-and-iterate).

### Named retry, triage and float probe

- **Resume a saved candidate** (read-only score against the current checkout,
  first strict difference and plan park history; needs a bootstrapped build):
  ```sh
  python3 tools/kickoff.py --resume-target FN SOURCE [--body DRAFT.c]
  ```
- **Bounded triage** (opt-in; zero model calls; writes local checkpoint under
  `work/retry-triage/`): add `--triage` (ceiling of 3 strict compiles) or
  `--triage-tight` (1 seed compile) and optional `--launched-at EPOCH`. Returns
  a JSON decision: try a match, answer one specific assembly question, or defer
  back to `next_target.py` without registering an exhausted park or mutating
  the sprint queue. See [retail replay](retry_triage_replay.md).
- **Extern scalar float probe** (opt-in; for near-matching ProDG candidates
  with retail `lfs` against a confirmed single-word pool):
  ```sh
  python3 tools/kickoff.py --resume-target FN SOURCE [--body DRAFT.c] --float-probe work/probe.c
  ```
  Writes a candidate and `.score.json` report when evidence supports a probe;
  accept only through the normal full-unit strict verifier.

### Replay parked candidates

```sh
python3 tools/replay_candidates.py NAME UNIT [--seed FILE] [--callee CALLEE] \
  [--limit N] [--rules baseline|class|both]
```

Rescans `NAME`'s hillclimb snapshots, sweep drafts and permuter farm sources
(or explicit `--seed FILE` units), recompiles distinct bodies in the current
unit (trying retail address order for appended drafts), and tests disjoint
pointer lifetimes, direct pointer uses, single-bit copies, flag reuse and
optional `--callee` argument swaps (default `--limit 16`). `--rules class` runs
the class-driven beam in [`class_rules.py`](../tools/class_rules.py)
([feedback loop](matching_feedback_loop.md#m3-class-driven-transforms)).
Outputs land in `work/replay/NAME/report.json` and `best.c`; review generated C
and accept matches only through full-unit strict verification. Record automated
matches separately from manual edits.

### Long permuter runs

Run only when Ellie asks (`AGENTS.md`). `tools/permute_long.sh` manages
persistent `systemd-run --user` queues with explicit slot and time limits; see
[decomp-permuter](code_matching_workflow.md#decomp-permuter) for queue
controls, `permwatch.py` and `permute_review.py`.

- Size overnight backlogs well past slot capacity so early matches keep slots
  busy:
  ```sh
  tools/permute_long.sh 7 2 --total 8 $(python3 tools/permute_backlog.py --slots 7 --hours 8 --per 2 --limit 60)
  ```
- Review improved targets with `python3 tools/permute_review.py NAME` (check
  changed prototypes/externs as well as the body) and port score-0 outputs with
  `score_fn.py --apply` and `verify_fn.py --strict-symbols`.

## Finish

See [matching quickstart](matching_quickstart.md#6-finish-and-open-the-pr) for
the normal command. Reference details:

- `--merge` fetches and merges `origin/main` (safe after pushing; aborts on
  conflict). `--rebase` refuses if it would rewrite pushed commits.
- A function can pass `verify_fn.py --strict-symbols` yet sit below 100% in
  objdiff when a literal relocation targets `.rodata+N` instead of the retail
  `lbl_` symbol. `matching_progress.py --strict-gap` (and `tools/strict_gap.py`)
  counts these separately; never report an adjusted objdiff total. To count
  them, follow [strict-only promotion](strict_only_promotion.md#loop) and
  `python3 tools/rodata_layout.py diff UNIT` / `placeholders`
  ([provisional ranges](build_config.md#provisional-rodata-ranges),
  [stripped constant pools](build_config.md#stripped-constant-pools-and-tu-starts)).
- If `main` moved after kickoff, the report delta includes `main`'s changes;
  note `includes main drift: yes` instead of building a separate baseline.
- Run `verify_unit.py UNIT --build --functions` only when every function in the
  unit matches, then follow [promotion](code_matching_workflow.md#promotion).

## Records

Keep matching results and tool improvements in the PR rather than duplicating
them in strategy or timing files:

```markdown
Sprint: `UNIT` (N matched, M parked)

| Function | Result |
|---|---|
| fn_X | VERIFIED |
| fn_Y | parked 41/51: <mismatch>; next: <hypothesis> |

- Promoted: none | UNIT (bytes), verify_unit and linked range clean
- Report: functions A → B, code bytes C → D (includes main drift: yes/no); strict-only E → F
- Hillclimb: `--metric "A% → B%" --score N` (printed by sprint_finish.py)
- DOL: byte-identical (`bash build.sh`); `matching_progress.py` passes
- Donor: <one line, or "no OpenSaga hits">
- Headers: <fields added with their consumer, or none>
- Workflow: <tooling commits and what each unlocked, or none>
```

Retain durable facts in the same PR:

- confirmed struct fields go into headers with a short comment naming their
  consumer;
- new layout facts go into [Nu2](nu2_engine_reference.md) or
  [game structs](game_structs.md);
- new compiler quirks become one bullet in
  [ProDG idioms](code_matching_workflow.md#prodg-source-idioms), or a tool fix
  when mechanical;
- update `strategy.md` only when a lane finishes or lane order changes.

## Kickoff prompt

Always cut a child's worktree from `origin/main`, not from a parent branch
(`kickoff.py --start` refuses commits from another local branch unless
`--allow-stacked` is passed).

Plan item:

```text
Plan item: ID. Branch t3/plan-ID from origin/main.
Run python3 tools/kickoff.py --start --item ID --model MODEL.
Follow docs/matching_quickstart.md.
```

Off plan (Ellie's request, tooling fix, or runtime evidence):

```text
Sprint: UNIT (optionally: fn_A, fn_B, ...). Branch t3/sprint-<unit-leaf> from origin/main.
Run python3 tools/kickoff.py --start UNIT [fn_A ...] --off-plan "REASON" --model MODEL.
Follow docs/matching_quickstart.md.
```
