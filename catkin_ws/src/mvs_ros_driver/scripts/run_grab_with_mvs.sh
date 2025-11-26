#!/usr/bin/env bash
set -euo pipefail

# Wrapper to run the node with minimal, safe env.
# Usage: run_grab_with_mvs.sh /path/to/config.yaml

if [[ $# -lt 1 ]]; then
  echo "Usage: $0 <config_yaml>" >&2
  exit 1
fi

CONFIG="$1"

exec env MVCAM_COMMON_RUNENV=/opt/MVS/lib \
  rosrun mvs_ros_driver grabImgWithTrigger "$CONFIG"

