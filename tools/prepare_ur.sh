#!/usr/bin/env bash
# Export a UR description from ROS and convert it for MuJoCo.
# Usage: tools/prepare_ur.sh [ur_type]
set -euo pipefail
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
"$HERE/export_ur_description.sh" "${1:-ur5e}"
uv run --project "$HERE/.." python "$HERE/urdf_to_mujoco.py" "${1:-ur5e}"
