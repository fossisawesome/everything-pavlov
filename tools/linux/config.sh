# Pavlov Modkit on Linux: settings shared by every script in this folder.
# Override any value in ~/.config/pavlov-modkit/config.sh (same syntax); that file is read first.
# See getting-started/linux-setup.md.

_user_cfg="${XDG_CONFIG_HOME:-$HOME/.config}/pavlov-modkit/config.sh"
# shellcheck source=/dev/null
[ -f "$_user_cfg" ] && . "$_user_cfg"

# Folder that holds everything: prefix/ (Wine), modkit/ (git clone), the engine, logs/, cache/, import/.
# Put it on a disk with ~100 GB free. Inside Wine it is mapped to drive P:.
PAVLOV_ROOT="${PAVLOV_ROOT:-$HOME/pavlov}"
PAVLOV_WINEPREFIX="${PAVLOV_WINEPREFIX:-$PAVLOV_ROOT/prefix}"
PAVLOV_DRIVE="${PAVLOV_DRIVE:-p}"   # Wine drive letter (lower case) mapped to PAVLOV_ROOT

# Windows paths as Wine sees them. The Epic launcher installs into <chosen folder>\UE_5.1.
UE_ENGINE_WIN="${UE_ENGINE_WIN:-P:\\UE_5.1\\UE_5.1}"
UE_PROJECT_WIN="${UE_PROJECT_WIN:-P:\\modkit\\Pavlov.uproject}"

# Nested X display that hosts the editor, and (sway only) its workspace and drop hotkey.
UE_XDISPLAY_NUM="${UE_XDISPLAY_NUM:-2}"
UE_WORKSPACE="${UE_WORKSPACE:-5}"
UE_DROP_KEY="${UE_DROP_KEY:-Mod4+i}"
# Size of the nested display when not on sway (WxH). Empty = Xwayland -fullscreen.
UE_XDISPLAY_SIZE="${UE_XDISPLAY_SIZE:-}"

# Derived
UE_TOOLS="${UE_TOOLS:-$(dirname "$(readlink -f "${BASH_SOURCE[0]}")")}"
UE_BIN="$UE_TOOLS/bin"                       # compiled helpers (./build.sh)
UE_LOGS="$PAVLOV_ROOT/logs"
UE_XAUTH="${XDG_RUNTIME_DIR:-/tmp}/ue-xauth-$UE_XDISPLAY_NUM"
UE_PENDING_DROP="${XDG_RUNTIME_DIR:-/tmp}/ue-pending-drop"
have_sway() { [ -n "${SWAYSOCK:-}" ] && command -v swaymsg >/dev/null 2>&1; }
notify() { command -v notify-send >/dev/null 2>&1 && notify-send -a "Pavlov modkit" "$@" || echo "$*" >&2; }
