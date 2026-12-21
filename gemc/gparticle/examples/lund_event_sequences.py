"""Integration checks for file-backed primaries across GEMC event batches."""

import argparse
import csv
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory


def lund_particle(index, pid, kind, momentum):
    return f"{index} 0 {kind} {pid} 0 0 0 0 {momentum} {momentum + 0.000001} 0 0 0 0\n"


def run_gemc(args, work, events, count, *extra):
    work.mkdir()
    records = []
    for tracked, untracked in events:
        records.append(f"{len(tracked) + len(untracked)} 1 1 0 0 0 0 0 0 0\n")
        records.extend(lund_particle(i, 11, 1, p) for i, p in enumerate(tracked, 1))
        records.extend(
            lund_particle(i, 22, 0, p) for i, p in enumerate(untracked, len(tracked) + 1)
        )
    (work / "events.lund").write_text("".join(records))
    (work / "weights.txt").write_text("11 1\n12 1\n13 0\n")
    return subprocess.run(
        [
            str(args.gemc),
            f"-plugin_path={args.plugin_path}",
            "-gparticlefile=[{format: lund, filename: events.lund}]",
            "-gstreamer=[{format: csv, filename: check}]",
            f"-n={count}",
            "-seed=12345",
            *extra,
        ],
        cwd=work, capture_output=True, text=True, timeout=45,
    )


def banks(work, name):
    result = []
    for path in sorted(work.glob(f"check*_{name}.csv")):
        with path.open() as stream:
            result.extend(csv.DictReader(stream, skipinitialspace=True))
    return result


def verify_events(work, weighted):
    generated = banks(work, "generated")
    tracked = banks(work, "generated_tracked")
    # Read both banks because file records can contribute only to generated.
    assert sorted(float(row["p"]) for row in tracked) == [1000 * p for p in range(1, 13)], tracked
    assert sorted(float(row["p"]) for row in generated) == [
        1000 * p for p in (*range(1, 13), *range(21, 33))
    ], generated
    if weighted:
        assert {int(row["run"]) for row in tracked} == {11, 12}, tracked


def test_offsets(args, root):
    events = [([p], [20 + p]) for p in range(1, 13)]
    control = root / "single"
    single = run_gemc(args, control, events, 12, "-nthreads=1")
    assert single.returncode == 0, single.stderr + single.stdout
    verify_events(control, weighted=False)
    for name, settings in (
        ("combined", ("-nthreads=1",)),
        ("split", ("-nthreads=1", "-runs_to_separate_files")),
        ("multithreaded", ("-nthreads=2", "-runs_to_separate_files")),
    ):
        work = root / name
        result = run_gemc(args, work, events, 12, "-run_weights=weights.txt", *settings)
        assert result.returncode == 0, result.stderr + result.stdout
        verify_events(work, weighted=True)


def test_exhaustion(args, root):
    events = [([p], []) for p in range(1, 4)] + [([], [4])]
    exact = root / "exact"
    result = run_gemc(args, exact, events, 4, "-nthreads=1")
    assert result.returncode == 0, result.stderr + result.stdout
    assert len(banks(exact, "generated")) == 4
    assert len(banks(exact, "generated_tracked")) == 3

    for label, extra in (
        ("short", ()),
        ("weighted_short", ("-run_weights=weights.txt",)),
    ):
        result = run_gemc(args, root / label, events, 5, "-nthreads=1", *extra)
        assert result.returncode != 0, f"{label} returned success:\n{result.stdout}"
        assert "File-backed particle input exhausted" in result.stderr, result.stderr
        assert "4 available events" in result.stderr and "event index 4" in result.stderr, result.stderr
        assert not banks(root / label, "generated_tracked"), "Batch preflight let primary generation start"

    mixed = root / "mixed"
    result = run_gemc(
        args, mixed, events, 5, "-nthreads=1", "-gparticle=[{name: geantino, p: 42*GeV}]"
    )
    assert result.returncode == 0, result.stderr + result.stdout
    tracked = banks(mixed, "generated_tracked")
    assert sum(row["name"] == "geantino" for row in tracked) == 5
    assert len(tracked) == 8


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("gemc", type=lambda path: Path(path).resolve())
    parser.add_argument("--plugin-path", required=True)
    parser.add_argument("case", choices=("offsets", "exhaustion"))
    args = parser.parse_args()
    with TemporaryDirectory(prefix="gemc-lund-input-") as directory:
        test = test_offsets if args.case == "offsets" else test_exhaustion
        test(args, Path(directory))
