#!/bin/bash
# Copies the SE98 icons named in fileicons/se98.json from the installed SE98
# icon theme. 32px so they stay sharp at 2x scaling (VS Code draws them at 16).
set -euo pipefail

here=$(cd "$(dirname "$0")" && pwd)
size=${SIZE:-32}
src=""
for d in "${SE98_DIR:-}" ~/.local/share/icons/SE98 ~/.icons/SE98 /usr/share/icons/SE98; do
    if [[ -n "$d" && -d "$d" ]]; then src=$d; break; fi
done
[[ -n "$src" ]] || { echo "SE98 icon theme not found; set SE98_DIR" >&2; exit 1; }

out="$here/fileicons/images"
rm -rf "$out"
mkdir -p "$out"

missing=0
for name in $(python3 -c 'import json,sys; print("\n".join(json.load(open(sys.argv[1]))["iconDefinitions"]))' "$here/fileicons/se98.json"); do
    f=$(ls "$src"/*/"$size"/"$name".png 2>/dev/null | head -n1 || true)
    if [[ -n "$f" ]]; then
        cp -L "$f" "$out/$name.png"
    else
        echo "missing: $name" >&2
        missing=1
    fi
done
echo "Copied icons from $src ($size px) to $out"
exit $missing
