#!/usr/bin/env python3
"""Record bounded, reproducible C-matching experiments using the strict verifier.

Run from any directory. Paths are relative to the repository root. No model is
invoked, no source is restored automatically, and no build flags are changed.
"""
import argparse
from contextlib import contextmanager
from datetime import datetime, timezone
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import time

try:
    from . import opensaga, shared_work
except ImportError:
    import opensaga
    import shared_work


ROOT = Path(__file__).resolve().parent.parent


def score(report):
    """Lower is better; reference/data differences remain failures at 100% code."""
    return [0 if report['verdict'] == 'MATCH' else 1,
            len(report['differences']),
            abs(report['target_insns'] - report['mine_insns']),
            -report['exact_insns'],
            sum(r['status'].startswith('unverified') for r in report['references'])]


def bench_verify(name, report, code, sources, seconds):
    """Log a no-candidate attempt (the checked-in unit through verify_fn.py) to the open bench
    run; score_fn.py logs candidate attempts itself. `src` is the unit's sha256 prefix, which
    the ledger stores in full, so tools/sprint_bench.py reconcile can pair the two."""
    try:
        from . import score_fn
    except ImportError:
        import score_fn
    src = next(iter(sources.values()), {}).get('sha256', '')[:16] or None
    old = os.environ.get('LSW1_BENCH_SOURCE')
    os.environ['LSW1_BENCH_SOURCE'] = 'hillclimb'
    try:
        if code not in (0, 1, 3) or 'verdict' not in report:
            score_fn.bench_note(name, 'ERROR', seconds=seconds, stage='verify', src=src, exit=code,
                                error='verify: ' + str(report.get('error', code)))
        else:
            score_fn.bench_note(name, 'MATCH' if report['verdict'] == 'MATCH' else 'MISMATCH',
                                int(report.get('exact_insns') or 0), int(report.get('target_insns') or 0),
                                seconds=seconds, src=src, exit=code, compiler='build')
    finally:
        if old is None:
            os.environ.pop('LSW1_BENCH_SOURCE', None)
        else:
            os.environ['LSW1_BENCH_SOURCE'] = old


def summarize(attempts, patience):
    best = None
    stale = 0
    for attempt in attempts:
        if attempt['score'] is not None and (best is None or attempt['score'] < best['score']):
            best, stale = attempt, 0
        else:
            stale += 1
    state = 'READY' if not attempts else 'ITERATE'
    if best and best['returncode'] == 0:
        state = 'VERIFIED'
    elif stale >= patience:
        state = 'PARK'
    return {'state': state, 'attempts': len(attempts), 'without_improvement': stale,
            'best_attempt': best['attempt'] if best else None,
            'best_score': best['score'] if best else None}


def plan_check(function, reason=None, targets=None):
    """Whether FUNCTION is in the plan target set (tools/plan.py: this checkout's claimed item,
    else the next item). Off-plan attempts are warned about and recorded, never blocked."""
    if targets is None:
        # Imported by name so plan.py stays out of score_fn's import closure (sweep's cache key):
        # the plan check never changes a score.
        import importlib
        sys.path.insert(0, str(ROOT / 'tools'))
        targets = importlib.import_module('plan').plan_targets(remote=False)
    record = {'item': targets.get('item'), 'in_plan': function in targets.get('functions', [])}
    if targets.get('error'):
        record['error'] = targets['error']
    if not record['in_plan'] and not targets.get('error'):
        record['off_plan'] = True
        if reason:
            record['off_plan_reason'] = reason
        print(f"warning: {function} is not in the plan target set (item {record['item']}); recorded as "
              "off plan" + ('' if reason else '; pass --off-plan REASON to say why'), file=sys.stderr)
    return record


@contextmanager
def lock(directory):
    """One writer per target; never truncate a prior experiment."""
    path = directory / '.lock'
    with path.open('x'):
        try:
            yield
        finally:
            path.unlink()


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('action', choices=['try', 'status'])
    ap.add_argument('function')
    ap.add_argument('--json', action='store_true',
                    help='try: emit the ledger summary and return the verifier exit code '
                         '(human output returns 0 for a recorded mismatch). Status always prints JSON.')
    ap.add_argument('--unit', required=True, help='configured comparison unit, e.g. numath/nuvec')
    ap.add_argument('--source', action='append', default=[],
                    help='snapshot an edited source/header; does not select what is compiled')
    candidate = ap.add_mutually_exclusive_group()
    candidate.add_argument('--candidate', type=Path, help='compile this full candidate unit without editing SOURCE')
    candidate.add_argument('--body', type=Path, help='score this function body in the configured unit without editing it')
    ap.add_argument('--hypothesis', help='one concrete source/codegen hypothesis')
    ap.add_argument('--donor-note', help='reviewed OpenSaga paths and JP PC pair, GC-confirmed facts, rejected differences or lookup limit')
    ap.add_argument('--off-plan', metavar='REASON',
                    help='why this attempt targets a function outside the plan target set (recorded)')
    ap.add_argument('--compiled-symbol')
    ap.add_argument('--ledger',
                    help='candidate ledger (default: the main checkout\'s work/hillclimb, shared by every worktree)')
    ap.add_argument('--patience', type=int, default=8)
    ap.add_argument('--max-attempts', type=int, default=40)
    ap.add_argument('--timeout', type=int, default=120)
    args = ap.parse_args(argv)
    if min(args.patience, args.max_attempts, args.timeout) < 1:
        ap.error('budgets must be positive')
    # Hash identity instead of trusting symbol/unit strings as filesystem paths.
    identity = {'function': args.function, 'unit': args.unit,
                'compiled_symbol': args.compiled_symbol}
    key = hashlib.sha256(json.dumps(identity, sort_keys=True).encode()).hexdigest()[:20]
    # ROOT differs from shared_work.ROOT only in tests, which keep their ledger in the fixture.
    ledger = (Path(args.ledger) if args.ledger
              else shared_work.ledger_dir() if ROOT == shared_work.ROOT else ROOT / 'work' / 'hillclimb')
    directory = ROOT / ledger / key
    if args.action == 'try' and (not (args.source or args.candidate or args.body) or not args.hypothesis):
        ap.error('try requires --source, --candidate or --body, and --hypothesis')
    directory.mkdir(parents=True, exist_ok=True)
    try:
        with lock(directory):
            recorded = [json.loads(p.read_text()) for p in sorted(directory.glob('[0-9]*.json'))]
            environment = {str(p): hashlib.sha256((ROOT / p).read_bytes()).hexdigest()
                           for p in ('configure.py', 'tools/prodg_cc.py', 'tools/verify_fn.py',
                                     'config/GL5E4F/symbols.txt', 'config/GL5E4F/splits.txt')}
            # The ledger is shared by every worktree, whose configure.py, symbols and splits move
            # with main: only attempts scored in this exact context are comparable.
            attempts = [a for a in recorded if a.get('environment') == environment]
            summary = summarize(attempts, args.patience)
            if len(attempts) >= args.max_attempts and summary['state'] != 'VERIFIED':
                summary['state'] = 'PARK'
            summary['other_contexts'] = len(recorded) - len(attempts)
            if args.action == 'status':
                print(json.dumps(dict(identity, **summary, ledger=str(directory),
                                      donor_review=attempts[-1].get('opensaga') if attempts else None), indent=2))
                return 0
            if summary['state'] == 'VERIFIED':
                ap.error('target already verified; inspect ledger for the matching candidate')
            if summary['state'] == 'PARK' or len(attempts) >= args.max_attempts:
                ap.error('configured budget exhausted; inspect ledger, adjust --patience/--max-attempts for further search, or park the target')
            donor = ({'result': 'sdk-not-applicable'} if args.unit.startswith('dolphin/')
                     else opensaga.lookup(args.function))
            previous = attempts[-1].get('opensaga', {}) if attempts else {}
            note = args.donor_note or (previous.get('review_note')
                                      if previous.get('revision') == donor.get('revision') else None)
            if not (note and note.strip()) and donor['result'] == 'no-name-hit':
                # A pinned checkout with no name lead needs no manual review note; record the limit.
                note = (f"auto: no OpenSaga name hit at {donor.get('revision')}; "
                        'renamed equivalents not searched')
            if donor['result'] != 'sdk-not-applicable' and not (note and note.strip()):
                ap.error('game/Nu2 attempts require --donor-note: record inspected OpenSaga paths and JP PC pair, '
                         'GC-confirmed facts/rejected transfers, or the no-hit/unavailable limit; '
                         'run python3 tools/opensaga.py lookup ' + args.function)
            donor['review_note'] = note
            plan_record = plan_check(args.function, args.off_plan)
            sources = {}
            for raw in args.source:
                path = (ROOT / raw).resolve()
                relative = path.relative_to(ROOT)
                data = path.read_bytes()
                sources[str(relative)] = {'sha256': hashlib.sha256(data).hexdigest(),
                                          'text': data.decode()}
            command = [sys.executable, str(ROOT / 'tools/verify_fn.py'), args.function,
                       '--unit', args.unit, '--build', '--strict-symbols', '--json']
            if args.candidate or args.body:
                try:
                    from . import verify_fn as vf, score_fn
                except ImportError:
                    import verify_fn as vf, score_fn
                unit_source = vf.source_for_unit(args.unit)
                if unit_source is None or unit_source.suffix != '.c':
                    ap.error('candidate scoring needs a configured C unit')
                path = (ROOT / (args.candidate or args.body)).resolve()
                candidate_text = path.read_text()
                text = (score_fn.splice_body(unit_source.read_text(),
                        args.compiled_symbol or args.function, candidate_text)
                        if args.body else candidate_text)
                relative = str(unit_source.relative_to(ROOT))
                sources[relative] = {'sha256': hashlib.sha256(text.encode()).hexdigest(), 'text': text}
                command = [sys.executable, str(ROOT / 'tools/score_fn.py'), args.function,
                           str(unit_source if args.body else path), '--json']
                if args.body:
                    command += ['--body', str(path)]
            if args.compiled_symbol:
                command += ['--compiled-symbol', args.compiled_symbol]
            env = dict(os.environ, LSW1_BENCH_SOURCE='hillclimb')
            started = time.monotonic()
            try:
                proc = subprocess.run(command, cwd=ROOT, capture_output=True, text=True,
                                      timeout=args.timeout, env=env)
                output, errors, code = proc.stdout, proc.stderr, proc.returncode
            except subprocess.TimeoutExpired:
                output, errors, code = '', 'verifier timed out', 2
            try:
                report = json.loads(output)
                measured = score(report) if code in (0, 1, 3) else None
            except (ValueError, KeyError, TypeError):
                report, measured, code = {'error': 'invalid verifier output'}, None, 2
            if command[1].endswith('verify_fn.py'):
                bench_verify(args.function, report, code, sources, time.monotonic() - started)
            record = dict(identity, opensaga=donor, attempt=len(recorded) + 1,
                          timestamp=datetime.now(timezone.utc).isoformat(),
                          hypothesis=args.hypothesis, sources=sources, command=command,
                          environment=environment, plan=plan_record,
                          **({'off_plan': True} if plan_record.get('off_plan') else {}),
                          head=subprocess.check_output(['git', 'rev-parse', 'HEAD'], cwd=ROOT, text=True).strip(),
                          returncode=code, score=measured, report=report,
                          stdout=output, stderr=errors)
            with (directory / f'{record["attempt"]:04d}.json').open('x') as stream:
                json.dump(record, stream, indent=2)
                stream.write('\n')
            summary = summarize(attempts + [record], args.patience)
            if args.json:
                print(json.dumps(dict(identity, **summary, ledger=str(directory)), indent=2))
                return code
            if len(attempts) + 1 >= args.max_attempts and summary['state'] != 'VERIFIED':
                summary['state'] = 'PARK'
            if measured is None:
                print(f"{args.function} #{record['attempt']} ERROR · see {directory}/{record['attempt']:04d}.json",
                      file=sys.stderr)
                return code or 2
            print(f"{args.function} #{record['attempt']} {report['verdict']} "
                  f"exact={report['exact_insns']}/{report['target_insns']} score={measured} "
                  f"best=#{summary['best_attempt']} {summary['state']} "
                  f"stale={summary['without_improvement']}/{args.patience}")
            return 0 if code == 1 else code
    except (OSError, ValueError) as exc:
        print(f'error: {exc}', file=sys.stderr)
        return 2


if __name__ == '__main__':
    sys.exit(main())
