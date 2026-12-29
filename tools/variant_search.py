#!/usr/bin/env python3
"""Try the cheap, known source rewrites for one function and score each one.

Most ProDG plateaus in Phase 3 were solved by one of a few mechanical changes. Instead of
trying them by hand, point this tool at the unit source (no markers needed) and it varies
only the named function. `--body FILE` searches a draft that is not in the unit yet
(spliced in as `score_fn.py --body` does):

  - declaration order of the leading locals, initialized ones included (stack slot layout,
    register order and prologue scheduling; the first MAX_DECLS when there are more),
  - `x = c ? a : b;` against an explicit if/else with the store in each branch,
  - `s32`/`u32`, `s16`/`u16`, `s8`/`u8` for each parameter and local,
  - an extra `case K:` on a switch's `default:` arm, K next to or between the other cases
    (it changes GCC's case-tree balancing without changing behavior; fn_80063F80),
  - each braced `if` (with its `else` chain) wrapped in `do { ... } while (0)`: the extra
    loop notes change GCC's register choice and load placement around it, which matched
    fn_8000A64C and fn_800FEBEC (first MAX_DO_WHILE `if` statements).
  - `volatile` on each address-taken local (its stack slot moves to declaration order).

    python3 tools/variant_search.py NuAnimCurve2SetApplyToMatrix src/nu3dx/nuanim.c

The unmodified function is scored first; if it does not compile the search refuses to start,
since every variant would fail the same way. Variants are tried fewest-changes first, so the
smallest edit that matches wins; a rewrite that does not compile alone is not combined with
others, and `--max-error-run` (default 64) compile errors in a row stop the search with the
commonest diagnostic. Every one is compiled with `score_fn.py` (strict verifier, same score order as hillclimb.py). The search
stops at the first strict MATCH. At most `--max-changes` dimensions (default 2; a
whole declaration permutation or all ternaries together count as one) change at once. A space
larger than `--limit` (default 2000, about 5 minutes serially, under a minute with -j 8) is
truncated to its first `--limit` variants, which are the fewest-change ones, instead of being
refused. The best variant is written to
`work/variant_search/NAME/best.c` (or `-o`); the checkout is never edited. Accept it only
through `verify_fn.py --build --strict-symbols` after porting it into the unit source.

Use `order_search.py` for statement order and `permute_setup.py` for everything else.
"""

from __future__ import annotations

import argparse
import contextlib
import io
import itertools
import json
import math
import re
import sys
import tempfile
import time
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass, field
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import jobs as shared_jobs  # noqa: E402
import order_search as osr  # noqa: E402

ROOT = osr.ROOT
DEFAULT_LIMIT = 2000
DEFAULT_TIMEOUT = 120.0
MAX_DECLS = 6
MAX_DO_WHILE = 16
SIGN_PAIRS = {"s32": "u32", "u32": "s32", "s16": "u16", "u16": "s16", "s8": "u8", "u8": "s8"}
DECL_RE = re.compile(r"^(?P<indent>[ \t]+)(?P<type>(?:struct \w+|[A-Za-z_]\w*)(?:[ \t]+\**|[ \t]*\*+))[ \t]*(?P<name>\w+)"
                     r"(?P<array>\[\w*\])?(?:\s*=\s*[^;]+)?;[ \t]*$")
TERNARY_RE = re.compile(r"^(?P<indent>[ \t]+)(?P<lhs>[^=?;{}()]+?)\s=\s(?P<cond>[^?;{}]+?)\s\?\s"
                        r"(?P<a>[^?:;{}]+?)\s:\s(?P<b>[^?:;{}]+?);[ \t]*$")
IF_RE = re.compile(r"^(?P<indent>[ \t]+)if \(.*\{[ \t]*$")
TYPE_RE = re.compile(r"\b(s32|u32|s16|u16|s8|u8)\b")


def summarize_dims(dims: list[Dimension]) -> str:
    """Group dimension names by kind (`16 sign-local, 8 do-while, 1 decl-order`)."""
    counts: Counter[str] = Counter()
    for d in dims:
        kind = re.split(r"[@\[]", d.name, maxsplit=1)[0]
        counts[kind] += 1
    return ", ".join(f"{n} {k}" for k, n in counts.items()) or "none"


class VariantError(Exception):
    pass


@dataclass
class Function:
    head: str           # text up to and including `{`
    body: str           # text between the braces
    tail: str           # closing `}` and everything after
    before: str         # file text before the function
    signature: str      # the parameter list text


@dataclass
class Dimension:
    name: str
    kind: str           # "order", "lines" or "param"
    slot: int           # first line of a permuted block, or character offset in the signature
    options: list       # option 0 is the original; "lines" options map line index -> new text


def find_function(text: str, name: str) -> Function:
    # A definition starts at column 0 and has no `(` or `=` before the name: that keeps a call
    # such as `    if (f(x) != 0) {` in an earlier function from being taken for f's definition.
    pat = re.compile(rf"^(?=[A-Za-z_])[^\n;{{}}()=]*\b{re.escape(name)}\s*\((?P<params>[^;{{}}]*)\)\s*\{{", re.M)
    m = pat.search(text)
    if not m:
        raise VariantError(f"no definition of {name} found")
    depth, i = 1, m.end()
    while i < len(text) and depth:
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
        i += 1
    if depth:
        raise VariantError(f"unbalanced braces in {name}")
    return Function(text[m.start():m.end()], text[m.end():i - 1], text[i - 1:], text[:m.start()],
                    m.group("params"))


def leading_decls(lines: list[str]) -> tuple[int, int]:
    """Half-open line range of the plain declarations at the top of the body."""
    start = 0
    while start < len(lines) and not lines[start].strip():
        start += 1
    end = start
    while end < len(lines) and DECL_RE.match(lines[end]):
        end += 1
    return start, end


def declaration_orders(lines: list[str]) -> list[tuple[int, ...]]:
    """Keep referenced locals on the same side of each array bound or initializer."""
    declarations = [DECL_RE.match(line) for line in lines]
    names = {decl["name"]: index for index, decl in enumerate(declarations)}
    constraints = set()
    for index, (line, decl) in enumerate(zip(lines, declarations)):
        for token in re.findall(r"\b[A-Za-z_]\w*\b", line[decl.end("name"):]):
            other = names.get(token)
            if other is not None and other != index:
                constraints.add((min(index, other), max(index, other)))
    return [order for order in itertools.permutations(range(len(lines)))
            if all(order.index(a) < order.index(b) for a, b in constraints)]


def build_dimensions(fn: Function) -> tuple[list[Dimension], list[str]]:
    """Return the dimensions and the body lines they refer to."""
    lines = fn.body.split("\n")
    dims: list[Dimension] = []
    s, e = leading_decls(lines)
    # Initialized locals count too: their order steers prologue scheduling. Past MAX_DECLS,
    # only the leading ones are permuted (the factorial grows too fast for more).
    n = min(e - s, MAX_DECLS)
    if n >= 2:
        orders = declaration_orders(lines[s:s + n])
        if len(orders) > 1:
            dims.append(Dimension(f"decl-order[{s}:{s + n}]", "order", s, orders))
    ternaries = {}
    for i, line in enumerate(lines):
        m = TERNARY_RE.match(line)
        if m and line.count("?") == 1:
            ind = m.group("indent")
            ternaries[i] = (f"{ind}if ({m.group('cond')}) {{\n{ind}    {m.group('lhs')} = {m.group('a')};\n"
                            f"{ind}}} else {{\n{ind}    {m.group('lhs')} = {m.group('b')};\n{ind}}}")
    if len(ternaries) <= 3:
        for i, expanded in ternaries.items():
            dims.append(Dimension(f"ternary@{i}", "lines", i, [{}, {i: expanded}]))
    if len(ternaries) >= 2:
        dims.append(Dimension("ternary-all", "lines", 0, [{}, dict(ternaries)]))
    dims += default_case_dims(lines)
    for i, line in enumerate(lines[s:e], s):
        if TYPE_RE.search(line) and DECL_RE.match(line):
            dims.append(Dimension(f"sign-local@{i}", "lines", i,
                                  [{}, {i: TYPE_RE.sub(lambda t: SIGN_PAIRS[t.group(1)], line, 1)}]))
    # A local whose address is taken gets its stack slot when the address is first expanded
    # (call arguments right to left); `volatile` gives it a slot at its declaration instead,
    # which swaps two address-taken locals' offsets (fn_8009D57C).
    for i, line in enumerate(lines[s:e], s):
        m = DECL_RE.match(line)
        if m and "volatile" not in line and not m.group("array") and re.search(rf"&\s*{m.group('name')}\b", fn.body):
            ind = m.group("indent")
            dims.append(Dimension(f"volatile-local@{i}", "lines", i,
                                  [{}, {i: f"{ind}volatile {line[len(ind):]}"}]))
    for i, j in if_blocks(lines)[:MAX_DO_WHILE]:
        ind = IF_RE.match(lines[i]).group("indent")
        dims.append(Dimension(f"do-while@{i}", "lines", i,
                              [{}, {i: f"{ind}do {{\n    {lines[i]}", j: f"    {lines[j]}\n{ind}}} while (0);"}]))
    # Binary dimensions first: within one change count, their few variants run before the
    # (up to MAX_DECLS!) declaration permutations.
    dims.sort(key=lambda d: d.kind == "order")
    return dims, lines


CASE_RE = re.compile(r"^\s*case (-?(?:0x[0-9A-Fa-f]+|\d+))U?:")
DEFAULT_RE = re.compile(r"^(?P<indent>[ \t]*)default:")
MAX_CASE_OPTIONS = 8


def default_case_values(cases: list[int]) -> list[int]:
    """Labels worth adding to a `default:` arm: the gaps between the other cases and the
    values just outside them (0 and 1 first), at most MAX_CASE_OPTIONS."""
    lo, hi = min(cases), max(cases)
    near = [0, 1, -1, lo - 1, lo - 2, hi + 1, hi + 2] + [v for v in range(lo + 1, hi) if hi - lo <= 64]
    out = []
    for v in near:
        if v not in cases and v not in out:
            out.append(v)
    return out[:MAX_CASE_OPTIONS]


def default_case_dims(lines: list[str]) -> list[Dimension]:
    """One dimension per `default:` arm (of a switch whose case labels precede it): option k
    puts `case K:` in front of it."""
    dims, cases = [], []
    for i, line in enumerate(lines):
        if "switch (" in line:
            cases = []
        c = CASE_RE.match(line)
        if c:
            cases.append(int(c[1], 0))
        d = DEFAULT_RE.match(line)
        if d and cases:
            opts = [{}] + [{i: f"{d['indent']}case {v}:\n{line}"} for v in default_case_values(cases)]
            dims.append(Dimension(f"default-case@{i}", "lines", i, opts))
    return dims


def if_blocks(lines: list[str]) -> list[tuple[int, int]]:
    """(first, last) line of each braced `if` statement, `else` chain included."""
    blocks = []
    for i, line in enumerate(lines):
        m = IF_RE.match(line)
        if not m:
            continue
        close = m.group("indent") + "}"
        for j in range(i + 1, len(lines)):
            if not lines[j].startswith(close):
                continue
            rest = lines[j][len(close):].strip()
            if rest.startswith("else"):
                if rest.endswith("{"):
                    continue
                break  # `} else stmt;` without braces: leave it alone
            if not rest:
                blocks.append((i, j))
            break
    return blocks


def sign_param_dims(fn: Function) -> list[Dimension]:
    """One dimension per signed/unsigned integer parameter; options rewrite the signature."""
    dims = []
    for m in TYPE_RE.finditer(fn.signature):
        dims.append(Dimension(f"sign-param@{m.start()}", "param", m.start(), [m.group(1), SIGN_PAIRS[m.group(1)]]))
    return dims


def combos(dims: list[Dimension], max_changes: int):
    """Yield option-index tuples, fewest changed dimensions first, at most max_changes at once."""
    n = len(dims)
    yield (0,) * n
    for size in range(1, min(max_changes, n) + 1):
        for chosen in itertools.combinations(range(n), size):
            for ks in itertools.product(*[range(1, len(dims[i].options)) for i in chosen]):
                c = [0] * n
                for i, k in zip(chosen, ks):
                    c[i] = k
                yield tuple(c)


def count(dims: list[Dimension], max_changes: int) -> int:
    n = len(dims)
    total = 1
    for size in range(1, min(max_changes, n) + 1):
        for chosen in itertools.combinations(range(n), size):
            total += math.prod(len(dims[i].options) - 1 for i in chosen)
    return total


def render(fn: Function, dims: list[Dimension], body_lines: list[str], choice: tuple[int, ...]) -> str:
    lines = list(body_lines)
    signature = fn.signature
    order = None
    for dim, k in zip(dims, choice):
        if not k:
            continue
        if dim.kind == "lines":
            for idx, text in dim.options[k].items():
                lines[idx] = text
        elif dim.kind == "param":  # token lengths are equal in both signs, so offsets stay valid
            signature = signature[:dim.slot] + dim.options[k] + signature[dim.slot + len(dim.options[0]):]
        else:
            order = (dim.slot, dim.options[k])
    if order:
        start, perm = order
        block = lines[start:start + len(perm)]
        lines[start:start + len(perm)] = [block[i] for i in perm]
    head = fn.head.replace(fn.signature, signature, 1)
    return fn.before + head + "\n".join(lines) + fn.tail


def search(name: str, text: str, scorer, *, jobs: int, limit: int, max_changes: int = 2, log=None,
           max_error_run: int = osr.DEFAULT_MAX_ERROR_RUN, timeout: float = 0.0):
    """Score the unmodified function, then its variants fewest-changes first.

    A rewrite option that does not compile on its own is not combined with others: its
    combinations are skipped (counted in `pruned`), since they fail the same way. The
    search stops at the first strict MATCH, after MAX_ERROR_RUN compile errors in a row,
    or after TIMEOUT seconds."""
    fn = find_function(text, name)
    dims, body_lines = build_dimensions(fn)
    dims += sign_param_dims(fn)
    if not dims:
        raise VariantError(f"{name} has no cheap variants (no leading locals, ternary stores or integer types)")
    total = count(dims, max_changes)
    truncated = total > limit
    cap = min(total, limit)
    deadline = (time.monotonic() + timeout) if timeout and timeout > 0 else None
    it = combos(dims, max_changes)
    seed_choice = next(it)
    seed_text = render(fn, dims, body_lines, seed_choice)
    try:
        rep = osr.check_seed(scorer, seed_text)
    except osr.SearchError as e:
        raise VariantError(str(e)) from None
    best = {"score": rep["score"], "changes": [], "text": seed_text, "report": rep}
    if log:
        log(f"[1/{cap}] seed {rep['verdict']} score={rep['score']} "
            f"exact={rep['exact_insns']}/{rep['target_insns']}")
    tried, errors, stopped = 1, 0, None
    broken: set[tuple[int, int]] = set()  # (dimension, option) that fails to compile alone
    pruned = {"n": 0}
    guard = osr.ErrorGuard(max_error_run)

    def viable():
        for c in it:
            if any((i, k) in broken for i, k in enumerate(c) if k):
                pruned["n"] += 1
                continue
            yield c

    remaining = itertools.islice(viable(), max(0, limit - 1))
    with ThreadPoolExecutor(max_workers=max(1, jobs)) as pool:
        while not stopped and not (best["report"].get("returncode") == 0 and best["report"]["verdict"] == "MATCH"):
            if deadline is not None and time.monotonic() >= deadline:
                stopped = f"time limit ({timeout:g}s)"
                break
            batch = list(itertools.islice(remaining, max(1, jobs) * 4))
            if not batch:
                break
            texts = [render(fn, dims, body_lines, c) for c in batch]
            reports = list(pool.map(lambda a: scorer(a[1], a[0]), enumerate(texts, tried)))
            for choice, variant, rep in zip(batch, texts, reports):
                tried += 1
                if guard.add(rep) and not stopped:
                    stopped = f"{guard.run} compile errors in a row"
                if rep.get("verdict") == "ERROR":
                    errors += 1
                    changed = [(i, k) for i, k in enumerate(choice) if k]
                    if len(changed) == 1:
                        broken.add(changed[0])
                    continue
                if rep["score"] < best["score"]:
                    changes = [d.name for d, k in zip(dims, choice) if k]
                    best = {"score": rep["score"], "changes": changes, "text": variant, "report": rep}
                    if log:
                        log(f"[{tried}/{cap}] {rep['verdict']} score={rep['score']} "
                            f"exact={rep['exact_insns']}/{rep['target_insns']} changes={changes or 'none'}")
    return {"total": total, "tried": tried, "errors": errors, "best": best, "pruned": pruned["n"],
            "truncated": truncated, "dimensions": [d.name for d in dims], "stopped": stopped,
            "warning": guard.report(tried)}


# Recognize ordinary column-zero definitions. Mask comments, literals and
# preprocessor lines so their braces cannot terminate a definition.
_SCREEN_TOKENS = re.compile(
    r"""^[ \t]*#(?:[^\n\\]|\\\n|\\[^\n])*|/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'""",
    re.M | re.S,
)
_SCREEN_DEFINITION = re.compile(
    r"^([A-Za-z_][^\n;{}()=]*?\b)([A-Za-z_]\w*)\s*\([^;{}]*\)\s*\{", re.M,
)
_SCREEN_BRACE = re.compile(r"[{}]")
_KEEP_DEFINITION = re.compile(r"\b(?:static|inline|__inline|__inline__|__attribute__)\b")


def screening_source(text: str, name: str) -> str:
    """Replace unrelated external definitions with declarations for provisional scoring."""
    masked = _SCREEN_TOKENS.sub(lambda match: re.sub(r"[^\n]", " ", match[0]), text)
    chunks = []
    end = 0
    for match in _SCREEN_DEFINITION.finditer(masked):
        if match.start() < end:
            continue
        start = match.end() - 1
        depth = 1
        for brace in _SCREEN_BRACE.finditer(masked, match.end()):
            depth += 1 if brace[0] == "{" else -1
            if depth == 0:
                end = brace.end()
                break
        if depth:
            return text
        body = text[start:end]
        if (match[2] != name and not _KEEP_DEFINITION.search(match[1])
                and not re.search(r"^[ 	]*#", body, re.M)):
            chunks.append((start, end, ";" + "\n" * body.count("\n")))
    parts = []
    offset = 0
    for start, end, replacement in chunks:
        parts.extend((text[offset:start], replacement))
        offset = end
    parts.append(text[offset:])
    return "".join(parts)


def screen_search(name, text, full_score, reduced_score, *, finalists, jobs, limit,
                  max_changes, max_error_run, timeout: float = 0.0):
    """Rank reduced builds and choose the winner exclusively from full-unit reports."""
    original = find_function(text, name)
    reduced = find_function(screening_source(text, name), name)
    if original.head != reduced.head or original.body != reduced.body:
        raise VariantError("could not preserve the target definition for reduced screening")
    full = {}
    provisional = {}

    def score_variant(variant, index):
        body = variant[len(original.before):len(variant) - len(original.tail)]
        report = reduced_score(reduced.before + body + reduced.tail, index)
        if report["verdict"] != "ERROR":
            provisional[index] = report, body
        if index == 0 or report["verdict"] == "ERROR":
            report = full_score(variant, index)
            full[index] = report, body
            return report
        # A provisional match may rank first, but cannot stop the search or be written.
        return {**report, "returncode": 3} if report["returncode"] == 0 else report

    result = search(name, text, score_variant, jobs=jobs, limit=limit,
                    max_changes=max_changes, max_error_run=max_error_run, timeout=timeout)
    ranked = sorted(provisional, key=lambda index: (provisional[index][0]["score"], index))
    seen = set()
    selected = []
    for index in ranked:
        report, body = provisional[index]
        signature = json.dumps(report, sort_keys=True)
        if signature in seen:
            continue
        seen.add(signature)
        if index not in full:
            selected.append((index, body))
            if len(selected) == finalists:
                break

    def score_finalist(item):
        index, body = item
        return full_score(original.before + body + original.tail, index)

    with ThreadPoolExecutor(max_workers=max(1, jobs)) as pool:
        for (index, body), report in zip(selected, pool.map(score_finalist, selected)):
            full[index] = report, body

    valid = [(report["score"], index) for index, (report, _) in full.items()
             if report["verdict"] != "ERROR"]
    if valid:
        score, index = min(valid)
        report, body = full[index]
        result["best"] = {"score": score, "text": original.before + body + original.tail, "report": report}
    else:
        result["best"] = None
    disagreements = sum(
        index in provisional and (report.get("score"), report["returncode"]) !=
        (provisional[index][0]["score"], provisional[index][0]["returncode"])
        for index, (report, _) in full.items()
    )
    full_errors = sum(report["verdict"] == "ERROR" for report, _ in full.values())
    result["screen_stats"] = len(full), full_errors, disagreements
    return result


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("name", help="retail function name in symbols.txt (also the C function name)")
    ap.add_argument("source", type=Path, help="C file containing the draft")
    ap.add_argument("-j", "--jobs", type=int, default=None,
                    help="parallel compiles (default: shared jobs.default_jobs())")
    ap.add_argument("--limit", type=int, default=DEFAULT_LIMIT, help="try at most this many variants, fewest changes first (default 2000)")
    ap.add_argument("--max-changes", type=int, default=2,
                    help="change at most this many dimensions at once (default 2)")
    ap.add_argument("-o", "--output", type=Path, help="write the best variant here")
    ap.add_argument("--compiled-symbol", help="passed to score_fn.py")
    ap.add_argument("--compiler", choices=("prodg", "sdk"), help="passed to score_fn.py")
    ap.add_argument("-I", dest="includes", action="append", default=[], help="passed to score_fn.py")
    ap.add_argument("--body", type=Path, metavar="FILE",
                    help="search a draft definition (as for score_fn.py --body) spliced into SOURCE, "
                         "without editing SOURCE")
    ap.add_argument("--dry-run", action="store_true", help="list the dimensions and variant count, then exit")
    ap.add_argument("--max-error-run", type=int, default=osr.DEFAULT_MAX_ERROR_RUN,
                    help=f"stop after this many compile errors in a row (default {osr.DEFAULT_MAX_ERROR_RUN}; 0: never)")
    ap.add_argument("--timeout", type=float, default=DEFAULT_TIMEOUT,
                    help=f"wall-clock limit in seconds (default {DEFAULT_TIMEOUT:g}; 0: no limit)")
    ap.add_argument("--screen-finalists", type=int, metavar="N",
                    help="opt in to reduced ProDG builds, then score up to N distinct finalists "
                         "in the full unit, in addition to the seed and screening errors")
    args = ap.parse_args(argv)
    if args.screen_finalists is not None and (args.screen_finalists < 1 or args.compiler == "sdk"):
        ap.error("--screen-finalists requires a positive count and ProDG")
    jobs = args.jobs if args.jobs is not None else shared_jobs.default_jobs()
    try:
        text = args.source.read_text()
        if args.body:
            from score_fn import splice_body
            with contextlib.redirect_stderr(io.StringIO()):
                text = splice_body(text, args.name, args.body.read_text())
        fn = find_function(text, args.name)
        dims, _ = build_dimensions(fn)
        dims += sign_param_dims(fn)
    except (OSError, VariantError) as e:
        print(f"error: {e}", file=sys.stderr)
        return 2
    total = count(dims, args.max_changes)
    if args.dry_run:
        print(f"{len(dims)} dimension(s), {total} variants: {', '.join(d.name for d in dims) or 'none'}")
        return 0
    cap_note = f" (limit {args.limit}, fewest changes first)" if total > args.limit else ""
    print(f"{len(dims)} dims ({summarize_dims(dims)}), {total} variants{cap_note}")
    extra = ["-I", str(args.source.resolve().parent)]
    for inc in args.includes:
        extra += ["-I", inc]
    if args.compiled_symbol:
        extra += ["--compiled-symbol", args.compiled_symbol]
    compiler = osr.compiler_args(args.compiler, args.source)
    if args.screen_finalists and compiler[:2] == ["--compiler", "sdk"]:
        ap.error("--screen-finalists requires ProDG")
    extra += compiler
    with tempfile.TemporaryDirectory(prefix="variant_search_") as tmp, osr.search_workers(jobs) as workers:
        def scorer(variant, index):
            return osr.score_source(args.name, variant, extra, Path(tmp), index, source="variant_search", workers=workers)
        try:
            if args.screen_finalists:
                def reduced_scorer(variant, index):
                    return osr.score_source(args.name, variant, [*extra, "--no-queue"], Path(tmp), index,
                                            source="variant_search", workers=workers)
                result = screen_search(args.name, text, scorer, reduced_scorer, finalists=args.screen_finalists,
                                       jobs=jobs, limit=args.limit, max_changes=args.max_changes,
                                       max_error_run=args.max_error_run, timeout=args.timeout)
            else:
                def fast_scorer(variant, index):
                    return osr.score_source(args.name, variant, extra, Path(tmp), index, source="variant_search",
                                            workers=workers, reduce=True)

                def run(score):
                    return search(args.name, text, score, jobs=jobs, limit=args.limit,
                                  max_changes=args.max_changes, log=print, max_error_run=args.max_error_run,
                                  timeout=args.timeout)
                result = osr.search_confirmed(run, fast_scorer, scorer)
        except VariantError as e:
            print(f"error: {e}", file=sys.stderr)
            return 2
    best = result["best"]
    osr.print_outcome(result)
    if "screen_stats" in result:
        count_full, full_errors, disagreements = result["screen_stats"]
        print(f"reduced screening: {count_full} full-unit attempts, {full_errors} full-unit errors, "
              f"{disagreements} provisional disagreements")
    if result["pruned"]:
        print(f"skipped {result['pruned']} combinations of rewrites that did not compile alone")
    if best is None:
        print("error: no variant compiled", file=sys.stderr)
        return 2
    out = args.output or ROOT / "work" / "variant_search" / args.name / "best.c"
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(best["text"])
    rep = best["report"]
    rel_out = osr._rel(out)
    if "changes" in best:
        changes = f" changes={best['changes']}" if best["changes"] else " unchanged"
    else:
        changes = ""
    print(f"best: {rep['verdict']} score={best['score']} exact={rep['exact_insns']}/{rep['target_insns']}{changes}")
    print(f"wrote {rel_out}")
    if rep["verdict"] == "MATCH" and rep["returncode"] == 0:
        print("Port it into the unit source, then accept with verify_fn.py --build --strict-symbols.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
