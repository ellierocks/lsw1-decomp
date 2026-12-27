# Matching quickstart

The shortest path from a prompt to one recorded C-matching attempt. Reference
details live in [C matching](code_matching_workflow.md) and the plan in
[strategy](strategy.md).

## 1. Bootstrap once per checkout

```sh
bash tools/bootstrap.sh
```

This fetches wibo, ProDG, binutils and objdiff, and builds the patched DTK. It
does not split the DOL. Worktrees share one toolchain: `build/tools`,
`build/compilers`, `build/binutils` and the retail DOL are linked from
`~/.cache/lsw1` (or the primary checkout), so a new worktree is ready in about a
second. The pinned dolsdk2004 and OpenSaga donors are cloned into the same cache
(`LSW1_CACHE` sets the shared cache; the existing toolchain/SDK overrides remain
unchanged). Verification also needs `orig/GL5E4F/sys/main.dol`; see the [README](../README.md#prerequisites).
Run `bash build.sh` when you change splits, configuration or compiler wiring.

OpenSaga uses the pin in `config/donors/opensaga.json`; `OPENSAGA` overrides its
checkout and `LSW1_NO_OPENSAGA=1` skips the fetch. See the
[donor workflow](symbol_donors/opensaga_matching.md#end-to-end-workflow) for offline
setup and checkout validation.

If a tool says the toolchain is missing, run the bootstrap again. For an SDK unit
rather than a game function, skip to `tools/sdk_import_unit.py` in
[SDK import](sdk_import.md#importing-a-unit-quickly).

## 2. Pick a target

`python3 tools/kickoff.py` prints checkout and sweep state and the plan's next item: the
highest-yield free item in
[`config/plan.toml`](../config/plan.toml) ([strategy](strategy.md#rule)). Use
`kickoff.py --start --item ID --model MODEL` to claim it and record the baseline.
Data items print the section-specific next step. Code items list functions and retain
park hypotheses. `plan.py --validate` checks inventory coverage against the built report.
A claim is visible in every local worktree. Use `--off-plan "REASON"` for work outside
the active items and include the reason in its PR. For SDK units, `python3 tools/sdk_probe.py --pending` ranks the queue and
`python3 tools/sdk_import_unit.py UNIT --apply` imports and proves a unit.

For a named retry with a saved candidate, run
`python3 tools/kickoff.py --resume-target FN SOURCE`. If the candidate is only a
function definition to splice into the unit, use the unit as `SOURCE` and pass
`--body DRAFT.c`. The report scores the supplied seed against the current checkout
and prints its first strict difference and any plan park history. The park's
historical best may come from a different seed. This read-only report needs a
bootstrapped build. It leaves sprint start and strict acceptance to their usual
commands.

For a bounded named retry, add `--triage` to the same command. Supply the
saved unit and optional body from the park handoff. The pass scores that seed,
reuses the current task-pack assembly and park evidence, and prints a JSON
decision with a local checkpoint under `work/retry-triage/`.

- **Try a match** returns a strict seed match or the result of a specific
  scalar float-pool experiment. Use the normal strict verifier for acceptance.
- **Answer one question** names the assembly range, the fact to extract and
  the file to save it in. Extend with one specific experiment if the new fact
  satisfies the compile condition.
- **Defer this target** preserves the checkpoint and points back to
  `next_target.py`. The JSON record is local to this retry and does not
  register an exhausted park or add a function to the sprint queue.

Use `--triage-tight` when quota is tight. It limits the single-target pass to
one seed compile and can still return one evidence question. The standard pass
has a ceiling of three strict compiles including the seed and currently
dispatches at most two. Pass `--launched-at EPOCH` from the actual triage
dispatch to count startup against the eight-second tool deadline. Without it,
the clock starts at kickoff's Python entry. The tool makes zero model calls.
An agent that invokes it still has its own model usage. Triage is opt-in.
See the [retail replay](retry_triage_replay.md) for the rollout decision.

For a near-matching ProDG game candidate with extern scalar float loads, try
`python3 tools/kickoff.py --resume-target FN SOURCE --float-probe work/probe.c`.
Use the complete unit as `SOURCE`, with `--body DRAFT.c` if needed. The opt-in probe
requires a retail `lfs` referencing a confirmed single-word pool and scalar uses
in the candidate. It writes one candidate and a `.score.json` report when the
evidence allows a probe. If it abstains or the candidate misses, continue from
the seed and pick a search or task-pack check for the remaining difference.
Use the normal full-unit strict verifier for acceptance.

```sh
python3 tools/kickoff.py                # state, the plan's next item, off-plan lanes
python3 tools/kickoff.py --start --item ID
python3 tools/sweep.py --unit UNIT --apply    # each of the item's units when the sweep is stale
python3 tools/sweep_permute.py          # permuter on the item's near misses, then its stage's
python3 tools/sweep_permute.py --apply-saved  # later: write its confirmed matches
python3 tools/next_target.py            # the item's functions, ranked
python3 tools/next_target.py --all --min-size 0x80 --max-size 0x400 --unit auto/game/ --limit 50
```

`next_target.py` lists the item's unmatched functions (claimed by this checkout, else the next
item), sorted by direct callee count and then size, with their unit, source, OpenSaga lookup
state and Japanese PC pair (`jp`, see [PC builds](research.md#pc-builds)); `in src` marks a
function that already has a non-matching definition. `--all` restores the global ranking of
undone functions in split units (default `--max-size 0x200`; `--jp-paired` keeps paired
ones). `hillclimb.py try` records whether its function is in the plan target set and warns
on an off-plan attempt. Choose a row that is not `claimed`, inspect related code shapes
first (the ranking does not estimate matching time), and let naming and donor mining serve
that target. The default shows 15 rows; widen with `--limit`. A `(new file)`
source means the unit has no C yet: create the `source_path` it names
(`src/<unit>.c`) and draft into it. If `configure.py` has no entry for the unit
yet (for example `auto/game/pickups`), add one beside the other `auto/` entries:
`Object(NonMatching, "auto/game/pickups.c", compiler="prodg", compiler_version=PRODG_VERSION, cflags=cflags_prodg)`.
A unit missing from `src/` is work to start, not a blocker.

For game/Nu2 candidates, read the [OpenSaga lane](symbol_donors/opensaga_matching.md)
and its [remaining queue](symbol_donors/opensaga_audit.md#remaining-matching-queue).
Name leads need current identity, unit and ownership checks.

## 3. Read the target

```sh
python3 tools/ls1_task_pack.py NAME --out-dir work
```

This writes `work/NAME/asm.s`, `context.md` and `donor_evidence.md` (ignored by git).
`asm.s` comes from the units the current build lists, and `draft_fn.py` and `sweep.py`
rewrite it (logging `refreshed ...`) whenever a rebuild changes it; other pack files stay.
Read the donor evidence, inspect listed source and relevant callees/keywords
against GC, and record what transfers or the no-hit/unavailable limit. Check
`symbol_donors/rejected_renames.tsv` before using a name.

For a first draft, `python3 tools/draft_fn.py NAME` writes `work/NAME/draft_m2c.c` from the
pinned [m2c](https://github.com/matt-kempster/m2c) (`tools/fetch_m2c.sh`, run by the
bootstrap). m2c reads the unit source as context, so declared prototypes, float returns and
struct fields carry over, and most drafts compile as written; `draft_m2c_plain.c` is the
context-free draft. Use the draft for the control flow and the types, not as matching source.

It also writes `work/NAME/ghidra.c`, which shows named small-data globals, loops and
switches that m2c leaves raw. Read it for loops, switches and nested conditions; skip it
for straight-line leaves. The bootstrap creates the Ghidra project. In a checkout without
one, the first draft copies the shared seed; with no seed, run `tools/ghidra_decompile.py setup` once. For "who else reads or writes this global", run
`tools/ghidra_decompile.py xrefs NAME`; REA covers callers, strings and tables interactively
([Ghidra and REA](research.md#ghidra-and-rea)).

When the target has a Japanese PC pair, the task pack and `draft_fn.py` also write
`work/NAME/jp_x86.s`: the MSVC x86 body with paired names, aligned call lists, switch
tables and an audit verdict. When that audit is `supported`, they also include
`jp_ghidra.c` from the shared batch cache (`tools/ghidra_decompile.py cache-pc`):
a 32-bit MSVC x86 decompile. Only its control flow, constants and strings are
evidence. Struct offsets, calling convention and register use do not transfer, and
target assembly decides. Other audits add no decompile. `next_target.py --jp-paired`
lists paired targets ([PC builds](research.md#pc-builds)).

## 4. Score candidates (fast loop)

```sh
python3 tools/score_fn.py NAME src/UNIT.c
```

It takes well under a second and prints the verdict, score, exact instructions
and the first difference. Change one source choice per attempt, guided by that
first difference. `--diff-json` prints that same first `!!` row, then compact
objdiff ranges (77,247 B down to 10,281 B on the
[measured near misses](tooling_survey.md#7-json-diffs)). `--diff`
is the full TARGET/MINE listing, and the fallback when objdiff-cli is missing.
`--body try.c` scores `try.c`, one full definition
of NAME plus any new externs, in place of NAME in the unit source without editing it.
Externs and `struct` definitions the unit already declares are dropped from the body, so
m2c's guessed prototypes cannot conflict. `--apply` writes it in only on a strict MATCH:

```sh
python3 tools/score_fn.py NAME src/UNIT.c --body /tmp/try.c --diff-json --apply
```

When the draft is close, try the known cheap rewrites in one run (declaration order of
locals, ternary against if/else, `s32`/`u32` for each integer, at most two changes at once):

```sh
python3 tools/variant_search.py NAME src/UNIT.c
```

If only the order of independent stores or loads differs, search every ordering
([order search](code_matching_workflow.md#store-and-load-order-search)). `--auto`
finds the runs of plain statements in your draft itself; mark a range with
`/* order: begin */` and `/* order: end */` in a scratch copy when you want a
different one:

```sh
python3 tools/order_search.py NAME src/UNIT.c --body work/NAME/try.c --auto
python3 tools/order_search.py NAME work/NAME/order.c --const-locals
```

For any other close plateau, run decomp-permuter scored by the strict verifier
([details](code_matching_workflow.md#decomp-permuter)):

```sh
python3 tools/permute_setup.py NAME --run -- --stop-on-zero --best-only
```

## 5. Record and accept

```sh
python3 tools/hillclimb.py try NAME --unit UNIT --source src/UNIT.c \
  --hypothesis 'one falsifiable change' \
  --donor-note '<inspected paths; GC-confirmed facts; differences or lookup limit>'
python3 tools/hillclimb.py status NAME --unit UNIT
python3 tools/verify_fn.py NAME --unit UNIT --build --strict-symbols
```

The first game/Nu2 attempt requires `--donor-note`; later attempts inherit it
for the same donor revision. When the pinned checkout has no name hit, `hillclimb.py`
records that limit as the note itself. Keep the review in the PR or plateau handoff. SDK
units use the Dolphin lane and are exempt.

Record a candidate with `try` when it improves the best score or settles a
hypothesis. `hillclimb.py` reports `PARK` when its configured search budget is exhausted.
Choose whether to adjust `--patience`/`--max-attempts` on the same ledger or park the
target with its best score, remaining mismatch and next hypothesis. Keep the history;
a default search budget is not a limit on the agent's task.

## 6. Rules that do not bend

- Never weaken the verifier, change pins or move a split to raise a score.
- A strict match is VERIFIED, not PROMOTED. Promotion needs the checks in
  [C matching](code_matching_workflow.md#promotion).
- Donor C is evidence. A function counts only after it matches with this
  game's compiler.

### Replay parked candidates

Run `python3 tools/replay_candidates.py NAME UNIT` with a unit such as
`auto/gamelib/gcutscn`. The command rescans this target's hillclimb snapshots,
local and shared sweep drafts and permuter farm sources. It compiles distinct
bodies in the current C unit, keeping helper declarations from single-insertion
ledger entries when their base commit is available. It also tries retail address
order for appended drafts. Missing declarations and stale types can still cause
compile errors. Use repeated `--seed FILE` arguments for explicit full units
instead of discovery.
`--rules class` replaces the one-level variant expansion with the class-driven beam in
[`class_rules.py`](../tools/class_rules.py), and `--rules both` runs both. `report.json` then
lists each rule's attempts, compiler calls, improvements and wins
([feedback loop](matching_feedback_loop.md#m3-class-driven-transforms)).

The default budget of 16 distinct sources includes seeds. Use `--limit N` to
change it. The search tests disjoint pointer lifetimes, direct pointer uses,
single-bit copies and flag reuse. Add `--callee NAME` to try adjacent integer
and floating-point argument swaps across a simple prototype and its calls.
Review the resulting types, scope, side effects and every affected caller.
The search uses textual patterns and can generate invalid C.

Read `work/replay/NAME/report.json` for origins, transformations, parent
attempt numbers, source hashes, scores, errors and elapsed seconds. A scored
run saves the best full unit as `best.c` beside it. Copy out anything needed
before rerunning. A scorer MATCH is a candidate. Review and port the change,
then run the normal full-unit strict verification and promotion checks.
Record automated matches separately from manual edits and retrospective tests.
