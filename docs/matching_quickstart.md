# Matching quickstart

Read only this guide for a normal matching run: start an item, draft, score,
search, park, finish and open the PR. Follow a link in
[References](#references) only when that situation comes up.

Never weaken the verifier, change compiler pins or move split boundaries to
raise a score. A strict function match is **VERIFIED**, not **PROMOTED**.

## 1. Prepare and start an item

Bootstrap once per checkout if the shared toolchain is missing (`LSW1_NO_GHIDRA=1`
skips Ghidra), and run a retail build to completion when `build/` is missing or
stale (never overlap an initial build with scoring):

```sh
bash tools/bootstrap.sh
tools/build-quiet
```

Inspect checkout state and the plan's next free item, then claim and start it on
a fresh branch cut from `origin/main` (for example `t3/plan-ID`; use
`--off-plan "REASON"` outside the active plan and record the reason in the PR):

```sh
python3 tools/kickoff.py
python3 tools/kickoff.py --start --item ID --model MODEL   # or --item next
python3 tools/next_target.py                               # claimed item's functions
```

Work the whole item queue, cheapest/closest first rather than address order.

- **New C unit:** create `src/<unit>.c` and add an
  `Object(NonMatching, "auto/...", compiler="prodg", compiler_version=PRODG_VERSION, cflags=cflags_prodg)`
  entry in `configure.py` beside sibling `auto/` entries.
- **Stale sweep on the item's units:** refresh with
  `python3 tools/sweep.py --unit UNIT --apply` (and
  `python3 tools/sweep_permute.py --apply` for near misses).
- **Quick function lookup** (unit, callers/callees, data xrefs, objdiff status,
  park history, twins): `python3 tools/lsw1_session.py lookup NAME`.

## 2. Draft and inspect

Write the task pack (`asm.s`, `context.md`, `donor_evidence.md` under ignored
`work/NAME/`) and an m2c draft (plus Ghidra/JP PC references when available;
add `--no-ghidra` to skip Ghidra, or pass several names with
`--no-ghidra --print` to draft a wave):

```sh
python3 tools/ls1_task_pack.py NAME --out-dir work
python3 tools/draft_fn.py NAME
```

Recover structure from the target assembly before tuning C: base registers,
offsets, access widths, local struct sizes, reused floats, literal vs `.rodata`
loads and argument order. Fix types and layout first; register order is last.

Check `work/NAME/donor_evidence.md` and `docs/symbol_donors/rejected_renames.tsv`
before adopting names. Donor C, Ghidra and JP PC decompiles are evidence for
control flow and constants only; target assembly decides, and a function counts
only after matching with this game's compiler.

## 3. Score candidates

Score the unit directly, or score a standalone function body (plus new externs)
spliced into the unit without editing it, writing to `src/UNIT.c` only on a
strict match:

```sh
python3 tools/score_fn.py NAME src/UNIT.c
python3 tools/score_fn.py NAME src/UNIT.c --body work/NAME/try.c --diff-json --apply
```

Change one hypothesis per attempt, guided by the first mismatch (`--diff-json`
for compact ranges, `--diff` for the full listing). On close mismatches, check
common ProDG shapes first: embedded struct base pointer (`T *p = &base->sub;`),
float barrier (`asm("" : "+f"(x));`), callee return type (`void` vs `s32`),
`const` on `.rodata` externs, and storing in both `if`/`else` arms instead of a
hoisted temporary. To classify a mismatch (scheduling, register, ABI) before
picking a search:

```sh
python3 tools/mismatch_classify.py NAME src/UNIT.c --body work/NAME/try.c
```

## 4. Search

Seed every search with a compiling candidate. Port any winner back into
`src/UNIT.c` and accept it with `verify_fn.py`.

```sh
# Cheap rewrites (decl order, ternary/if-else, signedness, do/while wraps, volatile locals)
python3 tools/variant_search.py NAME src/UNIT.c --body work/NAME/try.c

# Independent store/load order (--auto, or /* order: begin/end */; --climb for >7 stmts; --const-locals)
python3 tools/order_search.py NAME src/UNIT.c --body work/NAME/try.c --auto

# Close plateau mutations (keep bursts <= ~180 s; leave tools/permute_long.sh until Ellie asks)
python3 tools/permute_setup.py NAME --body work/NAME/try.c --run -- --stop-on-zero --best-only
```

## 5. Record, verify or park

Record improvements or settled hypotheses in the hillclimb ledger (game/Nu2
targets need `--donor-note` on the first attempt when OpenSaga has a hit):

```sh
python3 tools/hillclimb.py try NAME --unit UNIT --source src/UNIT.c \
  --hypothesis 'one falsifiable change' --donor-note '<paths; confirmed facts; differences>'
python3 tools/hillclimb.py status NAME --unit UNIT
```

Accept every matched function against the built unit with the strict verifier:

```sh
python3 tools/verify_fn.py NAME --unit UNIT --build --strict-symbols
```

**Parking rule:** try at least **25 distinct compiled candidates** before
parking a function as a plateau (unless a clear blocker prevents progress).
After ~30 minutes without a strict match, stop starting new large functions,
park what you tried with best score, remaining mismatch and next hypothesis,
and move to the next function or item:

```sh
python3 tools/plan.py --park "FN=best N/M: <mismatch>; next: <hypothesis>"
```

## 6. Finish and open the PR

Commit your own source, header and `config/plan.toml` changes first (never
commit `work/` or retail binaries). Run the finish gate to sync with
`origin/main`, rebuild once, strict-verify matched functions and generate the
PR record:

```sh
python3 tools/sprint_finish.py FN1 FN2 --unit UNIT --rebase \
  --parked "FN3=best N/M: <mismatch>; next: <hypothesis>"
```

- Use `--rebase` before first push, `--merge` once commits are pushed.
- `--matched-from-diff` with `--unit src/UNIT.c` collects newly defined
  functions since the merge base; `--deferred FN ...` lists untouched or
  unfinished queue items.
- Pass `--short-park REASON` or `--short-handoff REASON` if parking or
  deferring an attempted function under 25 distinct candidates.
- Run `python3 tools/verify_unit.py UNIT --build --functions` only when every
  function in the unit matches and you intend to promote it.

Push (`python3 tools/git_origin.py push -u origin HEAD` if GitHub SSH fails)
and open a PR against `main` with the sprint record (fill in Donor, Headers and
Workflow).

## References

- **Named retry, triage, float probe, candidate replay, long permuter queues:** [Sprint workflow: per-function search](sprint_workflow.md#per-function-search)
- **ProDG idioms, search tools, pattern library, per-TU flags:** [ProDG idioms](code_matching_workflow.md#prodg-source-idioms), [order search](code_matching_workflow.md#store-and-load-order-search), [variant search](code_matching_workflow.md#variant-search), [decomp-permuter](code_matching_workflow.md#decomp-permuter), [pattern library](code_matching_workflow.md#pattern-library), [per-TU flags](code_matching_workflow.md#per-tu-flag-investigations)
- **Strict verification semantics and limitations:** [Verifying a candidate](code_matching_workflow.md#verifying-a-candidate)
- **Unit promotion gates (sections, relocations, linked DOL):** [Promotion](code_matching_workflow.md#promotion)
- **Strict-only `.rodata` promotion and parked units:** [Strict-only promotion](strict_only_promotion.md#loop)
- **Dolphin SDK (MWCC) units:** [SDK import](sdk_import.md#importing-a-unit-quickly)
- **OpenSaga and JP PC donor rules:** [OpenSaga workflow](symbol_donors/opensaga_matching.md#end-to-end-workflow), [PC builds](research.md#pc-builds)
- **Resident query session, MCP, facts and twins:** [Agent session](agent_session.md#running-it)
- **Multi-child orchestration, queue/timing/usage accounting, yield ranking, workflow fixes:** [Sprint workflow](sprint_workflow.md#matching-brief)
- **Portable CI checks, worktree cleanup, secrets, README progress:** [Development workflow](development_workflow.md#checks)
