# LSW1 decomp

Matching decompilation of LEGO Star Wars: The Video Game (2005), GameCube `GL5E4F`. Game and Nu2 code
uses **SN Systems ProDG 3.9.3 (GCC)** through `tools/prodg_cc.py`; the Dolphin SDK uses CodeWarrior
**GC/1.2.5n**. CrashWOC's CodeWarrior code generation doesn't transfer.

## Starting

- `python3 tools/kickoff.py` reports the checkout and names the plan's next free item;
  `--start --item ID` claims it. Work the [plan](docs/strategy.md) unless Ellie asks for something
  else or a tooling fix would unlock more bytes than the item. If you go off plan, say why in the PR.
- Check [strict-only promotion](docs/strict_only_promotion.md) before hand-matching. A parked unit
  needs the evidence its park names.
- [Matching quickstart](docs/matching_quickstart.md) covers bootstrap, scoring and handoff;
  [C matching](docs/code_matching_workflow.md) covers strict verification, promotion and conventions.
  Children follow the [matching brief](docs/sprint_workflow.md#matching-brief).
- `python3 tools/lsw1_session.py lookup NAME` answers questions about one function.
- `tools/build-quiet` runs the retail build and prints the log's path. Which checks a change needs is
  in the [development workflow](docs/development_workflow.md#checks).
- If a tool is what's slowing matching down, fix the tool. [Workflow gaps](docs/workflow_gaps.md)
  ranks the known ones. The [README](README.md) indexes the other docs.

## Invariants

- A strict function match is **VERIFIED**, not **PROMOTED**. Promotion also needs the unit's sections,
  relocations and linked retail ranges to match without regression.
- Never weaken the oracle, change pins or move split boundaries to improve a score. Renamed symbols
  aren't matching progress.
- Target assembly, current source and `config/GL5E4F/symbols.txt` beat names in reports, donor code or
  decompiler output.
- Keep proprietary artifacts, dumps and raw experiment logs local.

## Working with Ellie

- She has speedrun this game for 8 years. Ask her short questions about how things work in game before
  guessing. Settle matching and engine questions yourself from evidence.
- Launching, stopping or driving Dolphin (`dolphin.py warp`) needs her go-ahead this session, since she
  may be playing. [How to ask for a state](docs/dolphin_runtime.md#asking-the-user).
- Permuter bursts of about 180 s are fine. Queue long runs (`tools/permute_long.sh`) only when she asks,
  because they tie up the machine; otherwise note one as the next idea.
- Leave merged worktrees and branches in place: their ignored `work/` holds parked research. She clears
  them in batches with `tools/worktree_cleanup.py`.
