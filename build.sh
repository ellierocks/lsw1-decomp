#!/usr/bin/env bash
# Bootstrap tools, split the retail DOL and compile the comparison report.
set -euo pipefail
cd "$(dirname "$(realpath "$0")")"
# A fresh worktree has no retail DOL; bootstrap links it and the shared toolchain from the primary checkout.
if [[ ! -e orig/GL5E4F/sys/main.dol ]]; then
    bash tools/bootstrap.sh
fi
if [[ ! -f orig/GL5E4F/sys/main.dol ]]; then
    echo 'Missing orig/GL5E4F/sys/main.dol; see README.md for extraction.' >&2
    exit 1
fi
if [[ $(sha1sum orig/GL5E4F/sys/main.dol | cut -d' ' -f1) != 95cca08a19224775d1a8d6cc64601fb7d0080981 ]]; then
    echo 'Retail DOL SHA-1 mismatch.' >&2
    exit 1
fi
if [[ ! -f build/tools/dtk_patched ]]; then
    bash tools/build_patched_dtk.sh
fi
# A receipt ties a successful fresh build to the bytes of all its inputs.
seed_state=
if [[ -z ${LSW1_NO_SEED:-} && -z ${LSW1_REFRESH:-} && ! -e build/GL5E4F ]]; then
    seed_state=$(python3 tools/seed_build.py --prepare) || seed_state=
fi
if [[ $seed_state != seeded ]]; then
    python3 configure.py
fi
# Shared-toolchain worktrees: keep ninja from refetching tools other worktrees are running.
# Record the downloaded tools in this checkout's log without touching the shared files.
if [[ -L build/tools && -z ${LSW1_REFRESH:-} ]]; then
    python3 tools/ninja_mark_tools.py --primary "$(git worktree list --porcelain | sed -n '1s/^worktree //p')"
fi
# Share the cores with sibling worktrees (LSW1_JOBS overrides; see tools/jobs.py).
JOBS=$(python3 tools/jobs.py)
ninja -j "$JOBS" build/GL5E4F/report.json build/GL5E4F/main.dol
python3 tools/dol_compare.py build/GL5E4F/main.dol orig/GL5E4F/sys/main.dol --linked-units
python3 tools/matching_progress.py
if [[ -n $seed_state && $seed_state != seeded ]]; then
    python3 tools/seed_build.py --record "$seed_state" || true
fi
