#!/usr/bin/env python3
"""
Generate pkg-config (.pc) file for Geant4

Writes:
  - geant4.pc        : full libs from geant4-config --libs (as before)
  - geant4_core.pc   : libs with graphical/GUI/vis/X11/OpenGL/Qt removed

The two .pc files are written directly into <output-dir> (created if missing).

Usage:
    ./g4_pkgconfig.py <output-dir> [geant4-config]

Example:
    ./g4_pkgconfig.py build/pkgconfig
    ./g4_pkgconfig.py build/pkgconfig $G4INSTALL/bin/geant4-config
"""
import subprocess
import sys
from pathlib import Path
from typing import List, Optional

print(f"[debug] Python version: {sys.version}")
print(f"[debug] Python executable: {sys.executable}")


# Helpers
def run_config(command: str, option: str) -> str:
	try:
		result = subprocess.run([command, option], capture_output=True, text=True, check=True)
		return result.stdout.strip()
	except FileNotFoundError:
		print(f"[FATAL] Command not found: {command}")
		raise
	except subprocess.CalledProcessError as e:
		print(f"[ERROR] Command failed: {command} {option}")
		print(f"stdout:\n{e.stdout}")
		print(f"stderr:\n{e.stderr}")
		raise


def filter_flag_groups(flags: str, unwanted) -> str:
	"""Remove matching flags together with their separate option arguments."""
	tokens = flags.split()
	kept = []
	i = 0
	while i < len(tokens):
		end = i + 1
		if tokens[i] in ("-framework", "-weak_framework", "-I", "-isystem", "-F", "-L"):
			end = min(i + 2, len(tokens))
		group = tokens[i:end]
		if not any(marker in token for token in group for marker in unwanted):
			kept.extend(group)
		i = end
	return " ".join(kept)


def filter_unwanted_flags(flags: str, bundled_clhep: bool) -> str:
	"""Keep Geant4's bundled CLHEP and any Xerces-C flags required by GDML."""
	unwanted = {"Qt", "qt", "TreePlayer", "-Wshadow"}
	if not bundled_clhep:
		# Meson resolves the external CLHEP package separately.
		unwanted.update(("CLHEP", "clhep"))
	return filter_flag_groups(flags, unwanted)


def supplement_xr_flags(prefix: str, libs: str, cflags: str):
	"""Older geant4-config scripts omit the installed XR driver's flags."""
	lib_tokens = libs.split()
	cflag_tokens = cflags.split()
	lib_dirs = [Path(t[2:]) for t in lib_tokens if t.startswith("-L")]
	lib_dirs += [Path(prefix) / "lib", Path(prefix) / "lib64"]
	xr_installed = any((directory / filename).is_file()
					   for directory in lib_dirs
					   for filename in ("libG4visXr.a", "libG4visXr.so", "libG4visXr.dylib"))
	if "-lG4visXr" in lib_tokens or xr_installed:
		if "-lG4visXr" not in lib_tokens:
			# Put the driver before its Geant4 dependencies for static linkers.
			index = next((i for i, token in enumerate(lib_tokens) if token.startswith("-lG4")), 0)
			lib_tokens.insert(index, "-lG4visXr")
		if not any(token.split("=", 1)[0] == "-DG4VIS_USE_XR" for token in cflag_tokens):
			cflag_tokens.append("-DG4VIS_USE_XR")
	return " ".join(lib_tokens), " ".join(cflag_tokens)


def filter_graphical_cflags(flags: str) -> str:
	"""
	Remove GUI/visualization-related compile flags for a "core" Geant4 .pc.

	This strips:
	  - G4VIS_* and G4UI_* feature defines (e.g. -DG4UI_USE_QT, -DG4VIS_USE_OPENGLX)
	  - X11 include paths (e.g. -I/usr/X11R6/include)
	  - obvious Qt/Framework search flags if they appear (-F..., -I...Qt..., -isystem ...Qt...)
	"""
	gui_markers = (
		"G4VIS_", "G4UI_",
		"/X11", "X11R6",
		"Qt5", "Qt6", "Qt",
	)

	kept = []
	toks = flags.split()
	i = 0
	while i < len(toks):
		t = toks[i]

		# Drop -D* that enable Geant4 UI/vis backends
		if t.startswith("-D") and any(m in t for m in ("G4VIS_", "G4UI_")):
			i += 1
			continue

		# Drop include / framework search paths that clearly reference X11 or Qt
		if t in ("-I", "-isystem", "-F"):
			if i + 1 < len(toks) and any(m in toks[i + 1] for m in gui_markers):
				i += 2
				continue

		# Drop combined forms: -I/path, -F/path
		if t.startswith(("-I", "-F")) and any(m in t for m in gui_markers):
			i += 1
			continue

		# Drop any remaining tokens that obviously reference Qt or X11
		if any(m in t for m in ("Qt5", "Qt6", "Qt", "X11R6", "/X11")):
			i += 1
			continue

		kept.append(t)
		i += 1

	return " ".join(kept)


def filter_graphical_libs(flags: str) -> str:
	"""
    Remove graphical/GUI/visualization-related link flags from a libs string.

    This aims to eliminate X11 / Xt / Xmu / Xext / Xcb / OpenGL / GLU / GLUT / Qt* /
    and common Geant4 visualization libraries (G4OpenGL*, G4vis_* etc.) if they
    appear explicitly.

    Note: This filter is intentionally conservative; it removes tokens whose text
    clearly indicates GUI/vis, and also removes absolute paths to corresponding
    static/shared libs.
    """
	# Substrings that identify GUI/vis tokens (works for -lX11, /usr/lib/.../libX11.a, etc.)
	gui_markers = (
		# X11 family
		"X11", "Xau", "Xdmcp", "Xext", "Xmu", "Xt", "xcb", "ICE", "SM",
		# OpenGL family
		"GLU", "glut", "OpenGL", "libGL", "-lGL", "GLX",
		# Qt
		"Qt5", "Qt6", "Qt",
		# Geant4 visualization libs (common names)
		"G4OpenGL", "G4RayTracer", "G4VRML", "G4GMocren", "G4vis",
		"G4ToolsSG",
	)

	return filter_flag_groups(flags, gui_markers)


def generate_pkgconfig(out_dir: Path,
					   config_cmd: str,
					   output_filename: str,
					   name: str,
					   description: str,
					   root_lbs: Optional[List[str]] = None,
					   cflags_filter=None,
					   libs_filter=None) -> None:
	"""Create <out_dir>/<output_filename>."""
	prefix = run_config(config_cmd, "--prefix")

	libs = run_config(config_cmd, "--libs")
	bundled_clhep = "-lG4clhep" in libs.split()
	libs = filter_unwanted_flags(libs, bundled_clhep)
	# Absolute Xerces-C paths bypass Meson's library lookup. Its macOS install name uses @rpath.
	for token in libs.split():
		if token.startswith("/") and Path(token).match("libxerces-c*.dylib"):
			libs += f" -Wl,-rpath,{Path(token).parent}"
	cflags = filter_unwanted_flags(run_config(config_cmd, "--cflags"), bundled_clhep)
	version = run_config(config_cmd, "--version")
	libs, cflags = supplement_xr_flags(prefix, libs, cflags)

	if cflags_filter is not None:
		cflags = cflags_filter(cflags)

	if libs_filter is not None:
		libs = libs_filter(libs)


	pc_content = f"""\
prefix={prefix}
exec_prefix=${{prefix}}
libdir=${{prefix}}/lib
includedir=${{prefix}}/include

Name: {name}
Description: {description}
Version: {version}
Cflags: {cflags}
Libs:  {libs}
"""

	pc_path = out_dir / output_filename
	pc_path.parent.mkdir(parents=True, exist_ok=True)
	if not pc_path.exists() or pc_path.read_text() != pc_content + "\n":
		pc_path.write_text(pc_content + "\n")
	print(f"Generated {pc_path}")


# Main
if __name__ == "__main__":
	if len(sys.argv) not in (2, 3):
		sys.exit(f"Usage: {sys.argv[0]} <output-dir> [geant4-config]")

	out_dir = Path(sys.argv[1]).expanduser().resolve()
	config_cmd = sys.argv[2] if len(sys.argv) == 3 else "geant4-config"
	if not out_dir.exists():
		print(f"Creating output directory {out_dir}")
		out_dir.mkdir(parents=True, exist_ok=True)

	generate_pkgconfig(out_dir, config_cmd,
					   "geant4.pc", "Geant4", "Geant4 Simulation Toolkit")

	generate_pkgconfig(out_dir, config_cmd,
					   "geant4_core.pc", "Geant4 Core",
					   "Geant4 Simulation Toolkit (core, no graphical/GUI libs)",
					   cflags_filter=filter_graphical_cflags,
					   libs_filter=filter_graphical_libs)
