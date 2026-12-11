#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
L=lib/RaspiLib
mkdir -p build/objects
includes=(-I"$L/Spider/inc" -I"$L/RaspiLib/inc" -I"$L/RaspiBlocks/inc" -I"$L/BCM2835" -I"$L/smbus/include")
gcc -c "$L/BCM2835/bcm2835_wrapper.c" -o build/objects/bcm.o
for f in "$L"/Spider/src/*.cpp "$L"/RaspiLib/src/*.cpp "$L"/RaspiBlocks/src/*.cpp "$L"/smbus/src/*.cpp; do
  case "$f" in */I2C_bcm2835.cpp|*/I2C_smbus.cpp) continue;; esac
  g++ -std=c++17 -pthread "${includes[@]}" -c "$f" -o "build/objects/$(basename "$f").o"
done
g++ -std=c++17 -pthread "${includes[@]}" src/main.cpp build/objects/*.o -o build/roboter
