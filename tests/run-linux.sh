#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
g++ -std=c++17 -Wall -Wextra -O2 src/core.cpp src/solver.cpp tests/test.cpp -o "$out/test"
"$out/test"
g++ -std=c++17 -Wall -Wextra -O2 src/core.cpp src/solver.cpp src/ui.cpp src/board.cpp src/report.cpp tests/screens.cpp -o "$out/screens"
(cd "$out" && ./screens)
echo 'Portable screen and input tests passed.'
