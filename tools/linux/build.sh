#!/usr/bin/env bash
# Build the helpers into ./bin. Needs gcc, the X11/Xext/Xfixes/Xcursor headers and winegcc (Wine dev tools).
set -euo pipefail
cd "$(dirname "$(readlink -f "$0")")"
mkdir -p bin
cc() { echo "  $1"; gcc -O2 -Wall -o "bin/$1" "src/$1.c" "${@:2}"; }
echo "X11 helpers:"
cc xwinlist            -lX11
cc ue-focus-keeper     -lX11
cc ue-shaper           -lX11 -lXext
cc ue-xdnd-drop        -lX11
cc ue-clipboard-bridge -lX11 -lXfixes
cc cursor-overlay      -lX11 -lXcursor -lXext
echo "Winelib helpers (winegcc):"
for t in ue-fitwin:user32 ue-rgnwatch:user32,gdi32; do
  n=${t%%:*}; libs=$(echo "${t#*:}" | sed 's/\([a-z0-9]*\)/-l\1/g; s/,/ /g')
  echo "  $n.exe"
  # shellcheck disable=SC2086
  winegcc -O2 -mconsole -o "bin/$n.exe" "src/$n.c" $libs
done
echo "Done: $(ls bin | wc -l) files in $(pwd)/bin"
