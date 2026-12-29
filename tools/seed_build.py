#!/usr/bin/env python3
"""Reuse the verified outputs of a complete build with the same content key.

Run via build.sh, which saves a snapshot after a fresh build passes the retail
comparison. Other worktrees copy it using reflinks or regular copies. Snapshots live
in the shared cache because a worktree's own build changes as soon as someone uses it.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import platform
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
PRODUCT = Path("build/GL5E4F")
RECEIPT = Path("receipt.json")
KEEP = 4  # snapshots; about 52 MB each, shared with the worktrees on btrfs
DEPS_SIG = b"# ninjadeps\n"
SKIP_SUFFIX = {".o", ".elf", ".dol", ".a", ".bin", ".exe", ".png", ".jpg"}
INPUTS = (
    "src", "include", "config", "orig/GL5E4F/sys/main.dol",
    "build/compilers", "build/binutils", "build/tools/dtk_patched",
    "build/tools/objdiff-cli", "build/tools/sjiswrap.exe", "build/tools/wibo",
    "configure.py", "tools/project.py", "tools/ninja_syntax.py",
    "tools/download_tool.py", "tools/transform_dep.py", "tools/prodg_cc.py",
    "tools/prodg_branch_relocs.py", "tools/prodg_rodata_syms.py",
    "tools/strip_unused.py", "tools/run_prodg_link.py",
)
MANIFESTS = ("build.ninja", "objdiff.json", "compile_commands.json")
GENERATED = (*MANIFESTS, ".ninja_deps", ".ninja_log")


def tree_key(root: Path, paths, *, follow_links: bool = False, changes=None,
             read_contents: bool = True) -> str:
    """Hash names and contents, checking that each read saw a stable file."""
    digest = hashlib.sha256()

    def visit(path: Path, parents: frozenset[Path]) -> None:
        if path.is_symlink() and not follow_links:
            raise ValueError(f"unexpected output symlink: {path}")
        name = os.fsencode(path.relative_to(root)) + b"\0"
        digest.update(name)
        if changes is not None:
            metadata = path.stat(follow_symlinks=follow_links)
            changes.update(name + struct.pack("<QQQQI", metadata.st_dev, metadata.st_ino,
                                               metadata.st_size, metadata.st_ctime_ns,
                                               metadata.st_mode & 0o111))
        if path.is_dir():
            real = path.resolve()
            if real in parents:
                raise ValueError(f"directory cycle: {path}")
            digest.update(b"D")
            for child in sorted(path.iterdir()):
                visit(child, parents | {real})
        elif path.is_file():
            if not read_contents:
                return
            with path.open("rb") as stream:
                before = os.fstat(stream.fileno())
                content = hashlib.sha256()
                for chunk in iter(lambda: stream.read(1024 * 1024), b""):
                    content.update(chunk)
            after = path.stat(follow_symlinks=follow_links)
            if (before.st_ino, before.st_dev, before.st_ctime_ns) != (
                after.st_ino, after.st_dev, after.st_ctime_ns
            ):
                raise ValueError(f"file changed while hashing: {path}")
            digest.update(b"F" + struct.pack("<I", before.st_mode & 0o111) + content.digest())
        else:
            raise ValueError(f"missing or unsupported file: {path}")

    for rel in paths:
        visit(root / rel, frozenset())
    return digest.hexdigest()


def input_changes(repo: Path) -> str:
    changes = hashlib.sha256()
    tree_key(repo, INPUTS, follow_links=True, changes=changes, read_contents=False)
    return changes.hexdigest()


def input_keys(repo: Path) -> tuple[str, str]:
    env = sorted((name, value) for name, value in os.environ.items()
                 if name.startswith(("WIBO", "WINE", "LD_", "PYTHON", "LC_"))
                 or name in {"LANG", "TZ", "SOURCE_DATE_EPOCH"})
    # The tools PATH finds, not PATH itself: each agent harness adds its own directories.
    host_tools = [os.path.realpath(shutil.which(name) or "") for name in ("python3", "ninja", "sh")]
    changes = hashlib.sha256()
    inputs = tree_key(repo, INPUTS, follow_links=True, changes=changes)
    host = (sys.version, platform.machine(), host_tools)
    key = hashlib.sha256(json.dumps([2, host, env, inputs]).encode()).hexdigest()
    return key, changes.hexdigest()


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
    return re.sub(re.escape(old) + rb'(?=[/"\'\s:\\\0]|$)', lambda _: new, data)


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


def store_root() -> Path:
    return Path(os.environ.get("LSW1_CACHE", Path.home() / ".cache" / "lsw1")) / "builds"


def copy_build(src: Path, dst: Path) -> None:
    """Copy the build products and manifests; never hardlink, which would share later writes."""
    (dst / "build").mkdir()
    subprocess.run(["cp", "-a", "--reflink=auto", *(src / p for p in GENERATED), dst],
                   check=True, capture_output=True)
    subprocess.run(["cp", "-a", "--reflink=auto", src / PRODUCT, dst / PRODUCT],
                   check=True, capture_output=True)


def empty_product(repo: Path) -> bool:
    path = repo / PRODUCT
    return not path.is_symlink() and (not path.exists() or (path.is_dir() and not any(path.iterdir())))


def check_dependencies(repo: Path) -> None:
    """Decline to certify a build if Ninja saw inputs outside the keyed trees."""
    generated = [repo / p for p in (PRODUCT, *GENERATED)]
    allowed = generated + [repo / name for name in INPUTS]
    roots = set(allowed) | {path.resolve() for path in allowed}
    root_set = {str(root) for root in roots}
    root_prefixes = tuple(str(root) + os.sep for root in roots)
    repo_str = str(repo)
    graph = subprocess.run(["ninja", "-t", "inputs", str(PRODUCT / "report.json"),
                            str(PRODUCT / "main.dol")],
                           cwd=repo, check=True, capture_output=True)
    _, deps = parse_deps((repo / ".ninja_deps").read_bytes())
    recorded = [rec[1] for rec in deps if rec[0] == "path"]
    for raw in set(graph.stdout.splitlines() + recorded):
        path = os.path.abspath(os.path.join(repo_str, os.fsdecode(raw)))
        if path not in root_set and not path.startswith(root_prefixes):
            raise ValueError(f"unkeyed Ninja input: {path}")


def record(repo: Path, key: str, changes: str, store: Path | None = None) -> None:
    """Snapshot REPO's build under KEY, if its inputs stayed the same throughout."""
    store = store or store_root()
    if (store / key).exists():
        return
    for name in ("config.json", "main.dol", "report.json"):
        if not (repo / PRODUCT / name).is_file():
            return
    check_dependencies(repo)
    store.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=store, prefix=".tmp-") as scratch:
        stage = Path(scratch) / "build"
        stage.mkdir()
        copy_build(repo, stage)
        outputs = tree_key(stage, (PRODUCT, *GENERATED))
        if outputs != tree_key(repo, (PRODUCT, *GENERATED)) or input_keys(repo) != (key, changes):
            return
        (stage / RECEIPT).write_text(json.dumps({"inputs": key, "outputs": outputs,
                                                 "root": str(repo.resolve())}))
        os.utime(stage)
        stage.rename(store / key)
    snapshots = sorted((p for p in store.iterdir() if re.fullmatch(r"[0-9a-f]{64}", p.name)),
                       key=lambda p: p.stat().st_mtime, reverse=True)
    for old in snapshots[KEEP:]:
        shutil.rmtree(old, ignore_errors=True)


def restamp(root: Path, stamp: int) -> None:
    """Make copied outputs at least as new as this worktree's inputs."""
    for path in (root / PRODUCT).rglob("*"):
        if path.is_file():
            os.utime(path, ns=(stamp, stamp))
    for name in MANIFESTS:
        os.utime(root / name, ns=(stamp, stamp))

    path = root / ".ninja_deps"
    version, records = parse_deps(path.read_bytes())
    updated = []
    for rec in records:
        if rec[0] == "deps":
            # Each deps payload starts with the output ID and a 64-bit mtime.
            rec = ("deps", rec[1][:4] + struct.pack("<Q", stamp) + rec[1][12:])
        updated.append(rec)
    path.write_bytes(encode_deps(version, updated))

    path = root / ".ninja_log"
    lines = path.read_text().splitlines()
    for i, line in enumerate(lines):
        fields = line.split("\t")
        if len(fields) == 5:
            fields[2] = str(stamp)
            lines[i] = "\t".join(fields)
    path.write_text("\n".join(lines) + "\n")


def seed(repo: Path, key: str, stamp: int, changes: str, store: Path | None = None) -> bool:
    snapshot = (store or store_root()) / key
    if not empty_product(repo) or not snapshot.is_dir():
        return False
    (repo / "build").mkdir(exist_ok=True)
    try:
        receipt = json.loads((snapshot / RECEIPT).read_text())
        if receipt["inputs"] != key:
            return False
        with tempfile.TemporaryDirectory(dir=repo / "build") as scratch:
            stage = Path(scratch)
            # Stage the whole copy independently before changing this checkout.
            copy_build(snapshot, stage)
            if tree_key(stage, (PRODUCT, *GENERATED)) != receipt["outputs"]:
                # Damaged: drop it so the build that follows can replace it.
                shutil.rmtree(snapshot, ignore_errors=True)
                return False
            old, new = os.fsencode(receipt["root"]), os.fsencode(repo.resolve())
            rewrite_tree(stage / PRODUCT, old, new)
            for name in MANIFESTS:
                path = stage / name
                path.write_bytes(replace_prefix(path.read_bytes(), old, new))
            path = stage / ".ninja_deps"
            version, records = parse_deps(path.read_bytes())
            path.write_bytes(encode_deps(version, rewrite_prefix(records, old, new)))
            if input_changes(repo) != changes or not empty_product(repo):
                return False
            restamp(stage, stamp)
            # Install the logs and manifests first. A failed setup cannot
            # expose a partially copied product, and Ninja regenerates the
            # manifests and missing outputs on the fallback path.
            for name in GENERATED:
                (stage / name).replace(repo / name)
            (stage / PRODUCT).replace(repo / PRODUCT)
        os.utime(snapshot)  # recently used, so pruning keeps it
    except (OSError, ValueError, KeyError, TypeError, subprocess.SubprocessError):
        # Damaged, or pruned by another worktree while it was copied.
        shutil.rmtree(snapshot, ignore_errors=True)
        return (repo / PRODUCT).exists()
    print(f"seed: copied {PRODUCT} from the build cache", file=sys.stderr)
    return True


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--repo", type=Path, default=ROOT)
    action = parser.add_mutually_exclusive_group()
    action.add_argument("--prepare", action="store_true",
                        help="seed or print the input key for recording a fresh build")
    action.add_argument("--record", metavar="KEY:CHANGES")
    args = parser.parse_args(argv)
    repo = args.repo.resolve()
    if os.environ.get("LSW1_NO_SEED") or os.environ.get("LSW1_REFRESH"):
        return 0
    try:
        if args.record:
            record(repo, *args.record.split(":", 1))
        elif empty_product(repo):
            if not all((repo / name).exists() for name in INPUTS):
                return 0
            stamp = time.time_ns()
            key, changes = input_keys(repo)
            if seed(repo, key, stamp, changes):
                if args.prepare:
                    print("seeded")
            elif args.prepare:
                print(f"{key}:{changes}")
    except (OSError, ValueError, subprocess.SubprocessError) as exc:
        print(f"seed: {exc}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
