"""Run the unit test modules in parallel: python3 -m tests.run."""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import subprocess
import sys

from tools.jobs import usable_cpus

ROOT = Path(__file__).resolve().parent.parent
SLOW_FIRST = (
    "test_permute_queue.py",
    "test_sprint_finish.py",
    "test_verify_fn.py",
    "test_lsw1_session.py",
    "test_kickoff.py",
    "test_plan.py",
)


def run_file(path: Path) -> subprocess.CompletedProcess[str]:
    target = str(path.relative_to(ROOT)) if path.is_relative_to(ROOT) else str(path)
    return subprocess.run([sys.executable, "-m", "unittest", "-q", target],
                          cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)


def main(argv: list[str] | None = None) -> int:
    args = sys.argv[1:] if argv is None else argv
    files = [Path(arg).resolve() for arg in args] if args else sorted((ROOT / "tests").glob("test_*.py"))
    if not files:
        print("No test modules found.", file=sys.stderr)
        return 1
    rank = {name: i for i, name in enumerate(SLOW_FIRST)}
    files.sort(key=lambda path: (rank.get(path.name, len(SLOW_FIRST)), path.name))
    workers = min(usable_cpus(), len(files))
    with ThreadPoolExecutor(max_workers=workers) as pool:
        failures = [(path, result) for path, result in zip(files, pool.map(run_file, files))
                    if result.returncode]
    for path, result in failures:
        label = path.relative_to(ROOT) if path.is_relative_to(ROOT) else path
        print(f"=== FAILED: {label} (exit {result.returncode}) ===", file=sys.stderr)
        print(result.stdout, end="", file=sys.stderr)
    if failures:
        return 1
    print(f"All {len(files)} test modules passed across {workers} workers.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
