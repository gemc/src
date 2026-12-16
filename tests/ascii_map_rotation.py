"""Check that the map footprint and field vector rotate together."""

from itertools import product
from math import isclose
from pathlib import Path
import re
import subprocess
import sys
import tempfile


def main():
    gemc = Path(sys.argv[1]).resolve()
    with tempfile.TemporaryDirectory(prefix="gemc-ascii-map-") as temporary:
        workdir = Path(temporary)
        # Bx in tesla equals local z in cm. The original three probes sample z = 1 cm when inside.
        (workdir / "map.txt").write_text("".join(
            f"{x} {y} {z} {z} 0 0\n" for x, y, z in product((0, 4), (0, 1), (0, 2))
        ))
        (workdir / "points.txt").write_text(
            "12*cm 20.5*cm 1*cm\n10.5*cm 18*cm 1*cm\n11*cm 18*cm -0.5*cm\n"
            "10.5*cm 20.5*cm 1.5*cm\n"
        )
        (workdir / "probe.yaml").write_text("gfields:\n" + "".join(
            f"""  - name: {name}
    type: asciimap
    symmetry: cartesian_3D
    map: ./map.txt
    field_unit: T
    coordinate1: 'X, 2, 0*cm, 4*cm'
    coordinate2: 'Y, 2, 0*cm, 1*cm'
    coordinate3: 'Z, 2, 0*cm, 2*cm'
    vx: 10*cm
    vy: 20*cm
    rx: {rx}*deg
    ry: {ry}*deg
    rz: {rz}*deg
"""
            for name, rx, ry, rz in (
                ("control", 0, 0, 0),
                ("single", 0, 0, 90),
                ("compound", 90, 0, 90),
                ("tilted", 0, 45, 0),
            )
        ))
        result = subprocess.run(
            [str(gemc), "probe.yaml", "-fieldMapPoints=points.txt", *sys.argv[2:]],
            cwd=workdir, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
            text=True, timeout=45,
        )
        if result.returncode != 0:
            raise AssertionError(f"GEMC exited with status {result.returncode}:\n{result.stdout}")

    observed = {}
    for line in result.stdout.splitlines():
        match = re.match(r"^field=(\w+) source=points\.txt:(\d+) ", line)
        if match:
            components = re.findall(r"B[xyz]=([-+\d.eE]+) (\w+)", line)
            observed[match[1], int(match[2])] = tuple(
                float(value) * {"T": 1.0, "kG": 0.1, "G": 1e-4}[unit] for value, unit in components
            )
    zero = (0, 0, 0)
    # Point 4 lies in both grids. With ry = 45 degrees its local z is (1.5 - 0.5) / sqrt(2) cm.
    # Rotating that local Bx back to the lab gives equal X and Z components of 0.5 T.
    expected = {
        "control": ((1, 0, 0), zero, zero, (1.5, 0, 0)),
        "single": (zero, (0, -1, 0), zero, zero),
        "compound": (zero, zero, (0, -1, 0), zero),
        "tilted": (zero, zero, zero, (0.5, 0, 0.5)),
    }
    for field, vectors in expected.items():
        for point, want in enumerate(vectors, 1):
            got = observed.get((field, point), ())
            if len(got) != 3 or not all(isclose(a, b, abs_tol=1e-6) for a, b in zip(got, want)):
                raise AssertionError(f"{field}, point {point}: expected {want} T, got {got} T\n{result.stdout}")


if __name__ == "__main__":
    main()
