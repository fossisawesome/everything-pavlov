#!/usr/bin/env bash
# One-time: create the Wine prefix for the Pavlov Modkit and apply the settings the editor needs.
# Safe to re-run. See getting-started/linux-setup.md, "Wine prefix".
set -euo pipefail
. "$(dirname "$(readlink -f "$0")")/config.sh"
export WINEPREFIX="$PAVLOV_WINEPREFIX" WINEARCH=win64 WINEDEBUG=-all
mkdir -p "$PAVLOV_ROOT"/{logs,cache,import} "$WINEPREFIX"

echo "== wineboot"; wineboot -i >/dev/null 2>&1 || true
echo "== winetricks: vcrun2022 d3dcompiler_47 dxvk corefonts (takes a few minutes)"
winetricks -q --unattended vcrun2022 d3dcompiler_47 dxvk corefonts >"$PAVLOV_ROOT/logs/winetricks.log" 2>&1 \
  || { echo "winetricks failed, see $PAVLOV_ROOT/logs/winetricks.log" >&2; exit 1; }

echo "== drive ${PAVLOV_DRIVE^^}: -> $PAVLOV_ROOT (short paths for Unreal)"
ln -sfn "$PAVLOV_ROOT" "$WINEPREFIX/dosdevices/${PAVLOV_DRIVE}:"

echo "== registry"
reg() { wine reg add "$@" /f >/dev/null; }
# Wine takes the screen size from the root window instead of XRandR. Needed for the nested
# rootful Xwayland display, whose XRandR reports the physical monitor, not the window size.
reg 'HKCU\Software\Wine\X11 Driver' /v UseXRandR   /t REG_SZ /d N
reg 'HKCU\Software\Wine\X11 Driver' /v UseXVidMode /t REG_SZ /d N
# No window manager inside the nested display: Wine places and focuses UE's windows itself.
reg 'HKCU\Software\Wine\AppDefaults\UnrealEditor.exe\X11 Driver' /v Managed /t REG_SZ /d N
# .NET (UnrealBuildTool, AutomationTool) rejects Wine's ICU locale "en-us-posix": use NLS instead.
reg 'HKCU\Environment' /v DOTNET_SYSTEM_GLOBALIZATION_USENLS /t REG_SZ /d 1
# Tray-hiding options were linked to fatal X_UnmapWindow crashes of the editor: make sure they are off.
for k in 'HKCU\Software\Wine\Explorer' 'HKCU\Software\Wine\Explorer\Desktops\Default'; do
  wine reg delete "$k" /v ShowSystray /f >/dev/null 2>&1 || true
done
wine reg delete 'HKCU\Software\Wine\Explorer'   /v NoTrayItemsDisplay /f >/dev/null 2>&1 || true
wine reg delete 'HKCU\Software\Wine\X11 Driver' /v NoTrayItemsDisplay /f >/dev/null 2>&1 || true
timeout 60 wineserver -w || true   # UnrealTraceServer.exe can keep the session alive; don't wait forever
echo "Prefix ready: $WINEPREFIX"
