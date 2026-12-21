"""Check bounded-cost cosine sampling and the generated theta distribution."""

import json
import math
import subprocess
import sys
import tempfile
from pathlib import Path
from statistics import mean


def run(binary, plugin_path, work, theta, delta, multiplicity=1):
    particle = (
        "[{name: geantino, p: 1*GeV, randomThetaModel: cosine, "
        f"theta: {theta}*deg, delta_theta: {delta}*deg, multiplicity: {multiplicity}}}]"
    )
    try:
        return subprocess.run(
            [binary, f"-plugin_path={plugin_path}", "-n=1", "-nthreads=1", "-seed=12345",
             f"-gparticle={particle}", "-gstreamer=[{format: json, filename: cosine}]"],
            cwd=work, capture_output=True, text=True, timeout=10,
        )
    except subprocess.TimeoutExpired as error:
        raise AssertionError(f"Cosine sampling timed out for theta={theta}, delta={delta} deg") from error


def angles(binary, plugin_path, work, theta, delta, multiplicity=1):
    result = run(binary, plugin_path, work, theta, delta, multiplicity)
    assert result.returncode == 0, result.stdout + result.stderr
    data = json.loads((work / "cosine_t0.json").read_text())
    values = [record["theta"] for record in data["events"][0]["generated"]["generated"]]
    assert len(values) == multiplicity, values
    # The JSON streamer writes doubles with six significant digits.
    lower = float(f"{math.radians(max(0, theta - delta)):.6g}")
    upper = float(f"{math.radians(min(180, theta + delta)):.6g}")
    assert all(lower <= value <= upper for value in values), values
    return values


def main():
    binary = str(Path(sys.argv[1]).resolve())
    plugin_path = Path(sys.argv[2]).resolve()
    with tempfile.TemporaryDirectory() as directory:
        work = Path(directory)
        angles(binary, plugin_path, work, theta=0.5, delta=0.5)
        angles(binary, plugin_path, work, theta=0.0005, delta=0.0005)
        angles(binary, plugin_path, work, theta=179.9995, delta=0.0005)
        angles(binary, plugin_path, work, theta=30, delta=0)
        angles(binary, plugin_path, work, theta=0.5, delta=1)
        angles(binary, plugin_path, work, theta=90, delta=90)

        values = angles(binary, plugin_path, work, theta=45, delta=45, multiplicity=64)
        cosines = [math.cos(value) for value in values]
        assert 0.39 < mean(cosines) < 0.61, cosines

        invalid = run(binary, plugin_path, work, theta=190, delta=0.5)
        assert invalid.returncode != 0, invalid.stdout
        assert "Cosine theta interval does not overlap" in invalid.stderr, invalid.stderr


if __name__ == "__main__":
    main()
