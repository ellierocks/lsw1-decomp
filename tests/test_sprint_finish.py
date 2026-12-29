import json
import subprocess
import sys
import tempfile
import unittest
import unittest.mock
from pathlib import Path
from tools import sprint_finish
from tools import sprint_metrics as metrics
from tools.sprint_finish import validate_queue, phase, rebase_refusal, merge_main


class SprintFinishTests(unittest.TestCase):
    def test_reverification_is_not_new_progress(self):
        baseline = {"strict_baseline": {"existing": True, "new": False}}
        self.assertEqual(sprint_finish.new_verified_names(
            baseline, {"existing": True, "new": True}), ["new"])
        self.assertEqual(sprint_finish.new_verified_names(baseline, {"existing": True}), [])
        self.assertIsNone(sprint_finish.new_verified_names({}, {"existing": True}))
        self.assertIsNone(sprint_finish.new_verified_names(baseline, {"later_added": True}))

    def test_later_queue_additions_use_the_kickoff_report_snapshot(self):
        baseline = {"strict_baseline": {"queued": False},
                    "matched_names": ["already_matched", "strict_only"]}
        results = {"queued": True, "later_new": True, "already_matched": True,
                   "strict_only": True, "later_failed": False}
        self.assertEqual(sprint_finish.new_verified_names(baseline, results), ["queued", "later_new"])
        # The kickoff queue check wins over the snapshot for a queued name.
        self.assertEqual(sprint_finish.new_verified_names(
            {"strict_baseline": {"x": True}, "matched_names": []}, {"x": True}), [])

    def test_snapshot_records_matched_and_strict_only_names(self):
        report = {"measures": {"matched_functions": 1, "matched_code": 8, "matched_code_percent": 1.0},
                  "units": [{"name": "u", "functions": [
                      {"name": "done", "fuzzy_match_percent": 100, "size": 4},
                      {"name": "strict", "fuzzy_match_percent": 99.5, "size": 4},
                      {"name": "near", "fuzzy_match_percent": 95, "size": 4},
                      {"name": "far", "fuzzy_match_percent": 10, "size": 4}]}]}
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "build" / "GL5E4F" / "report.json"
            path.parent.mkdir(parents=True)
            path.write_text(json.dumps(report))
            with unittest.mock.patch.object(sprint_finish, "ROOT", Path(tmp)), \
                    unittest.mock.patch.object(sprint_finish.strict_gap, "verified",
                                               return_value={"strict"}), \
                    unittest.mock.patch.object(sprint_finish, "run") as run:
                run.return_value = subprocess.CompletedProcess([], 0, "abc\n", "")
                snap = sprint_finish.snapshot()
        self.assertEqual(snap["matched_names"], ["done", "strict"])
        self.assertEqual(snap["strict_only_functions"], 1)

    def test_parks_need_25_distinct_compiled_candidates(self):
        def scores(name, hashes):
            return [{"kind": "score", "t": i, "name": name, "verdict": "MISMATCH", "exact": 1, "target": 9,
                     "codegen": h} for i, h in enumerate(hashes)]
        runs = {"r1": scores("deep", [f"h{i}" for i in range(20)]) + scores("shallow", ["a", "a", "b"]),
                "r2": scores("deep", [f"h{i}" for i in range(15, 30)]),
                "r3": [{"kind": "score", "t": 1, "name": "old", "verdict": "MISMATCH", "exact": 1, "target": 9}]}
        evidence = sprint_finish.park_evidence(["deep", "shallow", "old"], runs)
        self.assertEqual(evidence, {"deep": 30, "shallow": 2, "old": None})
        self.assertEqual(sprint_finish.short_parks(evidence), ["shallow (2)"])
        self.assertEqual(sprint_finish.park_evidence([], runs), {})

    def test_short_handoffs_need_a_reason(self):
        # The aisys-1 pass (PR 169) handed off 7 functions after 2-8 distinct candidates (gap 25).
        aisys = {"AIScriptResolveReferences": 3, "fn_8007E97C": 3, "fn_8007EBD0": 5,
                 "AIScriptProcessorInit": 2, "fn_8007EFA0": 4, "fn_8007F130": 8, "AIScriptProcess": 3}
        refusal = sprint_finish.floor_refusal({}, aisys, None, None)
        self.assertIn("to hand off: AIScriptResolveReferences (3)", refusal)
        self.assertIn("--short-handoff REASON", refusal)
        self.assertIn("AIScriptProcess (3)", refusal)
        self.assertIsNone(sprint_finish.floor_refusal({}, aisys, None, "rate limit at 03:10"))
        # Unattempted or deep handoffs pass; short parks still need --short-park.
        self.assertIsNone(sprint_finish.floor_refusal({}, {"untouched": None, "deep": 25}, None, None))
        refusal = sprint_finish.floor_refusal({"p": 4}, {"d": 4}, None, "time")
        self.assertIn("to park: p (4)", refusal)
        self.assertNotIn("hand off", refusal)
        self.assertNotIn("list them under --deferred", refusal)

    def test_pr52_omitted_candidates_are_rejected(self):
        matched = ['fn_8000556C', 'fn_800034A0', 'fn_800055EC', 'NuFileBeginBlkRead']
        queue = matched + ['NuDatFileOpenSize', 'NuFileSeek', 'NuDatFileSeek',
                           'NuDatFileLoadBufferLsn', 'NuFilePos', 'NuFileClose']
        with self.assertRaisesRegex(ValueError, 'unresolved=.*NuDatFileSeek'):
            validate_queue(queue, matched, [])
        parked = [f'{n}=1/2: register mismatch; next: inspect lifetime' for n in queue[4:]]
        validate_queue(queue, matched, parked)

    def test_cannot_double_count_or_silently_omit_queue(self):
        for queue, matched, parked in [([], ['a'], []), (['a'], ['a', 'a'], []),
                                        (['a'], ['a'], ['a=1/2; next: inspect']),
                                        (['a'], [], ['a=unfinished'])]:
            with self.assertRaises(ValueError):
                validate_queue(queue, matched, parked)

    def test_phase_totals_exclude_paused_waits(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'timing.json'
            phase(path, 'setup', 100)
            phase(path, 'matching', 110)
            phase(path, 'paused', 130)
            phase(path, 'matching', 500)
            state = phase(path, 'finish', 505)
            self.assertEqual(state['seconds'], {'setup': 10, 'matching': 25})

    def test_deferral_needs_no_time_cutoff(self):
        validate_queue(['a', 'b'], ['a'], [], ['b'])
        with self.assertRaises(ValueError):
            validate_queue(['a', 'b'], ['a'], ['b=1/2: regs; next: x'], ['b'])

    def test_fetch_timeout_kills_child_processes(self):
        import time
        from tools.sprint_finish import fetch
        start = time.monotonic()
        self.assertFalse(fetch(0.5, ("sh", "-c", "sleep 30 & wait")))
        self.assertLess(time.monotonic() - start, 5)
        self.assertTrue(fetch(5, ("true",)))

    def test_timing_is_reported_not_budgeted(self):
        from tools.sprint_metrics import timing_report, near_miss
        rep = timing_report({'seconds': {'setup': 10, 'matching': 900}})
        self.assertEqual(rep['active_seconds'], 910)
        self.assertNotIn('finish_due', rep)
        self.assertTrue(near_miss(70, 71))
        self.assertFalse(near_miss(54, 62))
        self.assertFalse(near_miss(71, 71))

    def test_usage_reimport_does_not_double_count_or_invent_cost(self):
        from tools.sprint_metrics import record_usage
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'usage.json'
            record = dict(run_id='run1', model='reported-model', source='provider export',
                          input_tokens=100, cached_input_tokens=80, output_tokens=20)
            record_usage(path, record)
            result = record_usage(path, record)
            self.assertEqual(result['input_tokens'], 100)
            self.assertIsNone(result['cost_usd'])
            record['cached_input_tokens'] = 101
            with self.assertRaises(ValueError):
                record_usage(path, record)


class NewlyCountedTests(unittest.TestCase):
    def test_only_this_runs_functions_newly_counted(self):
        base = {"counted_names": ["old"]}
        snap = {"counted_names": ["old", "promoted", "drift"]}
        # "drift" was counted by a merged main commit, not by this run's functions.
        self.assertEqual(sprint_finish.newly_counted(base, snap, ["old", "promoted", "still_strict_only"]),
                         ["promoted"])
        self.assertIsNone(sprint_finish.newly_counted({}, snap, ["promoted"]))


class DiffAndWorkflowTests(unittest.TestCase):
    def test_defined_functions_skips_prototypes_pointers_and_calls(self):
        text = ('s32 proto(void);\nvoid (*hook)(void);\nstatic int a(void)\n{\n    call(1);\n}\n'
                'struct s *b(int x,\n    int y) {\n    if (x) {\n    }\n}\n')
        self.assertEqual(sprint_finish.defined_functions(text), ['a', 'b'])

    def test_global_functions_skip_static_helpers(self):
        text = ('static inline void *Helper(void *a) {\n    return a;\n}\n'
                'static int b(void)\n{\n}\nvoid c(void) {\n    Helper(0);\n}\n')
        self.assertEqual(sprint_finish.global_functions(text), ['c'])

    def test_global_functions_skip_static_after_other_specifiers(self):
        # PR 98: --matched-from-diff counted a static helper (ForceObjsReady) as matched.
        helpers = ['static inline s32 ForceObjsReady(s32 count)\n{\n}\n',
                   'inline static void a(void) {\n}\n',
                   '__inline static void b(void) {\n}\n',
                   'const static int *c(void) {\n}\n',
                   'asm static void d(OSTime time) {\n}\n',
                   'static __attribute__((unused)) void e(void) {\n}\n',
                   '__attribute__((noinline)) static void f(void) {\n}\n']
        globals_ = ['void staticUser(void) {\n    ForceObjsReady(0);\n}\n',
                    '__attribute__((noinline)) void G(int a) {\n}\n',
                    'inline void H(void) {\n}\n']
        text = ''.join(helpers + globals_)
        self.assertEqual(sprint_finish.global_functions(text), ['staticUser', 'G', 'H'])
        self.assertEqual(sprint_finish.defined_functions(text),
                         ['ForceObjsReady', 'a', 'b', 'c', 'd', 'e', 'f', 'staticUser', 'G', 'H'])

    def test_tool_commits_keep_only_tooling_subjects(self):
        log = 'feat(match): x\nfix(tools): sweep repair\ndocs: y\nfeat(tools): new search\n'
        done = subprocess.CompletedProcess([], 0, log, '')
        with unittest.mock.patch.object(sprint_finish, 'run', return_value=done):
            self.assertEqual(sprint_finish.tool_commits('base'),
                             ['fix(tools): sweep repair', 'feat(tools): new search'])


class IdleAwareTimingTests(unittest.TestCase):
    def setUp(self):
        self.dir = tempfile.TemporaryDirectory()
        self.addCleanup(self.dir.cleanup)
        self.path = Path(self.dir.name) / 'timing.json'

    def test_long_gap_counts_only_up_to_cap(self):
        phase(self.path, 'matching', 0)
        metrics.record_activity(self.path, 600)           # 10 min gap: fully active
        metrics.record_activity(self.path, 600 + 36000)   # 10 h stall: capped at 15 min
        phase(self.path, 'tooling', 36000 + 600 + 60)
        report = metrics.timing_report(phase(self.path, 'paused', 36000 + 600 + 120))
        self.assertEqual(report['active_seconds'], 600 + 900 + 60 + 60)
        self.assertEqual(report['wall_seconds'], 36000 + 600 + 60 + 60)
        self.assertEqual(report['phases']['matching'], 600 + 900 + 60)
        self.assertEqual(report['idle_excluded_seconds'], 36000 - 900)
        self.assertEqual(report['idle_cap_seconds'], 900)

    def test_switching_phase_after_a_stall_is_capped_too(self):
        phase(self.path, 'matching', 0)
        state = phase(self.path, 'tooling', 99383)
        self.assertEqual(state['seconds'], {'matching': 900})
        self.assertEqual(state['wall'], {'matching': 99383})

    def test_cap_from_flag_env_and_saved_state(self):
        self.assertEqual(metrics.idle_cap(environ={}), 900)
        self.assertEqual(metrics.idle_cap(environ={'LSW1_IDLE_CAP': '60'}), 60)
        self.assertEqual(metrics.idle_cap(30, environ={'LSW1_IDLE_CAP': '60'}), 30)
        self.assertEqual(metrics.idle_cap(environ={}, state={'idle_cap': 120}), 120)
        with self.assertRaises(ValueError):
            metrics.idle_cap(0)
        phase(self.path, 'matching', 0, cap=60)
        state = phase(self.path, 'paused', 1000)
        self.assertEqual(state['seconds']['matching'], 60)

    def test_paused_stays_paused_and_ignores_activity(self):
        phase(self.path, 'matching', 0)
        phase(self.path, 'paused', 100)
        self.assertIsNone(metrics.record_activity(self.path, 50000))
        state = phase(self.path, 'matching', 90000)
        self.assertEqual(state['seconds'], {'matching': 100})

    def test_legacy_state_without_wall_fields_is_kept(self):
        self.path.write_text(json.dumps({'seconds': {'setup': 10}, 'active': 'matching', 'since': 100}))
        state = phase(self.path, 'paused', 160)
        self.assertEqual(state['seconds'], {'setup': 10, 'matching': 60})
        self.assertEqual(state['wall'], {'setup': 10, 'matching': 60})
        report = metrics.timing_report({'seconds': {'setup': 10}})
        self.assertEqual(report['wall_seconds'], 10)
        self.assertEqual(report['active_seconds'], 10)

    def test_backwards_clock_is_rejected(self):
        phase(self.path, 'matching', 100)
        with self.assertRaises(ValueError):
            phase(self.path, 'tooling', 50)


class QueueTests(unittest.TestCase):
    def test_queue_add_appends_missing_and_dedupes(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'baseline.json'
            self.assertIsNone(metrics.queue_add(path, ['x']))
            self.assertFalse(path.exists())
            path.write_text(json.dumps({'queue': ['a', 'b', 'a'], 'functions': 3}))
            self.assertEqual(metrics.queue_add(path, ['b', 'c', 'c', 'd']), ['c', 'd'])
            saved = json.loads(path.read_text())
            self.assertEqual(saved['queue'], ['a', 'b', 'c', 'd'])
            self.assertEqual(saved['functions'], 3)
            self.assertEqual(metrics.queue_add(path, ['a']), [])

    def test_queue_flag_tolerates_duplicates_but_unresolved_still_fails(self):
        validate_queue(['a', 'b', 'a'], ['a'], ['b=1/2: regs; next: x'])
        with self.assertRaisesRegex(ValueError, 'unresolved=.*b'):
            validate_queue(['a', 'b', 'a'], ['a'], [])
        with self.assertRaisesRegex(ValueError, 'outside queue=.*z'):
            validate_queue(['a'], ['a', 'z'], [])

    def test_prior_matches_leave_the_queue_unless_named(self):
        from tools.sprint_finish import drop_prior_matches
        queue, dropped = drop_prior_matches(['new', 'old', 'parked', 'again'], {'new', 'parked', 'again'},
                                            {'old', 'again'})
        self.assertEqual((queue, dropped), (['new', 'parked', 'again'], ['old']))
        validate_queue(queue, ['new', 'again'], ['parked=1/2: regs; next: x'])

    def test_source_paths_cover_every_unit_of_an_item(self):
        from tools.sprint_finish import source_paths
        with tempfile.TemporaryDirectory() as directory:
            a, b = Path(directory) / 'a.c', Path(directory) / 'b.c'
            a.write_text('')
            b.write_text('')
            self.assertEqual(source_paths([str(a), str(b)], 'save'), [str(a), str(b)])
            self.assertEqual(source_paths([], str(a)), [str(a)])
            self.assertEqual(source_paths([], 'save (two units)'), [])
            self.assertIsNone(source_paths([str(a), str(Path(directory) / 'gone.c')], None))

    def test_prior_matches_drop_across_sources_without_matched_from_diff(self):
        # A regression scan of two units queues their old matches; finish drops them from
        # every --source, even when the matches are listed by hand.
        prior = {'saveload': {'old_a', 'shared'}, 'apisave': {'old_b'}}
        with unittest.mock.patch.object(sprint_finish, 'defined_at_base', side_effect=lambda u: prior[u]), \
             unittest.mock.patch.object(sprint_finish, 'source_paths', return_value=['saveload', 'apisave']), \
             unittest.mock.patch.object(sprint_finish, 'BASELINE') as base, \
             unittest.mock.patch.object(sprint_finish, 'validate_queue', side_effect=ValueError('stop')) as check:
            base.is_file.return_value = True
            base.read_text.return_value = json.dumps({'queue': ['new', 'old_a', 'old_b', 'shared']})
            self.assertEqual(sprint_finish.main(['new', 'shared', '--unit', 'save',
                                                 '--source', 'saveload', '--source', 'apisave']), 2)
        self.assertEqual(check.call_args.args[0], ['new', 'shared'])

    def test_score_fn_adds_scored_function(self):
        from tools import score_fn
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'baseline.json'
            path.write_text(json.dumps({'queue': ['a']}))
            score_fn.note_queue('fn_new', path)
            score_fn.note_queue('a', path)
            self.assertEqual(json.loads(path.read_text())['queue'], ['a', 'fn_new'])
            score_fn.note_queue('b', Path(directory) / 'missing.json')
            self.assertFalse((Path(directory) / 'missing.json').exists())


class BaselineTimerTests(unittest.TestCase):
    def test_baseline_moves_setup_timer_to_matching(self):
        from unittest import mock
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            timing = root / 'work' / 'sprint_timing.json'
            timing.parent.mkdir()
            phase(timing, 'setup')
            snap = {'functions': 1, 'code': 2, 'strict_only_functions': 0}
            with mock.patch.object(sprint_finish, 'ROOT', root), \
                    mock.patch.object(sprint_finish, 'BASELINE', root / 'work' / 'sprint_baseline.json'), \
                    mock.patch.object(sprint_finish.retail_report, 'problem', return_value=None), \
                    mock.patch.object(sprint_finish, 'snapshot', return_value=snap), \
                    mock.patch.object(sprint_finish, 'verify', return_value=False), \
                    mock.patch('sys.stdout'):
                self.assertEqual(sprint_finish.main(['--baseline', '--allow-behind', '--queue', 'a']), 0)
            self.assertEqual(json.loads(timing.read_text())['active'], 'matching')


class MergeModeTests(unittest.TestCase):
    def git(self, cwd, *args):
        subprocess.run(['git', '-C', str(cwd), '-c', 'user.name=t', '-c', 'user.email=t@t',
                        '-c', 'commit.gpgsign=false', '-c', 'core.hooksPath=/dev/null', *args], check=True, capture_output=True)

    def setUp(self):
        self.dir = tempfile.TemporaryDirectory()
        self.addCleanup(self.dir.cleanup)
        root = Path(self.dir.name)
        self.origin, self.work = root / 'origin.git', root / 'work'
        subprocess.run(['git', 'init', '-q', '--bare', '-b', 'main', str(self.origin)], check=True)
        subprocess.run(['git', 'clone', '-q', str(self.origin), str(self.work)], check=True, capture_output=True)
        # merge_main() runs plain git, so the clone needs its own identity (CI has none).
        for key, value in [('user.name', 't'), ('user.email', 't@t'), ('commit.gpgsign', 'false'),
                           ('core.hooksPath', '/dev/null')]:
            subprocess.run(['git', '-C', str(self.work), 'config', key, value], check=True)
        (self.work / 'f').write_text('1\n')
        self.git(self.work, 'add', 'f')
        self.git(self.work, 'commit', '-qm', 'base')
        self.git(self.work, 'push', '-q', 'origin', 'HEAD:main')
        self.git(self.work, 'checkout', '-qb', 'feature')
        old = sprint_finish.ROOT
        sprint_finish.ROOT = self.work
        self.addCleanup(setattr, sprint_finish, 'ROOT', old)

    def commit(self, name, text='x\n'):
        (self.work / name).write_text(text)
        self.git(self.work, 'add', name)
        self.git(self.work, 'commit', '-qm', name)

    def test_unpushed_commits_may_be_rebased(self):
        self.commit('a')
        self.git(self.work, 'fetch', '-q', 'origin')
        self.assertEqual(sprint_finish.pushed_commits(), [])
        self.assertIsNone(rebase_refusal(sprint_finish.pushed_commits()))

    def test_pushed_commits_refuse_rebase_and_name_merge(self):
        self.commit('a')
        self.git(self.work, 'push', '-q', 'origin', 'feature')
        self.commit('b')            # local-only commit on top does not make the pushed one safe
        pushed = sprint_finish.pushed_commits()
        self.assertEqual(len(pushed), 1)
        message = rebase_refusal(pushed)
        self.assertIn('--merge', message)
        self.assertIn('force push', message)

    def test_merge_brings_in_main_without_rewriting(self):
        self.commit('a')
        self.git(self.work, 'push', '-q', 'origin', 'feature')
        before = subprocess.run(['git', '-C', str(self.work), 'rev-parse', 'HEAD'], capture_output=True, text=True).stdout.strip()
        other = Path(self.dir.name) / 'other'
        subprocess.run(['git', 'clone', '-q', str(self.origin), str(other)], check=True, capture_output=True)
        (other / 'g').write_text('g\n')
        self.git(other, 'add', 'g')
        self.git(other, 'commit', '-qm', 'drift')
        self.git(other, 'push', '-q', 'origin', 'HEAD:main')
        self.assertEqual(merge_main(), (True, ''))
        self.assertTrue((self.work / 'g').exists())
        ancestor = subprocess.run(['git', '-C', str(self.work), 'merge-base', '--is-ancestor', before, 'HEAD'])
        self.assertEqual(ancestor.returncode, 0)

    def test_merge_conflict_aborts_cleanly(self):
        self.commit('f', 'mine\n')
        other = Path(self.dir.name) / 'other'
        subprocess.run(['git', 'clone', '-q', str(self.origin), str(other)], check=True, capture_output=True)
        (other / 'f').write_text('theirs\n')
        self.git(other, 'add', 'f')
        self.git(other, 'commit', '-qm', 'conflict')
        self.git(other, 'push', '-q', 'origin', 'HEAD:main')
        ok, why = merge_main()
        self.assertFalse(ok)
        self.assertIn('aborted', why)
        self.assertEqual((self.work / 'f').read_text(), 'mine\n')
        self.assertFalse((self.work / '.git' / 'MERGE_HEAD').exists())
        status = subprocess.run(['git', '-C', str(self.work), 'status', '--porcelain'], capture_output=True, text=True).stdout
        self.assertEqual(status, '')


class ProvenanceTests(unittest.TestCase):
    def test_each_verified_function_says_how_it_was_won(self):
        events = [{"kind": "score", "name": "a", "verdict": "MATCH", "target": 4, "source": "replay", "t": 1},
                  {"kind": "score", "name": "b", "verdict": "MATCH", "target": 4, "source": "hillclimb", "t": 2},
                  {"kind": "score", "name": "b", "verdict": "MATCH", "target": 4, "source": "sweep", "t": 3}]
        results = {"a": True, "b": True, "c": True, "old": True, "bad": False}
        self.assertEqual(sprint_finish.verification_provenance(results, ["a", "b", "c"], events),
                         {"a": "automated", "b": "manual", "c": "unlogged", "old": "pre-existing", "bad": "failed"})


class ZeroArgFinishTests(unittest.TestCase):
    def _make_repo(self, tmp: Path):
        def git(*args):
            subprocess.run(['git', '-C', str(tmp), '-c', 'user.name=t', '-c', 'user.email=t@t',
                            '-c', 'commit.gpgsign=false', '-c', 'core.hooksPath=/dev/null', *args],
                           check=True, capture_output=True)
        git('init', '-q', '-b', 'main')
        (tmp / 'src').mkdir()
        (tmp / 'src' / 'u.c').write_text('void old_fn(void) {}\n')
        (tmp / 'config').mkdir()
        (tmp / 'config' / 'plan.toml').write_text('revision = 1\n')
        git('add', '.')
        git('commit', '-qm', 'init')
        git('update-ref', 'refs/remotes/origin/main', 'HEAD')
        git('checkout', '-qb', 'feat')
        (tmp / 'build' / 'GL5E4F').mkdir(parents=True)
        (tmp / 'work').mkdir()
        return git

    def _write_report(self, tmp: Path, fns: list[dict], code: int = 100, data: int = 200, secs: list[dict] | None = None):
        report = {
            "measures": {
                "matched_functions": sum(1 for f in fns if (f.get("fuzzy_match_percent") or 0) >= 100),
                "matched_code": code,
                "matched_code_percent": 10.0,
                "matched_data": data,
                "matched_data_percent": 20.0,
            },
            "units": [{"name": "main/u", "functions": fns, "sections": secs or []}],
        }
        (tmp / 'build' / 'GL5E4F' / 'report.json').write_text(json.dumps(report))

    def test_zero_arg_code_sprint_infers_unit_queue_matched_parked_and_deferred(self):
        import io, contextlib
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            self._make_repo(root)
            (root / 'src' / 'u.c').write_text('void old_fn(void) {}\nvoid fn_ok(void) {}\n')
            (root / 'config' / 'plan.toml').write_text(
                'revision = 1\n\n[[parked]]\nfunction = "fn_park"\n'
                'reason = "Best 10/12: mismatch. Next: try inline"\ncandidates = 30\n'
            )
            queue = ['fn_ok', 'fn_park', 'd1', 'd2', 'd3', 'd4', 'd5', 'd6', 'd7']
            baseline = {
                "lane": "plan", "item": "frame", "unit": None,
                "functions": 1, "code": 100, "code_percent": 10.0,
                "data": 200, "data_percent": 20.0,
                "strict_only_functions": 0, "strict_only_bytes": 0,
                "matched_names": ["old_fn"], "counted_names": ["old_fn"],
                "counted_sections": [], "dol_sha1": None, "head": "abc",
                "queue": queue,
                "strict_baseline": {n: False for n in queue},
            }
            (root / 'work' / 'sprint_baseline.json').write_text(json.dumps(baseline))
            self._write_report(root, [
                {"name": "old_fn", "fuzzy_match_percent": 100, "size": 4},
                {"name": "fn_ok", "fuzzy_match_percent": 100, "size": 16},
            ], code=116, data=200)

            out = io.StringIO()
            err = io.StringIO()
            with unittest.mock.patch.object(sprint_finish, 'ROOT', root), \
                    unittest.mock.patch.object(sprint_finish, 'BASELINE', root / 'work' / 'sprint_baseline.json'), \
                    unittest.mock.patch.object(sprint_finish, 'DOL', root / 'build' / 'GL5E4F' / 'main.dol'), \
                    unittest.mock.patch.object(sprint_finish, 'ORIG_DOL', root / 'orig' / 'main.dol'), \
                    unittest.mock.patch.object(sprint_finish, 'build_is_fresh', return_value=True), \
                    unittest.mock.patch.object(sprint_finish, 'verify', return_value=True), \
                    unittest.mock.patch.object(sprint_finish.strict_gap, 'verified', return_value=set()), \
                    unittest.mock.patch.object(sprint_finish, 'park_evidence', side_effect=[{'fn_park': 30}, {f'd{i}': None for i in range(1, 8)}]), \
                    unittest.mock.patch.object(sprint_finish, 'check_plan_validate', return_value={"skipped": False, "ok": True, "warnings": []}), \
                    unittest.mock.patch('sprint_bench.load', return_value=[]), \
                    unittest.mock.patch('sprint_bench.finish', return_value=root / 'bench.json') as bench_fin, \
                    unittest.mock.patch('plan.finish_claims', return_value=['frame']) as claim_fin, \
                    unittest.mock.patch('plan.unpark_functions', return_value=[]), \
                    contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
                rc = sprint_finish.main([])
            self.assertEqual(rc, 0, err.getvalue())
            text = out.getvalue()
            self.assertIn('PASS: `frame` (1 matched, 1 parked, 7 deferred; build reused', text)
            self.assertIn('| fn_ok | VERIFIED |', text)
            self.assertIn('| fn_park | parked Best 10/12', text)
            self.assertIn('+2 more omitted, pass `--full` to list all', text)
            self.assertIn('- Gates:', text)
            bench_fin.assert_called_once()
            claim_fin.assert_called_once()

    def test_zero_arg_data_sprint_with_empty_queue_succeeds_and_reports_data_delta(self):
        import io, contextlib
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            self._make_repo(root)
            baseline = {
                "lane": "plan", "item": "rodata", "unit": None,
                "functions": 1, "code": 100, "code_percent": 10.0,
                "data": 200, "data_percent": 20.0,
                "strict_only_functions": 0, "strict_only_bytes": 0,
                "matched_names": ["old_fn"], "counted_names": ["old_fn"],
                "counted_sections": [], "dol_sha1": None, "head": "abc",
                "queue": [], "strict_baseline": {},
            }
            (root / 'work' / 'sprint_baseline.json').write_text(json.dumps(baseline))
            self._write_report(root, [{"name": "old_fn", "fuzzy_match_percent": 100, "size": 4}],
                               code=100, data=520,
                               secs=[{"name": ".rodata", "size": 320, "fuzzy_match_percent": 100.0}])
            out, err = io.StringIO(), io.StringIO()
            with unittest.mock.patch.object(sprint_finish, 'ROOT', root), \
                    unittest.mock.patch.object(sprint_finish, 'BASELINE', root / 'work' / 'sprint_baseline.json'), \
                    unittest.mock.patch.object(sprint_finish, 'DOL', root / 'build' / 'GL5E4F' / 'main.dol'), \
                    unittest.mock.patch.object(sprint_finish, 'ORIG_DOL', root / 'orig' / 'main.dol'), \
                    unittest.mock.patch.object(sprint_finish, 'build_is_fresh', return_value=True), \
                    unittest.mock.patch.object(sprint_finish.strict_gap, 'verified', return_value=set()), \
                    unittest.mock.patch.object(sprint_finish, 'check_plan_validate', return_value={"skipped": False, "ok": True, "warnings": []}), \
                    unittest.mock.patch('sprint_bench.load', return_value=[]), \
                    unittest.mock.patch('sprint_bench.finish', return_value=root / 'bench.json') as bench_fin, \
                    unittest.mock.patch('plan.finish_claims', return_value=['rodata']), \
                    contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
                rc = sprint_finish.main([])
            self.assertEqual(rc, 0, err.getvalue())
            self.assertIn('data 200 → 520 B (+320 B)', out.getvalue())
            self.assertEqual(bench_fin.call_args.args[0]["data_bytes_delta"], 320)

    def test_zero_arg_still_enforces_hypothesis_floor_and_names_exact_command(self):
        import io, contextlib
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            self._make_repo(root)
            baseline = {
                "lane": "plan", "item": "frame", "unit": None,
                "functions": 1, "code": 100, "code_percent": 10.0,
                "strict_only_functions": 0, "strict_only_bytes": 0,
                "matched_names": ["old_fn"], "counted_names": ["old_fn"],
                "dol_sha1": None, "head": "abc",
                "queue": ["fn_half"], "strict_baseline": {"fn_half": False},
            }
            (root / 'work' / 'sprint_baseline.json').write_text(json.dumps(baseline))
            err = io.StringIO()
            with unittest.mock.patch.object(sprint_finish, 'ROOT', root), \
                    unittest.mock.patch.object(sprint_finish, 'BASELINE', root / 'work' / 'sprint_baseline.json'), \
                    unittest.mock.patch.object(sprint_finish, 'park_evidence', side_effect=[{}, {'fn_half': 7}]), \
                    contextlib.redirect_stderr(err):
                rc = sprint_finish.main([])
            self.assertEqual(rc, 2)
            self.assertIn('python3 tools/sprint_finish.py --short-handoff REASON', err.getvalue())
            self.assertIn('fn_half (7)', err.getvalue())

    def test_missing_baseline_and_no_args_names_exact_commands(self):
        import io, contextlib
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            self._make_repo(root)
            err = io.StringIO()
            with unittest.mock.patch.object(sprint_finish, 'ROOT', root), \
                    unittest.mock.patch.object(sprint_finish, 'BASELINE', root / 'work' / 'sprint_baseline.json'), \
                    contextlib.redirect_stderr(err):
                with self.assertRaises(SystemExit) as cm:
                    sprint_finish.main([])
            self.assertEqual(cm.exception.code, 2)
            self.assertIn('python3 tools/kickoff.py --start --item next --model MODEL', err.getvalue())

    def test_regression_gate_catches_dropped_function_or_section_with_omitted_fuzzy_key(self):
        base = {"counted_names": ["fn_a", "fn_b"], "counted_sections": ["u:.rodata"]}
        report = {"units": [{"name": "main/u",
                             "functions": [{"name": "fn_a", "fuzzy_match_percent": 100.0},
                                           {"name": "fn_b"}],  # omitted fuzzy_match_percent == 0%
                             "sections": [{"name": ".rodata"}]}]}  # omitted fuzzy_match_percent == 0%
        reg = sprint_finish.check_regressions(base, report)
        self.assertFalse(reg["ok"])
        self.assertEqual(reg["functions"], ["fn_b (0.0%)"])
        self.assertEqual(reg["sections"], ["u:.rodata (0.0%)"])

    def test_failed_gate_does_not_close_bench_or_claim(self):
        import io, contextlib
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            self._make_repo(root)
            (root / 'src' / 'u.c').write_text('void old_fn(void) {}\nvoid fn_bad(void) {}\n')
            baseline = {
                "lane": "plan", "item": "frame", "unit": None,
                "functions": 1, "code": 100, "code_percent": 10.0,
                "strict_only_functions": 0, "strict_only_bytes": 0,
                "matched_names": ["old_fn"], "counted_names": ["old_fn"],
                "dol_sha1": None, "head": "abc",
                "queue": ["fn_bad"], "strict_baseline": {"fn_bad": False},
            }
            (root / 'work' / 'sprint_baseline.json').write_text(json.dumps(baseline))
            self._write_report(root, [{"name": "old_fn", "fuzzy_match_percent": 100, "size": 4}])
            out, err = io.StringIO(), io.StringIO()
            with unittest.mock.patch.object(sprint_finish, 'ROOT', root), \
                    unittest.mock.patch.object(sprint_finish, 'BASELINE', root / 'work' / 'sprint_baseline.json'), \
                    unittest.mock.patch.object(sprint_finish, 'DOL', root / 'build' / 'GL5E4F' / 'main.dol'), \
                    unittest.mock.patch.object(sprint_finish, 'ORIG_DOL', root / 'orig' / 'main.dol'), \
                    unittest.mock.patch.object(sprint_finish, 'build_is_fresh', return_value=True), \
                    unittest.mock.patch.object(sprint_finish, 'verify', return_value=False), \
                    unittest.mock.patch.object(sprint_finish.strict_gap, 'verified', return_value=set()), \
                    unittest.mock.patch.object(sprint_finish, 'check_plan_validate', return_value={"skipped": False, "ok": True, "warnings": []}), \
                    unittest.mock.patch('sprint_bench.load', return_value=[]), \
                    unittest.mock.patch('sprint_bench.finish') as bench_fin, \
                    unittest.mock.patch('plan.finish_claims') as claim_fin, \
                    contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
                rc = sprint_finish.main([])
            self.assertEqual(rc, 1)
            bench_fin.assert_not_called()
            claim_fin.assert_not_called()

    def test_validate_queue_accepts_capitalized_next_from_plan_toml(self):
        validate_queue(['a'], [], ['a=Best 10/12: mismatch. Next: inspect loop'])

    def test_git_origin_help_exits_zero(self):
        res = subprocess.run([sys.executable, str(Path(sprint_finish.__file__).with_name('git_origin.py')), '--help'],
                             capture_output=True, text=True)
        self.assertEqual(res.returncode, 0)
        self.assertIn('usage: git_origin.py', res.stdout)

    def test_parallel_post_build_gates_populates_strict_gap_cache(self):
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            self._make_repo(root)
            self._write_report(root, [
                {"name": "old_fn", "fuzzy_match_percent": 100.0, "size": 4},
                {"name": "gap_a", "fuzzy_match_percent": 95.0, "size": 16},
                {"name": "gap_b", "fuzzy_match_percent": 92.0, "size": 12},
            ], code=100, data=200)
            # Mock verify & strict_gap.inspect in-process (workers=1 exercises cache + gate integration cleanly)
            with unittest.mock.patch.object(sprint_finish, 'ROOT', root), \
                    unittest.mock.patch.object(sprint_finish, 'DOL', root / 'build' / 'GL5E4F' / 'main.dol'), \
                    unittest.mock.patch.object(sprint_finish, 'ORIG_DOL', root / 'orig' / 'main.dol'), \
                    unittest.mock.patch.object(sprint_finish, 'verify', return_value=True), \
                    unittest.mock.patch.object(sprint_finish.strict_gap, 'inspect', return_value=(True, None)), \
                    unittest.mock.patch.object(sprint_finish, 'check_plan_validate', return_value={"skipped": False, "ok": True, "warnings": []}):
                out = sprint_finish.run_post_build_gates(['old_fn'], [], None, False, workers=1)
            self.assertEqual(out["results"], {"old_fn": True})
            self.assertEqual(out["snap"]["strict_only_functions"], 2)
            self.assertEqual(out["snap"]["strict_only_bytes"], 28)
            self.assertTrue(out["plan"]["ok"])
            self.assertTrue(out["regressions"]["ok"])
