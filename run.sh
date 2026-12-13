#!/usr/bin/env sh
set -eu
root=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
cmake -S "$root" -B "$root/build" -DCMAKE_BUILD_TYPE=Release
cmake --build "$root/build" --config Release
(cd "$root/build" && ctest -C Release --output-on-failure)
exec "$root/build/graph_demo" "$@"
