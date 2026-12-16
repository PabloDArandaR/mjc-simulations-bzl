#!/usr/bin/env bash
# Export a UR URDF (xacro-expanded) and its meshes from ROS 2 into assets/urdf/<ur_type>/.
# Usage: tools/export_ur_description.sh [ur_type]   (default: ur5e)
set -euo pipefail

UR_TYPE="${1:-ur5e}"
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
OUT="$ROOT/assets/urdf/$UR_TYPE"

# ROS setup scripts reference unset variables, so relax -u while sourcing.
set +u
source "${ROS_SETUP:-/opt/ros/jazzy/setup.bash}"
set -u

SHARE="$(ros2 pkg prefix --share ur_description)"
mkdir -p "$OUT/meshes"

# Expand xacro to a temp file first so a failure never leaves an empty .urdf behind.
TMP="$(mktemp)"
trap 'rm -f "$TMP"' EXIT
ros2 run xacro xacro "$SHARE/urdf/ur.urdf.xacro" name:=ur ur_type:="$UR_TYPE" > "$TMP"
mv "$TMP" "$OUT/$UR_TYPE.urdf"
trap - EXIT

cp -r "$SHARE/meshes/$UR_TYPE/collision" "$SHARE/meshes/$UR_TYPE/visual" "$OUT/meshes/"

echo "Wrote $OUT/$UR_TYPE.urdf and meshes in $OUT/meshes/"
