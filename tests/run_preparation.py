"""Check truth retention, complete weight parsing, and conditions validation before event output."""

from collections import Counter
import json
import os
from pathlib import Path
import re
import sqlite3
import subprocess
import sys
import tempfile


def main():
    binary = str(Path(sys.argv[1]).resolve())
    plugin = Path(sys.argv[2]).resolve()
    source = Path(__file__).resolve().parents[1]
    environment = dict(os.environ, GEMC_LANGUAGE="en", G4RUN_MANAGER_TYPE="Serial")
    for key in ("GEMC_TEST_BAD_RUN", "GEMC_TEST_FAILURE", "GEMC_TEST_INTRINSIC"):
        environment.pop(key, None)
    paths = [str(plugin.parent)]
    paths += [arg.split("=", 1)[1] for arg in sys.argv if arg.startswith("--plugin-path=")]
    environment["GEMC_PLUGIN_PATH"] = os.pathsep.join(paths)

    with tempfile.TemporaryDirectory(prefix="gemc-run-preparation-") as temporary:
        work = Path(temporary)
        database = work / "geometry.db"
        setup = subprocess.run(
            [sys.executable, str(source / "examples/basic/simple_flux/simple_flux.py"),
             "-f", "sqlite", "-sql", str(database)],
            cwd=work, env=environment, capture_output=True, text=True, timeout=30,
        )
        assert setup.returncode == 0, setup.stdout + setup.stderr
        with sqlite3.connect(database) as connection:
            connection.row_factory = sqlite3.Row
            connection.execute("UPDATE geometry SET digitization='run_preparation_probe' "
                               "WHERE digitization='flux'")
            plane = dict(connection.execute("SELECT * FROM geometry WHERE name='FluxPlane'").fetchone())
            plane.pop("id")
            plane.update(name="FluxPlane2", position="0*mm, 0*mm, 40*mm", identifier="flux_plane: 2")
            connection.execute(
                "INSERT INTO geometry (" + ",".join(plane) + ") VALUES (" + ",".join("?" for _ in plane) + ")",
                list(plane.values()),
            )

        common = [binary, str(source / "examples/basic/simple_flux/simple_flux.yaml"),
                  "-sql=" + str(database), "-nthreads=1", "-seed=8241", "-n=4", "-run=18305",
                  "-log_every=1", "-verbosity.eventdispenser=1",
                  "-gstreamer=[{format: json, filename: result}]"]
        case_number = 0

        def run(*arguments, success=True, env=None):
            nonlocal case_number
            case_number += 1
            directory = work / str(case_number)
            directory.mkdir()
            result = subprocess.run(
                common + list(arguments), cwd=directory, env={**environment, **(env or {})},
                capture_output=True, text=True, timeout=30,
            )
            output = result.stdout + result.stderr
            diagnostic = f"Case {case_number}: {arguments}, return code {result.returncode}\n{output}"
            assert (result.returncode == 0) == success, diagnostic
            if not success:
                assert result.returncode > 0, "Failure must exit cleanly, without a signal:\n" + diagnostic
                assert not list(directory.glob("*.json")), output
                assert "Starting event n." not in output, output
            events = []
            for path in sorted(directory.glob("result_t*.json")):
                events.extend(json.loads(path.read_text())["events"])
            return output, events

        def counts(events):
            truth, digitized = [], []
            for event in events:
                detectors = event.get("detectors", {})
                truth.extend(detectors.get("run_preparation_probe", {}).get("true_info", []))
                digitized.extend(detectors.get("digitized_by_detector", {}).get("run_preparation_probe", []))
            return truth, digitized

        # The same event contains one kept hit and one rejected hit. Truth must remain independently sized.
        _, control = run()
        assert tuple(map(len, counts(control))) == (8, 8)
        for policy, option in (("threshold", "applyThresholds"), ("efficiency", "applyInefficiencies")):
            for intrinsic in (False, True):
                env = {"GEMC_TEST_INTRINSIC": policy} if intrinsic else {}
                arguments = [] if intrinsic else [f"-{option}=run_preparation_probe"]
                _, kept = run(*arguments, "-also_reject_true_info=false", env=env)
                _, dropped = run(*arguments, "-also_reject_true_info=true", env=env)
                kept_truth, kept_adc = counts(kept)
                dropped_truth, dropped_adc = counts(dropped)
                assert (len(kept_truth), len(kept_adc), len(dropped_truth)) == (8, 4, 4)
                assert kept_adc == dropped_adc, "Truth selection must not change digitization"
                # Accepted hits are renumbered to match digitization; compare the original deposits.
                assert [row["vars"]["totalEDeposited"] for row in kept_truth] == [
                    row["vars"]["totalEDeposited"] for row in counts(control)[0]
                ], "Retained truth must match the full control deposits"

        # A trailing newline is valid. Every malformed tail must fail even after a complete valid pair.
        for name, contents in {
            "truncated": "18305 1\n18306\n", "nonnumeric": "18305 1\n18306 bad\n",
            "invalid_run": "18305 1\nbad 0.5\n", "empty": "", "negative": "18305 1\n18306 -1\n",
            "zero": "18305 0\n", "overflow": "18305 1e308\n18306 1e308\n",
            "nan": "18305 nan\n", "infinity": "18305 inf\n", "fractional_run": "18305.5\n",
        }.items():
            weights = work / (name + ".txt")
            weights.write_text(contents)
            for events in (0, 4):
                output, _ = run("-run_weights=" + str(weights), f"-n={events}", success=False)
                assert "RUN_WEIGHTS error:" in output and str(weights) in output, output
                if name in ("truncated", "nonnumeric", "negative"):
                    assert "18306" in output, output

        run("-run_weights=" + str(work / "missing.txt"), success=False)

        weights = work / "weights.txt"
        weights.write_text("18305 1\n18306 1\n18307 0\n")
        for threads in (1, 2):
            output, events = run("-run_weights=" + str(weights), "-n=20", f"-nthreads={threads}",
                                 env={"G4RUN_MANAGER_TYPE": "Serial" if threads == 1 else "MT"})
            first_event = output.index("Starting event n.")
            for number in (18305, 18306, 18307):
                assert output.index(f"PREPARE constants {number}") < first_event, output
                assert output.index(f"PREPARE translation {number}") < first_event, output
            allocations = {int(run): int(count) for run, count in
                           re.findall(r"Starting run (\d+) with (\d+) events", output)}
            actual = Counter(row["vars"]["conditions_run"] for row in counts(events)[1])
            # Check conditions on every hit in each dispatched batch. Worker G4 run IDs are independent.
            assert sum(allocations.values()) == output.count("Starting event n.") == 20, output
            assert len(events) == 20, "All conditions runs must retain their output"
            assert Counter(event["header"]["run"] for event in events) == Counter(allocations), output
            assert actual == Counter({number: 2 * count for number, count in allocations.items()}), output
            for number, count in allocations.items():
                start = output.index(f"Starting run {number} with {count} events")
                end = output.index(f"Run {number} done", start)
                loaded = re.findall(r"TRANSPORT conditions (\d+)", output[start:end])
                assert loaded == [str(number)] * (2 * count), output
            assert 18307 not in allocations, "Zero-event runs must be validated without issuing beamOn"

        # A later invalid run, including one with no events, must fail before any output is created.
        for bad_run in (18306, 18307):
            for failure in ("constants", "translation", "constants_throw", "translation_throw"):
                output, _ = run("-run_weights=" + str(weights), success=False,
                                env={"GEMC_TEST_BAD_RUN": str(bad_run), "GEMC_TEST_FAILURE": failure})
                assert "run_preparation_probe" in output and str(bad_run) in output, output
                assert "variation default" in output, output

        output, events = run("-n=0")
        assert "PREPARE constants 18305" in output and not events, output
        output, events = run("-n=0", "-run_weights=" + str(weights))
        assert all(f"PREPARE constants {run}" in output for run in (18305, 18306, 18307)), output
        assert not events and "Starting event n." not in output, output

        macro = work / "run.mac"
        macro.write_text("/control/echo PREPARE_MACRO\n/run/beamOn 2\n")
        output, events = run("-n=0", "-geant4_macro=" + str(macro))
        assert output.index("PREPARE translation 18305") < output.index("PREPARE_MACRO"), output
        assert len(events) == 2, output
        run("-n=0", "-geant4_macro=" + str(macro), success=False,
            env={"GEMC_TEST_BAD_RUN": "18305", "GEMC_TEST_FAILURE": "constants_throw"})
        print(f"Truth retention and run preparation checks passed ({case_number} cases).")


if __name__ == "__main__":
    main()
