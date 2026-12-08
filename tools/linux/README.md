# Linux tools for the Pavlov Modkit

Scripts and small helper programs to run the Windows Modkit (UE 5.1.1) under Wine on a Linux Wayland desktop. What each one does and why: [getting-started/linux-setup.md](../../getting-started/linux-setup.md).

| File | Use |
|---|---|
| `config.sh` | Settings (paths, display number, workspace, drop key). Override in `~/.config/pavlov-modkit/config.sh`. |
| `build.sh` | Builds the helpers in `src/` into `bin/` (gcc, X11 headers, `winegcc`). |
| `setup-prefix.sh` | One-time Wine prefix: winetricks, drive `P:`, registry settings. |
| `epic-wine` | Epic Games Launcher in the prefix, with its Wine workarounds. |
| `post-install.sh` | After the engine install: BuildId check, EngineFix, UE prerequisites. |
| `install-desktop.sh` | App-menu entry and file-manager "Send to Unreal (Pavlov)" action. |
| `pavlov-editor` | Starts the editor on the nested display with all helpers. |
| `ue-xdisplay` | Nested rootful Xwayland display (sway: own workspace, drop hotkey). |
| `ue-region-bridge` | Applies Unreal's window regions (tooltips) as X11 shapes. |
| `send-to-unreal`, `ue-drop-pending` | Import files into the Content Browser folder under the mouse. |
| `ue-nuget-prefetch` | Lets AutomationTool (packaging) restore its NuGet packages under Wine. |
| `src/*.c` | Helpers: `ue-focus-keeper`, `ue-shaper`, `ue-clipboard-bridge`, `ue-xdnd-drop`, `xwinlist`, `cursor-overlay` (X11); `ue-fitwin`, `ue-rgnwatch` (Winelib). |

Tested on one machine (CachyOS, SwayFX, Wine 11.23, AMD); see the test machine table in the setup doc. Everything else is untested: please report results.
