#!/usr/bin/env bash
# Run once after the Epic launcher has installed UE 5.1.1 and the Modkit is cloned:
# checks the build IDs match, applies the Modkit's EngineFix (with a backup) and installs UE's prerequisites.
set -euo pipefail
. "$(dirname "$(readlink -f "$0")")/config.sh"
export WINEPREFIX="$PAVLOV_WINEPREFIX" WINEDEBUG=-all
ENGINE=$(winepath -u "$UE_ENGINE_WIN" 2>/dev/null)/Engine
MODKIT=$(dirname "$(winepath -u "$UE_PROJECT_WIN" 2>/dev/null)")
[ -f "$ENGINE/Binaries/Win64/UnrealEditor.exe" ] || { echo "No UnrealEditor.exe under $ENGINE (check UE_ENGINE_WIN)" >&2; exit 1; }
[ -f "$MODKIT/Pavlov.uproject" ] || { echo "No Pavlov.uproject in $MODKIT (check UE_PROJECT_WIN)" >&2; exit 1; }

bid() { grep -o '"BuildId": *"[^"]*"' "$1" | grep -o '[0-9]\+'; }
eid=$(bid "$ENGINE/Binaries/Win64/UnrealEditor.modules")
echo "== build IDs (engine $eid)"
bad=0
for m in "$MODKIT"/Binaries/Win64/UnrealEditor.modules "$MODKIT"/Plugins/*/Binaries/Win64/UnrealEditor.modules; do
  id=$(bid "$m"); printf '  %-60s %s\n' "${m#"$MODKIT"/}" "$id"; [ "$id" = "$eid" ] || bad=1
done
[ $bad = 0 ] || echo "WARNING: a Modkit module was built for another engine build; the editor will ask to rebuild it and fail (no source)." >&2

echo "== EngineFix"
D="$ENGINE/Binaries/Win64/UnrealEditor-UnrealEd.dll"
if cmp -s "$D" "$MODKIT/EngineFix/UnrealEditor-UnrealEd.dll"; then echo "  already applied"
else [ -f "$D.orig" ] || cp -p "$D" "$D.orig"; cp "$MODKIT/EngineFix/UnrealEditor-UnrealEd.dll" "$D"; echo "  applied (original kept as $D.orig)"; fi

echo "== UE prerequisites"
wine "$ENGINE/Extras/Redist/en-us/UEPrereqSetup_x64.exe" /quiet /norestart && echo "  installed"
timeout 60 wineserver -w || true   # UnrealTraceServer.exe can keep the session alive; don't wait forever
