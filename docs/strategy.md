# Matching strategy

Revision 17 measures the retail GameCube build at `fbae95e3` on 2026-12-03. Of 4,318 functions,
3,785 count in objdiff. The remaining 533 account for **723,172 code bytes**. Data has
**1,727,524 bytes** left. Together they account for all **2,450,696** remaining bytes.
Game units under `auto/game/` hold 433,272 B, or 59.9% of the remaining code.

## Rule

Use `python3 tools/kickoff.py` after a retail build. Start its highest-yield free item with
`python3 tools/kickoff.py --start --item ID --model MODEL`. The
[machine-readable plan](../config/plan.toml) records each lane’s expected counted bytes per
engineering hour, basis, gate, exit and reorder condition. A ready farm port can go straight
to verification. A short run can still select a smaller code item. An off-plan run records
Ellie’s request, the higher-yield tooling fix, or the ambiguity that requires runtime evidence.

## Remaining inventory

The full sweep produced 488 rows (382 MISMATCH, 97 COMPILE-ERROR, 8 UNHANDLED, 1 M2C-FAILED). The sweep covers ready targets.
Of the 492 ready targets, four lacked source and 17 already counted in objdiff. Another
58 unmatched report functions were outside the ready list. The inventory includes existing source
definitions and parked functions. The first applicable code class owns the bytes in this order:
strict-only, sweep MATCH, ≥90% exact, compile error, unhandled/no source, smaller frame with
the same saved GPRs, symbol+offset, remaining diff shape, and functions outside the sweep.
The [sweep breakdown](sweep_blockers.md) retains all secondary tags and first compiler diagnostics.
The three `outside-sweep` entries cover 36 B of named .text/.init padding. They need retail
entry and ownership evidence before changing a split. Retry and farm lists are views of the
same bytes. A park closes an attempt. Its bytes remain
in the inventory until objdiff counts them, and a park under 25 distinct candidates is offered
once more ([gap 37](workflow_gaps.md#37-weak-parks-took-functions-off-the-plan)).

Objdiff credits data by fully matched sections. Partially matching sections contribute their
full size to the remainder. The three `.bss` regions follow the retail link script at
`0x802F34C0` and `0x8030FE80`. This also accounts for padding in reported sections.

| Lane | Functions | Bytes left | Expected B/h | Evidence or first gate |
|---|---:|---:|---:|---|
| Game .bss rollbacks and remaining ranges | — | 294,284 | 32,000 | Estimate: one sixth of the 191,089 B rollback inventory per engineering hour. Prove each range from retail references, types, section layout and the linked DOL. |
| Verified code awaiting objdiff promotion | 13 | 7,336 | 25,000 | Measured across the seven TU and pool promotions. All current units have a park. Reopen a documented pool, symbol alias or TU boundary only with new retail evidence. |
| COMMON allocation and attribution | — | 1,014,716 | 19,300 | Pilot estimate: prove one thirty-second of 618,186 single-reference-owner bytes in one hour. Prove defining object, SHN_COMMON allocation order, size and alignment through the pinned linker and objdiff. |
| Sweep ports and near misses | 1 | 76 | 13,000 | Measured near-miss repair at 13,121 B/h. Apply the same prior to a sweep port until timed. Recompile the best draft in its full unit, then pass strict and report gates. |
| Literal pools and read-only objects | — | 110,160 | 3,600 | Measured: 2,784 B in 0.77 active hours over the last two runs (#451, #452); the easy sections are counted. Prove pool order, addends and stripped words at retail TU boundaries. |
| m2c type context and compile errors | 83 | 205,340 | 4,300 | Measured: 5,616 B in 1.30 active hours over the last four runs (#453 to #457); the last three counted nothing. Recover the first real type/prototype error, replay the error class, then strictly verify the outputs. |
| SDK zero-data residue | — | 1,496 | 5,272 | Pilot estimate: 2,636 B with a matching licensed donor in half an hour. Confirm SDK version, owner and MWCC layout at the retail addresses. |
| Stack frames with unchanged saved registers | 90 | 148,516 | 12,000 | Measured: 21,604 B in 1.80 active hours over five runs (#460 to #471). Disambiguate missing aggregates and arrays from spill and scheduling changes using retail stack accesses. |
| Base symbol and displacement | 54 | 69,612 | 4,000 | Pilot estimate: one 4 KB counted function per hour using a shared base type. Recover table extent, stride and relocation target from retail operands and callers. |
| Remaining code shapes and unswept targets | 292 | 292,292 | 3,000 | Measured hand-matching baseline, used until a repeatable repair beats it. Compare the first divergence with target assembly, the best saved body and the donor evidence. Ask Ellie if gameplay semantics decide the next hypothesis. |
| Writable data and table relocations | — | 290,936 | 2,500 | Pilot estimate: one 2.5 KB relocated table per hour. Recover elements, relocations and original object ownership, then prove the complete section. |
| Small data and small zero data | — | 14,792 | 2,000 | Pilot estimate: one 2 KB batch per hour. Prove SDA base, object size and link order per section. |

The code item lists and data selectors give each byte one owner. Remaining shape classes and
small-data sections break down as follows.

| Item | Functions | Bytes left |
|---|---:|---:|
| `length-10pct` | 68 | 73,536 |
| `length-3pct` | 139 | 144,092 |
| `mine-longer` | 10 | 6,020 |
| `mine-shorter` | 16 | 18,816 |
| `no-source` | 4 | 4,436 |
| `outside-sweep` | 3 | 36 |
| `registers` | 1 | 548 |
| `same-length` | 3 | 728 |
| `source-seed` | 42 | 30,520 |
| `unhandled` | 6 | 13,560 |
| `.sdata` | — | 9,960 |
| `.sbss` | — | 3,716 |
| `.sdata2` | — | 1,116 |

## First batch and tooling budget

Game `.bss` leads. The earlier batch promoted 714,420 B across 25 units. Its 26–65 s
replay time excludes developing and testing the tool. The 32,000 B/h estimate discounts
the harder residue. The dry run identifies 14 rolled-back ranges totalling 191,089 B.
Start with the two NuFile arrays whose externs are in included headers, totalling 4,288 B.
They have retail bounds, typed element access and a section verifier. Time diagnosis, repair,
tests and both gates together. The other 103,195 B of uncounted game `.bss` fall outside
these 14 ranges and need further ownership evidence. The [first batch](workflow_metrics.md#nufile-header-declarations)
counted 4,128 B in 79 s and left 186,961 B across 13 rollback candidates. The two
header cases exhaust that tested repair. Keep the 32,000 B/h planning estimate for
the remaining game lane until a separate rollback class has a timed batch.

All 13 strict-only functions (7,336 B) are in parked units. Reopen one when its documented
alias, double-alignment or TU boundary has fresh evidence. COMMON has 618,186 B with one
referencing unit, 328,395 B with several and 68,125 B with none. Those figures describe
symbol references. The remaining 10 B are the difference between symbol sizes and reported
section sizes. Prove the allocating object and the pinned linker's order on a pilot before
budgeting a rollout. SDK `.bss` is closed after promoting `GXDisplayList`
(`0x8030EB90..0x8030F164` plus the 4-byte alignment pad before `hvqm4dec` and
`OldCPUFifo` at `.sbss:0x8040ACA8`).

At 3,000 B/h, a 40-hour week of hand-matching yields 120,000 B. Put a fix with a demonstrated
unlock above that threshold ahead of individual code edits. For unproven fixes, a cheap
class-wide probe comes first, followed by a gated output measurement. A large overlapping
blocker class by itself gives an upper bound. [Workflow gaps](workflow_gaps.md#tooling-budget)
lists the byte opportunity and first proof for each family.

## Runtime and SDK routes

Use the [SDK import workflow](sdk_import.md) for compiler version and licensed donor checks,
and the [SN runtime notes](sn_runtime.md) for newlib, libsn and debugger evidence.
[OpenSaga and the paired PC build](symbol_donors/opensaga_matching.md) can establish
types and source structure. Retail assembly settles transfers. Ask Ellie when an actual
gameplay distinction gates a type or name.

## Revising the plan

Run these from the same checkout and build. Keep raw inputs and rescores under ignored
`work/`. Commit the allowlisted sweep summary and the updated lane assignments.

```sh
tools/build-quiet
python3 tools/sweep.py --all
python3 tools/sweep_report.py --write --json work/plan-blockers.json
python3 tools/sweep_summary.py
python3 tools/plan.py --validate
python3 tools/plan.py --next
```

Each code lane exits when every assigned function reaches 100% in the retail report.
Each data lane exits when all assigned section bytes count. An evidence gate can defer an
open lane. Replace estimates with observed whole-batch counted B/h, including zero-gain
attempts. Update rates when a newly free lane overtakes the current one. Preserve park reasons
and release expired claim records after checking worktree state and open PRs.

For each promotion keep full-unit or section proof, relocations, linked retail addresses,
byte-identical DOL and the score regression check. Record verified-only work separately.
The [matching workflow](code_matching_workflow.md), [BSS layout policy](build_config.md#bss-layout-policy)
and [strict-only playbook](strict_only_promotion.md) give the exact gates. Use 180 s permuter
bursts. Raw experiments stay local. Prior stage decisions and donor details are available in
[revision 16](https://github.com/ellierocks767/lsw1-decomp/blob/fbae95e3/docs/strategy.md).
