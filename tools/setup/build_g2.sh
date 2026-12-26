#!/usr/bin/env bash
# Private overlay for the matched YDLidar SDK and Jazzy-compatible driver.
set -eo pipefail
source /opt/ros/jazzy/setup.bash
root=$(cd "$(dirname "$0")/../.." && pwd)
work="$root/external/ydlidar"
mkdir -p "$work"
cd "$work"
touch COLCON_IGNORE
fetch() {
  local repo=$1 rev=$2 archive=$3
  if [[ ! -f "$archive" ]]; then
    curl --fail --location --retry 2 "https://codeload.github.com/YDLIDAR/$repo/tar.gz/$rev" -o "$archive.part"
    mv "$archive.part" "$archive"
  fi
  local actual
  actual=$(gzip -dc "$archive" | { git get-tar-commit-id; cat >/dev/null; })
  [[ "$actual" = "$rev" ]] || { echo "Unexpected revision for $repo" >&2; exit 1; }
  mkdir -p "$repo"
  tar -xzf "$archive" --strip-components=1 -C "$repo"
}
fetch YDLidar-SDK bb4296c870efbcc63b9a3c0fb683c258a9e1a1b3 sdk.tgz
fetch ydlidar_ros2_driver 632e8094b7707443d3930d9e6ab9a94b9396b4c6 g2.tgz
cmake -S YDLidar-SDK -B sdk-build -DBUILD_EXAMPLES=OFF -DCMAKE_INSTALL_PREFIX="$work/sdk"
cmake --build sdk-build -j4
cmake --install sdk-build
# SDK exports -lydlidar_sdk without a library directory. Prefer this exact archive.
colcon --log-base log build --base-paths ydlidar_ros2_driver --build-base build \
  --install-base install --cmake-args "-Dydlidar_sdk_DIR=$work/sdk/lib/cmake/ydlidar_sdk" \
  "-DCMAKE_EXE_LINKER_FLAGS=-L$work/sdk/lib"
