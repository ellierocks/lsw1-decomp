#!/usr/bin/env python3
"""Seed a fresh worktree's build outputs from a clean worktree that already built this commit.

A new worktree checks sources out with the current mtime, so ninja rebuilds every
object even when another checkout already built this commit. This copies that
checkout's `build/GL5E4F` products with a reflink or a plain copy (never a hardlink,
which would write back into the donor `build/`), rewrites absolute paths so they
name this worktree, and restores source mtimes from the donor. The donor must be
clean and its DOL at least as new as its sources: a stale build still makes ninja
resplit and recompile, which is slower than starting empty. `build.sh` still
compares the DOL to retail.

    python3 tools/seed_build.py

Skips when `LSW1_NO_SEED` is set, this is the primary checkout, the commits differ,
or the primary checkout has no `build/GL5E4F`. Never writes outside this worktree.
"""
from __future__ import annotations

import argparse
import os
import shutil
import struct
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
PRODUCT = Path("build/GL5E4F")
DEPS_SIG = b"# ninjadeps\n"
SKIP_SUFFIX = {".o", ".elf", ".dol", ".a", ".bin", ".exe", ".png", ".jpg"}


def git(repo: Path, *args: str) -> subprocess.CompletedProcess[str]:
    return subprocess.run(["git", "-C", str(repo), *args], capture_output=True, text=True)


def head(repo: Path) -> str | None:
    out = git(repo, "rev-parse", "HEAD")
    return out.stdout.strip() if out.returncode == 0 and out.stdout.strip() else None


def primary_checkout(repo: Path) -> Path | None:
    out = git(repo, "worktree", "list", "--porcelain")
    if out.returncode != 0:
        return None
    for line in out.stdout.splitlines():
        if line.startswith("worktree "):
            return Path(line.split(" ", 1)[1])
    return None


def parse_deps(data: bytes) -> tuple[int, list]:
    """(version, records). A path record is ('path', bytes, checksum); a deps record is
    ('deps', payload). The high bit marks a deps record, matching ninja 1.13."""
    if not data.startswith(DEPS_SIG):
        raise ValueError("not a ninja deps log")
    off = len(DEPS_SIG)
    if off + 4 > len(data):
        raise ValueError("truncated deps log")
    version = struct.unpack_from("<I", data, off)[0]
    off += 4
    if version != 4:
        raise ValueError(f"unsupported deps log version {version}")
    records = []
    while off + 4 <= len(data):
        raw = struct.unpack_from("<I", data, off)[0]
        off += 4
        is_deps = bool(raw & 0x80000000)
        size = raw & 0x7FFFFFFF
        if size < 4 or off + size > len(data):
            raise ValueError("truncated deps record")
        payload = data[off:off + size]
        off += size
        if is_deps:
            records.append(("deps", payload))
            continue
        body = payload[:-4]
        for _ in range(3):
            if body.endswith(b"\0"):
                body = body[:-1]
        checksum = struct.unpack_from("<I", payload, len(payload) - 4)[0]
        records.append(("path", body, checksum))
    if off != len(data):
        raise ValueError("trailing bytes in deps log")
    return version, records


def encode_deps(version: int, records: list) -> bytes:
    out = bytearray(DEPS_SIG)
    out += struct.pack("<I", version)
    for rec in records:
        if rec[0] == "path":
            path, checksum = rec[1], rec[2]
            padding = (4 - (len(path) % 4)) % 4
            payload = path + (b"\0" * padding) + struct.pack("<I", checksum)
            out += struct.pack("<I", len(payload))
        else:
            payload = rec[1]
            out += struct.pack("<I", len(payload) | 0x80000000)
        out += payload
    return bytes(out)


def rewrite_prefix(records: list, old: bytes, new: bytes) -> list:
    """Point absolute paths under OLD at NEW. Relative paths stay. Checksums (path ids) stay."""
    if old == new:
        return records
    out = []
    for rec in records:
        if rec[0] == "path" and (rec[1] == old or rec[1].startswith(old + b"/")):
            out.append(("path", new + rec[1][len(old):], rec[2]))
        else:
            out.append(rec)
    return out


def replace_prefix(data: bytes, old: bytes, new: bytes) -> bytes:
    if old == new or old not in data:
        return data
    return data.replace(old, new)


def rewrite_tree(root: Path, old: bytes, new: bytes) -> int:
    """Rewrite OLD to NEW in generated text under ROOT. Objects are left untouched."""
    if old == new or not root.is_dir():
        return 0
    changed = 0
    for path in root.rglob("*"):
        if not path.is_file() or path.is_symlink() or path.suffix in SKIP_SUFFIX:
            continue
        data = path.read_bytes()
        updated = replace_prefix(data, old, new)
        if updated != data:
            path.write_bytes(updated)
            changed += 1
    return changed


def detach_donor_symlinks(root: Path, donor: Path) -> int:
    """Replace symlinks that resolve inside DONOR with real copies, so a later write
    cannot land in the primary checkout."""
    donor = donor.resolve()
    replaced = 0
    links = [p for p in root.rglob("*") if p.is_symlink()]
    for path in links:
        target = path.resolve()
        if donor != target and donor not in target.parents:
            continue
        path.unlink()
        if target.is_dir():
            copy_tree(target, path)
        else:
            copy_file(target, path)
        replaced += 1
    return replaced


def copy_file(src: Path, dst: Path) -> None:
    dst.parent.mkdir(parents=True, exist_ok=True)
    cmd = ["cp", "-a", "--reflink=auto", str(src), str(dst)]
    out = subprocess.run(cmd, capture_output=True, text=True)
    if out.returncode != 0:
        shutil.copy2(src, dst, follow_symlinks=False)


def copy_tree(src: Path, dst: Path) -> None:
    if dst.exists():
        raise FileExistsError(dst)
    dst.parent.mkdir(parents=True, exist_ok=True)
    out = subprocess.run(["cp", "-a", "--reflink=auto", str(src), str(dst)],
                         capture_output=True, text=True)
    if out.returncode != 0:
        shutil.copytree(src, dst, symlinks=True, copy_function=shutil.copy2)


def restore_mtimes(repo: Path, donor: Path) -> int:
    """Give tracked files the primary checkout's mtimes when the bytes match, so ninja
    sees the same freshness it sees there. A file whose bytes differ keeps its mtime."""
    listed = subprocess.run(["git", "-C", str(donor), "ls-files", "-z"], capture_output=True)
    if listed.returncode != 0:
        return 0
    restored = 0
    for raw in listed.stdout.split(b"\0"):
        if not raw:
            continue
        rel = raw.decode()
        src, dst = donor / rel, repo / rel
        if not src.is_file() or src.is_symlink() or not dst.is_file() or dst.is_symlink():
            continue
        if src.stat().st_size != dst.stat().st_size or src.read_bytes() != dst.read_bytes():
            continue
        st = src.stat()
        os.utime(dst, ns=(st.st_atime_ns, st.st_mtime_ns))
        restored += 1
    return restored


def worktrees(repo: Path) -> list[Path]:
    out = git(repo, "worktree", "list", "--porcelain")
    if out.returncode != 0:
        return []
    return [Path(line.split(" ", 1)[1]) for line in out.stdout.splitlines() if line.startswith("worktree ")]


def is_clean(repo: Path) -> bool:
    out = git(repo, "status", "--porcelain")
    return out.returncode == 0 and not out.stdout.strip()


def build_is_current(donor: Path, product: Path = PRODUCT) -> bool:
    """True when DONOR's linked DOL is at least as new as its sources, headers and config.
    A stale DOL still matches retail, but ninja would rebuild the split and every compile
    that follows it, so copying it costs more than building here."""
    dol = donor / product / "main.dol"
    if not dol.is_file() or not (donor / product / "obj").is_dir() or not (donor / "build.ninja").is_file():
        return False
    dol_m = dol.stat().st_mtime_ns
    listed = subprocess.run(["git", "-C", str(donor), "ls-files", "-z", "--", "src", "include", "config"],
                            capture_output=True)
    if listed.returncode != 0:
        return False
    for raw in listed.stdout.split(b"\0"):
        if not raw:
            continue
        path = donor / raw.decode()
        if path.is_file() and not path.is_symlink() and path.stat().st_mtime_ns > dol_m:
            return False
    return True


def choose_donor(repo: Path, explicit: Path | None, product: Path = PRODUCT) -> Path | None:
    """A clean worktree of this commit whose build is current, preferring the newest DOL.
    An explicit donor is used as given. build.ninja is not compared: configure writes it
    in two passes, and the first pass is only the split rule."""
    if explicit is not None:
        return explicit.resolve()
    ours = head(repo)
    best: Path | None = None
    best_m = -1
    for path in worktrees(repo):
        candidate = path.resolve()
        if candidate == repo or head(candidate) != ours or not is_clean(candidate):
            continue
        if not build_is_current(candidate, product):
            continue
        mtime = (candidate / product / "main.dol").stat().st_mtime_ns
        if mtime > best_m:
            best, best_m = candidate, mtime
    return best


TOOL_DIRS = ("build/compilers", "build/binutils", "build/tools")


def _words(payload: bytes) -> tuple[int, ...]:
    return struct.unpack("<" + "I" * (len(payload) // 4), payload)


def restamp_fresh(repo: Path, records: list) -> tuple[list, dict[str, int]]:
    """Give fresh outputs a mtime newer than the shared toolchain.

    Shared toolchain paths can be newer than copied objects, which list them as inputs. Outputs
    whose real source inputs are already older stay fresh; a newer source is left alone so
    ninja rebuilds that edge. Returns the deps records and the log paths to restamp."""
    stamp = time.time_ns()
    for rel in TOOL_DIRS:
        path = repo / rel
        if path.exists():
            stamp = max(stamp, path.stat().st_mtime_ns + 1)
    paths = [rec[1] for rec in records if rec[0] == "path"]
    fresh: dict[int, Path] = {}
    for rec in records:
        if rec[0] != "deps":
            continue
        words = _words(rec[1])
        if len(words) < 3:
            continue
        out_id, inputs = words[0], words[3:]
        if out_id >= len(paths):
            continue
        rel = paths[out_id].decode()
        out_path = Path(rel) if rel.startswith("/") else repo / rel
        if not out_path.is_file() or out_path.is_symlink():
            continue
        out_m = out_path.stat().st_mtime_ns
        stale = False
        for dep in inputs:
            if dep >= len(paths):
                stale = True
                break
            dep_rel = paths[dep].decode()
            dep_path = Path(dep_rel) if dep_rel.startswith("/") else repo / dep_rel
            if dep_path.exists() and not dep_path.is_symlink() and dep_path.stat().st_mtime_ns > out_m:
                stale = True
                break
        if not stale:
            fresh[out_id] = out_path
    for path in fresh.values():
        os.utime(path, ns=(stamp, stamp))
    updated = []
    for rec in records:
        if rec[0] != "deps":
            updated.append(rec)
            continue
        words = list(_words(rec[1]))
        if len(words) >= 3 and words[0] in fresh:
            words[1] = stamp & 0xFFFFFFFF
            words[2] = (stamp >> 32) & 0xFFFFFFFF
            updated.append(("deps", struct.pack("<" + "I" * len(words), *words)))
        else:
            updated.append(rec)
    logged = {}
    for out_id, path in fresh.items():
        rel = paths[out_id].decode()
        logged[rel] = stamp
        try:
            logged[str(path.relative_to(repo))] = stamp
        except ValueError:
            pass
    return updated, logged


def restamp_log(path: Path, logged: dict[str, int]) -> None:
    if not path.is_file() or not logged:
        return
    lines = []
    for line in path.read_text(errors="replace").splitlines():
        parts = line.split("\t")
        if len(parts) == 5 and parts[3] in logged:
            parts[2] = str(logged[parts[3]])
            line = "\t".join(parts)
        lines.append(line)
    path.write_text("\n".join(lines) + "\n")


def seed(repo: Path, donor: Path | None = None, product: Path = PRODUCT) -> str:
    """Copy DONOR's build products into REPO. Returns a one-line status. Raises OSError
    or ValueError when a copy would be unsafe; a skip is a status, not an error."""
    if os.environ.get("LSW1_NO_SEED"):
        return "seed: skipped (LSW1_NO_SEED)"
    repo = repo.resolve()
    donor = choose_donor(repo, donor, product)
    if donor is None:
        return ("seed: skipped (no clean worktree has a current build of this commit; "
                "ninja will build from scratch)")
    if donor == repo:
        return "seed: skipped (this is the primary checkout)"
    dest_product = repo / product
    src_product = donor / product
    if (dest_product / "obj").exists():
        return "seed: skipped (build outputs already present)"
    if not (src_product / "obj").is_dir():
        return f"seed: skipped ({donor} has no {product}/obj)"
    ours, theirs = head(repo), head(donor)
    if not ours or ours != theirs:
        return (f"seed: skipped (HEAD {ours or 'unknown'} != {theirs or 'unknown'}; "
                "a different commit must build its own objects)")
    # configure.py creates an empty product dir before the split. It is not a build.
    if dest_product.exists():
        shutil.rmtree(dest_product)
    copy_tree(src_product, dest_product)
    detach_donor_symlinks(dest_product, donor)
    old, new = str(donor).encode(), str(repo).encode()
    for name in (".ninja_deps", ".ninja_log"):
        src, dst = donor / name, repo / name
        if src.is_file() and not src.is_symlink():
            copy_file(src, dst)
    deps_path = repo / ".ninja_deps"
    version, records = (None, [])
    if deps_path.is_file():
        version, records = parse_deps(deps_path.read_bytes())
        records = rewrite_prefix(records, old, new)
    rewritten = rewrite_tree(dest_product, old, new)
    restored = restore_mtimes(repo, donor)
    logged: dict[str, int] = {}
    if version is not None:
        records, logged = restamp_fresh(repo, records)
        deps_path.write_bytes(encode_deps(version, records))
        restamp_log(repo / ".ninja_log", logged)
    return (f"seed: copied {product} from {donor} @ {ours[:12]} "
            f"({rewritten} path rewrite(s), {restored} source mtimes restored, "
            f"{len({k for k in logged if not k.startswith('/')})} outputs restamped)")


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--repo", type=Path, default=ROOT)
    ap.add_argument("--donor", type=Path, default=None, help="primary checkout (default: the main worktree)")
    args = ap.parse_args(argv)
    try:
        print(seed(args.repo, args.donor))
    except (OSError, ValueError) as exc:
        print(f"seed: failed ({exc})", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
