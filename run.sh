#!/usr/bin/env sh
set -eu

# Configure and compile from the directory containing this script.
root=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
cmake -S "$root" -B "$root/build" -DCMAKE_BUILD_TYPE=Release
cmake --build "$root/build" --config Release

# Stop on a failed regression before starting the demo or selected solver.
(cd "$root/build" && ctest -C Release --output-on-failure)
exec "$root/build/graph_demo" "$@"
