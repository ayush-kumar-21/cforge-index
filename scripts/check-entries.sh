#!/usr/bin/env bash
# For every entry: add its oldest and newest version to a fresh project, build
# the library, then compile and run smoke/<name>.cpp against it.
#   scripts/check-entries.sh [name...]     (default: every <name>.toml)
# Needs `cforge` on PATH. CFORGE_INDEX defaults to this checkout.
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
export CFORGE_INDEX=${CFORGE_INDEX:-$root}
work=$(mktemp -d)
names=("$@"); [ ${#names[@]} -gt 0 ] || { for f in "$root"/*.toml; do names+=("$(basename "$f" .toml)"); done; }
fail=0
for name in "${names[@]}"; do
  [ -f "$root/smoke/$name.cpp" ] || { echo "FAIL $name: no smoke/$name.cpp"; fail=1; continue; }
  versions=$(cforge search "$name" | awk -v n="$name" '$1==n{f=1} f&&/^versions:/{sub("versions: ","");print}')
  # the test project takes the entry's std: header-only libraries compile with it
  std=$(tr -d '\r' < "$root/$name.toml" | sed -n 's/^std = "\(.*\)"$/\1/p')
  for ver in "${versions%%, *}" "${versions##*, }"; do
    dir="$work/$name-$ver"; mkdir -p "$dir"
    if ( cd "$dir" && cforge new p --lang cpp ${std:+--std "$std"} >/dev/null && cd p &&
         cforge add "$name@=$ver" >/dev/null && cforge sync >/dev/null &&
         mkdir -p src && cp "$root/smoke/$name.cpp" src/main.cpp &&
         cforge build >/dev/null && cforge run p >/dev/null ) >"$dir/log" 2>&1; then
      echo "ok   $name $ver"
    else
      echo "FAIL $name $ver"; tail -25 "$dir/log"; fail=1
    fi
  done
done
exit $fail
