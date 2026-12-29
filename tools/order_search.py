#!/usr/bin/env python3
"""Exhaustive statement-order search for one function, scored by score_fn.py.

GCC's scheduler does not follow source order, so independent stores and loads
often need a specific source order (and sometimes a shared constant local) to
reproduce retail. Mark the statements whose order is free in a copy of the
candidate C file, then let this tool try every ordering:

    void fn(struct s* p)
    {
        /* order: decl */
        /* order: begin */
        p->a = 0;
        p->b = -1;
        p->c = -1;
        /* order: end */
    }

    python3 tools/order_search.py fn_800127D8 scratch.c --const-locals

With `--body try.c`, the markers sit in a single draft definition that is spliced
into the unit source (as `score_fn.py --body` does), so no scratch copy of the
whole unit is needed:

    python3 tools/order_search.py fn_X src/auto/u.c --body try.c -j 4

With `--auto`, no markers are needed: runs of two or more plain assignments
(each on its own line, at any brace depth) become blocks. Calls and direct scalar
dependencies or repeated memory expressions end a run. This catches obvious
dependencies, not memory aliasing; review the result against assembly before
accepting it. A product over
`--limit` keeps the run nearest the seed's first score difference; `--climb`
searches them all. The output is then NAME's definition (with `--body`, the body
file's own externs too), ready for `score_fn.py NAME SOURCE --body best.c --apply`:

    python3 tools/order_search.py fn_X src/auto/u.c --body draft.c --auto -j 4

Each block between `/* order: begin */` and `/* order: end */` is split into
top-level statements (a braced statement counts as one). Several blocks are
permuted independently and searched as a product. With `--const-locals`, an
integer constant that is the whole right-hand side of two or more assignments in
a block may also be replaced by one shared `s32` local; its declaration goes at
the `/* order: decl */` marker, or in a brace around the block when there is no
marker. Every variant is compiled and scored with `score_fn.py` (strict
verifier, same score order as hillclimb.py). The search stops at the first
strict MATCH. It refuses searches larger than `--limit` (default 7! = 5040,
about 13 minutes serially at 0.15 s per compile, or 2 minutes with -j 8).

Larger blocks (a 12-store descriptor fill is 479M orders) use `--climb`: start
from the source order, score every single-statement move (n*(n-1) per block),
take the best strict improvement and repeat; at a plateau, kick from the best
order with a few random moves and climb again. It stops at a strict MATCH or
after `--budget` scored variants (default 2000), and never rescores an order:

    python3 tools/order_search.py fn_800262BC scratch.c --climb --budget 1500

The source order is scored first, and a search whose unmodified source does not
compile is refused: every variant would fail the same way. `--max-error-run`
(default 64) compile errors in a row stop either mode, and more than 20% compile
errors print the commonest diagnostic.

The best variant is written to `work/order_search/NAME/best.c` (or `-o`): the whole
file for a marked scratch copy, only the definition with `--body` or `--auto`.
A candidate is accepted only through `verify_fn.py --build --strict-symbols`
after porting it into the unit source; this tool never edits the checkout.
"""

from __future__ import annotations

import argparse
import contextlib
import io
import itertools
import json
import math
import multiprocessing
import os
import random
import re
import shlex
import subprocess
import sys
import tempfile
import time
from collections import Counter
from concurrent.futures import ProcessPoolExecutor, ThreadPoolExecutor
from dataclasses import dataclass
from functools import lru_cache
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import jobs as shared_jobs  # noqa: E402
MARK = re.compile(r"^[ \t]*/\*\s*order:\s*(begin|end|decl)\s*\*/[ \t]*\n?", re.M)
CONST_ASSIGN = re.compile(r"^(?P<lhs>[^=;]*[^=!<>+\-*/%&|^])=\s*(?P<const>-?(?:0[xX][0-9a-fA-F]+|\d+))\s*;$",
                          re.S)
DEFAULT_LIMIT = math.factorial(7)
DEFAULT_BUDGET = 2000
DEFAULT_TIMEOUT = 120.0
# Consecutive ERROR scores after which a search stops: by then the variants are not testing
# hypotheses, the seed or its types are (docs/workflow_gaps.md#11-search-attempts-mostly-fail-to-compile).
DEFAULT_MAX_ERROR_RUN = 64
WARN_ERROR_RATE = 0.2


def _rel(path: Path) -> str:
    try:
        return str(path.resolve().relative_to(ROOT))
    except ValueError:
        return str(path)


def _format_count(n: int) -> str:
    return f"~{n:.2g}" if n >= 10**9 else str(n)


def _format_orders(orders: tuple[tuple[int, ...], ...]) -> str:
    changed = [(i, list(o)) for i, o in enumerate(orders) if tuple(range(len(o))) != o]
    if not changed:
        return "unchanged"
    if len(orders) <= 3:
        return f"orders={[list(o) for o in orders]}"
    return "changed=" + ", ".join(f"#{i}:{o}" for i, o in changed)


class SearchError(Exception):
    pass


def diagnostic(rep: dict) -> str:
    """The first compiler error line of an ERROR report, without its file and line prefix."""
    lines = [line.strip() for line in (rep.get("error") or "").splitlines() if line.strip()]
    line = next((x for x in lines if "error" in x.lower()), lines[-1] if lines else "")
    return re.sub(r"^\S*?:\d+:(?:\d+:)?\s*", "", line)[:200]


class ErrorGuard:
    """Tallies ERROR scores by diagnostic and says when a run of them should stop the search."""

    def __init__(self, max_run: int = DEFAULT_MAX_ERROR_RUN):
        self.max_run, self.run, self.counts = max_run, 0, Counter()

    def add(self, rep: dict) -> bool:
        """Record one score; True once `max_run` ERRORs in a row have been seen (0: never)."""
        if rep.get("verdict") != "ERROR":
            self.run = 0
            return False
        self.run += 1
        self.counts[diagnostic(rep)] += 1
        return bool(self.max_run) and self.run >= self.max_run

    def common(self) -> tuple[str, int] | None:
        return self.counts.most_common(1)[0] if self.counts else None

    def report(self, tried: int) -> str | None:
        """A warning when ERRORs exceed WARN_ERROR_RATE of TRIED, naming the commonest diagnostic."""
        errors = sum(self.counts.values())
        if not tried or errors / tried <= WARN_ERROR_RATE:
            return None
        text, n = self.common()
        return (f"{errors}/{tried} variants did not compile ({100 * errors / tried:.0f}%); "
                f"most common ({n}x): {text}. Fix the seed's types or drop that rewrite before searching on.")


def check_seed(scorer, text: str) -> dict:
    """Score the unmodified source first: if it does not compile, no variant tests a hypothesis."""
    rep = scorer(text, 0)
    if rep.get("verdict") == "ERROR":
        raise SearchError(f"the unmodified source does not compile, so the search would test nothing: "
                          f"{diagnostic(rep) or 'no diagnostic'}")
    return rep


@dataclass
class Block:
    start: int          # offset of the begin marker in the source
    end: int            # offset just past the end marker
    indent: str
    statements: list[str]


@dataclass
class Template:
    text: str
    blocks: list[Block]
    decl: tuple[int, int, str] | None   # (start, end, indent) of the decl marker


def split_statements(body: str) -> list[str]:
    """Top-level statements of a block body: `;`-terminated at depth 0, or a braced group."""
    return [stmt for _, _, stmt in statement_spans(body)]


def statement_spans(body: str) -> list[tuple[int, int, str]]:
    """`split_statements` with each statement's [start, end) offsets in BODY."""
    out, cur, depth, i = [], [], 0, 0
    first = None
    while i < len(body):
        if first is None and not body[i].isspace():
            first = i
        c = body[i]
        if body.startswith("/*", i):
            j = body.find("*/", i + 2)
            if j < 0:
                raise SearchError("unterminated comment in order block")
            cur.append(body[i:j + 2])
            i = j + 2
            continue
        if body.startswith("//", i):
            j = body.find("\n", i)
            j = len(body) if j < 0 else j
            cur.append(body[i:j])
            i = j
            continue
        if c in "\"'":
            j = i + 1
            while j < len(body) and body[j] != c:
                j += 2 if body[j] == "\\" else 1
            cur.append(body[i:j + 1])
            i = j + 1
            continue
        cur.append(c)
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
            if depth < 0:
                raise SearchError("unbalanced brackets in order block")
        if depth == 0 and (c == ";" or (c == "}" and not _continues(body, i + 1))):
            stmt = "".join(cur).strip()
            if stmt and stmt != ";":
                out.append((first, i + 1, stmt))
            cur, first = [], None
        i += 1
    if depth or "".join(cur).strip():
        raise SearchError(f"order block has an incomplete statement: {''.join(cur).strip()!r}")
    return out


def _continues(body: str, i: int) -> bool:
    """`} else ...` and `} while (...)` belong to the same statement."""
    rest = body[i:].lstrip()
    return rest.startswith("else") or rest.startswith("while") or rest.startswith(";")


def parse(text: str) -> Template:
    blocks, decl, begin = [], None, None
    for m in MARK.finditer(text):
        kind = m.group(1)
        indent = re.match(r"[ \t]*", m.group(0)).group(0)
        if kind == "decl":
            if decl is not None:
                raise SearchError("more than one /* order: decl */ marker")
            decl = (m.start(), m.end(), indent)
        elif kind == "begin":
            if begin is not None:
                raise SearchError("nested /* order: begin */")
            begin = m
        else:
            if begin is None:
                raise SearchError("/* order: end */ without begin")
            body = text[begin.end():m.start()]
            stmts = split_statements(body)
            if not stmts:
                raise SearchError("empty order block")
            ind = re.match(r"[ \t]*", begin.group(0)).group(0)
            blocks.append(Block(begin.start(), m.end(), ind, stmts))
            begin = None
    if begin is not None:
        raise SearchError("/* order: begin */ without end")
    if not blocks:
        raise SearchError("no /* order: begin */ ... /* order: end */ block in the source")
    if decl and any(b.start <= decl[0] < b.end for b in blocks):
        raise SearchError("/* order: decl */ must be outside the order blocks")
    return Template(text, blocks, decl)


LABEL = re.compile(r"^[A-Za-z_]\w*\s*:(?!:)")
CONTROL = re.compile(r"^(?:if|else|for|while|do|switch|case|default|return|goto|break|continue)\b")
DECLARATION = re.compile(r"^(?:(?:static|const|volatile|register|unsigned|signed|struct|union|enum)\s+)*"
                         r"[A-Za-z_]\w*[\s*]+[A-Za-z_]\w*\s*(?:\[[^\]]*\]\s*)*(?:=[^;]*)?;$", re.S)


def movable(stmt: str) -> bool:
    """A plain expression statement (assignment or call) another can be swapped with."""
    return (stmt.endswith(";") and "{" not in stmt and not stmt.startswith(("/*", "//", "#"))
            and not CONTROL.match(stmt) and not DECLARATION.match(stmt) and not LABEL.match(stmt))


CALL = re.compile(r"\b[A-Za-z_]\w*\s*\(")
SCALAR_WRITE = re.compile(r"^([A-Za-z_]\w*)\s*(?:<<=|>>=|[+\-*/%&|^]?=(?!=)|\+\+|--)")
UPDATE = re.compile(r"\+\+|--")
ASSIGNMENT = re.compile(r"(?<![=!<>])(?:<<=|>>=|[+\-*/%&|^]?=)(?!=)")
SIMPLE_CAST = re.compile(r"(?:(?:const|volatile|unsigned|signed)\s+)*"
                         r"(?:void|char|short|int|long|float|double|[us](?:8|16|32|64)|f(?:32|64)|"
                         r"(?:struct|union)\s+[A-Za-z_]\w*)\s*(?:\*\s*)*")


def has_call(stmt: str) -> bool:
    """Calls end automatic runs; distinguish indirect calls from m2c's raw casts."""
    if CALL.search(stmt):
        return True
    for match in re.finditer(r"\)\s*\(", stmt):
        depth, i = 1, match.start() - 1
        while i >= 0 and depth:
            depth += (stmt[i] == ")") - (stmt[i] == "(")
            i -= 1
        if depth or not SIMPLE_CAST.fullmatch(stmt[i + 2:match.start()].strip()):
            return True
    return False


def scalar_dependency(left: str, right: str) -> bool:
    """Keep a direct scalar write before every other use or write of that name.

    Memory aliases and callees need assembly review; this is deliberately only the
    obvious local def/use case, including the loader's `result = 0; result = alloc()`.
    """
    for writer, other in ((left, right), (right, left)):
        match = SCALAR_WRITE.match(writer)
        if match and re.search(rf"\b{re.escape(match[1])}\b", other):
            return True
    return False


def memory_dependency(left: str, right: str) -> bool:
    """Preserve a store relative to the exact same lvalue expression.

    This catches `p->b = p->a` and raw m2c pointer copies, without pretending to
    prove that distinct expressions cannot alias.
    """
    for writer, other in ((left, right), (right, left)):
        match = ASSIGNMENT.search(writer)
        if match:
            lhs = re.sub(r"\s+", "", writer[:match.start()])
            if lhs and lhs in re.sub(r"\s+", "", other):
                return True
    return False


def auto_blocks(text: str, name: str, min_run: int = 2) -> tuple[list[Block], int, int]:
    """Runs of MIN_RUN+ assignments without obvious dependencies (gaps 26, 28).

    Each statement occupies its own line, at any brace depth. Returns the blocks
    and the body's [start, end) offsets; memory aliases still need manual review.
    """
    from variant_search import VariantError, find_function
    try:
        fn = find_function(text, name)
    except VariantError as e:
        raise SearchError(str(e)) from None
    base = len(fn.before) + len(fn.head)
    blocks: list[Block] = []
    walk_runs(text, fn.body, base, min_run, blocks)
    blocks.sort(key=lambda b: b.start)
    if not blocks:
        raise SearchError(f"no run of {min_run}+ movable statements in {name}; mark one by hand")
    return blocks, base, base + len(fn.body)


def brace_groups(stmt: str) -> list[tuple[int, int]]:
    """[start, end) of the text inside each outermost `{...}` of STMT."""
    out, depth, start = [], 0, 0
    for i, c in enumerate(stmt):
        if c == "{":
            if depth == 0:
                start = i + 1
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                out.append((start, i))
    return out


def walk_runs(text: str, body: str, base: int, min_run: int, blocks: list[Block]) -> None:
    """Append to BLOCKS each run of MIN_RUN+ movable statements in BODY (at offset BASE of TEXT),
    at every brace depth."""
    run: list[tuple[int, int, str]] = []

    def close():
        if len(run) >= min_run:
            s0, e0 = run[0][0], run[-1][1]
            line_start = text.rfind("\n", 0, s0) + 1
            nl = text.find("\n", e0)
            blocks.append(Block(line_start, len(text) if nl < 0 else nl + 1, text[line_start:s0],
                                [r[2] for r in run]))
        run.clear()

    try:
        spans = statement_spans(body)
    except SearchError:
        return
    for start, end, stmt in spans:
        a, b = start + base, end + base
        nl = text.find("\n", b)
        own_line = (not text[text.rfind("\n", 0, a) + 1:a].strip()
                    and not text[b:len(text) if nl < 0 else nl].strip())
        if movable(stmt) and own_line and not has_call(stmt) and not UPDATE.search(stmt):
            if any(scalar_dependency(previous, stmt) or memory_dependency(previous, stmt)
                   for _, _, previous in run):
                close()
            run.append((a, b, stmt))
            continue
        close()
        raw = body[start:end]
        for gs, ge in brace_groups(raw):
            walk_runs(text, raw[gs:ge], a + gs, min_run, blocks)
    close()


def nearest_block(blocks: list[Block], body: tuple[int, int], first_diff: float) -> int:
    """Index of the block whose position in the body is nearest FIRST_DIFF, the first scored
    difference as a fraction of the target's instructions. Source and instruction order only
    roughly correspond, so this picks a start, not a proof."""
    span = max(body[1] - body[0], 1)
    return min(range(len(blocks)), key=lambda i: abs(((blocks[i].start + blocks[i].end) / 2 - body[0]) / span
                                                      - first_diff))


def definition(text: str, name: str) -> str | None:
    """NAME's definition from a variant: what `score_fn.py --body` needs, without the unit."""
    from variant_search import VariantError, find_function
    try:
        fn = find_function(text, name)
    except VariantError:
        return None
    line_start = fn.before.rfind("\n") + 1
    return text[line_start:len(text) - len(fn.tail) + 1].rstrip() + "\n"


def shared_constants(stmts: list[str]) -> list[str]:
    """Constants that are the whole right-hand side of two or more assignments."""
    counts: dict[str, int] = {}
    for s in stmts:
        m = CONST_ASSIGN.match(s)
        if m:
            counts[m.group("const")] = counts.get(m.group("const"), 0) + 1
    return [c for c, n in counts.items() if n >= 2]


def const_variants(template: Template, enabled: bool) -> list[tuple[tuple[int, str], ...]]:
    """Each variant is the set of (block index, constant) pairs that use a shared local."""
    if not enabled:
        return [()]
    options = [(bi, c) for bi, b in enumerate(template.blocks) for c in shared_constants(b.statements)]
    return [tuple(o for o, on in zip(options, bits) if on)
            for bits in itertools.product((False, True), repeat=len(options))]


def local_name(bi: int, const: str) -> str:
    tag = const.replace("-", "m").lower()
    return f"order_k{bi}_{tag}"


def render_block(block: Block, bi: int, order: tuple[int, ...], locals_: set[str],
                 wrap_decls: list[str]) -> str:
    lines = []
    for k in order:
        stmt = block.statements[k]
        m = CONST_ASSIGN.match(stmt)
        if m and m.group("const") in locals_:
            stmt = f"{m.group('lhs').rstrip()} = {local_name(bi, m.group('const'))};"
        lines.append(block.indent + stmt + "\n")
    if not wrap_decls:
        return "".join(lines)
    inner = "".join("    " + line for line in lines)
    decls = "".join(f"{block.indent}    {d}\n" for d in wrap_decls)
    return f"{block.indent}{{\n{decls}{inner}{block.indent}}}\n"


def render(template: Template, orders: tuple[tuple[int, ...], ...],
           variant: tuple[tuple[int, str], ...]) -> str:
    """Source text for one ordering and constant-local choice; markers are dropped."""
    per_block: dict[int, set[str]] = {}
    for bi, c in variant:
        per_block.setdefault(bi, set()).add(c)
    decls = [f"s32 {local_name(bi, c)} = {c};" for bi, c in variant]
    pieces: list[tuple[int, int, str]] = []
    for bi, (block, order) in enumerate(zip(template.blocks, orders)):
        wrap = [] if template.decl else [f"s32 {local_name(bi, c)} = {c};"
                                         for c in sorted(per_block.get(bi, ()))]
        pieces.append((block.start, block.end, render_block(block, bi, order, per_block.get(bi, set()), wrap)))
    if template.decl:
        start, end, indent = template.decl
        pieces.append((start, end, "".join(f"{indent}{d}\n" for d in decls)))
    out, pos = [], 0
    for start, end, repl in sorted(pieces):
        out.append(template.text[pos:start])
        out.append(repl)
        pos = end
    out.append(template.text[pos:])
    return "".join(out)


def candidates(template: Template, const_locals: bool):
    """Yield (orders, variant) in a deterministic order: source order and no locals first."""
    perms = [list(itertools.permutations(range(len(b.statements)))) for b in template.blocks]
    for variant in const_variants(template, const_locals):
        for orders in itertools.product(*perms):
            yield orders, variant


def count(template: Template, const_locals: bool) -> int:
    n = len(const_variants(template, const_locals))
    for b in template.blocks:
        n *= math.factorial(len(b.statements))
    return n


def compiler_args(compiler: str | None, source: Path) -> list[str]:
    """Carry the original unit's SDK settings across temporary candidate paths.

    Without COMPILER, an SDK/middleware SOURCE (an mwcc edge in build.ninja) still selects
    sdk: score_fn.py's own detection cannot see the unit from a temporary path."""
    try:
        from .score_fn import unit_mw_settings
    except ImportError:
        from score_fn import unit_mw_settings
    settings = unit_mw_settings(source) if compiler in (None, "sdk") else None
    compiler = compiler or ("sdk" if settings else None)
    if not compiler:
        return []
    args = ["--compiler", compiler]
    if compiler == "sdk":
        if settings:
            version, flags = settings
            args += ["--mw-version", version, "--mw-flags", shlex.join(flags)]
    return args


FULL_UNIT_ENV = "LSW1_FULL_UNIT"  # 1: every candidate compiles the full unit


@lru_cache(maxsize=1)
def parse_search_symbols(text: str):
    import verify_fn
    return verify_fn.SymbolTable(text=text)


def search_symbols():
    import verify_fn

    path = verify_fn.SYMBOLS
    try:
        text = path.read_text(errors="replace")
    except OSError as exc:
        raise verify_fn.ToolError(f"cannot read symbols file {path}: {exc}") from exc
    # Key on the exact text parsed below so even an edit with preserved metadata
    # invalidates the table. Splits and target objects stay on the normal read path.
    return parse_search_symbols(text)


@lru_cache(maxsize=1)
def search_reducer(state: str | None):
    import fast_unit
    return fast_unit.Reducer(Path(state) if state else None)


def score_in_worker(args: list[str], source: str, context: dict | None = None,
                    reduce: str | None = None) -> subprocess.CompletedProcess:
    """Run the same scorer in a dedicated process with reusable parsed symbols. CONTEXT maps
    lineage environment names (score_fn.BENCH_CONTEXT_ENV) to this attempt's values. REDUCE lets
    plain mismatches come from reduced compiles (tools/fast_unit.py): a directory this search's
    workers share, or "" for one process."""
    import score_fn
    reducer = search_reducer(reduce) if reduce is not None and os.environ.get(FULL_UNIT_ENV) != "1" else None

    out, err = io.StringIO(), io.StringIO()
    env = {score_fn.BENCH_SOURCE_ENV: source, **(context or {})}
    previous = {key: os.environ.get(key) for key in (*env, *score_fn.BENCH_CONTEXT_ENV.values())}
    for key in score_fn.BENCH_CONTEXT_ENV.values():
        os.environ.pop(key, None)  # a worker is reused: no lineage leaks between attempts
    os.environ.update(env)
    try:
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            try:
                code = score_fn.main(args, load_symbols=search_symbols, reducer=reducer)
            except SystemExit as exc:
                code = exc.code
        return subprocess.CompletedProcess(args, code, out.getvalue(), err.getvalue())
    finally:
        for key, value in previous.items():
            if value is None:
                os.environ.pop(key, None)
            else:
                os.environ[key] = value


def search_workers(jobs: int):
    if os.environ.get("LSW1_FRESH_SCORER") == "1":
        return contextlib.nullcontext()
    # The search's scheduling threads submit work concurrently. Spawn avoids
    # inheriting their locks and keeps the CLI scorer's globals process-local.
    return ProcessPoolExecutor(max_workers=max(1, jobs), mp_context=multiprocessing.get_context("spawn"),
                               initializer=os.chdir, initargs=(ROOT,))


def score_source(name: str, text: str, extra: list[str], tmpdir: Path, index: int,
                 source: str = "order_search", *, workers: ProcessPoolExecutor | None = None,
                 context: dict | None = None, reduce: bool = False) -> dict:
    """Compile and score one variant with score_fn.py; returns its JSON report or an error.
    With REDUCE (and WORKERS), a plain mismatch may come from a reduced compile.

    SOURCE tags the bench `score` event (score_fn.BENCH_SOURCE_ENV) so workflow metrics keep
    mechanical search attempts apart from hand edits."""
    src = tmpdir / f"cand{index}.c"
    src.write_text(text)
    args = [name, str(src), "--json", *extra]
    try:
        if workers is None:
            env = dict(os.environ, LSW1_BENCH_SOURCE=source, **(context or {}))
            r = subprocess.run([sys.executable, str(ROOT / "tools" / "score_fn.py"), *args],
                               cwd=ROOT, capture_output=True, text=True, env=env)
        else:
            r = workers.submit(score_in_worker, args, source, context, str(tmpdir) if reduce else None).result()
    finally:
        src.unlink()
    if r.returncode == 2 or not r.stdout.strip():
        return {"verdict": "ERROR", "error": (r.stderr or r.stdout).strip()[-500:], "returncode": r.returncode}
    rep = json.loads(r.stdout)
    rep["returncode"] = r.returncode
    return rep


def search(template: Template, scorer, *, const_locals: bool, jobs: int, limit: int, log=None,
           max_error_run: int = DEFAULT_MAX_ERROR_RUN, timeout: float = 0.0):
    """Score the source order, then every variant (in parallel batches); stop at the first strict
    MATCH, after MAX_ERROR_RUN compile errors in a row, or after TIMEOUT seconds."""
    total = count(template, const_locals)
    if total > limit:
        raise SearchError(f"{total} variants exceed --limit {limit}; use --climb, shrink the blocks "
                          "or raise --limit")
    deadline = (time.monotonic() + timeout) if timeout and timeout > 0 else None
    it = candidates(template, const_locals)
    orders, variant = next(it)  # source order, no shared locals
    text = render(template, orders, variant)
    rep = check_seed(scorer, text)
    best = {"score": rep["score"], "orders": orders, "variant": variant, "text": text, "report": rep}
    if log:
        log(f"[1/{total}] seed {rep['verdict']} score={rep['score']} "
            f"exact={rep['exact_insns']}/{rep['target_insns']}")
    tried, errors, stopped = 1, 0, None
    guard = ErrorGuard(max_error_run)
    with ThreadPoolExecutor(max_workers=max(1, jobs)) as pool:
        while not stopped and not (best["report"].get("returncode") == 0 and best["report"]["verdict"] == "MATCH"):
            if deadline is not None and time.monotonic() >= deadline:
                stopped = f"time limit ({timeout:g}s)"
                break
            batch = list(itertools.islice(it, max(1, jobs) * 4))
            if not batch:
                break
            texts = [render(template, o, v) for o, v in batch]
            reports = list(pool.map(lambda a: scorer(a[1], a[0]), enumerate(texts, tried)))
            for (orders, variant), text, rep in zip(batch, texts, reports):
                tried += 1
                if guard.add(rep) and not stopped:
                    stopped = f"{guard.run} compile errors in a row"
                if rep.get("verdict") == "ERROR":
                    errors += 1
                    continue
                key = rep["score"]
                if key < best["score"]:
                    best = {"score": key, "orders": orders, "variant": variant, "text": text, "report": rep}
                    if log:
                        log(f"[{tried}/{total}] {rep['verdict']} score={key} "
                            f"exact={rep['exact_insns']}/{rep['target_insns']}")
    return {"total": total, "tried": tried, "errors": errors, "best": best, "stopped": stopped,
            "warning": guard.report(tried)}


def moves(orders: tuple[tuple[int, ...], ...]):
    """Every order reachable by moving one statement to another position in its block."""
    seen = set()
    for bi, order in enumerate(orders):
        for i in range(len(order)):
            for j in range(len(order)):
                if i == j:
                    continue
                o = list(order)
                o.insert(j, o.pop(i))
                cand = orders[:bi] + (tuple(o),) + orders[bi + 1:]
                if cand not in seen:
                    seen.add(cand)
                    yield cand


def kick(orders: tuple[tuple[int, ...], ...], rng: random.Random, n: int):
    """Apply N random single-statement moves."""
    for _ in range(n):
        bi = rng.choice([b for b, o in enumerate(orders) if len(o) > 1])
        o = list(orders[bi])
        i, j = rng.sample(range(len(o)), 2)
        o.insert(j, o.pop(i))
        orders = orders[:bi] + (tuple(o),) + orders[bi + 1:]
    return orders


def climb(template: Template, scorer, *, jobs: int, budget: int, seed: int = 0, log=None,
          max_error_run: int = DEFAULT_MAX_ERROR_RUN, timeout: float = 0.0):
    """Best-improvement hill climb over statement orders with random restarts from the best."""
    if all(len(b.statements) < 2 for b in template.blocks):
        raise SearchError("--climb needs a block with at least two statements")
    deadline = (time.monotonic() + timeout) if timeout and timeout > 0 else None
    rng = random.Random(seed)
    seen: dict[tuple, dict | None] = {}
    state = {"tried": 0, "errors": 0, "best": None, "stopped": None}
    guard = ErrorGuard(max_error_run)
    pool = ThreadPoolExecutor(max_workers=max(1, jobs))
    chunk = max(1, jobs) * 4

    def evaluate(cands: list[tuple]) -> list[tuple[tuple, dict | None]]:
        cands = [c for c in dict.fromkeys(cands) if c not in seen][:max(0, budget - state["tried"])]
        out = []
        for off in range(0, len(cands), chunk):
            if deadline is not None and time.monotonic() >= deadline:
                state["stopped"] = f"time limit ({timeout:g}s)"
                break
            batch = cands[off:off + chunk]
            texts = [render(template, c, ()) for c in batch]
            reps = list(pool.map(lambda a: scorer(a[1], a[0]), enumerate(texts, state["tried"])))
            for c, text, rep in zip(batch, texts, reps):
                state["tried"] += 1
                if guard.add(rep) and not state["stopped"]:
                    state["stopped"] = f"{guard.run} compile errors in a row"
                if rep.get("verdict") == "ERROR":
                    state["errors"] += 1
                    rep = None
                seen[c] = rep
                out.append((c, rep))
                best = state["best"]
                if rep and (best is None or rep["score"] < best["score"]):
                    state["best"] = {"score": rep["score"], "orders": c, "variant": (), "text": text, "report": rep}
                    if log:
                        log(f"[{state['tried']}/{budget}] {rep['verdict']} score={rep['score']} "
                            f"exact={rep['exact_insns']}/{rep['target_insns']}")
            if state["stopped"] or matched():
                break
        return out

    def matched() -> bool:
        b = state["best"]
        return bool(b and b["report"].get("returncode") == 0 and b["report"]["verdict"] == "MATCH")

    kicks = 0
    try:
        start = tuple(tuple(range(len(b.statements))) for b in template.blocks)
        evaluate([start])
        if seen[start] is None:
            raise SearchError(f"the unmodified source does not compile, so the search would test nothing: "
                              f"{(guard.common() or ('no diagnostic',))[0]}")
        cur, cur_score = start, seen[start]["score"]
        while state["tried"] < budget and not matched() and not state["stopped"]:
            if deadline is not None and time.monotonic() >= deadline:
                state["stopped"] = f"time limit ({timeout:g}s)"
                break
            neighbours = list(moves(cur))
            evaluate(neighbours)
            if state["stopped"] or matched():
                break
            # Already-seen neighbours count too, so a revisited region still climbs.
            scored = [(c, seen[c]) for c in neighbours if seen.get(c)]
            nxt = min(scored, key=lambda cr: cr[1]["score"], default=None)
            if nxt and nxt[1]["score"] < cur_score:
                cur, cur_score = nxt[0], nxt[1]["score"]
                continue
            # Plateau: restart from the best order with 2-4 random moves.
            kicks += 1
            if kicks > 500:
                break
            for _ in range(50):
                cand = kick(state["best"]["orders"], rng, rng.randint(2, 4))
                if cand not in seen:
                    break
            evaluate([cand])
            if seen.get(cand) is None:
                continue
            cur, cur_score = cand, seen[cand]["score"]
    finally:
        pool.shutdown()
    return {"total": budget, "tried": state["tried"], "errors": state["errors"], "best": state["best"],
            "stopped": state["stopped"], "warning": guard.report(state["tried"]), "kicks": kicks}


def confirmed(result: dict, full_scorer) -> bool:
    """Whether the full unit gives RESULT's best variant the score the search ranked it by.
    The full report replaces the search's own. A match was already scored in full."""
    best = result["best"]
    if best is None or best["report"].get("returncode") == 0:
        return True
    rep = full_scorer(best["text"], result["tried"])
    if rep.get("verdict") != best["report"]["verdict"] or rep["score"] != best["score"]:
        return False
    best["report"] = rep
    return True


def search_confirmed(run, scorer, full_scorer) -> dict:
    """RUN(SCORER), or RUN(FULL_SCORER) when the full unit disagrees about the winner."""
    result = run(scorer)
    if not confirmed(result, full_scorer):
        print("reduced compiles misjudged the best variant; repeating the search on the full unit")
        result = run(full_scorer)
    return result


def print_outcome(result: dict) -> None:
    """The tried/errors line, then why the search stopped early and the error-rate warning."""
    kicks = f", {result['kicks']} kicks" if result.get("kicks") else ""
    print(f"tried {result['tried']}/{result['total']} variants, {result['errors']} compile errors{kicks}")
    if result.get("stopped"):
        print(f"stopped: {result['stopped']}")
    if result.get("warning"):
        print(f"warning: {result['warning']}", file=sys.stderr)


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("name", help="retail function name in symbols.txt")
    ap.add_argument("source", type=Path, help="candidate C file with order markers, or the unit source with --body/--auto")
    ap.add_argument("--const-locals", action="store_true",
                    help="also try a shared s32 local for repeated assigned constants")
    ap.add_argument("-j", "--jobs", type=int, default=None,
                    help="parallel compiles (default: shared jobs.default_jobs())")
    ap.add_argument("--limit", type=int, default=DEFAULT_LIMIT,
                    help="exhaustive search cap (default 7!); larger searches fall back to --climb")
    ap.add_argument("-o", "--output", type=Path, help="write the best variant here")
    ap.add_argument("--compiled-symbol", help="passed to score_fn.py")
    ap.add_argument("--compiler", choices=("prodg", "sdk"), help="passed to score_fn.py")
    ap.add_argument("-I", dest="includes", action="append", default=[], help="passed to score_fn.py")
    ap.add_argument("--body", type=Path, metavar="FILE",
                    help="take the marked definition from FILE (as for score_fn.py --body) and splice "
                         "it into SOURCE, without editing SOURCE")
    ap.add_argument("--auto", action="store_true",
                    help="no markers needed: search assignment runs with call/dependency barriers; without "
                         "--climb, a product over --limit keeps the run nearest the first score difference")
    ap.add_argument("--dry-run", action="store_true", help="print the variant count and exit")
    ap.add_argument("--climb", action="store_true",
                    help="hill-climb with single-statement moves instead of trying every order")
    ap.add_argument("--budget", type=int, default=DEFAULT_BUDGET,
                    help=f"with --climb: stop after this many scored variants (default {DEFAULT_BUDGET})")
    ap.add_argument("--seed", type=int, default=0, help="with --climb: random seed for plateau kicks")
    ap.add_argument("--max-error-run", type=int, default=DEFAULT_MAX_ERROR_RUN,
                    help=f"stop after this many compile errors in a row (default {DEFAULT_MAX_ERROR_RUN}; 0: never)")
    ap.add_argument("--timeout", type=float, default=DEFAULT_TIMEOUT,
                    help=f"wall-clock limit in seconds (default {DEFAULT_TIMEOUT:g}; 0: no limit)")
    args = ap.parse_args(argv)
    if args.climb and args.const_locals:
        ap.error("--climb does not combine with --const-locals; run the exhaustive search on the "
                 "climbed order instead")
    jobs = args.jobs if args.jobs is not None else shared_jobs.default_jobs()
    try:
        text = args.source.read_text()
        if args.body:
            from score_fn import splice_body
            with contextlib.redirect_stderr(io.StringIO()):
                text = splice_body(text, args.name, args.body.read_text())
        body_span = None
        if args.auto and not MARK.search(text):
            blocks, *body_span = auto_blocks(text, args.compiled_symbol or args.name)
            template = Template(text, blocks, None)
        else:
            template = parse(text)
    except (OSError, SearchError) as e:
        print(f"error: {e}", file=sys.stderr)
        return 2
    extra = ["-I", str(args.source.resolve().parent)]
    for inc in args.includes:
        extra += ["-I", inc]
    if args.compiled_symbol:
        extra += ["--compiled-symbol", args.compiled_symbol]
    extra += compiler_args(args.compiler, args.source)
    with tempfile.TemporaryDirectory(prefix="order_search_") as tmp, search_workers(jobs) as workers:
        def scorer(text, index):
            return score_source(args.name, text, extra, Path(tmp), index, workers=workers, reduce=True)

        def full_scorer(text, index):
            return score_source(args.name, text, extra, Path(tmp), index, workers=workers)

        if body_span and not args.climb and count(template, args.const_locals) > args.limit:
            try:
                seed = check_seed(scorer, text)
            except SearchError as e:
                print(f"error: {e}", file=sys.stderr)
                return 2
            diffs, target = seed.get("differences") or [], seed.get("target_insns") or 0
            frac = (diffs[0].get("index_t") or 0) / target if diffs and target else 0.0
            pick = nearest_block(template.blocks, tuple(body_span), frac)
            print(f"auto: {len(template.blocks)} runs exceed --limit; searching nearest to first diff "
                  f"(@{diffs[0].get('index_t') if diffs else 0}/{target}); --climb searches all")
            template = Template(text, [template.blocks[pick]], None)
        total = count(template, args.const_locals)
        use_climb = args.climb
        climb_budget = args.budget
        if not use_climb and not args.const_locals and total > args.limit:
            use_climb = True
            climb_budget = args.limit
            print(f"note: {_format_count(total)} variants exceed --limit {args.limit}; "
                  f"climbing with budget {climb_budget}")
        lens = [len(b.statements) for b in template.blocks]
        if len(lens) <= 8:
            sizes = "of " + ", ".join(str(n) for n in lens) + " statements"
        else:
            sizes = f"({min(lens)}..{max(lens)} stmts, {sum(lens)} total)"
        mode = f"; climbing (budget {climb_budget})" if use_climb else ""
        print(f"{len(template.blocks)} block(s) {sizes}; {_format_count(total)} variants{mode}")
        if body_span:
            shown = template.blocks if args.dry_run else template.blocks[:3]
            for b in shown:
                print(f"  block: {b.statements[0]} ... {b.statements[-1]}")
            if not args.dry_run and len(template.blocks) > 3:
                print(f"  ... (+{len(template.blocks) - 3} more blocks; pass --dry-run to list all)")
        if args.dry_run:
            return 0

        def run(scorer):
            if use_climb:
                return climb(template, scorer, jobs=jobs, budget=climb_budget, seed=args.seed, log=print,
                             max_error_run=args.max_error_run, timeout=args.timeout)
            return search(template, scorer, const_locals=args.const_locals, jobs=jobs,
                          limit=args.limit, log=print, max_error_run=args.max_error_run, timeout=args.timeout)

        try:
            result = search_confirmed(run, scorer, full_scorer)
        except SearchError as e:
            print(f"error: {e}", file=sys.stderr)
            return 2
    best = result["best"]
    print_outcome(result)
    if best is None:
        print("error: no variant compiled", file=sys.stderr)
        return 2
    out = args.output or ROOT / "work" / "order_search" / args.name / "best.c"
    out.parent.mkdir(parents=True, exist_ok=True)
    # With --body or --auto, SOURCE is the unit: write NAME's definition, ready for --body (gap 26).
    only = definition(best["text"], args.compiled_symbol or args.name) if args.body or body_span else None
    if only and args.body:  # keep the body file's own externs and helpers around the definition
        draft = args.body.read_text()
        old = definition(draft, args.compiled_symbol or args.name)
        only = draft.replace(old, only, 1) if old and old in draft else only
    out.write_text(only or best["text"])
    rep = best["report"]
    rel_out = _rel(out)
    locals_s = f" shared locals={', '.join(c for _, c in best['variant']) or 'none'}" if args.const_locals or best["variant"] else ""
    print(f"best: {rep['verdict']} score={best['score']} exact={rep['exact_insns']}/{rep['target_insns']} "
          f"{_format_orders(best['orders'])}{locals_s}")
    print(f"wrote {rel_out}")
    if rep["verdict"] == "MATCH" and rep["returncode"] == 0:
        if only:
            print(f"Apply it: python3 tools/score_fn.py {args.name} {args.source} --body {rel_out} --apply, then "
                  "accept with verify_fn.py --build --strict-symbols.")
        else:
            print("Port it into the unit source, then accept with verify_fn.py --build --strict-symbols.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
