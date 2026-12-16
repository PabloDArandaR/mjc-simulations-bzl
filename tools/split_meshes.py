#!/usr/bin/env python3
"""Split an MJCF model's flat mesh folder into meshes/visual and meshes/collision.

A mesh is "collision" if every geom using it has class="collision", and "visual"
otherwise. Meshes that no geom references are left untouched and reported.
The MJCF is rewritten in place: <mesh file="x.obj"> -> file="visual/x.obj" and
<compiler meshdir> is set to the mesh folder.

Usage: uv run tools/split_meshes.py assets/franka_fr3/fr3v2.xml [--meshdir meshes] [--dry-run]
"""
import argparse
import re
import shutil
import xml.etree.ElementTree as ET
from pathlib import Path


def classify(root: ET.Element) -> dict[str, str]:
    """Map mesh name -> 'visual' | 'collision' from the geoms that reference it."""
    users: dict[str, set[str]] = {}
    for geom in root.iter("geom"):
        mesh = geom.get("mesh")
        if mesh:
            users.setdefault(mesh, set()).add(geom.get("class", ""))
    return {m: ("collision" if cls == {"collision"} else "visual") for m, cls in users.items()}


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("mjcf", type=Path)
    ap.add_argument("--meshdir", default="meshes", help="mesh folder relative to the MJCF")
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()

    mjcf = args.mjcf.resolve()
    meshroot = mjcf.parent / args.meshdir
    text = mjcf.read_text()
    kinds = classify(ET.fromstring(text))

    moves: dict[str, str] = {}  # old file attr -> new file attr
    for mesh in ET.fromstring(text).iter("mesh"):
        file = mesh.get("file")
        name = mesh.get("name") or Path(file).stem
        kind = kinds.get(name)
        if kind and file and "/" not in file:
            moves[file] = f"{kind}/{file}"

    used = set(moves)
    unused = sorted(p.name for p in meshroot.iterdir() if p.is_file() and p.name not in used)

    for old, new in sorted(moves.items()):
        print(f"{old} -> {new}")
        if not args.dry_run:
            (meshroot / new).parent.mkdir(exist_ok=True)
            shutil.move(meshroot / old, meshroot / new)

    def patch_mesh(m: re.Match) -> str:
        tag = m.group(0)
        f = re.search(r'file="([^"]+)"', tag)
        return tag.replace(f'file="{f.group(1)}"', f'file="{moves[f.group(1)]}"') if f and f.group(1) in moves else tag

    new_text = re.sub(r"<mesh\b[^>]*>", patch_mesh, text)
    if re.search(r'meshdir="[^"]*"', new_text):
        new_text = re.sub(r'meshdir="[^"]*"', f'meshdir="{args.meshdir}"', new_text, count=1)
    else:
        new_text = re.sub(r"<compiler\b", f'<compiler meshdir="{args.meshdir}"', new_text, count=1)
    if not args.dry_run:
        mjcf.write_text(new_text)

    print(f"\n{sum(k == 'visual' for k in kinds.values())} visual, "
          f"{sum(k == 'collision' for k in kinds.values())} collision meshes")
    if unused:
        print(f"{len(unused)} unreferenced files left in {args.meshdir}/: {', '.join(unused)}")


if __name__ == "__main__":
    main()
