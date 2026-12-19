#!/bin/bash
# Compile everything into ./bin
set -e
cd "$(dirname "$0")/.."
mkdir -p bin
for f in solution brute generator validator; do
    g++ -O2 -std=c++17 -o bin/$f $f.cpp
done
echo "build ok"
