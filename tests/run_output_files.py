"""Keep every run in combined or run-numbered files across the standard output backends."""

from collections import Counter
import csv
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile


def main():
    binary = str(Path(sys.argv[1]).resolve())
    normalization = str(Path(sys.argv[2]).resolve())
    source = Path(__file__).resolve().parents[1]
    root_enabled = "--root" in sys.argv
    env = dict(os.environ, GEMC_LANGUAGE="en", G4RUN_MANAGER_TYPE="Serial")
    env["GEMC_PLUGIN_PATH"] = next(arg.split("=", 1)[1] for arg in sys.argv if arg.startswith("--plugin-path="))
    formats = ["json", "csv", "ascii"] + (["root"] if root_enabled else [])

    def invoke(command, directory, environment=env):
        result = subprocess.run(command, cwd=directory, env=environment,
                                capture_output=True, text=True, timeout=45)
        assert result.returncode == 0, result.stdout + result.stderr
        return result.stdout + result.stderr

    def table(path):
        with path.open() as stream:
            return list(csv.DictReader(stream, skipinitialspace=True))

    def inspect_root(directory, expected):
        if not root_enabled:
            return
        files = ",".join(json.dumps(name + ".root") for name in expected)
        (directory / "inspect.C").write_text(r'''
#include "TFile.h"
#include "TTree.h"
#include "TSystem.h"
#include <iostream>
#include <vector>
void inspect() {
  for (const auto* name : {FILES}) {
    TFile file(name);
    for (const auto* key : {"event_header", "true_info_flux", "digitized_flux"}) {
      auto* tree = dynamic_cast<TTree*>(file.Get(key));
      if (!tree) continue;
      std::vector<int>* run = nullptr;
      if (!tree->GetBranch("runNumber")) { gSystem->Exit(2); return; }
      tree->SetBranchAddress("runNumber", &run);
      for (Long64_t entry = 0; entry < tree->GetEntries(); ++entry) {
        tree->GetEntry(entry);
        if (!run || run->size() != 1) { gSystem->Exit(3); return; }
        std::cout << "ROOT_ROW " << name << " " << key << " " << run->at(0) << std::endl;
      }
    }
  }
}
'''.replace("FILES", files))
        output = invoke(["root", "-l", "-b", "-q", "inspect.C"], directory)
        actual = Counter((name.removesuffix(".root"), key, int(run)) for name, key, run in
                         re.findall(r"ROOT_ROW (\S+) (\S+) (-?\d+)", output))
        wanted = Counter()
        for name, events in expected.items():
            for event in events:
                number = event["header"]["run"]
                wanted[name, "event_header", number] += 1
                detectors = event.get("detectors", {})
                if detectors.get("flux", {}).get("true_info"):
                    wanted[name, "true_info_flux", number] += 1
                if detectors.get("digitized_by_detector", {}).get("flux"):
                    wanted[name, "digitized_flux", number] += 1
        assert actual == wanted, (actual, wanted)

    def check_outputs(directory, separate, total):
        references = {}
        for path in directory.glob("out*.json"):
            events = json.loads(path.read_text())["events"] if path.stat().st_size else []
            references[path.stem] = events
            runs = {event["header"]["run"] for event in events}
            if separate:
                assert all(f"_run{number}_t" in path.stem for number in runs), path
                assert len(runs) <= 1, path
            else:
                assert "_run" not in path.stem, path
            text = path.with_suffix(".txt").read_text()
            assert text.count("} end of event ") == len(events), path
            assert Counter(map(int, re.findall(r"\brun: (-?\d+)", text))) == Counter(
                event["header"]["run"] for event in events
            ), path
            for kind, detector_key in (("true_info", "flux"), ("digitized", "digitized_by_detector")):
                rows = table(path.with_name(path.stem + "_" + kind + ".csv"))
                wanted = Counter()
                for event in events:
                    detectors = event.get("detectors", {})
                    hits = (detectors.get("flux", {}).get("true_info", []) if kind == "true_info" else
                            detectors.get(detector_key, {}).get("flux", []))
                    wanted[event["header"]["run"]] += len(hits)
                assert Counter(int(row["run"]) for row in rows) == +wanted, path
            generated = table(path.with_name(path.stem + "_generated_tracked.csv"))
            assert Counter(int(row["run"]) for row in generated) == Counter(
                {number: 10 * count for number, count in Counter(
                    event["header"]["run"] for event in events).items()}
            ), path
        assert sum(map(len, references.values())) == total, references.keys()
        inspect_root(directory, references)
        return Counter(event["header"]["run"] for events in references.values() for event in events)

    with tempfile.TemporaryDirectory(prefix="gemc-run-files-") as temporary:
        work = Path(temporary)
        database = work / "geometry.db"
        invoke([sys.executable, str(source / "examples/basic/simple_flux/simple_flux.py"),
                "-f", "sqlite", "-sql", str(database)], work)
        weights = work / "weights.txt"
        weights.write_text("18305 1\n18306 1\n18307 0\n")
        outputs = "-gstreamer=" + json.dumps([{"format": kind, "filename": "out"} for kind in formats])
        common = [binary, str(source / "examples/basic/simple_flux/simple_flux.yaml"),
                  "-sql=" + str(database), "-seed=8241", "-run=18305", outputs,
                  "-verbosity.eventdispenser=1"]

        for mode, threads in (("Serial", 1), ("MT", 2), ("Tasking", 2)):
            for separate in (False, True):
                directory = work / f"{mode}_{separate}"
                directory.mkdir()
                # Files from an earlier invocation retain the existing replace-on-start behavior.
                stem = "out_run18305_t0" if separate else "out_t0"
                (directory / (stem + ".json")).write_text("PREVIOUS JOB\n")
                switch = ("-runs_to_separate_files" if separate else "-runs_to_separate_files=false")
                arguments = ["-run_weights=" + str(weights), "-n=20", f"-nthreads={threads}", switch]
                output = invoke(common + arguments, directory, {**env, "G4RUN_MANAGER_TYPE": mode})
                wanted = Counter({int(run): int(count) for run, count in
                                  re.findall(r"Starting run (\d+) with (\d+) events", output)})
                assert check_outputs(directory, separate, 20) == wanted
                assert not list(directory.glob("out_run18307*"))

        # Repeated beamOn commands keep the same selected conditions run as local G4 run IDs advance.
        macro = work / "repeat.mac"
        macro.write_text("/run/beamOn 2\n/run/beamOn 3\n")
        for separate in (False, True):
            directory = work / f"repeat_{separate}"
            directory.mkdir()
            invoke(common + ["-geant4_macro=" + str(macro), "-nthreads=1",
                             f"-runs_to_separate_files={str(separate).lower()}"], directory)
            assert check_outputs(directory, separate, 5) == Counter({18305: 5})

        # Integrated summaries remain independent per run, including returning to an earlier run.
        for separate, fixed in ((False, False), (True, False), (False, True), (True, True)):
            directory = work / f"integrated_{separate}_{fixed}"
            directory.mkdir()
            run_formats = [kind for kind in formats if kind != "json"]
            fixed_options = ["-fixed_conditions", "-run=18305"] if fixed else []
            invoke([normalization, "-multiple_runs", f"-runs_to_separate_files={str(separate).lower()}",
                    "-gstreamer=" + json.dumps([{"format": kind, "filename": "summary"}
                                               for kind in run_formats])] + fixed_options, directory)
            rows = []
            for path in directory.glob("summary*_digitized.csv"):
                if "_t0" not in path.stem:
                    records = table(path)
                    rows.extend(records)
                    if separate:
                        assert all(f"_run{int(row['run'])}_" in path.name for row in records), path
            expected = Counter({(18305 if fixed else 11, 11.0): 2, (18305 if fixed else 12, 12.0): 1})
            assert Counter((int(row["run"]), float(row["dose"])) for row in rows) == expected, rows
            if root_enabled:
                files = ",".join(json.dumps(path.name) for path in directory.glob("summary*.root")
                                 if "_t0" not in path.stem)
                (directory / "summaries.C").write_text(r'''
#include "TFile.h"
#include "TTree.h"
#include "TSystem.h"
#include <iostream>
#include <vector>
void summaries() {
  for (const auto* name : {FILES}) {
    TFile file(name);
    auto* header = dynamic_cast<TTree*>(file.Get("run_header"));
    auto* data = dynamic_cast<TTree*>(file.Get("digitized_fixed"));
    if (!header || !data || header->GetEntries() != data->GetEntries()) { gSystem->Exit(2); return; }
    std::vector<int>* run = nullptr;
    std::vector<double>* dose = nullptr;
    header->SetBranchAddress("runID", &run);
    data->SetBranchAddress("dose", &dose);
    for (Long64_t entry = 0; entry < header->GetEntries(); ++entry) {
      header->GetEntry(entry); data->GetEntry(entry);
      if (!run || !dose || run->size() != 1 || dose->size() != 1) { gSystem->Exit(3); return; }
      std::cout << "SUMMARY " << run->at(0) << " " << dose->at(0) << std::endl;
    }
  }
}
'''.replace("FILES", files))
                output = invoke(["root", "-l", "-b", "-q", "summaries.C"], directory)
                assert Counter((int(run), float(dose)) for run, dose in
                               re.findall(r"SUMMARY (\d+) ([\d.]+)", output)) == expected, output
        print("Run-numbered and combined ASCII/CSV/JSON/ROOT output checks passed.")


if __name__ == "__main__":
    main()
