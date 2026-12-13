#!/usr/bin/env bash
# Run from the source checkout with g++, FFmpeg and ImageMagick 7.
set -euo pipefail
cd "$(dirname "$0")/.."
work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT
g++ -std=c++17 -O3 -ffast-math -march=native -fopenmp art/glass.cpp -o "$work/glass"
"$work/glass" 3200 4 | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgba \
  -s 3200x800 -i - -start_number 0 -frames:v 2 "$work/layer-%d.png"
magick "$work/layer-0.png" -define webp:method=6 -define webp:lossless=true dist/calyco.webp
magick "$work/layer-1.png" -define webp:method=6 -quality 91 dist/refraction.webp
