# Development Workflow

Reference for checks, CI jobs, worktree cleanup, secrets, reports and README
progress. For normal matching PRs, see
[matching quickstart](matching_quickstart.md); for verification and promotion
gates, see [C matching](code_matching_workflow.md).

## Repositories

| Remote | Role |
|---|---|
| [GitHub `ellierocks/lsw1-decomp`](https://github.com/ellierocks/lsw1-decomp) | Primary. All pushes go here; CI runs here. |

## Branches and pull requests

- `main` changes only through merged pull requests.
- If GitHub SSH fails with `Permission denied (publickey)` while `gh` is
  authenticated, run `python3 tools/git_origin.py fetch origin` or
  `python3 tools/git_origin.py push -u origin HEAD`. It retries that failure
  over HTTPS with the current `gh` login without altering origin or stored
  credentials.
- Binary tool downloads replace completed temp files atomically so a running
  shared `wibo` is not truncated; finish initial bootstrap/archive extraction
  before sweeping.

## Checks

Portable checks need no retail input and run in CI on every PR:

```sh
python3 -m compileall -q configure.py tools tests
python3 -m unittest discover -s tests
python3 configure.py
mkdir -p artifacts && python3 tools/symbols_to_map.py --all --output artifacts/GL5E4F.map
bash -n build.sh tools/build_patched_dtk.sh tools/orig_crypt.sh
```

Retail checks need `orig/GL5E4F/sys/main.dol` (SHA-1
`95cca08a19224775d1a8d6cc64601fb7d0080981`):

```sh
bash build.sh                          # verify input, build tools, split, compile, report
python3 tools/matching_progress.py     # objdiff matching summary
```

- Run retail checks when touching splitting, configuration, compiler wiring,
  candidate sources or the report.
- Pure tooling changes need only the portable checks.
- Documentation-only changes need link validation, preserved-fact review and
  `git diff --check`.
- Verify C candidates with `tools/verify_fn.py` before proposing them; a
  candidate is not linked into the build until promoted.

## Continuous integration

| Job | Workflow file | Runs on | Purpose |
|---|---|---|---|
| `tooling` | `.github/workflows/build.yml` | push to `main`, PRs | Portable checks above |
| `retail` | `.github/workflows/build.yml` | push to `main`, same-repo PRs, dispatch | Skips Markdown-only PRs. Decrypts DOL with `ORIG_KEY`, runs `bash build.sh` with cached `dtk_patched`, runs verifier tests (`VERIFY_FN_REQUIRE_RETAIL=1`), uploads `dashboard-progress` and `GL5E4F_report` for decomp.dev |
| `progress` | `.github/workflows/build.yml` | successful `main` push/dispatch | Publishes allowlisted [website statistics](progress_site.md), history and README image to `progress-data` |
| `build-map` | `.github/workflows/generate-map.yml` | symbol/map tooling changes | Uploads the Dolphin map |

Fork PRs have no `ORIG_KEY` and skip `retail` without failing. A PR is ready
when required checks succeed on its current head (skipped/cancelled required
checks do not count).

## Worktree cleanup

Merged worktrees keep local research under ignored `work/`. After merges, run
from any checkout:

```sh
python3 tools/worktree_cleanup.py                 # dry run
python3 tools/worktree_cleanup.py --apply --remote
```

This archives `work/` from merged, clean worktrees idle at least 6 hours
(`--min-idle`) into the main checkout's `work/archive/worktrees/NAME/`, removes
those worktrees and merged local/`origin` branches, and rebuilds
`work/archive/worktrees/INDEX.md` (every parked/plateaued function with main
state, permuter scores and notes). Unmerged or dirty worktrees are kept; pass
`--keep PATH_OR_BRANCH` for an active thread.

`--audit` (optional `--fetch`) inspects every worktree read-only except for
updating `INDEX.md`, listing ahead/behind status, dirty paths, unpushed commits,
idle hours and parked notes. `--audit` and `--index-only` also index parked
notes in live worktrees (`live:NAME`).

## Secrets

`ORIG_KEY` is the passphrase for `orig/GL5E4F/sys/main.dol.enc` (GitHub Actions
secret). Never commit the decrypted DOL or print the key in logs. See
[key rotation](#key-rotation).

## Matching evidence

Retain experiment snapshots locally under ignored `work/`. PRs include the
baseline/best attempt, target addresses, verification commands, promoted bytes
and remaining limits ([sprint record](sprint_workflow.md#records),
[matching tools](code_matching_workflow.md#measure-and-iterate)).

Symbol naming (`config/GL5E4F/symbols.txt`) and matched code (objdiff report /
decomp.dev) are separate measures; state which a change affects. Donor projects
are evidence only; never commit original game code or assets.

## Reports and splitter maintenance

The `retail` CI job uploads `build/GL5E4F/report.json` as `GL5E4F_report` for
decomp.dev (`functionRelocDiffs=all`). `tools/build_patched_dtk.sh` builds the
pinned DTK commit with the patches in `tools/patches/` (ProDG exception tables
and target symbol map); do not substitute an unpatched release tag
([splitter constraints](build_config.md#splitter-and-startup-constraints)).

### Key rotation

With the replacement `ORIG_KEY` in the environment:

```sh
bash tools/orig_crypt.sh encrypt
```

Commit `orig/GL5E4F/sys/main.dol.enc` and update the GitHub Actions secret.
`orig_crypt.sh` verifies the retail SHA-1 before encrypting and after
decrypting.

## Automatic README progress

The README displays `progress.svg` from `progress-data`. `retail` generates it
via `tools/progress_svg.py` from the exported snapshot and `symbols.txt`, and
`progress` publishes it beside [`progress.json`](progress_site.md#publication)
after a successful `main` build. CI never writes to `main`.

To render locally after `bash build.sh`:

```sh
python3 tools/export_progress.py --output work/progress.json
python3 tools/progress_svg.py work/progress.json --output work/progress.svg
```
