"""Check that the job seed reproduces weighted run allocations."""

import re
import subprocess
import sys
import tempfile
from pathlib import Path


def run(binary, plugin_path, work, seed):
    return subprocess.run(
        [binary, f"-plugin_path={plugin_path}", "-n=12", "-nthreads=1",
         "-run_weights=weights.txt", *([] if seed is None else [f"-seed={seed}"])],
        cwd=work, capture_output=True, text=True, timeout=30,
    )


def allocation(result):
    assert result.returncode == 0, result.stdout + result.stderr
    rows = re.findall(
        r"\[\s*eventdispenser\s+-\s+\d+\s*\]\s+INFO L0:"
        r"\s+(\d+)[ \t]+\S+[ \t]+(\d+)[ \t]*$",
        result.stdout, re.MULTILINE,
    )
    counts = {int(run_number): int(events) for run_number, events in rows}
    assert counts.keys() == {11, 12, 13, 14}, result.stdout
    assert sum(counts.values()) == 12 and counts[14] == 0, counts
    return counts


def main():
    binary = str(Path(sys.argv[1]).resolve())
    plugin_path = Path(sys.argv[2]).resolve()
    with tempfile.TemporaryDirectory() as directory:
        work = Path(directory)
        weights = work / "weights.txt"
        weights.write_text("11 1\n12 1\n13 1\n14 0\n")
        automatic = run(binary, plugin_path, work, seed=None)
        expected = allocation(automatic)
        match = re.search(r"Starting random engine \S+ with seed (-?\d+)", automatic.stdout)
        assert match, automatic.stdout
        assert allocation(run(binary, plugin_path, work, int(match[1]))) == expected

        repeated = [allocation(run(binary, plugin_path, work, seed=12345)) for _ in range(3)]
        assert repeated[0] == repeated[1] == repeated[2], (
            f"Identical seeds produced different allocations: {repeated}"
        )
        alternatives = [allocation(run(binary, plugin_path, work, seed))
                        for seed in (1, 2, 3)]
        assert any(counts != repeated[0] for counts in alternatives), (repeated[0], alternatives)

        weights.write_text("11 1\n12 invalid\n13 1\n")
        invalid = run(binary, plugin_path, work, seed=12345)
        assert invalid.returncode != 0, invalid.stdout
        assert "Missing or invalid weight for run 12" in invalid.stderr, invalid.stderr


if __name__ == "__main__":
    main()
