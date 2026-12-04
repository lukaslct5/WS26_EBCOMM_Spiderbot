#!/usr/bin/env bash
set -euo pipefail

if [[ "$(uname -s)" != Linux ]]; then
    printf '%s\n' 'Dieses Skript ist für Linux gedacht. Starte es auf dem Raspberry Pi.' >&2
    exit 1
fi

project_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
output_dir="$project_dir/build/native"

cmake -S "$project_dir" -B "$output_dir" -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build "$output_dir" --parallel
(cd -- "$output_dir" && ctest --output-on-failure)

printf '\nProgramm: %s\n' "$output_dir/spidey-leg"
