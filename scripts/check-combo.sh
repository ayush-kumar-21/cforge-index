#!/usr/bin/env bash
# Build and run combo/main.cpp against every library in combo/libs.txt (newest
# version of each) in one project. Needs `cforge` on PATH.
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
export CFORGE_INDEX=${CFORGE_INDEX:-$root}
work=$(mktemp -d)
cd "$work"
cforge new combo --lang cpp >/dev/null
cd combo
# tr: a Windows checkout may give the list CRLF line endings
while read -r lib; do [ -z "$lib" ] || cforge add "$lib" >/dev/null; done < <(tr -d '\r' < "$root/combo/libs.txt")
mkdir -p src
cp "$root/combo/main.cpp" src/main.cpp
cforge build
cforge run combo >/dev/null
echo "ok   combo ($(wc -l < "$root/combo/libs.txt" | tr -d ' ') libraries)"
