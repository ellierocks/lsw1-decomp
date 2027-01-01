# LSW1 decomp

`python3 tools/kickoff.py` shows the checkout's state and claims the plan's next item.
[Matching quickstart](docs/matching_quickstart.md) covers the rest; the [README](README.md) indexes the docs.

## Invariants

- A strict function match is **VERIFIED**, not **PROMOTED**: promotion also needs the unit's sections,
  relocations and linked retail ranges to match.
- Never weaken the oracle, change pins or move split boundaries to improve a score.
- Keep proprietary artifacts, dumps and raw experiment logs local.

## Ellie

- She has speedrun this game for 8 years, so ask her how things work in game instead of guessing.
- Driving Dolphin needs her go-ahead each session, since she may be playing. Long permuter runs
  (`tools/permute_long.sh`) also wait until she asks.
- Leave merged worktrees in place: their ignored `work/` holds parked research.
- Keep going: after a merge, start the next plan item without asking. Stop only when `agent-usage` says
  stop, when the 30-minute no-match rule triggers with the queue exhausted, or for a question only she
  can answer (game knowledge).
- The final message is one table of totals, not a per-PR recap.
