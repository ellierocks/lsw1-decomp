"""Read the open PR heads used to resolve matching-plan ownership."""
from contextlib import contextmanager
from contextvars import ContextVar
import subprocess

REPO = "ellierocks/lsw1-decomp"
_snapshot: ContextVar[list[frozenset[str]] | None] = ContextVar("open_pr_heads", default=None)


@contextmanager
def snapshot():
    """Share a successful lookup within one ownership decision; nested readers reuse it."""
    if _snapshot.get() is not None:
        yield
        return
    token = _snapshot.set([])
    try:
        yield
    finally:
        _snapshot.reset(token)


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
