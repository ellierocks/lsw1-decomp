#!/usr/bin/env python3
"""Unattended m2c sweep: draft, compile and strict-score every ready target in parallel.

    python3 tools/sweep.py --all                    # every ready target, report only
    python3 tools/sweep.py                          # the plan item's targets only
    python3 tools/sweep.py --all --max-size 0x400 -j 16   # bound the sweep
    python3 tools/sweep.py --all --unit auto/game/ --apply  # one stale unit (kickoff prints these)
    python3 tools/sweep.py --unit auto/game/config --include-defined
    python3 tools/sweep.py --all --retry fn_8005A3F8

For each `next_target.py` target this runs m2c in `--valid-syntax` mode on the retail
assembly, rewrites m2c's macros into plain C, and scores the draft with `score_fn.py
--body` against the function's unit source (appended in a temporary copy, so SOURCE is
untouched). A draft that redeclares a function or global with conflicting types is
retried without m2c's declaration. No model or agent is involved.

m2c also reads the unit source, preprocessed, as `--context`: its structs, globals and
prototypes (including the unit's headers) type the draft's field accesses and calls. Each
target is drafted with and without that context and the better-scoring draft is kept, so
typing a header can only raise the sweep's yield. With `--stack-structs` one further
draft passes m2c's `--stack-structs` (cached with the other m2c output). It is kept only
when it scores strictly better (`better`); an m2c error, or text already queued, leaves
the existing drafts. It is off by default: on 2026-11-30 it was kept 0 times in 307
(docs/workflow_gaps.md, gap 7), and each use costs another m2c run and ProDG score.
m2c declares only the arguments a function reads, so each draft is also scored
with its signature padded to the registers those arguments arrive in (`pad_signature`),
keeping the better score.
Each draft's callee declarations are then repaired (`fix_prototypes`: the unit's or the
repo's prototype, or a variadic/unprototyped one where the target sets cr1eq) and its
undeclared stack slots folded into arrays (`stack_arrays`), keeping the better score.

`--apply` writes strict MATCHes into their unit sources one at a time, re-scoring each
against the updated file with `score_fn.py --apply`; run `bash build.sh` and
`sprint_finish.py` afterwards for the build-level strict verification. Everything else is
ranked in `work/sweep/results.json` (and printed) by unmatched bytes closest to a match:
that ranking is the agent queue, biggest progress first. Task packs go to
`work/sweep/NAME/`, which does not claim the target for `next_target.py`; their asm.s is
refreshed from the current build first (tools/pack_asm.py). A full sweep (no `--unit` or
`--retry`) also writes `work/sweep/meta.json`: the swept HEAD, time and verdict counts, which
`kickoff.py` reads to tell whether the results are stale, and with `--all` its scope; an
`--all --unit` sweep marks that unit rescored there (`write_meta`). Targets run in worker
processes (`-j`); the repairs are Python text passes that threads serialised.

m2c output and score verdicts are cached in `~/.cache/lsw1/sweep` (`LSW1_SWEEP_CACHE`),
shared by every checkout. A verdict's key covers the scoring tools, the whole unit
source and its preprocessed headers, the target assembly and the body. `--narrow-cache`
replaces the unit source with the declarations and macro state the candidate can see.
That key is not the default: score_fn compiles the whole translation unit, so a neighbour
body that fails to compile changes every verdict, and the narrow key does not see that
body. MWCC (`-inline auto`) and a failed preprocess stay on the whole-unit key either way.
With `--narrow-cache`, the m2c key also drops function bodies; m2c's typemap records
signatures, globals and types, not those bodies. sweep.py's own rewrites always rerun,
so a sweep.py change needs no invalidation. `--no-cache` bypasses both.
"""
from __future__ import annotations

import argparse
import atexit
import hashlib
import json
import multiprocessing
import os
import re
import select
import subprocess
import sys
import tempfile
import threading
import time
import traceback
from concurrent.futures import ProcessPoolExecutor, ThreadPoolExecutor, as_completed
from pathlib import Path
from typing import Iterator

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(Path(__file__).resolve().parent))
import draft_fn  # noqa: E402
import mac_protos  # noqa: E402
import pack_asm  # noqa: E402
from m2c_helpers import ASM_COMMENT as ASM_COMMENT_RE  # noqa: E402
from m2c_helpers import (split_args, expand_macros, fold_cror, fold_ps, fix_ps_calls,
                         moves_to_args, type_derefs, strip_vararg_saves, declare_unset,
                         call_sites, PS_CALLS, prepare_asm, repair_indirect_prototypes)
import sweep_repairs  # noqa: E402  (registers every repair module)
import jobs as shared_jobs  # noqa: E402
# Repairs live in tools/sweep_repairs/; re-exported for the tools and tests that use them here.
from sweep_repairs._common import call_args  # noqa: E402,F401
from sweep_repairs.callees import float_blocks, int_callees, void_callees, wide_return  # noqa: E402,F401
from sweep_repairs.frames import empty_frame, frame_buffer, frame_gap_buffer  # noqa: E402,F401
from sweep_repairs.guards import negate, positive_guards, split_top, unwrap  # noqa: E402,F401
from sweep_repairs.loops import countdown_loops, index_loops, loop_guard  # noqa: E402,F401
from sweep_repairs.pointers import base_pointer, byte_strides  # noqa: E402,F401
from sweep_repairs.prototypes import (adopt_own_prototype, expand_by_register,  # noqa: E402,F401
                                      find_protos, fix_prototypes, float_positions, parse_proto,
                                      passthrough, place_args, plain_type, raw_protos, repo_protos,
                                      variadic_calls)
from sweep_repairs.signature import add_params, pad_signature, passthrough_regs  # noqa: E402,F401
from sweep_repairs.stack import float_ge, native_shifts, stack_arrays, volatile_locals  # noqa: E402,F401
from sweep_repairs.stores import (both_rewrites, const_rodata, rodata_symbols,  # noqa: E402,F401
                                  sorted_stores, store_in_arms, swap_stores)
from sweep_repairs.switches import switch_chain, switch_pivots  # noqa: E402,F401

OUT = ROOT / "work" / "sweep"
# Macros that only stand for an instruction m2c could not express; such a draft cannot match.
UNHANDLED = re.compile(r"\bM2C_(?:ERROR|TRAP_IF|BREAK|SYNC|DCACHE|ICACHE|PREFETCH|CARRY|OVERFLOW|"
                       r"LWL|FIRST3BYTES|UNALIGNED32|LOAD_|STORE_)|\b(?:GLUE_F64|MULT_HI|MULTU_HI|"
                       r"CLZ|ROTATE_RIGHT|BSWAP\d+)\(")


_CONTEXTS: dict[str, Path | None] = {}
_CONTEXT_LOCK = threading.Lock()
CPP = ["cpp", "-P", "-nostdinc", "-Isrc", "-Iinclude", "-Ibuild/GL5E4F/include", "-D__attribute__(x)="]


def unit_context(source: str) -> Path | None:
    """SOURCE preprocessed for m2c's `--context` (cached per sweep), or None if cpp fails."""
    with _CONTEXT_LOCK:
        if source not in _CONTEXTS:
            out = OUT / "ctx" / (source.replace("/", "_") + ".i")
            out.parent.mkdir(parents=True, exist_ok=True)
            try:
                r = subprocess.run(CPP + [source], cwd=ROOT, capture_output=True, text=True)
            except OSError:
                r = None
            if r is not None and r.returncode == 0:
                write_atomic(out, r.stdout, required=True)
                _CONTEXTS[source] = out
            else:
                _CONTEXTS[source] = None
        return _CONTEXTS[source]


def m2c_cmd(context: Path | None = None, sized: bool = False, stack_structs: bool = False) -> list[str]:
    """m2c invocation for one draft. SIZED is an environment variable, not a flag;
    `--stack-structs` is a flag and therefore part of the m2c cache key."""
    cmd = [sys.executable, str(draft_fn.m2c_dir() / "m2c.py"), "-t", draft_fn.TARGET, "--valid-syntax"]
    if stack_structs:
        cmd.append("--stack-structs")
    if context is not None:
        cmd += ["--context", str(context)]
    return cmd


M2C_TIMEOUT = 120
_M2C_WORKER_CODE = """
import contextlib, fcntl, functools, hashlib, io, json, os, pickle, sys
from pathlib import Path

script = Path(sys.argv[1]).resolve()
sys.path.insert(0, str(script.parent))
from m2c import c_types, main as api, types as m2c_types

base_recursion = sys.getrecursionlimit()
orig_build_typemap = api.build_typemap
digests = {}


def digest_file(path: Path) -> str:
    st = path.stat()
    key = (path, st.st_ino, st.st_mtime_ns, st.st_size)
    if key not in digests:
        digests[key] = hashlib.sha256(path.read_bytes()).hexdigest()
    return digests[key]


@functools.lru_cache(maxsize=4)
def cached_typemap(arch_type, paths_and_digests, use_cache: bool) -> bytes:
    arch = arch_type()
    paths = [Path(p) for p, _ in paths_and_digests]
    if not paths:
        typemap = orig_build_typemap([], arch, use_cache=use_cache)
    elif len(paths) == 1 and use_cache:
        try:
            with paths[0].with_name(f"{paths[0].name}.lock").open("a") as lock:
                fcntl.flock(lock, fcntl.LOCK_EX)
                typemap = orig_build_typemap(paths, arch, use_cache=True)
        except OSError:
            typemap = orig_build_typemap(paths, arch, use_cache=True)
    else:
        typemap = orig_build_typemap(paths, arch, use_cache=use_cache)
    # m2c's own lru_cache keys on each new arch instance; clear it so old TypeMaps do not accumulate.
    if hasattr(c_types, "_build_typemap") and hasattr(c_types._build_typemap, "cache_clear"):
        c_types._build_typemap.cache_clear()
    return pickle.dumps(typemap, protocol=pickle.HIGHEST_PROTOCOL)


def build_typemap_isolated(paths, arch, use_cache):
    key = tuple((str(p), digest_file(p)) for p in paths)
    return pickle.loads(cached_typemap(type(arch), key, bool(use_cache)))


api.build_typemap = build_typemap_isolated
proto_fd = os.dup(1)
os.dup2(2, 1)
proto_out = os.fdopen(proto_fd, "w", encoding="utf-8")

for line in sys.stdin:
    req = json.loads(line)
    out_buf, err_buf = io.StringIO(), io.StringIO()
    if req["sized"]:
        os.environ["M2C_SIZED_DEREFS"] = "1"
    else:
        os.environ.pop("M2C_SIZED_DEREFS", None)
    sys.setrecursionlimit(min(2**31 - 1, 10 * base_recursion))
    try:
        with contextlib.redirect_stdout(out_buf), contextlib.redirect_stderr(err_buf):
            try:
                code = api.run(api.parse_flags(req["argv"]))
            except SystemExit as exc:
                code = exc.code
            except Exception:
                code = 1
    finally:
        m2c_types.DEBUG_REPR_IDS.clear()
        sys.setrecursionlimit(base_recursion)
        os.environ.pop("M2C_SIZED_DEREFS", None)
    proto_out.write(json.dumps({"code": 0 if not code else 1, "out": "" if code else out_buf.getvalue()}) + "\\n")
    proto_out.flush()
"""


def m2c_worker_available(script: Path) -> bool:
    """Whether SCRIPT is a fetched m2c checkout that can run in a persistent helper."""
    return os.name == "posix" and (script.parent / "m2c" / "main.py").is_file()


class _M2CWorker:
    """One persistent m2c subprocess per sweep worker: reuses Python, m2c imports and
    parsed typemaps across drafts while isolating crashes, OOMs and hangs to one draft."""

    def __init__(self, script: Path) -> None:
        self.script = script.resolve()
        self.pid = os.getpid()
        self.proc: subprocess.Popen | None = subprocess.Popen(
            [sys.executable, "-c", _M2C_WORKER_CODE, str(self.script)],
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.DEVNULL,
            bufsize=0,
        )

    def alive(self) -> bool:
        return self.pid == os.getpid() and self.proc is not None and self.proc.poll() is None

    def close(self, *, force: bool = True) -> None:
        if self.pid != os.getpid():
            return
        proc = self.proc
        if proc is None:
            return
        self.proc = None
        for stream in (proc.stdin, proc.stdout):
            if stream is not None:
                try:
                    stream.close()
                except OSError:
                    pass
        if not force and proc.poll() is None:
            try:
                proc.wait(timeout=2)
                return
            except subprocess.TimeoutExpired:
                pass
        if proc.poll() is None:
            try:
                proc.kill()
            except OSError:
                pass
        try:
            proc.wait(timeout=5)
        except (OSError, subprocess.TimeoutExpired):
            pass

    def run(self, argv: list[str], sized: bool, timeout: float) -> tuple[str, str]:
        """Run one draft; returns ('ok', text), ('send-error', '') or ('failed', '')."""
        if not self.alive() or self.proc is None or self.proc.stdin is None or self.proc.stdout is None:
            return "send-error", ""
        payload = (json.dumps({"argv": argv, "sized": sized}) + "\n").encode("utf-8")
        try:
            view = memoryview(payload)
            while view:
                written = self.proc.stdin.write(view)
                if not written:
                    return "send-error", ""
                view = view[written:]
        except OSError:
            return "send-error", ""
        fd = self.proc.stdout.fileno()
        deadline = time.monotonic() + timeout
        chunks: list[bytes] = []
        while True:
            remaining = deadline - time.monotonic()
            if remaining <= 0:
                return "failed", ""
            ready, _, _ = select.select([fd], [], [], remaining)
            if not ready:
                return "failed", ""
            try:
                chunk = os.read(fd, 65536)
            except OSError:
                return "failed", ""
            if not chunk:
                return "failed", ""
            chunks.append(chunk)
            if b"\n" in chunk:
                break
        try:
            reply = json.loads(b"".join(chunks).decode("utf-8"))
        except ValueError:
            return "failed", ""
        return "ok", "" if reply.get("code") else reply.get("out", "")


_M2C_LOCAL = threading.local()
_M2C_ALL_WORKERS: list[_M2CWorker] = []
_M2C_WORKERS_LOCK = threading.Lock()


def _close_m2c_workers() -> None:
    with _M2C_WORKERS_LOCK:
        workers = list(_M2C_ALL_WORKERS)
        _M2C_ALL_WORKERS.clear()
    for worker in workers:
        worker.close(force=False)


atexit.register(_close_m2c_workers)


def _drop_m2c_worker(worker: _M2CWorker) -> None:
    if getattr(_M2C_LOCAL, "worker", None) is worker:
        _M2C_LOCAL.worker = None
    with _M2C_WORKERS_LOCK:
        if worker in _M2C_ALL_WORKERS:
            _M2C_ALL_WORKERS.remove(worker)
    worker.close(force=True)


def _get_m2c_worker(script: Path) -> _M2CWorker:
    resolved = script.resolve()
    worker = getattr(_M2C_LOCAL, "worker", None)
    if worker is not None and worker.alive() and worker.script == resolved:
        return worker
    if worker is not None:
        _drop_m2c_worker(worker)
    worker = _M2CWorker(resolved)
    _M2C_LOCAL.worker = worker
    with _M2C_WORKERS_LOCK:
        _M2C_ALL_WORKERS.append(worker)
    return worker


def run_m2c(cmd: list[str], context: Path | None, sized: bool) -> str:
    """Run one draft in this sweep worker's persistent m2c helper process."""
    script = Path(cmd[1])
    if not m2c_worker_available(script):
        env = {**os.environ, "M2C_SIZED_DEREFS": "1"} if sized else {
            k: v for k, v in os.environ.items() if k != "M2C_SIZED_DEREFS"}
        try:
            result = subprocess.run(cmd, capture_output=True, text=True, env=env, timeout=M2C_TIMEOUT)
        except subprocess.TimeoutExpired:
            return ""
        return "" if result.returncode else result.stdout
    for attempt in range(2):
        worker = _get_m2c_worker(script)
        status, out = worker.run(cmd[2:], sized, M2C_TIMEOUT)
        if status == "ok":
            return out
        _drop_m2c_worker(worker)
        if status != "send-error" or attempt == 1:
            return ""
    return ""


def m2c_output(cmd: list[str], asm: Path, context: Path | None, sized: bool = False) -> str:
    """m2c's C for ASM ('' on failure), keyed by m2c version, flags, asm and context.

    The flags include SIZED and any `--stack-structs` in CMD. The opt-in narrow key
    excludes function bodies. sweep.py's post-processing reruns on cache hits."""
    path = None
    if USE_CACHE:
        h = hashlib.sha256(m2c_version().encode())
        # The full context includes bodies that could cause a parse error. The
        # opt-in narrow key hashes just the declarations m2c uses for typing.
        if context and NARROW_CACHE:
            ctx_key = context_digest(context)
        else:
            ctx_key = file_digest(context) if context else ""
        for part in (" ".join(cmd[2:-1] if context else cmd[2:]) + (" sized" if sized else ""), asm.read_text(),
                     ctx_key):
            h.update(len(part).to_bytes(8, "little") + part.encode())
        digest = h.hexdigest()
        path = CACHE_ROOT / "m2c" / digest[:2] / f"{digest}.c"
        try:
            cached = path.read_text()
        except OSError:
            CACHE_STATS["m2c_miss"] += 1
        else:
            CACHE_STATS["m2c_hit"] += 1
            return cached
    out = run_m2c(cmd + [str(asm.resolve())], context, sized)
    if not out.strip():
        return ""
    if path is not None:
        write_atomic(path, out)
    return out


_M2C_VERSION: list[str] = []


def m2c_version() -> str:
    """m2c's checked-out commit (fetch_m2c.sh pins it), or a digest of its sources."""
    if not _M2C_VERSION:
        m2c = draft_fn.m2c_dir()
        r = subprocess.run(["git", "-C", str(m2c), "rev-parse", "HEAD"], capture_output=True, text=True)
        dirty = subprocess.run(["git", "-C", str(m2c), "status", "--porcelain", "--untracked-files=no"],
                               capture_output=True, text=True)
        if r.returncode == 0 and dirty.returncode == 0 and not dirty.stdout.strip():
            _M2C_VERSION.append(r.stdout.strip())
        else:
            h = hashlib.sha256()
            for f in sorted(m2c.rglob("*.py")):
                h.update(str(f.relative_to(m2c)).encode() + f.read_bytes())
            _M2C_VERSION.append(h.hexdigest())
    return _M2C_VERSION[0]


_DIGESTS: dict[tuple[Path, int, int], str] = {}


def file_digest(path: Path) -> str:
    """sha256 of PATH's bytes, memoised per (path, mtime, size) for cache keys."""
    st = path.stat()
    key = (path, st.st_mtime_ns, st.st_size)
    if key not in _DIGESTS:
        _DIGESTS[key] = hashlib.sha256(path.read_bytes()).hexdigest()
    return _DIGESTS[key]


def prepare_draft(name: str) -> tuple[Path, str] | None:
    """Refresh and prepare the assembly once for all of this target's drafts."""
    asm = pack_asm.ensure_asm(name, OUT, asm_only=True)
    if not asm.is_file() or not (text := asm.read_text()).strip():
        return None
    m2c_in = asm.with_name("asm_m2c.s")
    m2c_in.write_text(prepare_asm(text))
    return m2c_in, text


def draft(name: str, context: Path | None = None, sized: bool = False,
          stack_structs: bool = False, *, prepared: tuple[Path, str] | None = None) -> tuple[str, str]:
    """(status, C body) for NAME; status is 'ok', 'no-asm', 'm2c-failed' or 'unhandled'.

    SIZED sets M2C_SIZED_DEREFS (tools/patches/m2c-sized-derefs.patch): `*(a + b)` derefs
    keep their load width as `*(u8 *)(a + b)`, which the C types may otherwise lose.
    STACK_STRUCTS passes `--stack-structs`, which emits the inferred frame struct. A
    failing run returns 'm2c-failed' and the caller keeps the draft it already has."""
    prepared = prepared or prepare_draft(name)
    if prepared is None:
        return "no-asm", ""
    m2c_in, asm = prepared
    cmd = m2c_cmd(context, sized, stack_structs)
    raw = m2c_output(cmd, m2c_in, context, sized)
    if not raw:
        return "m2c-failed", ""
    out = declare_unset(raw, name)
    if UNHANDLED.search(out):
        return "unhandled", ""
    try:
        body = type_derefs(expand_macros(out))
    except ValueError:
        return "m2c-failed", ""
    body = draft_fn.clean(body, name, asm)
    body = body.replace('#include "types.h"\n', "", 1).strip() + "\n"
    return "ok", body


CONFLICT = re.compile(r"conflicting types for [`'‘](\w+)|redefinition of [`'‘](\w+)|"
                      r"previous declaration of [`'‘](\w+)|[`'‘](\w+)' redeclared as different kind")


def drop_decl(body: str, sym: str, name: str) -> str | None:
    """Remove m2c's top-level declaration of SYM (never NAME's own definition)."""
    if sym == name:
        return None
    lines = body.splitlines()
    kept = [ln for ln in lines if not (ln.rstrip().endswith(";") and not ln.startswith((" ", "\t"))
                                        and re.search(rf"\b{re.escape(sym)}\b", ln))]
    return "\n".join(kept) + "\n" if len(kept) != len(lines) else None


DECL_LINE = re.compile(r"^(?:extern\s+)?(?P<decl>[^;{}()=#]*?\b(?P<sym>\w+)\b(?P<rest>\s*(?:\[[^\]]*\]\s*)*|\s*\([^;{}]*\)\s*));\s*$")


def alias_decl(body: str, sym: str, name: str) -> str | None:
    """Replace m2c's top-level declaration of SYM, which conflicts with the unit's, by a macro
    that reads SYM through m2c's type: `#define g (*(T *(*))&g)` for data and
    `#define f ((R (*)(A))f)` for a function. The body keeps m2c's typing, the code generated
    for the access is the same, and an `#undef` after the body restores the unit's type."""
    if sym == name:
        return None
    lines = body.splitlines()
    for i, ln in enumerate(lines):
        if ln.startswith((" ", "\t")) or not re.search(rf"\b{re.escape(sym)}\b", ln):
            continue
        m = DECL_LINE.match(ln.strip())
        if not m or m["sym"] != sym or m["decl"].lstrip().startswith(("static", "typedef")):
            continue
        decl = re.sub(r"^extern\s+", "", ln.strip()[:-1].strip())
        abstract = re.sub(rf"\b{re.escape(sym)}\b", "(*)", decl, count=1)
        if m["rest"].strip().startswith("("):
            lines[i] = f"#define {sym} (({abstract}){sym})"
        else:
            lines[i] = f"#define {sym} (*({abstract})&{sym})"
        return "\n".join(lines) + f"\n#undef {sym}\n"
    return None


_SCORES: dict[tuple[str, str, str], dict] = {}
# Verdicts and m2c output shared by every checkout and sweep run, keyed by their inputs.
CACHE_ROOT = Path(os.environ.get("LSW1_SWEEP_CACHE") or Path.home() / ".cache/lsw1/sweep")
# score_fn.py and every tools/ module it imports (tests.test_sweep checks the closure).
# score_fn.py hardcodes its compiler flags, so configure.py and config.yml are not inputs:
# keying on them dropped the whole cache on most merges.
SCORE_TOOLS = ("score_fn.py", "prodg_cc.py", "verify_fn.py", "verify_unit.py", "hillclimb.py",
               "variant_search.py", "order_search.py", "sprint_bench.py", "sprint_metrics.py", "opensaga.py",
               "prodg_branch_relocs.py", "prodg_rodata_syms.py", "strip_unused.py", "jobs.py", "shared_work.py",
               "mismatch_classify.py", "fast_unit.py")
SCORE_CONFIG: tuple[str, ...] = ()
CACHED_VERDICTS = {"MATCH", "MISMATCH", "COMPILE-ERROR"}
USE_CACHE = True
# Opt-in. The whole unit stays the default key: see score_key.
NARROW_CACHE = False
_TOOLS_DIGEST: list[str] = []
# Disk lookups only. The in-run _SCORES map is not counted again.
CACHE_STATS = {"score_hit": 0, "score_miss": 0, "m2c_hit": 0, "m2c_miss": 0}


def target_object(source: str) -> Path:
    """The split retail object verify_fn.py compares SOURCE's functions with."""
    rel = Path(source)
    return ROOT / "build/GL5E4F/obj" / (rel.relative_to("src") if rel.is_relative_to("src") else rel).with_suffix(".o")


# File-scope names that never declare a symbol the body can call or read.
_KEYWORDS = frozenset("""
auto break case char const continue default do double else enum extern float for goto if
inline int long register return short signed sizeof static struct switch typedef union
unsigned void volatile while restrict _Bool _Complex _Imaginary asm __asm __asm__
__inline __inline__ __attribute__ __attribute
""".split())
_FUNC_HEAD = re.compile(
    r"^(?=[A-Za-z_])(?P<head>[^\n;{}()=]*\b(?P<name>\w+)\s*\((?P<params>[^;{}]*)\)\s*)\{",
    re.M)
_IDENT = re.compile(r"\b[A-Za-z_]\w*\b")
_PREPROCESSED: dict[tuple[str, int, int], str | None] = {}
_CONTEXT_DIGESTS: dict[tuple[Path, int, int], str] = {}
_MWCC_UNSET = object()
_MWCC_SOURCES: list = [set(), _MWCC_UNSET]  # ({paths}, ninja cache key)
# id(preprocessed text) -> (text object, per-function view). The text is kept so a
# freed string cannot reuse the id. Per function: (prefix, bound names, later decls).
_PREFIX_CACHE: dict[int, tuple] = {}


class _Fn:
    __slots__ = ("name", "start", "brace", "end", "inline")

    def __init__(self, name: str, start: int, brace: int, end: int, inline: bool):
        self.name = name
        self.start = start
        self.brace = brace
        self.end = end
        self.inline = inline


def _skip_literal(text: str, i: int) -> int:
    """Index just after a string, character, or comment that starts at I."""
    if text.startswith("//", i):
        nxt = text.find("\n", i)
        return len(text) if nxt < 0 else nxt
    if text.startswith("/*", i):
        nxt = text.find("*/", i + 2)
        return len(text) if nxt < 0 else nxt + 2
    quote = text[i]
    i += 1
    while i < len(text):
        if text[i] == "\\":
            i += 2
            continue
        if text[i] == quote:
            return i + 1
        i += 1
    return i


def _match_brace(text: str, open_at: int) -> int | None:
    """Index just after the `}` that closes the `{` at OPEN_AT, skipping literals."""
    depth = 0
    i = open_at
    while i < len(text):
        c = text[i]
        if c in "\"'" or text.startswith(("//", "/*"), i):
            i = _skip_literal(text, i)
            continue
        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                return i + 1
        i += 1
    return None


def _function_spans(text: str) -> list[_Fn]:
    """Top-level function definitions. A parameter list with nested parentheses is left
    in place: missing one keeps its body in the key, which can only miss the cache."""
    spans = []
    for m in _FUNC_HEAD.finditer(text):
        if spans and m.start() < spans[-1].end:
            continue
        end = _match_brace(text, m.end() - 1)
        if end is None:
            continue
        spans.append(_Fn(m.group("name"), m.start(), m.end() - 1, end, "inline" in m.group("head")))
    return spans


def _directive_lines(body: str) -> str:
    """Preprocessor lines in BODY, including `\\` continuations. A `#define` inside an
    earlier function is visible to everything after it."""
    lines = body.splitlines(keepends=True)
    kept: list[str] = []
    i = 0
    while i < len(lines):
        if re.match(r"[ \t]*#", lines[i]):
            kept.append(lines[i])
            while lines[i].rstrip("\r\n").endswith("\\") and i + 1 < len(lines):
                i += 1
                kept.append(lines[i])
        i += 1
    return "".join(kept)


def strip_function_bodies(text: str, *, keep_inline: bool = False, keep_directives: bool = False) -> str:
    """TEXT with function bodies removed. Signatures stay, so a neighbour's statements
    cannot change the key. `inline` bodies stay when KEEP_INLINE: GCC 2.95 -O2 will
    inline them into a later caller. KEEP_DIRECTIVES retains `#` lines from the bodies."""
    parts: list[str] = []
    pos = 0
    for fn in _function_spans(text):
        if keep_inline and fn.inline:
            continue
        parts.append(text[pos:fn.brace + 1])
        if keep_directives:
            parts.append(_directive_lines(text[fn.brace + 1:fn.end - 1]))
        parts.append(text[fn.end - 1:fn.end])
        pos = fn.end
    parts.append(text[pos:])
    return "".join(parts)


def _mask_disabled(text: str) -> str:
    """Drop lines in a constant-false preprocessor branch (`#if 0` / a taken `#if 1`'s else).

    The condition is only the literals 0 and 1, matching the branches score_fn.py ignores
    when it splices a body. Any other condition is kept: the preprocessed text has already
    resolved it, and a raw branch that is not obviously dead stays in the key."""
    kept: list[str] = []
    branches: list[tuple[bool, bool]] = []
    for line in text.splitlines(keepends=True):
        directive = re.match(r"^[ \t]*#\s*(if|ifdef|ifndef|else|elif|endif)\b(.*)", line)
        if directive:
            op, value = directive.groups()
            if op == "if":
                branches.append((value.strip() == "0", value.strip() == "1"))
            elif op in ("ifdef", "ifndef"):
                branches.append((False, False))
            elif op in ("else", "elif") and branches:
                _, taken = branches[-1]
                condition = value.strip()
                disabled = taken or (op == "elif" and condition == "0")
                branches[-1] = (disabled, taken or op == "else" or condition == "1")
            elif op == "endif" and branches:
                branches.pop()
        if any(disabled for disabled, _ in branches):
            continue
        kept.append(line)
    return "".join(kept)


def _mentioned(text: str) -> set[str]:
    return {m.group(0) for m in _IDENT.finditer(text) if m.group(0) not in _KEYWORDS}


def _bound_names(text: str) -> set[str]:
    """File-scope names TEXT declares: functions, typedefs, objects, tags and enumerators."""
    names = {fn.name for fn in _function_spans(text)}
    for m in re.finditer(r"\b(?:struct|union|enum)\s+(\w+)", text):
        if m.group(1) not in _KEYWORDS:
            names.add(m.group(1))
    for m in re.finditer(r"\benum\b[^{;]*\{([^}]*)\}", text, re.S):
        names.update(ident for ident in re.findall(r"\b([A-Za-z_]\w*)\b", m.group(1))
                     if ident not in _KEYWORDS)
    depth = 0
    pending: str | None = None
    i = 0
    while i < len(text):
        c = text[i]
        if c in "\"'" or text.startswith(("//", "/*"), i):
            i = _skip_literal(text, i)
            pending = None
            continue
        if c in "{(":
            if depth == 0 and c == "(" and pending and pending not in _KEYWORDS:
                names.add(pending)
            depth += 1
            pending = None
            i += 1
            continue
        if c in "})":
            depth = max(0, depth - 1)
            pending = None
            i += 1
            continue
        if depth == 0 and (c.isalnum() or c == "_"):
            j = i + 1
            while j < len(text) and (text[j].isalnum() or text[j] == "_"):
                j += 1
            pending = text[i:j]
            i = j
            continue
        if depth == 0 and c in ";,=[":
            if pending and pending not in _KEYWORDS:
                names.add(pending)
            pending = None
        elif depth == 0 and c not in " \t\n\r*&":
            pending = None
        i += 1
    return names


def _split_top(text: str) -> list[tuple[int, str]]:
    """Top-level declarations and definitions, with the index each one starts at.

    A `{` after `)` is a function body and ends the chunk at its `}`. Any other `{`
    (struct, enum, initializer) stays inside the declaration through the `;`."""
    chunks: list[tuple[int, str]] = []
    i, n = 0, len(text)
    while i < n:
        while i < n and text[i] in " \t\r\n":
            i += 1
        if i >= n:
            break
        start = i
        if text[i] == "#":
            while i < n and text[i] != "\n":
                if text[i] == "\\" and i + 1 < n and text[i + 1] == "\n":
                    i += 2
                    continue
                i += 1
            i = min(n, i + 1)
            chunks.append((start, text[start:i]))
            continue
        depth = 0
        while i < n:
            c = text[i]
            if c in "\"'" or text.startswith(("//", "/*"), i):
                i = _skip_literal(text, i)
                continue
            if c == "{":
                if depth == 0 and text[start:i].rstrip().endswith(")"):
                    end = _match_brace(text, i)
                    if end is None:
                        chunks.append((start, text[start:]))
                        return chunks
                    chunks.append((start, text[start:end]))
                    i = end
                    break
                depth += 1
            elif c == "}":
                depth = max(0, depth - 1)
            elif c == ";" and depth == 0:
                i += 1
                chunks.append((start, text[start:i]))
                break
            i += 1
        else:
            chunks.append((start, text[start:]))
            break
    return chunks


def _as_prototype(chunk: str) -> str:
    """The declaration form of a function definition, without its body."""
    fn = _function_spans(chunk.lstrip())
    if not fn:
        return chunk if chunk.endswith("\n") else chunk + "\n"
    sig = chunk.lstrip()[:fn[0].brace].rstrip()
    # Keep a leading newline-free declaration. The signature includes the parameter list.
    return sig + ";\n"


def _chunk_entry(chunk: str) -> tuple[str, frozenset[str], frozenset[str]] | None:
    """(text to hash, file-scope names it binds, names the hashed text mentions).

    A non-inline function contributes its prototype only. Preprocessor lines are not
    declarations of a later region: a macro after the function is not in scope."""
    if chunk.lstrip().startswith("#"):
        return None
    fn = _function_spans(chunk.lstrip())
    if fn and not chunk.lstrip().startswith(("struct", "union", "enum", "typedef")):
        emit = chunk if fn[0].inline else _as_prototype(chunk)
        # Only the function name is file-scope. Names inside the body are not visible
        # to a neighbour, and treating them as bound would hide a later declaration.
        binds = frozenset({fn[0].name})
    else:
        emit = chunk if chunk.endswith("\n") else chunk + "\n"
        binds = frozenset(_bound_names(chunk))
    return emit, binds, frozenset(_mentioned(emit))


def _unit_views(text: str) -> dict[str, tuple[str, frozenset[str], tuple]]:
    """Per function: (prefix, names bound there, later declaration entries).

    One pass over the file. `()` is the view used when NAME is not defined and the
    candidate is appended after every declaration."""
    masked = _mask_disabled(text)
    spans = _function_spans(masked)
    parts: list[str] = []
    pos = 0
    start_at: dict[str, int] = {}
    built = 0
    for fn in spans:
        gap = masked[pos:fn.start]
        parts.append(gap)
        built += len(gap)
        start_at.setdefault(fn.name, built)
        if fn.inline:
            piece = masked[fn.start:fn.end]
        else:
            piece = (masked[fn.start:fn.brace + 1]
                     + _directive_lines(masked[fn.brace + 1:fn.end - 1])
                     + masked[fn.end - 1:fn.end])
        parts.append(piece)
        built += len(piece)
        pos = fn.end
    parts.append(masked[pos:])
    stripped = "".join(parts)
    entries_at: list[tuple[int, tuple]] = []
    for at, chunk in _split_top(masked):
        entry = _chunk_entry(chunk)
        if entry is not None:
            entries_at.append((at, entry))
    views: dict[str, tuple[str, frozenset[str], tuple]] = {}
    running: set[str] = set()
    ei = 0
    for fn in spans:
        if fn.name in views:
            continue
        while ei < len(entries_at) and entries_at[ei][0] < fn.start:
            running |= entries_at[ei][1][1]
            ei += 1
        later = tuple(entry for at, entry in entries_at[ei:] if at >= fn.end)
        views[fn.name] = (stripped[:start_at[fn.name]], frozenset(running), later)
    # Appended candidate: every declaration is in the prefix, nothing is "later".
    while ei < len(entries_at):
        running |= entries_at[ei][1][1]
        ei += 1
    views[""] = (stripped, frozenset(running), ())
    return views


def _prefix_view(text: str, name: str):
    """(prefix, names it binds, later declarations) for NAME in TEXT."""
    cached = _PREFIX_CACHE.get(id(text))
    if cached is None or cached[0] is not text:
        cached = (text, _unit_views(text))
        _PREFIX_CACHE[id(text)] = cached
    views = cached[1]
    if name in views:
        return views[name]
    return views[""]


def visible_context(text: str, name: str, body: str) -> str:
    """Declarations and macro state BODY can see when it is compiled as NAME.

    The preprocessed text before NAME, with other function bodies removed, plus later
    declarations BODY names. An `inline` function BODY calls is kept whole, wherever
    it stands: its body is part of the caller's codegen. A declaration NAME cannot see
    (after it and unreferenced, or under `#if 0`) is left out. When nothing here names
    the dependency, the whole text is the context — a missed declaration is a stale score."""
    prefix, bound, entries = _prefix_view(text, name)
    need = _mentioned(body) - _KEYWORDS - bound
    if not need or not entries:
        return prefix
    selected = [False] * len(entries)
    changed = True
    while changed:
        changed = False
        for index, (_, binds, mentioned) in enumerate(entries):
            if selected[index] or not (binds & need):
                continue
            selected[index] = True
            need |= mentioned - _KEYWORDS - bound
            changed = True
    return prefix + "".join(emit for index, (emit, _, _) in enumerate(entries) if selected[index])


def context_digest(path: Path) -> str:
    """sha256 of PATH with function bodies removed, for the m2c cache key."""
    st = path.stat()
    key = (path, st.st_mtime_ns, st.st_size)
    if key not in _CONTEXT_DIGESTS:
        _CONTEXT_DIGESTS[key] = hashlib.sha256(
            strip_function_bodies(path.read_text()).encode()).hexdigest()
    return _CONTEXT_DIGESTS[key]


def inlines_across_unit(source: str) -> bool:
    """True when score_fn.py compiles SOURCE with MWCC.

    MWCC's `-inline auto` may inline a callee defined anywhere in the translation unit,
    so the score key keeps the whole unit. With no `mwcc` edge, score_fn.py uses ProDG
    or SN (GCC 2.95 -O2), which inline only an `inline` body already in scope."""
    ninja = ROOT / "build.ninja"
    try:
        st = ninja.stat()
        key = (ninja, st.st_mtime_ns, st.st_size)
    except OSError:
        key = None
    if _MWCC_SOURCES[1] != key:
        found: set[str] = set()
        try:
            lines = ninja.read_text(errors="replace").splitlines()
        except OSError:
            lines = []
        for line in lines:
            if line.startswith("build ") and ": mwcc " in line:
                found.update(part for part in line.split() if part.endswith(".c"))
        _MWCC_SOURCES[0] = found
        _MWCC_SOURCES[1] = key
    return source in _MWCC_SOURCES[0]


def score_preprocessed(source: str) -> str | None:
    """SOURCE preprocessed with macro definitions kept (`cpp -dD`), cached per sweep.

    Host cpp, same include and `-D__attribute__(x)=` as `unit_context`. The `-dD` lines
    are the macros a candidate body is expanded with; `-P` alone drops them, so a macro
    used only by the candidate would not change the key. None if cpp fails."""
    path = ROOT / source
    try:
        st = path.stat()
    except OSError:
        return None
    key = (source, st.st_mtime_ns, st.st_size)
    with _CONTEXT_LOCK:
        if key not in _PREPROCESSED:
            try:
                r = subprocess.run(CPP + ["-dD", source], cwd=ROOT, capture_output=True, text=True)
            except OSError:
                r = None
            _PREPROCESSED[key] = r.stdout if r is not None and r.returncode == 0 else None
        return _PREPROCESSED[key]


def _whole_unit_parts(name: str, source: str, body: str, obj: Path, asm: Path) -> tuple | None:
    """The default key material: every byte of the unit can change a neighbour's verdict,
    because score_fn compiles the whole translation unit."""
    ctx = unit_context(source)
    if ctx is None:
        return None
    return (name, file_digest(ROOT / source), file_digest(ctx), file_digest(obj), file_digest(asm), body)


def score_key(name: str, source: str, body: str) -> str | None:
    """Digest of a score's inputs, or None when the asm or the retail object is missing.

    The default is the whole unit. `--narrow-cache` uses the declarations and macros the
    body can see, and falls back to the whole unit for an MWCC translation (`-inline auto`
    can inline a callee defined anywhere) or when preprocessing fails."""
    if not _TOOLS_DIGEST:
        h = hashlib.sha256()
        for tool in SCORE_TOOLS:
            h.update((Path(__file__).resolve().parent / tool).read_bytes())
        for flags in SCORE_CONFIG:  # per-unit compiler and flags
            h.update((Path(__file__).resolve().parent.parent / flags).read_bytes())
        _TOOLS_DIGEST.append(h.hexdigest())
    asm = pack_asm.ensure_asm(name, OUT, make=False)  # keyed on the current target asm
    obj = target_object(source)
    if not asm.is_file() or not obj.is_file():
        return None
    parts = None
    if NARROW_CACHE and not inlines_across_unit(source):
        pre = score_preprocessed(source)
        if pre is not None:
            parts = (name, visible_context(pre, name, body), file_digest(obj), file_digest(asm), body)
    if parts is None:
        parts = _whole_unit_parts(name, source, body, obj, asm)
        if parts is None:
            return None
    h = hashlib.sha256(_TOOLS_DIGEST[0].encode())
    for part in parts:
        h.update(len(part).to_bytes(8, "little") + part.encode())
    return h.hexdigest()


def score(name: str, source: str, body: str, apply: bool = False) -> dict:
    """score_fn.py's verdict for BODY. Repeat checks reuse the first result: in-run
    (repairs and variants often converge on the same text) and across runs and checkouts
    through CACHE_ROOT/scores (a rerun after a sweep.py change rescores only changed drafts)."""
    if apply:
        return _score(name, source, body, True)
    key = (name, source, body)
    if key not in _SCORES:
        digest = score_key(name, source, body) if USE_CACHE else None
        path = CACHE_ROOT / "scores" / digest[:2] / f"{digest}.json" if digest else None
        try:
            _SCORES[key] = json.loads(path.read_text()) if path else None
        except (OSError, ValueError):
            _SCORES[key] = None
        if _SCORES[key] and _SCORES[key].get("reduced") and not REDUCE:
            _SCORES[key] = None
        if _SCORES[key] is None:
            if USE_CACHE:
                CACHE_STATS["score_miss"] += 1
            _SCORES[key] = _score(name, source, body)
            if path and _SCORES[key].get("verdict") in CACHED_VERDICTS:
                write_atomic(path, json.dumps(_SCORES[key]))
        elif USE_CACHE:
            CACHE_STATS["score_hit"] += 1
            note_cache_hit(name, _SCORES[key])
    return strip_tmp({k: v for k, v in _SCORES[key].items() if k != "reduced"})


def full_unit_agrees(name: str, source: str, body: str, res: dict) -> bool:
    """Whether the full unit gives BODY the score RES. Nothing to do unless a reduced compile
    produced it; a confirmed score is cached as a full one."""
    global REDUCE
    if not (_SCORES.get((name, source, body)) or {}).get("reduced"):
        return True
    del _SCORES[(name, source, body)]
    REDUCE = False
    try:
        full = score(name, source, body)
    finally:
        REDUCE = True
    return all(full.get(k) == res.get(k) for k in ("verdict", "exact", "target"))


def note_cache_hit(name: str, res: dict) -> None:
    """Log a cached verdict to an open bench run as a `cache` event: the sweep reused an
    earlier compile, so it is a finding without a compiler call."""
    try:
        import sprint_bench
        sprint_bench.append("cache", name=name, verdict=res.get("verdict"), exact=res.get("exact") or 0,
                            target=res.get("target") or 0,
                            source=os.environ.get("LSW1_BENCH_SOURCE") or "sweep")
    except (OSError, ValueError, ImportError):
        pass  # verdicts cached before strip_tmp keep the name


def write_atomic(path: Path, text: str, *, required: bool = False) -> None:
    try:
        path.parent.mkdir(parents=True, exist_ok=True)
        tmp = path.with_name(f"{path.name}.{os.getpid()}.{threading.get_ident()}")
        tmp.write_text(text)
        tmp.replace(path)
    except OSError:
        if required:
            raise


SCORE_TIMEOUT = 120
REDUCE = True  # let a plain mismatch come from a reduced compile (tools/fast_unit.py)


def _score(name: str, source: str, body: str, apply: bool = False) -> dict:
    """score_fn.py's verdict, from its scorer running in this process: a new interpreter and a
    fresh symbols.txt parse per draft cost more than the verifier."""
    import order_search
    import prodg_cc
    import score_fn
    with tempfile.NamedTemporaryFile("w", suffix=".c", delete=False) as f:
        f.write(body)
        path = f.name
    prodg_cc.STAGE_TIMEOUT = score_fn.STAGE_TIMEOUT = SCORE_TIMEOUT
    args = [name, str(ROOT / source), "--body", path, "--no-queue", "--apply" if apply else "--json"]
    lineage = {env: os.environ[env] for env in score_fn.BENCH_CONTEXT_ENV.values() if os.environ.get(env)}
    try:
        r = order_search.score_in_worker(args, os.environ.get("LSW1_BENCH_SOURCE") or "sweep", lineage,
                                         reduce="" if REDUCE and not apply else None)
    except subprocess.TimeoutExpired:
        return {"verdict": "TIMEOUT"}
    except Exception:  # what a crashed scorer process used to report
        return strip_tmp({"verdict": "ERROR", "error": traceback.format_exc()[-400:]})
    finally:
        Path(path).unlink(missing_ok=True)
    if apply:
        return {"verdict": "MATCH" if r.returncode == 0 else "NOT-APPLIED", "log": r.stdout[-300:]}
    if r.returncode == 2 and not r.stdout.strip().startswith("{"):
        return strip_tmp({"verdict": "COMPILE-ERROR", "error": r.stderr})
    try:
        rep = json.loads(r.stdout)
    except ValueError:
        return strip_tmp({"verdict": "ERROR", "error": (r.stdout + r.stderr)[-400:]})
    return {"verdict": rep.get("verdict"), "exact": rep.get("exact_insns"), "target": rep.get("target_insns"),
            **({"reduced": True} if rep.get("reduced_unit") else {})}


TMP_DIR = re.compile(r"(?:\b[A-Za-z]:)?[^\s:'\"`]*?score_fn_[A-Za-z0-9_]+[/\\]")


def strip_tmp(res: dict) -> dict:
    """RES with score_fn.py's random temporary directory dropped from its error text, so a
    COMPILE-ERROR row reads the same in every run (`Z:/tmp/score_fn_x1y2/u.c:5: ...` -> `u.c:5: ...`)."""
    if isinstance(res.get("error"), str):
        res["error"] = TMP_DIR.sub("", res["error"])
    return res


RANK = {"MATCH": 3, "MISMATCH": 2}


def better(a: dict, b: dict) -> bool:
    """Whether score A beats score B (MATCH, then more exact instructions)."""
    return (RANK.get(a["verdict"], 0), a.get("exact") or 0) > (RANK.get(b["verdict"], 0), b.get("exact") or 0)


def improves(new: dict, old: dict) -> bool:
    """Whether a repaired draft's score replaces OLD. Repairs accumulate, so a draft that
    still fails to compile is kept in its further-repaired form (its error is the live one);
    repair_draft retries the forms such a blind acceptance replaced."""
    return better(new, old) or new["verdict"] == old["verdict"] == "COMPILE-ERROR"


SCORE_FIELDS = ("verdict", "exact", "target", "error")


def repair_steps(name: str, asm_text: str, unit_text: str) -> list[tuple[str, object]]:
    """The repairs repair_draft applies after stack_arrays, in order, as
    (row flag, rewrite(body, res) -> body)."""
    steps = [(f.__name__, lambda b, r, f=f: f(b, asm_text)) for f in sweep_repairs.stage("frame")]
    steps += [(f.__name__, lambda b, r, f=f: f(b)) for f in sweep_repairs.stage("scored")]
    steps += [("padded", lambda b, r: pad_signature(b, name)),
              ("prototypes", lambda b, r: fix_prototypes(b, name, asm_text, unit_text)),
              ("own_prototype", lambda b, r: adopt_own_prototype(b, name, unit_text)
               if r["verdict"] == "COMPILE-ERROR" else b)]
    return steps


def run_steps(name: str, source: str, steps, start: int, res: dict | None, body: str,
              unit_text: str, asm_text: str, checkpoints: list | None) -> tuple[dict, str]:
    """Apply STEPS[START:] to BODY (scored RES), then the Mac demo's
    prototypes. With CHECKPOINTS, a failing draft keeps a failing repair (`improves`) and
    each form it replaced is recorded as (next step, res, body); without, a repair is kept
    only when it scores better."""
    keep = improves if checkpoints is not None else better
    pre = body
    for i in range(start, len(steps)):
        flag, rewrite = steps[i]
        if flag == "prototypes":
            pre = body
        alt = rewrite(body, res)
        if alt == body:
            continue
        alt_res, alt = score_draft(name, source, alt)
        if keep(alt_res, res):
            if checkpoints is not None and not better(alt_res, res):
                checkpoints.append((i + 1, res, body))
            flags = {k: v for k, v in res.items() if k not in SCORE_FIELDS}
            res, body = {**alt_res, **flags, flag: True}, alt
    for mac_body in (fix_prototypes(pre, name, asm_text, unit_text, True),
                     mac_protos.pad_params(body, name)):  # the Mac demo's types: strictly better only
        if mac_body not in (pre, body):
            mac_res, mac_body = score_draft(name, source, mac_body)
            if better(mac_res, res):
                flags = {k: v for k, v in res.items() if k not in SCORE_FIELDS}
                res, body = {**mac_res, **flags, "mac": True}, mac_body
    return res, body


def repair_draft(name: str, source: str, body: str, asm_text: str, unit_text: str) -> tuple[dict, str]:
    """(score, body) of m2c draft BODY after the sweep's repairs (repair_steps). Repairs
    accumulate on a draft that fails to compile; each form such a failing repair replaced
    (and the draft before stack_arrays) is then repaired again keeping only improvements,
    and the best result wins: a repair accepted blind can never hide a draft that a later
    repair alone would have made compile, nor one it would have compiled better."""
    steps = repair_steps(name, asm_text, unit_text)
    stacked = stack_arrays(body)
    checkpoints: list = [(0, None, body)] if stacked != body else []
    res, out = score_draft(name, source, stacked)
    res, out = run_steps(name, source, steps, 0, res, out, unit_text, asm_text, checkpoints)
    for start, cp_res, cp_body in checkpoints:
        if cp_res is None:
            cp_res, cp_body = score_draft(name, source, cp_body)
        alt_res, alt = run_steps(name, source, steps, start, cp_res, cp_body, unit_text, asm_text, None)
        if better(alt_res, res):
            res, out = alt_res, alt
    return res, out


STACK_STRUCTS = False  # set by --stack-structs


def draft_candidates(
    name: str, ctx: Path | None, prepared: tuple[Path, str],
) -> Iterator[tuple[Path | None, tuple[str, str], bool]]:
    """Yield distinct drafts in score order. A MATCH can end drafting immediately."""
    seen = set()
    for context in [None, ctx] if ctx is not None else [None]:
        for sized in (False, True):
            got = draft(name, context, sized=sized, prepared=prepared)
            if got not in seen:
                seen.add(got)
                yield context, got, False
    if STACK_STRUCTS:
        got = draft(name, ctx, stack_structs=True, prepared=prepared)
        if got[0] == "ok" and got not in seen:
            yield ctx, got, True


def best_draft(t: dict) -> tuple[dict, str | None]:
    """(score, text) of T's best draft."""
    name, source = t["name"], t["source"]
    prepared = prepare_draft(name)
    if prepared is None:
        return {"verdict": "NO-ASM"}, ""
    _, asm = prepared
    best = None
    ctx = unit_context(source)
    unit_text = (ctx or ROOT / source).read_text(errors="replace")
    for context, (status, body), from_stack in draft_candidates(name, ctx, prepared):
        if status != "ok":
            res = {"verdict": status.upper()}
        else:
            res, body = repair_draft(name, source, body, asm, unit_text)
            res["context"] = context is not None
            res, body = try_variants(name, source, res, body)
            res, body = final_repairs(name, source, res, body, asm, unit_text)
        if best is None or better(res, best[0]):
            if from_stack:
                res["stack_structs"] = True  # kept only when this draft scores strictly better
            best = (res, body)
        elif from_stack:
            # Scored and not kept: the existing draft remains. Record the alt for the
            # before/after count; it does not change the body.
            best[0]["stack_structs_alt"] = {"verdict": res["verdict"], "exact": res.get("exact")}
        if res["verdict"] == "MATCH":
            break
    return best


def save_draft(t: dict, res: dict, body: str | None) -> dict:
    """Write T's draft beside its assembly and return its row for results.json."""
    name = t["name"]
    row = {"name": name, "unit": t["unit"], "source": t["source"], "size": t["size"]}
    if res["verdict"] in ("MATCH", "MISMATCH"):
        (OUT / name / "sweep_draft.c").write_text(body)
    elif res["verdict"] == "COMPILE-ERROR" and body:
        (OUT / name / "sweep_error.c").write_text(body)  # the failing draft, for repair work
    err = res.pop("error", "").strip()
    if res["verdict"] in ("COMPILE-ERROR", "ERROR") and err:
        msgs = [ln for ln in err.splitlines() if re.search(r":\d+: ", ln)
                and not re.search(r"\(Each undeclared|for each function it appears in|previous declaration|"
                                  r"this is the first entry", ln)]
        res["error"] = (msgs[0] if msgs else err.splitlines()[-1])[:200]
    return {**row, **res}


def sweep_one(t: dict) -> dict:
    """The result row for T, its draft saved. Reduced compiles only rank drafts: when the full
    unit scores the winner differently, T is swept again without them."""
    global REDUCE
    res, body = best_draft(t)
    if body is not None and not full_unit_agrees(t["name"], t["source"], body, res):
        for key in [k for k in _SCORES if k[0] == t["name"]]:
            del _SCORES[key]
        REDUCE = False
        try:
            res, body = best_draft(t)
        finally:
            REDUCE = True
    return save_draft(t, res, body)


def final_repairs(name: str, source: str, res: dict, body: str,
                  asm: str, unit: str) -> tuple[dict, str]:
    """Independent alternatives to the completed pipeline; always retain its result.

    A locally better greedy repair can block a later improvement. Final repairs each
    start from the same completed draft and cannot lower its score, even indirectly.
    """
    base = body
    seen = {base}
    for rewrite in sweep_repairs.stage("final"):
        alternatives = rewrite(base, name, asm, unit)
        if isinstance(alternatives, str):
            alternatives = [alternatives]
        for alt in alternatives:
            if alt in seen:
                continue
            seen.add(alt)
            candidate, alt = score_draft(name, source, alt)
            candidate, alt = try_variants(name, source, candidate, alt)
            if better(candidate, res):
                candidate[rewrite.__name__] = True
                candidate["context"] = res.get("context")
                res, body = candidate, alt
    return res, body


def try_variants(name: str, source: str, res: dict, body: str) -> tuple[dict, str]:
    """Score each `variant`/`variants` repair of a draft at least 80% exact; keep the best."""
    if res["verdict"] != "MISMATCH" or (res.get("exact") or 0) < 0.8 * (res.get("target") or 1):
        return res, body
    seen = {body}
    alts = [(v.__name__, v(body)) for v in sweep_repairs.stage("variant")]
    alts += [(v.__name__, a) for v in sweep_repairs.stage("variants") for a in v(body)]
    for vname, alt in alts:
        if alt in seen:
            continue
        seen.add(alt)
        alt_res, alt = score_draft(name, source, alt)
        if better(alt_res, res):
            res, body = {**alt_res, "context": res.get("context"), "rewrite": vname}, alt
            if res["verdict"] == "MATCH":
                break
    return res, body


def score_draft(name: str, source: str, body: str) -> tuple[dict, str]:
    """Score BODY, dropping m2c declarations that conflict with SOURCE; (result, final body)."""
    for _ in range(4):
        res = score(name, source, body)
        if res["verdict"] != "COMPILE-ERROR":
            break
        syms = [next(g for g in m.groups() if g) for m in CONFLICT.finditer(res.get("error", ""))]
        for sym in syms:
            if (new := alias_decl(body, sym, name) or drop_decl(body, sym, name)):
                body = new
                break
        else:
            break
    else:
        res = score(name, source, body)
    return res, body


def kept_rows(previous: list[dict], unit: str, todo: list[dict]) -> list[dict]:
    """Rows of an earlier results.json that a sweep of the unit prefix UNIT does not replace."""
    names = {t["name"] for t in todo}
    return [r for r in previous if not r["unit"].startswith(unit) and r["name"] not in names
            and not r.get("applied")]


def include_defined_targets(unit: str, max_size: int) -> list[dict]:
    """Functions already defined in src/ under units starting with UNIT.

    `next_target.py --all` skips those, which is why a unit that gained C after the
    last sweep (gap 8) never appears in a plan-scoped run. Passing the names into
    `collect` keeps them, the same way a plan item keeps its drafted functions."""
    import next_target
    import verify_fn as vf
    defined = next_target.defined_in_src()
    splits = tuple(vf.text_split_ranges())
    names = {name for name, addr, size in next_target.read_symbols()
             if size and size <= max_size and name in defined
             and (found := vf.lookup_unit(addr, splits)) and found.startswith(unit)}
    if not names:
        return []
    rows, _ = next_target.collect(max_size, 0, [unit], names=names)
    return rows


def targets(args) -> list[dict]:
    cmd = [sys.executable, str(ROOT / "tools" / "next_target.py"), "--json", "--no-remote",
           "--limit", "100000", "--max-size", args.max_size]
    if getattr(args, "all", False) or getattr(args, "include_defined", False):
        cmd.append("--all")
    if args.unit:
        cmd += ["--unit", args.unit]
    rows = json.loads(subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, check=True).stdout)
    if getattr(args, "include_defined", False) and args.unit:
        have = {r["name"] for r in rows}
        rows.extend(r for r in include_defined_targets(args.unit, int(args.max_size, 0))
                    if r["name"] not in have)
    return rows


def sweep_counted(t: dict) -> tuple[dict, dict[str, int]]:
    """sweep_one's row and the cache hits and misses it counted, which a worker process
    must hand back because its CACHE_STATS is its own."""
    before = dict(CACHE_STATS)
    row = sweep_one(t)
    return row, {k: CACHE_STATS[k] - before[k] for k in CACHE_STATS}


def sweep_pool(jobs: int):
    """Worker processes for `sweep_one`, forked after option parsing so they inherit it.

    The repairs are pure-Python text passes, so threads serialised on the GIL: an all-hit
    `--all` rerun took 235 s at -j 16 on 2026-12-03. One job stays in this process."""
    if jobs <= 1:
        return ThreadPoolExecutor(1)
    return ProcessPoolExecutor(jobs, mp_context=multiprocessing.get_context("fork"))


def write_meta(args, counts: dict[str, int]) -> None:
    """Record what this sweep covered in work/sweep/meta.json for kickoff.py.

    A full sweep (no `--unit` or `--retry`) replaces the file: the swept HEAD, its scope
    (`all` for `--all`, else `plan`: a plan-only sweep says nothing about other targets)
    and the verdict counts. An `--all --unit U` sweep adds `units[U]` = HEAD to the last
    full sweep's record, so kickoff stops counting the commits it rescored."""
    head = subprocess.run(["git", "rev-parse", "HEAD"], cwd=ROOT, capture_output=True, text=True).stdout.strip()
    path = OUT / "meta.json"
    if args.retry or getattr(args, "include_defined", False):
        return
    if not args.unit:
        path.write_text(json.dumps({"head": head, "time": int(time.time()), "max_size": args.max_size,
                                    "scope": "all" if args.all else "plan", "verdicts": counts},
                                   indent=1) + "\n")
        return
    if not args.all:
        return
    try:
        meta = json.loads(path.read_text())
    except (OSError, ValueError):
        return  # no full sweep to refresh
    meta.setdefault("units", {})[args.unit] = head
    path.write_text(json.dumps(meta, indent=1) + "\n")


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--unit", help="unit prefix, as for next_target.py")
    ap.add_argument("--all", action="store_true",
                    help="sweep every ready target (next_target.py --all), not only the plan item")
    ap.add_argument("--include-defined", action="store_true",
                    help="with --unit, also sweep functions that already have a C definition")
    ap.add_argument("--stack-structs", action="store_true",
                    help="also score an m2c --stack-structs draft (kept 0/307 on 2026-11-30; off by default)")
    ap.add_argument("--max-size", default="0x100000", help="largest function to sweep")
    ap.add_argument("-j", type=int, default=shared_jobs.default_jobs(),
                    help="parallel jobs (default: LSW1_JOBS or cores / active worktrees)")
    ap.add_argument("--apply", action="store_true", help="write strict MATCHes into their unit sources")
    ap.add_argument("--top", type=int, default=30, help="near-misses to print")
    ap.add_argument("--no-cache", action="store_true",
                    help="rerun m2c and rescore every body instead of reusing ~/.cache/lsw1/sweep")
    ap.add_argument("--narrow-cache", action="store_true",
                    help="key scores on the declarations the body can see, not the whole unit. "
                         "A neighbour body that fails to compile changes every verdict and this "
                         "key does not see it, so the default stays the whole unit")
    ap.add_argument("--retry", metavar="VERDICT", action="append",
                    help="resweep only the targets the last results.json gave VERDICT, or the named "
                         "target (repeatable, e.g. COMPILE-ERROR), and merge the new rows into it")
    args = ap.parse_args(argv)
    global USE_CACHE, NARROW_CACHE, STACK_STRUCTS
    USE_CACHE = not args.no_cache
    NARROW_CACHE = args.narrow_cache
    STACK_STRUCTS = args.stack_structs
    if not (draft_fn.m2c_dir() / "m2c.py").is_file():
        print("error: m2c not fetched; run bash tools/fetch_m2c.sh", file=sys.stderr)
        return 2
    if not any((ROOT / "build/GL5E4F/asm").rglob("*.s")):
        print("error: no generated target assembly; run bash build.sh to completion before sweeping",
              file=sys.stderr)
        return 2
    todo = targets(args)
    previous = []
    if args.retry:
        previous = json.loads((OUT / "results.json").read_text())
        names = {r["name"] for r in previous if r["verdict"] in args.retry or r["name"] in args.retry}
        names |= set(args.retry)  # a named target the last sweep did not cover
        todo = [t for t in todo if t["name"] in names]
        previous = [r for r in previous if r["name"] not in {t["name"] for t in todo}
                    and not r.get("applied")]
    elif args.unit and (OUT / "results.json").is_file():
        # a unit-scoped sweep refreshes that unit's rows and keeps the rest of the ranking
        previous = kept_rows(json.loads((OUT / "results.json").read_text()), args.unit, todo)
    OUT.mkdir(parents=True, exist_ok=True)
    rows = []
    if USE_CACHE:
        m2c_version()  # resolved once here; the forked workers inherit it
    import order_search
    order_search.search_symbols()  # parsed once here; the forked workers inherit it
    with sweep_pool(args.j) as pool:
        futures = {pool.submit(sweep_counted, t): t for t in todo if t.get("source")}
        for i, fut in enumerate(as_completed(futures), 1):
            try:
                row, stats = fut.result()
                rows.append(row)
                for k, v in stats.items():
                    CACHE_STATS[k] += v
            except Exception as exc:  # one bad target must not lose the sweep
                t = futures[fut]
                rows.append({"name": t["name"], "unit": t["unit"], "source": t["source"],
                             "size": t["size"], "verdict": "ERROR", "error": str(exc)[:200]})
            if i % 100 == 0:
                print(f"  {i}/{len(todo)}", file=sys.__stderr__)  # a scorer may hold sys.stderr
    applied = []
    if args.apply:
        for row in sorted((r for r in rows if r["verdict"] == "MATCH"), key=lambda r: (r["source"], r["name"])):
            body = (OUT / row["name"] / "sweep_draft.c").read_text()
            ok = score(row["name"], row["source"], body, apply=True)["verdict"] == "MATCH"
            if not ok:  # an earlier match in the same unit can now conflict with its externs
                res, body = score_draft(row["name"], row["source"], body)
                ok = res["verdict"] == "MATCH" and score(
                    row["name"], row["source"], body, apply=True)["verdict"] == "MATCH"
                if ok:
                    (OUT / row["name"] / "sweep_draft.c").write_text(body)
            if ok:
                applied.append(row["name"])
                row["applied"] = True
    if previous:
        print(f"swept {len(rows)} targets; {len(previous)} rows kept from the last results.json")
    rows += previous
    for r in rows:
        r["closeness"] = (r["exact"] / r["target"]) if r.get("target") else 0.0
    rows.sort(key=lambda r: (r["verdict"] != "MATCH", -(r["size"] * r["closeness"])))
    (OUT / "results.json").write_text(json.dumps(rows, indent=1) + "\n")
    counts: dict[str, int] = {}
    for r in rows:
        counts[r["verdict"]] = counts.get(r["verdict"], 0) + 1
    match_bytes = sum(r["size"] for r in rows if r["verdict"] == "MATCH")
    print(f"swept {len(rows)} targets: " + ", ".join(f"{k} {v}" for k, v in sorted(counts.items())))
    print(f"strict MATCH: {counts.get('MATCH', 0)} functions, {match_bytes:,} bytes"
          + (f"; applied {len(applied)}" if args.apply else " (rerun with --apply to write them)"))
    near = [r for r in rows if r["verdict"] == "MISMATCH" and r["closeness"] >= 0.9]
    print(f"near misses (>=90% exact): {len(near)} functions, {sum(r['size'] for r in near):,} bytes")
    for r in sorted(near, key=lambda r: -r["size"] * r["closeness"])[:args.top]:
        print(f"  {r['name']:<28} {r['unit']:<28} 0x{r['size']:<5x} {r['exact']}/{r['target']}")
    print(f"results: {(OUT / 'results.json').relative_to(ROOT)}")
    if USE_CACHE:
        def _rate(hit: int, miss: int) -> str:
            total = hit + miss
            if not total:
                return "0/0"
            return f"{hit}/{total} ({100 * hit / total:.0f}% hit), {miss} miss"
        print(f"cache: score {_rate(CACHE_STATS['score_hit'], CACHE_STATS['score_miss'])}; "
              f"m2c {_rate(CACHE_STATS['m2c_hit'], CACHE_STATS['m2c_miss'])}")
    write_meta(args, counts)
    if counts.get("NO-ASM"):
        print("error: incomplete sweep (NO-ASM); run bash build.sh, then rerun the affected units",
              file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main())
