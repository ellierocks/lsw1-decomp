"""A fresh worktree reuses the primary checkout's build without writing into it."""
import os
import shutil
import struct
import subprocess
import tempfile
import time
import unittest
from pathlib import Path
from unittest.mock import patch

from tools import seed_build as sb


class DepsLogTests(unittest.TestCase):
    def test_prefix_rewrite_keeps_ids_and_relative_paths(self):
        records = [
            ("path", b"src/a.c", 0xFFFFFFFF),
            ("path", b"/donor/src/a.c", 0xFFFFFFFE),
            ("deps", struct.pack("<iIII", 1, 5, 0, 0)),
        ]
        again = sb.parse_deps(sb.encode_deps(4, records))[1]
        self.assertEqual(again, records)
        rewritten = sb.rewrite_prefix(records, b"/donor", b"/work/new")
        self.assertEqual(rewritten[0][1], b"src/a.c")
        self.assertEqual(rewritten[1], ("path", b"/work/new/src/a.c", 0xFFFFFFFE))
        self.assertEqual(sb.parse_deps(sb.encode_deps(4, rewritten))[1][1][1], b"/work/new/src/a.c")

    def test_real_deps_log_roundtrips(self):
        path = Path.home() / "projects/lsw1-decomp/.ninja_deps"
        if not path.is_file():
            self.skipTest("primary checkout has no deps log")
        data = path.read_bytes()
        version, records = sb.parse_deps(data)
        self.assertEqual(sb.parse_deps(sb.encode_deps(version, records))[1], records)
        old = str(Path.home() / "projects/lsw1-decomp").encode()
        rewritten = sb.rewrite_prefix(records, old, old + b"-wt")
        paths = [rec[1] for rec in rewritten if rec[0] == "path"]
        self.assertTrue(any(p.startswith(old + b"-wt/") for p in paths))
        self.assertFalse(any(p.startswith(old + b"/") for p in paths))


class SeedTests(unittest.TestCase):
    def test_seed_reuses_objects_and_does_not_touch_the_donor(self):
        if not shutil.which("ninja") or not shutil.which("gcc"):
            self.skipTest("needs ninja and gcc")
        env = {**os.environ, "GIT_AUTHOR_NAME": "Test", "GIT_AUTHOR_EMAIL": "test@example.com",
               "GIT_COMMITTER_NAME": "Test", "GIT_COMMITTER_EMAIL": "test@example.com"}
        tmp = Path(tempfile.mkdtemp())
        self.addCleanup(shutil.rmtree, tmp)
        donor = tmp / "donor"
        donor.mkdir()
        subprocess.check_call(["git", "init", "-q"], cwd=donor)
        (donor / "src").mkdir()
        (donor / "src/foo.c").write_text("int foo(void) { return 1; }\n")
        (donor / "build.ninja").write_text(
            "rule cc\n"
            "  command = gcc -nostdinc -c -MD -MF $out.d $in -o $out\n"
            "  depfile = $out.d\n"
            "  deps = gcc\n"
            "build build/GL5E4F/obj/foo.o: cc src/foo.c\n"
            "build build/GL5E4F/main.dol: phony build/GL5E4F/obj/foo.o\n"
            "build build/GL5E4F/report.json: phony build/GL5E4F/obj/foo.o\n")
        subprocess.check_call(["git", "add", "src/foo.c", "build.ninja"], cwd=donor)
        subprocess.check_call(["git", "commit", "-q", "-m", "test: seed fixture"], cwd=donor, env=env)
        subprocess.check_call(["ninja", "build/GL5E4F/obj/foo.o"], cwd=donor)
        (donor / "build/GL5E4F/note.txt").write_bytes(str(donor).encode() + b"/include/x.h\n")
        for name in ("config.json", "main.dol", "report.json"):
            (donor / sb.PRODUCT / name).write_text("{}")
        (donor / "objdiff.json").write_text("{}")
        (donor / "compile_commands.json").write_text("[]")
        before = (donor / "build/GL5E4F/obj/foo.o").read_bytes()
        mtime = (donor / "build/GL5E4F/obj/foo.o").stat().st_mtime_ns
        dest = tmp / "dest"
        subprocess.check_call(["git", "-C", str(donor), "worktree", "add", "--detach", str(dest), "HEAD"])
        with patch.object(sb, "INPUTS", ("src", "build.ninja")):
            store = tmp / "store"
            key, changes = sb.input_keys(donor)
            dest_changes = sb.input_changes(dest)
            self.assertFalse(sb.seed(dest, key, time.time_ns(), dest_changes, store))
            sb.record(donor, key, changes, store)
            # Later work in the donor must not spoil the snapshot.
            (donor / sb.PRODUCT / "strict_verified.json").write_text("{}")
            source = dest / "src/foo.c"
            original_mtime = source.stat().st_mtime_ns
            source.write_text("int foo(void) { return 9; }\n")
            os.utime(source, ns=(original_mtime, original_mtime))
            self.assertFalse(sb.seed(dest, sb.input_keys(dest)[0], time.time_ns(), sb.input_changes(dest), store))
            source.write_text("int foo(void) { return 1; }\n")

            # A damaged snapshot is refused and dropped, and the next build replaces it.
            for damage in ("alias", "missing"):
                saved = store / key / sb.PRODUCT
                if damage == "alias":
                    (saved / "alias.txt").symlink_to(donor / "src/foo.c")
                else:
                    (saved / "obj/foo.o").unlink()
                self.assertFalse(sb.seed(dest, key, time.time_ns(), sb.input_changes(dest), store))
                self.assertFalse((dest / sb.PRODUCT).exists())
                self.assertFalse((store / key).exists())
                sb.record(donor, key, changes, store)
            # Pre-existing bootstrap manifests must not block seeding.
            (dest / "objdiff.json").write_text("stale")
            (dest / ".ninja_log").write_text("# ninja log v7\n")
            dest_key, dest_changes = sb.input_keys(dest)
            self.assertEqual(dest_key, key)
            self.assertFalse(sb.seed(dest, dest_key, time.time_ns(), changes, store))
            self.assertTrue(sb.seed(dest, dest_key, time.time_ns(), dest_changes, store))
            self.assertEqual((dest / "objdiff.json").read_text(), "{}")

        self.assertEqual((donor / "build/GL5E4F/obj/foo.o").read_bytes(), before)
        self.assertEqual((donor / "build/GL5E4F/obj/foo.o").stat().st_mtime_ns, mtime)
        self.assertEqual((donor / "src/foo.c").read_text(), "int foo(void) { return 1; }\n")
        obj = dest / "build/GL5E4F/obj/foo.o"
        self.assertNotEqual(obj.stat().st_ino, (donor / "build/GL5E4F/obj/foo.o").stat().st_ino)
        note = (dest / "build/GL5E4F/note.txt").read_bytes()
        self.assertIn(str(dest).encode(), note)
        self.assertNotIn(str(donor).encode(), note)
        dry = subprocess.run(["ninja", "-n", "build/GL5E4F/obj/foo.o"], cwd=dest,
                             capture_output=True, text=True)
        self.assertIn("no work to do", dry.stdout + dry.stderr, dry.stdout + dry.stderr)
        (dest / "src/foo.c").write_text("int foo(void) { return 2; }\n")
        dirty = subprocess.run(["ninja", "-n", "build/GL5E4F/obj/foo.o"], cwd=dest,
                               capture_output=True, text=True)
        self.assertNotIn("no work to do", dirty.stdout + dirty.stderr)

    def test_replace_prefix_respects_path_boundaries(self):
        data = b'"/tmp/donor" "/tmp/donor/src/a.c" "/tmp/donor-other/src/a.c"'
        got = sb.replace_prefix(data, b"/tmp/donor", b"/tmp/dest")
        self.assertEqual(got, b'"/tmp/dest" "/tmp/dest/src/a.c" "/tmp/donor-other/src/a.c"')

    def test_prepare_skips_silently_when_inputs_are_not_downloaded_yet(self):
        tmp = Path(tempfile.mkdtemp())
        self.addCleanup(shutil.rmtree, tmp)
        with patch.object(sb, "INPUTS", ("missing_tool",)):
            self.assertEqual(sb.main(["--repo", str(tmp), "--prepare"]), 0)

    def test_key_ignores_path_directories_that_hold_no_build_tool(self):
        tmp = Path(tempfile.mkdtemp())
        self.addCleanup(shutil.rmtree, tmp)
        (tmp / "src").mkdir()
        with patch.object(sb, "INPUTS", ("src",)):
            key = sb.input_keys(tmp)[0]
            with patch.dict(os.environ, PATH=f"{tmp}{os.pathsep}{os.environ['PATH']}"):
                self.assertEqual(sb.input_keys(tmp)[0], key)
                (tmp / "ninja").write_text("#!/bin/sh\n")
                (tmp / "ninja").chmod(0o755)
                self.assertNotEqual(sb.input_keys(tmp)[0], key)

    def test_unkeyed_ninja_input_is_rejected_by_record(self):
        if not shutil.which("ninja") or not shutil.which("gcc"):
            self.skipTest("needs ninja and gcc")
        tmp = Path(tempfile.mkdtemp())
        self.addCleanup(shutil.rmtree, tmp)
        (tmp / "src").mkdir()
        (tmp / "extra").mkdir()
        (tmp / "extra/x.h").write_text("#define X 1\n")
        (tmp / "src/foo.c").write_text('#include "../extra/x.h"\nint foo(void) { return X; }\n')
        (tmp / "build.ninja").write_text(
            "rule cc\n"
            "  command = gcc -nostdinc -c -MD -MF $out.d $in -o $out\n"
            "  depfile = $out.d\n"
            "  deps = gcc\n"
            "build build/GL5E4F/obj/foo.o: cc src/foo.c\n"
            "build build/GL5E4F/main.dol: phony build/GL5E4F/obj/foo.o\n"
            "build build/GL5E4F/report.json: phony build/GL5E4F/obj/foo.o\n")
        subprocess.check_call(["ninja", "build/GL5E4F/obj/foo.o"], cwd=tmp)
        for name in ("config.json", "main.dol", "report.json"):
            (tmp / sb.PRODUCT / name).write_text("{}")
        (tmp / "objdiff.json").write_text("{}")
        (tmp / "compile_commands.json").write_text("[]")
        with patch.object(sb, "INPUTS", ("src", "build.ninja")):
            key, changes = sb.input_keys(tmp)
            with self.assertRaisesRegex(ValueError, "unkeyed Ninja input"):
                sb.record(tmp, key, changes, tmp / "store")
        self.assertFalse((tmp / "store").exists())


if __name__ == "__main__":
    unittest.main()
