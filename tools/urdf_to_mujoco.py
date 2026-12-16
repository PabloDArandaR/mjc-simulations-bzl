#!/usr/bin/env python3
"""Make an exported URDF loadable by MuJoCo and write an MJCF next to it.

Steps:
  1. Convert visual .dae meshes to .obj (MuJoCo cannot read Collada).
  2. Rewrite package://ur_description/meshes/<type>/ paths to relative ones.
  3. Insert a <mujoco><compiler .../></mujoco> block.
  4. Load the result with MuJoCo (validates it) and save <type>.xml (MJCF).

Usage: tools/urdf_to_mujoco.py [ur_type]     (default: ur5e)
Run with: uv run tools/urdf_to_mujoco.py [ur_type]
"""
import re
import sys
from pathlib import Path

import mujoco
import trimesh

ROOT = Path(__file__).resolve().parent.parent

MUJOCO_BLOCK = (
    "  <mujoco>\n"
    '    <compiler meshdir="." strippath="false" discardvisual="false" balanceinertia="true"/>\n'
    "  </mujoco>\n"
)


def convert_meshes(mesh_dir: Path) -> None:
    for dae in sorted(mesh_dir.rglob("*.dae")):
        obj = dae.with_suffix(".obj")
        if obj.exists():
            continue
        trimesh.load(dae, force="mesh").export(obj)
        print(f"converted {dae.relative_to(ROOT)} -> {obj.name}")


def patch_urdf(urdf: Path, ur_type: str) -> None:
    text = urdf.read_text()
    text = text.replace(f"package://ur_description/meshes/{ur_type}/", "meshes/")
    text = re.sub(r'(filename="[^"]*)\.dae"', r'\1.obj"', text)
    if "<mujoco>" not in text:
        text = re.sub(r"(<robot\b[^>]*>\n?)", lambda m: m.group(1) + MUJOCO_BLOCK, text, count=1)
    urdf.write_text(text)
    leftover = re.findall(r'filename="(package://[^"]*|/[^"]*)"', text)
    if leftover:
        print("WARNING: non-relative mesh paths remain:", *leftover, sep="\n  ")


def main() -> None:
    ur_type = sys.argv[1] if len(sys.argv) > 1 else "ur5e"
    base = ROOT / "assets" / "urdf" / ur_type
    urdf = base / f"{ur_type}.urdf"
    if not urdf.exists():
        sys.exit(f"{urdf} not found; run tools/export_ur_description.sh {ur_type} first")

    convert_meshes(base / "meshes")
    patch_urdf(urdf, ur_type)

    model = mujoco.MjModel.from_xml_path(str(urdf))
    mjcf = base / f"{ur_type}.xml"
    mujoco.mj_saveLastXML(str(mjcf), model)
    print(f"OK: {model.nbody} bodies, {model.njnt} joints -> {mjcf.relative_to(ROOT)}")


if __name__ == "__main__":
    main()
