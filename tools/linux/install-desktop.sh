#!/usr/bin/env bash
# Add an app-menu entry for the editor and the file-manager action "Send to Unreal (Pavlov)".
# Files go to ~/.local/share (a few KB). Re-run after moving this folder.
set -euo pipefail
. "$(dirname "$(readlink -f "$0")")/config.sh"
export WINEPREFIX="$PAVLOV_WINEPREFIX" WINEDEBUG=-all   # for winepath
APPS="${XDG_DATA_HOME:-$HOME/.local/share}/applications"; mkdir -p "$APPS"
ICON_DIR="${XDG_DATA_HOME:-$HOME/.local/share}/icons/hicolor/256x256/apps"; mkdir -p "$ICON_DIR"
ICON=pavlov-modkit
SRC_ICON="$(winepath -u "$UE_ENGINE_WIN" 2>/dev/null)/Engine/Source/Runtime/Launch/Resources/Linux/UnrealEngine.png"
if [ -f "$SRC_ICON" ]; then cp "$SRC_ICON" "$ICON_DIR/$ICON.png"; else ICON=applications-games; fi

cat > "$APPS/pavlov-modkit.desktop" <<EOF
[Desktop Entry]
Type=Application
Name=Pavlov Modkit
GenericName=Unreal Editor (UE 5.1.1, Wine)
Comment=Open the Pavlov Modkit in Unreal Editor
Exec=$UE_TOOLS/pavlov-editor
Icon=$ICON
Terminal=false
Categories=Development;
Keywords=Unreal;UE5;Pavlov;Modkit;Shack;
EOF
echo "App entry: $APPS/pavlov-modkit.desktop"

# KDE Dolphin (KF6) service menu. Must be executable to be used.
SM="${XDG_DATA_HOME:-$HOME/.local/share}/kio/servicemenus"; mkdir -p "$SM"
cat > "$SM/send-to-unreal-pavlov.desktop" <<EOF
[Desktop Entry]
Type=Service
MimeType=all/allfiles;inode/directory;
Actions=sendToUnrealPavlov
X-KDE-Priority=TopLevel

[Desktop Action sendToUnrealPavlov]
Name=Send to Unreal (Pavlov)
Icon=$ICON
Exec=$UE_TOOLS/send-to-unreal %F
EOF
chmod +x "$SM/send-to-unreal-pavlov.desktop"
echo "Dolphin action: $SM/send-to-unreal-pavlov.desktop (restart Dolphin)"

# GNOME Files (Nautilus): Scripts menu.
NS="${XDG_DATA_HOME:-$HOME/.local/share}/nautilus/scripts"
if command -v nautilus >/dev/null 2>&1; then
  mkdir -p "$NS"
  printf '#!/bin/sh\n# Nautilus passes the selection as arguments\nexec "%s" "$@"\n' "$UE_TOOLS/send-to-unreal" > "$NS/Send to Unreal (Pavlov)"
  chmod +x "$NS/Send to Unreal (Pavlov)"; echo "Nautilus script: $NS/Send to Unreal (Pavlov)"
fi
command -v update-desktop-database >/dev/null 2>&1 && update-desktop-database -q "$APPS" || true
