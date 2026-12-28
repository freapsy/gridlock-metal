#!/bin/bash
# Run from the project root. Supply the output folder from the 1920x1080
# GRIDLOCK_RIDE, GRIDLOCK_WORLDS=1, GRIDLOCK_CABIN_PROBE=1 development ride.
# Keep the horizontal overscan, so adjacent reflections can overlap.
set -eu
tmp=$(mktemp src/cabin_sky.XXXXXX)
trap 'unlink "$tmp"' EXIT
for f in front right rear left; do
  test "$(head -c 16 "$1/$f.ppm")" = 'P6 1920 1080 255'
  ffmpeg -v error -i "$1/$f.ppm" -vf scale=256:256:flags=area \
    -frames:v 1 -pix_fmt rgba -f rawvideo - >> "$tmp"
done
test "$(wc -c < "$tmp")" -eq 1048576
chmod 644 "$tmp"
mv "$tmp" src/cabin_sky.bin
trap - EXIT
