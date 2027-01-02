# Unattended kickoff replay

Keep this path opt-in. Apply the four keys in
[the dispatcher overrides](../config/hillclimb-unattended.toml) to only the
`lsw1-decomp` project in `~/.config/hillclimb/projects.toml` after the code is
available on origin/main. Validate a copy with `hillclimb validate PATH` before
adopting it. The production dispatcher gives the worker the command below with
the budget and epoch timestamp filled in.

```sh
python3 tools/kickoff.py --unattended --start --budget-minutes MINUTES --launched-at EPOCH
```

The command claims a target through the same plan and sprint baseline as manual
kickoff. A checkpoint can move to another item without resetting the baseline
or releasing a claim on edits still in the worktree. A zero-score farm output
comes first, followed by current strict ledger proof, focused smaller functions,
then larger functions with a usable seed. The focused cutoffs are 90% exact, or
80% when the park names a specific next experiment. An older verifier can
supply a historical score for replay if the compiler/config/symbol/split
hashes still agree. Sweep drafts are historical evidence and need a saved
body and fresh sweep metadata. A missing score is unknown.

If no target has enough evidence, kickoff gives one evidence task without
claiming speculative matching work. An experiment stops at eight minutes unless
it produces a strict result or a new fact supporting one specific experiment.
The extension ends by 20 minutes from dispatch. The handoff reserve is five
minutes on a full run, or a third of the budget for shorter runs. These are pilot
settings informed by the traces below. Evidence-blocked work has a recorded
deferral in the worktree baseline. An exhausted park still goes through
[sprint finish accounting](sprint_workflow.md#matching-brief).

Tested both the full and short briefs against a copy of the actual dispatcher
configuration using its `read_config`, `validate`, `brief` and `launch_thread`.
The launch intercepted the T3 subprocess and captured the prompt without
starting the scheduler. The full render omits the batch survey instructions,
and a farm suggestion in the short render yields to kickoff's live ownership
check. The deployed configuration was left in place. After `hillclimb finish`
and `hillclimb kick` succeed, the resulting brief directs the worker to send its
summary immediately.

## November 30 traces

The three `~/.cache/lsw1/bench/events/*91e4d291*.jsonl` files use the same
dispatch timestamp, 11:57:38.4 UTC. The original segment times are measured from
that timestamp. Distinct bodies below use the pair of target and recorded
function-byte hash.

| Segment | Kickoff | First score | Last score | Calls | Distinct bodies | New strict bytes |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| GameAI | 1:55 | 2:21 | 10:20 | 220 | 102 | 0 |
| Creature actions | 12:21 | 14:39 | 21:22 | 318 | 166 | 0 |
| Parked retry | 23:42 | 23:59 | 34:13 | 540 | 169 | 800 |

The first two segments finished at 22:47. Their 538 attempted scores and 268
distinct bodies took 246.49 summed scorer seconds. Across the run, 1,078
calls and 437 distinct outputs took 632.53 summed seconds. Parallel scoring and
the gaps between calls explain why the sum cannot substitute for dispatch wall
time. The first measured evidence for the original GameAI decision arrived
about 2:21 from dispatch. Its initial compiling drafts were 344/856, 650/989
and 188/993. The creature drafts initially failed to compile. The retry
kickoff listed 114 names in two orders and reported missing scores as zero.
Initial scoring of the farm-derived DoorTrigger source also failed on an
argument count. The earlier full-unit ledger snapshot reproduced at 190/200
in one current score call, including the original first branch difference.
It avoided that reconstruction. This replay of an already landed function
earned zero new bytes.

The existing 9/9 wrapper was a reverification. DoorTrigger first strictly
matched at 34:04. At minutes 5, 8 and 20 the trace had zero new strict bytes.
It finished with **800 new strict bytes and zero promoted or report-code
bytes**. The first improvement over the saved 190/200 was 191/200 at 4:56 into
the retry segment. The final match came at 10:22 into the segment, within one
eight-minute extension if the worker can name what the 191/200 experiment
established. Hillclimb recorded the PR at about 38:56 and T3 was still active
when Ellie interrupted it at 47:26. Provider usage is shared and per-thread
usage is unknown.

## Fixed inputs and controls

The November replay uses the three candidate lists in the sibling's
`work/hc/kickoff*.log`, resolving all 3, 2 and 114 names to retail sizes.
It takes the plan and ledger context files from dispatch head `ffe80c3`,
cuts off ledger records at dispatch and feeds the lists into the unattended
kickoff CLI with the captured plan scopes. It compares the parked subset once
ownership opens up. It was owned by a sibling initially, so its ready bytes
cannot be assigned to the initial dispatch. Current Git claims cannot
reconstruct all historical ownership transitions. The replay neither imports
the winning patch nor uses scores from the run as input.

| Snapshot | Original action | Unattended decision |
| --- | --- | --- |
| GameAI | Claim 3 and survey | No claim. One named evidence task, zero ready bytes |
| Creature actions | Claim 2 and draft both | No claim. One named evidence task, zero ready bytes |
| Parked retry available | Claim 114, then select a retry batch | Two focused seeds, 1,328 candidate bytes and zero saved strict bytes. Move_DROIDEKA (528 B) first, DoorTrigger (800 B) second |
| Current main, remote ownership on | Plan rank plus separate sweep advice | 12 focused targets and 7,676 candidate bytes, with zero saved strict bytes. ConfigureLevelBeforeLoad (344 B, 84/86 historical) first |

All seven captured snapshot decisions took about 0.09 s in the offline CLI
harness after loading the fixture, with zero model calls and zero scorer calls.
The current read-only kickoff took 2.52 s with remote ownership and 0.61 s
with local-only ownership. The local-only path conservatively returned one
target and 528 candidate bytes. T3 startup is outside those measurements.
The CLI test drives claim, deferral, rotation and hard-case extension with a
fixed clock. It also checks that invalid, future and missing scores cannot
override the latest usable score. The fast control is a saved score-zero farm
result, corroborated by the retained `LC_other_level` result and a 57/57 strict
recheck on main. That function is already counted, so the control contributes
zero new bytes today. DoorTrigger is the productive hard control.

The new decision path removes both initial survey-and-draft instructions and
moves ranking, size resolution, ownership checks and seed recovery out of the
model. In the frozen first two scopes it dispatches zero of the original 538
calls. This is a routing difference. The alternate evidence task or the
earlier retry was not executed from a live dispatch. New strict bytes,
attempts, distinct bodies and time to first strict match on that alternate
timeline are unknown.

## High-yield checks

This comparison uses archived score timestamps from the respective sprint
start. Dispatch startup is missing on these records. The rightmost column uses
finish verification, while the checkpoints use first strict scores.

| Cohort | First strict score | Calls / distinct | 5 min | 8 min | 20 min | Finished new strict / report bytes |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| aisys d590fc6c | 2:17 | 399 / 115 | 3,892 | 5,572 | 12,936 | 16,432 / 3,468 |
| gameaiscript 472eb18f | 6:13 | 742 / 186 | 0 | 196 | 1,764 | 8,316 / 2,164 |
| audio d35ac151, second segment | 3:31 | 885 / 347 | 400 | 2,004 | 5,368 | 6,324 / 1,236 |

The aisys run shared movement and path action shapes. `Action_FollowOpponent`
opened at 94/104, and closely related follow/retreat bodies matched in the
next minute. The later `Action_GoToLocator` added 2,192 B at 27:23 of sprint
time. Gameaiscript had short parser actions, including the 47/49 seed for
`Action_SetDoorFinished`, and larger candidates with a concrete first repair,
including 144/160 for `Action_UseForce`. Audio accumulated shared stream and
bank layout evidence. Its early winners started as low as 36/100 and 5/85
before a shared structure or source shape was established. The late
956-byte streaming state machine was verified during final handoff outside
the logged strict scoring stream.

The comparator harness uses the archived scored target names as a fixed
retrospective candidate set. None of the three cohorts' eventual wins had a
qualifying saved pre-start ledger snapshot in the recovered records. A first score generated inside a
sprint is outcome evidence, even when it would pass the gate once saved.
Audio's surviving sweep was created after dispatch, so it does not enter the
comparison. On the recovered inputs, **zero historical cohort wins clear the
initial gate**. This is a coverage loss for the opt-in as a general dispatcher
default. It could reflect missing artifacts as well as seed discovery done
during each run. The seedless route handles one evidence task, so it still
needs live evidence before it can replace the broader entry point. No pilot
was dispatched. There is no measured improvement in new strict bytes per
dispatch minute yet.
