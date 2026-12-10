"""Exercise the example copier as a relocated installation, without Geant4."""

import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest


HELPER = Path(__file__).resolve().parents[1] / "bin" / "gemc-example"


class ExampleCopyTest(unittest.TestCase):
    def setUp(self):
        self.temporary = tempfile.TemporaryDirectory()
        self.addCleanup(self.temporary.cleanup)
        self.root = Path(self.temporary.name)
        self.prefix = self.root / "installed gemc"
        self.helper = self.prefix / "bin" / "gemc-example"
        self.helper.parent.mkdir(parents=True)
        shutil.copy2(HELPER, self.helper)
        self.source = self.prefix / "examples" / "basic" / "b1"
        self.source.mkdir(parents=True)
        (self.source / "b1.py").write_text("# geometry\n")
        (self.source / "b1.py").chmod(0o755)
        (self.source / "meshes").mkdir()
        (self.source / "meshes" / "shape.stl").write_bytes(b"mesh contents")
        self.work = self.root / "working directory"
        self.work.mkdir()

    def run_helper(self, *args):
        # A stale GEMC_HOME must not override the installation containing the helper.
        return subprocess.run(
            [sys.executable, str(self.helper), *args], cwd=self.work,
            env={**os.environ, "GEMC_HOME": str(self.root / "wrong installation")},
            text=True, capture_output=True,
        )

    def test_list_and_copy_nested_files_and_permissions(self):
        result = self.run_helper("--list")
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(result.stdout, "basic/b1\n")
        self.assertFalse((self.work / "b1").exists())
        result = self.run_helper("basic/b1")
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual((self.work / "b1" / "meshes" / "shape.stl").read_bytes(), b"mesh contents")
        self.assertEqual((self.work / "b1" / "b1.py").stat().st_mode & 0o777, 0o755)

    def test_yaml_only_example_and_nonexample_directories(self):
        yaml_example = self.prefix / "examples" / "fields" / "constant"
        yaml_example.mkdir(parents=True)
        (yaml_example / "constant.yaml").write_text("n: 10\n")
        (self.prefix / "examples" / "basic" / "empty").mkdir()
        self.assertEqual(self.run_helper("--list").stdout, "basic/b1\nfields/constant\n")
        self.assertEqual(self.run_helper("fields/constant").returncode, 0)

    def test_existing_directory_is_unchanged(self):
        destination = self.work / "b1"
        destination.mkdir()
        sentinel = destination / "b1.py"
        sentinel.write_text("my edits\n")
        result = self.run_helper("basic/b1")
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("destination already exists", result.stderr)
        self.assertEqual(sentinel.read_text(), "my edits\n")
        self.assertFalse((destination / "meshes").exists())

    def test_existing_file_and_dangling_symlink_are_unchanged(self):
        destination = self.work / "b1"
        destination.write_text("keep me")
        self.assertNotEqual(self.run_helper("basic/b1").returncode, 0)
        self.assertEqual(destination.read_text(), "keep me")
        destination.unlink()
        destination.symlink_to(self.work / "missing")
        self.assertNotEqual(self.run_helper("basic/b1").returncode, 0)
        self.assertTrue(destination.is_symlink())

    def test_unknown_and_traversal_paths_fail_without_copying(self):
        for name in ("basic/missing", "../bin", str(self.source), "basic/b1/../../bin"):
            with self.subTest(name=name):
                result = self.run_helper(name)
                self.assertNotEqual(result.returncode, 0)
                self.assertIn("unknown example", result.stderr)
        self.assertEqual(list(self.work.iterdir()), [])

    def test_relocation_and_symlink_invocation(self):
        relocated = self.root / "relocated gemc"
        self.prefix.rename(relocated)
        link = self.root / "gemc-example"
        link.symlink_to(relocated / "bin" / "gemc-example")
        self.helper = link
        result = self.run_helper("basic/b1")
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertTrue((self.work / "b1" / "b1.py").is_file())

    def test_missing_installation_and_invalid_arguments(self):
        for args in ((), ("--list", "basic/b1")):
            with self.subTest(args=args):
                self.assertEqual(self.run_helper(*args).returncode, 2)
        shutil.rmtree(self.prefix / "examples")
        result = self.run_helper("--list")
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("installed examples were not found", result.stderr)


if __name__ == "__main__":
    unittest.main()
