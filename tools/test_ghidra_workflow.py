# SPDX-License-Identifier: GPL-3.0-only
"""Import, export and headless-run checks for the Ghidra workflow."""

import argparse
import json
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

import ghidra_analysis
import ghidra_project

import ghidra


def import_args(root):
    return argparse.Namespace(
        project=root / "project",
        inputs=root / "inputs",
        analysis=root / "analysis",
        cli="reprise",
    )


class WorkflowTests(unittest.TestCase):
    def test_failed_verification_does_not_publish_project(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            args = import_args(root)
            spec = {"path": "2.0.5/osos.elf", "input": "2.0.5/osos.elf"}
            manifest = {"language": "ARM:LE:32:v8T"}

            def verify(project, folder, options, phase, markers=()):
                (project / "osos.gpr").write_text("partial")
                if phase == "verify":
                    raise RuntimeError("verification failed")

            with (
                patch.object(ghidra, "WORK", root / "work"),
                patch.object(ghidra, "prepare", return_value=[spec]),
                patch.object(ghidra, "overlay"),
                patch.object(ghidra, "headless", side_effect=verify),
            ):
                with self.assertRaisesRegex(RuntimeError, "verification"):
                    ghidra.import_project(args, manifest)
                self.assertEqual(sorted(p.name for p in root.iterdir()), ["work"])
                with patch.object(ghidra, "headless"):
                    ghidra.import_project(args, manifest)
            self.assertTrue(args.project.is_dir())

    def test_import_never_replaces_existing_project(self):
        with tempfile.TemporaryDirectory() as temporary:
            args = import_args(Path(temporary))
            args.project.mkdir()
            saved = args.project / "saved"
            saved.write_text("annotations")
            with self.assertRaisesRegex(ValueError, "new project directory"):
                ghidra.import_project(args, {})
            self.assertEqual(saved.read_text(), "annotations")

    def test_export_publication_failure_restores_annotations(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            destination, source = root / "analysis", root / "new"
            destination.mkdir()
            (destination / "saved").write_text("annotations")
            source.mkdir()
            (source / "program.json").write_text("{}")
            rename = Path.rename

            def fail_publish(path, target):
                if path.name == "ready":
                    raise OSError("publication failed")
                return rename(path, target)

            with patch.object(Path, "rename", fail_publish):
                with self.assertRaisesRegex(OSError, "publication failed"):
                    ghidra_analysis.publish(source, destination)
            self.assertEqual((destination / "saved").read_text(), "annotations")
            self.assertFalse((destination / "program.json").exists())
            ghidra_analysis.publish(source, destination)
            self.assertTrue((destination / "program.json").exists())
            self.assertFalse((destination / "saved").exists())

    def test_export_keeps_only_data_types_auto_analysis_does_not_apply(self):
        for name in ("undefined4", "undefined *", "pointer", "string"):
            self.assertFalse(ghidra_analysis.keep("defined_data", {"typeName": name}))
        self.assertTrue(ghidra_analysis.keep("defined_data", {"typeName": "int"}))
        self.assertIn("defined_data", ghidra_analysis.OVERLAY_RULES)

    def test_manifest_entries_have_explicit_modes_in_executable_regions(self):
        manifest = json.loads(ghidra.MANIFEST.read_text())
        self.assertEqual(len(manifest["programs"]), 41)
        for spec in manifest["programs"]:
            executable = [r for r in spec["regions"] if r["flags"] & 1]
            self.assertTrue(
                set(spec["thumb_regions"]) <= {r["name"] for r in executable}
            )
            for entry in spec["entry_points"]:
                self.assertEqual(entry["address"] & 1, 0)
                self.assertIsInstance(entry["thumb"], bool)
                self.assertTrue(
                    any(
                        r["address"] <= entry["address"] < r["address"] + r["size"]
                        for r in executable
                    ),
                    spec["path"],
                )

    def test_project_paths_reject_hidden_directories_and_locked_projects(self):
        with tempfile.TemporaryDirectory() as temporary:
            project = Path(temporary).resolve() / "project"
            with self.assertRaisesRegex(ValueError, "hidden directories"):
                ghidra_project.project_dir(Path(temporary) / ".cache/project")
            self.assertEqual(ghidra_project.project_dir(project / "osos.gpr"), project)
            project.mkdir()
            with self.assertRaisesRegex(ValueError, "No Ghidra project"):
                ghidra_project.require_closed(project)
            (project / "osos.gpr").touch()
            ghidra_project.require_closed(project)
            (project / "osos.lock").touch()
            with self.assertRaisesRegex(ValueError, "lock file present"):
                ghidra_project.require_closed(project)

    def run_headless(self, output, markers):
        with tempfile.TemporaryDirectory() as temporary:

            def run(command, stdout, **kwargs):
                stdout.write(output)
                return argparse.Namespace(returncode=0)

            with (
                patch.object(ghidra_project, "WORK", Path(temporary)),
                patch.dict("os.environ", {"GHIDRA_INSTALL_DIR": temporary}),
                patch("ghidra_project.subprocess.run", side_effect=run),
            ):
                return ghidra_project.headless(
                    Path(temporary), "2.0.5", [], "test", markers
                )

    def test_missing_completion_marker_is_failure_even_with_zero_exit(self):
        with self.assertRaisesRegex(RuntimeError, "Missing or repeated markers"):
            self.run_headless("INFO Import finished\n", ["VERIFIED "])
        with self.assertRaisesRegex(RuntimeError, "Missing or repeated markers"):
            self.run_headless("VERIFIED a\nVERIFIED a\n", ["VERIFIED a"])

    def test_arm_context_conflict_is_tolerated_but_other_exceptions_fail(self):
        self.run_headless(
            ghidra_project.ARM_CONTEXT_CONFLICT + "\nPREPARED firmware\n",
            ["PREPARED firmware"],
        )
        with self.assertRaisesRegex(RuntimeError, "RuntimeException"):
            self.run_headless(
                "ERROR Unexpected Exception (ArmAnalyzer) RuntimeException\n"
                "PREPARED firmware\n",
                ["PREPARED firmware"],
            )


if __name__ == "__main__":
    unittest.main()
