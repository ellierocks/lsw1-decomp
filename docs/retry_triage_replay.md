# Bounded retry triage replay

Keep `kickoff.py --resume-target --triage` **opt-in** for named retries with a
saved seed. This is off-plan tooling for reducing repeated matching work across
units. The deterministic pass can issue a concrete evidence request and
eliminate speculative compiles. This sample supports the compile savings.
It does not establish a twofold wall-time improvement or lower agent model
usage. There are no new verified or promoted bytes in this change.

## Archived decisions

Times are from original run dispatch, including setup. These are the first
checkpoints in the visible activity that support a specific route. They are
upper bounds on when the information was available. The live replay below
starts with saved candidates, so its times cannot be subtracted from these
cold-run times to estimate an agent speedup.

| Target | First defensible route in the activity (UTC, elapsed) | Logged scores / distinct function outputs by then | Whole matching segment |
| --- | --- | ---: | --- |
| `fn_80128D58` | 12:01:22, 224 s. Try the typed row/vector edit. The first assembly inspection and typed draft isolated four on-stack row extents. After that edit, map cursor updates before reopening declaration order. | 3 / 3 | 78 scores, 29 outputs, 14.38 s summed scorer time, best 716/989 |
| `GameCreatureOpponentSelection` | 12:02:34, 296 s. Answer which offsets feed the native shift/mask and which values are live across the call. The frame and relevant assembly/draft reads were available by then. A concrete native-mask experiment appears at 12:03:13. | 1 / 1 | 70 scores, 36 outputs, 11.09 s summed scorer time, best 479/856 |
| `PreparingForSpecialMove` | 12:03:37, 379 s. Answer how the first state and connection accesses feed distinct exits. The donor comparison, retail call/branch scan and draft state paths were available. The later wide-guard experiment was justified by the mismatch around the `0x8000` test. | 1 / 1 | 72 scores, 37 outputs, 11.82 s summed scorer time, best 533/993 |
| `fn_8011A83C`, quick | 11:22:50, about 142 s. Try typed token advancement and the chained coin assignment, after reading the clamp and token paths. First recorded score at about 158 s was preliminary; the first strict match was at 167.3 s. | 0 / 0 at decision, 3 / 2 in segment | 304 B historical match |
| `DebrisPosOrientationMtx`, hard | 11:12:07, about 110 s. The park and in-unit struct definition plus retail assembly justify testing a typed copy to slot base plus `0x80`, with a separate offset lifetime. The first typed C attempt was written at 11:12:43. | 0 / 0 | 1,209 scores, 172 errors, distinct outputs unknown, first match at 419.7 s, 192 B historical match |

The GameAI worktree `91e4d291a4cc11b3` retains the source, `work/hc` diagnostic
logs and `work/sprint_bench.1796040574.jsonl`. Correlate these with the
03:57:40 parent and 04:00:30 matching child activity archives. The parent
recorded 115.4 s dispatch-to-sprint startup (2.0 s worktree creation). Through
the first review of the GameAI draft it ran four kickoff reports, three
start commands (two for the retry lane), one build, one unit sweep and one
draft batch. The three 64-variant searches account for 192 of the 220 logged
GameAI scores. Commit `61c7c06` records that worktree's best snapshots. The
default branch took the sibling park notes in `188e59e` (#307), so current
park history and the replayed score can differ.

For the quick case use the 03:20:31 activity and cached bench summary
`a738c9e017a164c2-1796037775` (146.0 s startup, two kickoff reports, two starts and two
builds as main advanced). For the hard case use 03:10:18 and
`b315dd7c22f7d65d-1796037079` (62.8 s startup, report twice, start once,
one build and then task pack and draft). Cached bench summaries omit the hard
case's distinct counts, so its archived count stays unknown.

Codex cumulative token counters exist at coarse activity boundaries. The
GameAI child's last reported usage before the park write was 5,073,362 input
(4,886,912 cached) and 13,608 output (2,627 reasoning). These are shared
across the three targets. Per-target model usage is **unknown**. The quick
run's counters before the 11:22:50 attempt were 792,694 input (744,448 cached)
and 2,925 output (18 reasoning). The hard run's counters before the
11:12:07 read were at most the later 11:12:15 counters of 683,916 input
(632,576 cached) and 2,752 output (117 reasoning). Reasoning is included
in output. Usage between sampled counters, usage from unlogged processes,
and billed quota per decision are **unknown**.

## Same-seed CLI replay

Base `188e59e`, GL5E4F build, pinned ProDG 3.9.3 and strict verifier, warmed
local filesystem, stock scorer settings, one search worker, no screening,
no farm invocation. The build and task packs are outside the measured setup
budget, though triage checks or refreshes the assembly as needed. Run both
paths with identical source and body arguments. Keep raw reports, objects,
code and assembly in ignored `work/retry-replay/` and `work/retry-triage/`.
The 10 s outer replay timeout was a backstop.

```sh
python3 tools/kickoff.py --resume-target FN SOURCE --body BODY
python3 tools/variant_search.py FN SOURCE --body BODY --limit 3 -j 1 -o work/retry-replay/FN-best.c
python3 tools/kickoff.py --resume-target FN SOURCE --body BODY --triage --launched-at "$(date +%s.%N)"
```

Omit `--body` for a full candidate. The legacy packet alone performs one
compile. The capped search is the separate comparison for what happens when
the old route follows a cheap search. It is a fixed stress test of speculative
work including for the archived parks, not an assertion that the existing
kickoff automatically starts searches. A search after the legacy packet would
score the seed again. Triage consolidates scoring and routing in one command.
All replay paths used zero model calls. Scorer events and full-unit object
function-byte hashes were used to count distinct codegen. Those hashes exclude
relocations. Strict verdicts include relocation checks.

| Target | Seed exact instructions | Legacy packet wall | Search wall / CPU | Triage wall / CPU (startup) | Search → triage compiles / distinct outputs | Search → triage strict match within three |
| --- | ---: | ---: | ---: | ---: | ---: | --- |
| `fn_80128D58` | 716/989 | 0.318 s | 0.645 / 0.642 s | 0.555 / 0.528 s (0.080 s) | 3/2 → 1/1 | no → no |
| `GameCreatureOpponentSelection` | 479/856 | 0.328 s | 0.696 / 0.690 s | 0.915 / 0.884 s (0.090 s) | 3/2 → 1/1 | no → no |
| `PreparingForSpecialMove` | 533/993 | 0.292 s | 0.631 / 0.630 s | 0.804 / 0.789 s (0.078 s) | 3/3 → 1/1 | no → no |
| `fn_8011A83C` | 76/76 | 0.205 s | 0.291 / 0.289 s | 0.430 / 0.421 s (0.104 s) | 1/1 → 1/1 | yes → yes |
| `DebrisPosOrientationMtx` | 8/48 | 0.413 s | 0.901 / 0.896 s | 0.618 / 0.593 s (0.093 s) | 3/1 → 1/1 | no → no |
| `drawViewFrustrum` (known float-probe positive control) | 79/83 | 0.199 s | 0.413 / 0.409 s | 0.868 / 0.857 s (0.093 s) | 3/2 → 2/2 | no → yes |

Each sampled path did zero repeated bootstrap, build, donor, or task-pack
generation commands. The GameAI rows reduced search compiles by 67% with three
short assembly investigations in place of more variants. Total wall time was
2.27 s versus 1.97 s for capped searches alone, and 2.91 s for legacy packets
followed by those searches. Summing the packet and search timings measures the
repeated setup scenario, not an agent turn. No timing met the 50% target.

The hard control's first difference is the register operand of the stride
multiply. The saved question points to the part of the target where
`r9 = slot * 0x2ec` survives in `r8` while the base is added and the copy
destination becomes base plus `0x80`. Following that same value beyond the
initial range shows `r8` reused with a reloaded base after the bulk copy.
Save those facts and try isolating the aggregate copy from the subsequent
unsigned offset-first field stores. This satisfies the extension gate.
The archived winning source from `cf0862e` independently verifies 48/48.
This replay checks that the hard target gets an evidence gate instead of a
deferral and that the eventual result still verifies. It does not establish
how many attempts it would have taken under that route. The quick and float
control objects also passed independent `verify_fn.py --object
OBJECT --strict-symbols` with DOL bytes checked.

### Replay inputs

SHA-256 prefixes are listed in source/body order. The full scores and source
hashes are retained in the local replay directory.

- GameAI uses `src/auto/game/gameai.c` at the replay base (`5c7e19a2c665`).
  The three body files in the original worktree's `work/FN` are
  `try-entry-call.c` (`1f38d365a0f3`), `best-body.c` (`0a485bdfcde4`),
  and `try-connection.c` (`c517031a1ff9`), respectively.
- Quick uses `4028eef^:src/auto/game/config.c` (`18d8c0650334`) and the
  first hand-written `work/hc-gamevar.c` from 11:22:50 (`5924880f3139`),
  before its first strict score. This tests a fast path with an already good
  candidate. It does not measure discovering that candidate.
- Hard uses `cf0862e^:src/auto/gamelib/debris.c` (`a28e9ca1fee6`) and
  `work/hc/DebrisPosOrientationMtx/try.c` from 11:12:43 (`9573118ea3bb`).
- Float uses `daa11b5^:src/auto/nu3d/nuportal_gen.c` (`c5227d7303c6`).

### Budget verified at kickoff

`--triage-tight` on the float control ran one compile and skipped the probe.
A replay dispatched with 0.25 s left killed the worker process group during
its first score and returned a deferral at 8.002 s overall. A dispatch already
over budget returned a deferral with zero compiles. Startup is reported from
the supplied dispatch timestamp to the pass's entry. Without a timestamp,
kickoff starts its own clock. The tool dispatches at most one seed and one
probe, with a separate cap checked before scoring. It launches no model
runner. Codex reasoning effort is configurable but is not a numeric reasoning
or turn cap for the surrounding agent in this entry point. The eight-second
deadline is for the tool, including its subprocesses. Agent usage after an
evidence handoff remains unmeasured. A single short model comparison would
not resolve the coverage and adoption questions, so the rollout stays opt-in.
