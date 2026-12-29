"""Read the open PR heads and active local branches used to resolve matching-plan ownership."""
from contextlib import contextmanager
from contextvars import ContextVar
import subprocess

REPO = "ellierocks/lsw1-decomp"
_snapshot: ContextVar[list[frozenset[str]] | None] = ContextVar("open_pr_heads", default=None)
_local_snapshot: ContextVar[dict | None] = ContextVar("local_branch_snapshot", default=None)


@contextmanager
def snapshot():
    """Share successful PR and local-branch lookups within one ownership decision; nested readers reuse them."""
    if _snapshot.get() is not None:
        yield
        return
    token = _snapshot.set([])
    local_token = _local_snapshot.set({})
    try:
        yield
    finally:
        _snapshot.reset(token)
        _local_snapshot.reset(local_token)


def open_pr_heads(cwd) -> frozenset[str] | None:
    """Return None on lookup failure so callers can fall back to local ownership."""
    cached = _snapshot.get()
    if cached:
        return cached[0]
    try:
        out = subprocess.run(["gh", "pr", "list", "--repo", REPO, "--state", "open", "--limit", "200",
                              "--json", "headRefName", "--jq", ".[].headRefName"],
                             cwd=cwd, capture_output=True, text=True, timeout=15)
    except (OSError, subprocess.TimeoutExpired):
        return None
    if out.returncode:
        return None
    heads = frozenset(out.stdout.split())
    if cached is not None:
        cached.append(heads)
    return heads


def current_branch(cwd) -> str:
    """Current git branch name, shared within an active snapshot()."""
    local = _local_snapshot.get()
    key = ("current", str(cwd))
    if local is not None and key in local:
        return local[key]
    try:
        cur = subprocess.run(["git", "branch", "--show-current"],
                             cwd=cwd, capture_output=True, text=True, timeout=15).stdout.strip()
    except (OSError, subprocess.TimeoutExpired):
        cur = ""
    if local is not None:
        local[key] = cur
    return cur


def unmerged_branches(cwd, prefix: str) -> frozenset[str]:
    """Local and origin branch names (origin/ stripped) not merged into origin/main matching PREFIX.

    Within an active snapshot(), fetches all `t3/*` unmerged branches once when PREFIX starts with
    `t3/`, avoiding repeated `git branch --no-merged` scans across plan and sprint ownership checks.
    """
    local = _local_snapshot.get()
    if local is not None and prefix.startswith("t3/"):
        key = ("unmerged_t3", str(cwd))
        all_t3 = local.get(key)
        if all_t3 is None:
            all_t3 = _git_unmerged(cwd, "t3/")
            local[key] = all_t3
        return frozenset(h for h in all_t3 if h.startswith(prefix))
    return _git_unmerged(cwd, prefix)


def _git_unmerged(cwd, prefix: str) -> frozenset[str]:
    try:
        out = subprocess.run(["git", "branch", "-a", "--no-merged", "origin/main", "--format=%(refname:short)",
                              "--list", prefix + "*", "origin/" + prefix + "*"],
                             cwd=cwd, capture_output=True, text=True, timeout=15)
        if out.returncode == 0:
            return frozenset(h.removeprefix("origin/") for h in out.stdout.split())
    except (OSError, subprocess.TimeoutExpired):
        pass
    return frozenset()
