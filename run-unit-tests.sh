#!/usr/bin/env bash

# Copyright 2026 Comcast Cable Communications Management, LLC
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
# http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
#
# SPDX-License-Identifier: Apache-2.0

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="build-dev"
BUILD_ONLY=false
NO_BUILD=false
CLEAN=false
UNIT_FILTER=""
BUILD_ARGS=()

usage() {
  cat <<EOF
Usage: ./run-unit-tests.sh [options]

Builds test binaries via ./build.sh +tests, then runs utApp only.

Options:
  --clean                      Remove build-dev before building
  --build-only                 Build tests only; do not run
  --no-build                    Skip building; run utApp from build-dev/test
  --unit-filter <gtest-filter> GTest filter passed to utApp
  --transport-src <dir>        Build and install this transport checkout, then
                               build the client against it
  --transport-root <prefix>    Build the client against an already installed
                               transport (contains lib/cmake/FireboltTransport)
  --help                       Show this help

Examples:
  ./run-unit-tests.sh
  ./run-unit-tests.sh --unit-filter "ActionsUTest.*"
  ./run-unit-tests.sh --transport-src ../firebolt-cpp-transport
  ./run-unit-tests.sh --transport-root /opt/firebolt-transport
EOF
}

clear_stale_coverage_data() {
  local target_dir="$1"
  if [[ ! -d "$target_dir" ]]; then
    return
  fi

  # Old .gcda/.gcov files can carry checksums from a different binary revision.
  # Remove them before test execution to prevent libgcov overwrite warnings.
  # No mapfile: macOS bash 3.2 does not have it
  local count
  count=$(find "$target_dir" -type f \( -name '*.gcda' -o -name '*.gcov' \) -print -delete | wc -l)
  if [[ $count -gt 0 ]]; then
    printf '[run-unit-tests] Removed %d stale coverage files from %s\n' "$count" "$target_dir"
  fi
}

while [[ $# -gt 0 ]]; do
  case "$1" in
    --clean)
      CLEAN=true
      ;;
    --build-only)
      BUILD_ONLY=true
      ;;
    --no-build)
      NO_BUILD=true
      ;;
    --unit-filter)
      if [[ $# -lt 2 || -z "${2:-}" || "$2" == --* ]]; then
        echo "Missing value for --unit-filter" >&2
        usage
        exit 1
      fi
      UNIT_FILTER="${2:-}"
      shift
      ;;
    --transport-src|--transport-root)
      if [[ $# -lt 2 || -z "${2:-}" || "$2" == --* ]]; then
        echo "Missing value for $1" >&2
        usage
        exit 1
      fi
      BUILD_ARGS+=("$1" "$2")
      shift
      ;;
    --help|-h)
      usage
      exit 0
      ;;
    *)
      echo "Unknown option: $1" >&2
      usage
      exit 1
      ;;
  esac
  shift
done

cd "$ROOT_DIR"

if [[ "$CLEAN" == true ]]; then
  rm -rf "$BUILD_DIR"
fi

if [[ "$NO_BUILD" == false ]]; then
  # ${a[@]+...}: bash 3.2 (macOS) treats an empty array as unbound under `set -u`
  ./build.sh +tests ${BUILD_ARGS[@]+"${BUILD_ARGS[@]}"}
fi

if [[ "$BUILD_ONLY" == true ]]; then
  echo "Build complete. Skipping test execution (--build-only)."
  exit 0
fi

clear_stale_coverage_data "$BUILD_DIR"

cd "$BUILD_DIR/test"
export LD_LIBRARY_PATH="../src:${LD_LIBRARY_PATH:-}"

unit_cmd=(./utApp)
if [[ -n "$UNIT_FILTER" ]]; then
  unit_cmd+=("--gtest_filter=$UNIT_FILTER")
fi
echo "[run-unit-tests] Running unit tests: ${unit_cmd[*]}"
"${unit_cmd[@]}"