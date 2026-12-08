# Running the Modkit on Linux

How to run the Pavlov Modkit (Windows Unreal Engine 5.1.1) on Linux with Wine, why each step is needed, and what goes wrong. Written for people and agents. Scripts are in [tools/linux/](../tools/linux/). Added 2026-12-08.

**Tags in this file.** [L] = done and working on the test machine below. [V], [?] as in the [tag table](../README.md#how-facts-are-tagged). Anything about other distros, desktops or GPUs is [?] unless it says otherwise.

**Status.** [L] The editor runs (menus, tooltips, typing, clipboard, importing files from the file manager) and AutomationTool, which packaging uses, builds its scripts including the Modkit's `PavlovUGCPak`. **Not yet done on Linux: mod.io login, cooking and uploading.** See [open questions](../reference/gaps-and-open-questions.md#linux).

## Test machine
| | |
|---|---|
| Distro | CachyOS (Arch based), kernel 7.3 |
| Desktop | SwayFX 0.6.1 (sway, wlroots), Wayland session |
| Xwayland | 24.1.15 |
| Wine | 11.23 (distro package), winetricks |
| GPU | AMD RX 580 (Polaris), Mesa 26.3 RADV |
| Linux .NET SDK | 10.0.114 (only for one fix, see "Packaging") |
| Epic Games Launcher | Windows EGL v2, 0.131.0, inside Wine |
| Engine | UE 5.1.1 for Windows, changelist 23901901 (compatible 23058290) |
| Modkit | branch `5.1.1`, commit `612c8d4` (2024-12-04) |

## Why Wine and not Linux Unreal
- [V] The Modkit has no C++ source: `Source/` holds only the three `*.Target.cs` files. The Pavlov game module and all four plugins (CustomMapTools, VRFramework, JsonUtils, modio_ue4) ship only as `Binaries/Win64/*.dll`, and `EngineFix/` is a Windows DLL. A Linux editor cannot load them and there is nothing to rebuild them from.
- [V] Their `UnrealEditor.modules` BuildId is `23058290`, the same as the Windows UE 5.1.1 from the Epic launcher, so that engine loads them without a rebuild prompt.
- [L] Epic's Linux UE 5.1.1 zip (21.6 GB download, 62 GB unpacked) is therefore not needed.
- [?] A modder reports (2026-12) that `5.1.1` is the main branch, that its uploader also targets Shack, and that `Pavlov-Shack` is deprecated. [Environment setup](environment-setup.md) still points Shack users to `Pavlov-Shack`.

## Requirements
**Disk** [L]: engine 50 GB (Win64 editor with Starter Content, Engine Source, Android and Linux options), Wine prefix 4 GB (of it 960 MB WebView2 and 700 MB Epic launcher), Modkit clone 1.5 GB, NuGet cache about 0.9 GB, shader caches grow with use. Put it all on one disk with about 100 GB free; nothing has to live in your home folder.

**RAM** [V]: 16 GB minimum for cooking ([environment setup](environment-setup.md#hardware)).

**GPU**: Vulkan for DXVK. [L] AMD with Mesa RADV. [?] NVIDIA and Intel untested.

**Session**: [L] a Wayland session with Xwayland 24.1. [?] Xwayland 23.1 or newer should be enough (rootful `-geometry`). For X11 sessions see [Desktop environments](#desktop-environments).

**Packages.** [L] Arch names are tested; the others are the usual names for the same programs and are [?].

| Need | Arch / CachyOS | Debian / Ubuntu [?] | Fedora [?] |
|---|---|---|---|
| Wine, winetricks | `wine winetricks` | `wine64 winetricks` (or WineHQ packages) | `wine winetricks` |
| `winegcc` (builds 2 helpers) | in `wine` | `wine64-tools` | `wine-devel` |
| Xwayland | `xorg-xwayland` | `xwayland` | `xorg-x11-server-Xwayland` |
| X tools | `xdotool xorg-xauth util-linux` | `xdotool xauth util-linux` | `xdotool xorg-x11-xauth util-linux` |
| C compiler, X headers | `gcc libx11 libxext libxfixes libxcursor` | `build-essential libx11-dev libxext-dev libxfixes-dev libxcursor-dev` | `gcc libX11-devel libXext-devel libXfixes-devel libXcursor-devel` |
| Clipboard bridge | `wl-clipboard` | `wl-clipboard` | `wl-clipboard` |
| Linux .NET SDK (8 or newer) | `dotnet-sdk` | `dotnet-sdk-8.0` | `dotnet-sdk-8.0` |
| Notifications, misc | `libnotify python git` | `libnotify-bin python3 git` | `libnotify python3 git` |

[?] Distro Wine can be old (Debian 12 ships Wine 8). Everything here was done with Wine 11.23; older Wine may behave differently.

## Setup, step by step
1. **Folder and Modkit.** Pick a folder on the big disk; the scripts call it `PAVLOV_ROOT` (default `~/pavlov`). Clone the Modkit into `$PAVLOV_ROOT/modkit`:
   `git clone --branch 5.1.1 https://github.com/vankruptgames/PavlovVR-ModKit.git "$PAVLOV_ROOT/modkit"`
   [V] The repository uses no Git LFS files.
2. **Tools.** Copy [tools/linux/](../tools/linux/) anywhere and run `./build.sh`. If `PAVLOV_ROOT` is not `~/pavlov`, or the engine goes elsewhere, set the values from `config.sh` in `~/.config/pavlov-modkit/config.sh`.
3. **Wine prefix.** `./setup-prefix.sh`. It creates the prefix, installs `vcrun2022 d3dcompiler_47 dxvk corefonts` with winetricks, maps drive `P:` to `PAVLOV_ROOT` (short paths; Unreal dislikes long ones), and sets the registry values explained under [How the editor is hosted](#how-the-editor-is-hosted). [L]
4. **Epic Games Launcher in Wine.** Download the Windows installer from epicgames.com (`EpicGamesLauncherSetup.exe`, EGL v2) and run `WINEPREFIX=$PAVLOV_ROOT/prefix wine EpicGamesLauncherSetup.exe`. It installs Edge WebView2 by itself. [L] Then start it with `./epic-wine` and sign in.
   - [L] Go to **Develop → Tools → Unreal Engine**, choose **5.1.1**, install location **`P:\`** (the launcher adds `UE_5.1`, giving `P:\UE_5.1\UE_5.1`), and tick the options from [environment setup](environment-setup.md#unreal-engine). The download ran at about 40 MB/s; 189,163 files.
   - [L] The launcher crashed after the install had finished. The install was complete: its log shows `All files committed to disk ... corrupt_count=0` and `ProductState ... CanLaunch`.
   - [L] The native Linux Epic launcher (`epic-games-launcher-bin`, EGL v2 preview 0.128) offers only "Get for Linux" for Unreal Engine, so it cannot install the Windows engine.
   - Launcher quirks and fixes: see [Problems and fixes](#problems-and-fixes).
5. **After the install.** `./post-install.sh`: checks the BuildIds match, copies `EngineFix/UnrealEditor-UnrealEd.dll` over the engine's (keeps `.orig`), and runs `UEPrereqSetup_x64.exe /quiet`. [L]
6. **Menu entries.** `./install-desktop.sh` adds an app entry "Pavlov Modkit" and a file-manager action "Send to Unreal (Pavlov)" (Dolphin service menu; a Nautilus script if Nautilus is installed). [L] Dolphin, [?] Nautilus.
7. **First start.** `./pavlov-editor` (or the app entry). [L] The first start compiled shaders for about 9 minutes (RX 580, 12 threads); later starts take under a minute. Close the Epic launcher first: the editor needs a fresh Wine session (the script refuses otherwise).
8. **Packaging prerequisite.** `./ue-nuget-prefetch` once (needs the Linux .NET SDK). See [Packaging](#packaging-automationtool). [L]
9. **mod.io login and upload.** As in [environment setup](environment-setup.md#log-in-to-modio) and [publishing and testing](../mapping/publishing-and-testing.md). [?] Not yet done on Linux.

Expected harmless messages [L]: many `Error:` lines in `Saved/Logs/Pavlov.log` such as `ObjectProperty FShotConcurrencyQuality::Quest is not initialized properly. Module:Pavlov` (warnings from the closed Pavlov module) and `LogTemp: Error: Accepted EULA`. A "Project file is out of date" prompt at start can be answered **Not Now**; see [Problems and fixes](#problems-and-fixes).

## How the editor is hosted
[L] Unreal's menus, submenus, tooltips and dialogs are separate top-level windows that Unreal places and focuses itself. Under a Wayland compositor that acts as the X11 window manager (sway here) this breaks: sway re-centres every floating X11 window on each move or resize request, and gives and takes focus in ways Wine does not expect, so menus open in the middle of the screen or close early.

The working setup runs the editor on a **nested rootful Xwayland display** (`Xwayland :2`), which the compositor shows as one ordinary window. There is **no window manager inside it**, so Wine does the window manager's job, as on Windows:

| Piece | Why |
|---|---|
| `ue-xdisplay` | Starts `Xwayland :2` with an xauth cookie (only your programs can connect). On sway it moves it to its own workspace, sizes it to the tile, floats other windows opened there and binds the drop key. Elsewhere it runs `-fullscreen` or at `UE_XDISPLAY_SIZE` [?]. |
| Registry `AppDefaults\UnrealEditor.exe\X11 Driver\Managed=N` | Wine treats all UE windows as unmanaged and places and focuses them itself. |
| Registry `X11 Driver\UseXRandR=N`, `UseXVidMode=N` | Rootful Xwayland reports the physical monitor through XRandR, not the window size; without this Wine maximizes the editor to the monitor size and the window is cut off. Wine then uses the root window size. |
| Fresh Wine session per launch (`wineserver -k`) | Wine reads the screen size once per session. `UnrealTraceServer.exe daemon`, which the editor starts, keeps running after the editor closes and so keeps the session alive; the next launch then got the old, half size. |
| `ue-fitwin.exe max` (Winelib) | Maximizes the editor so it fills the display, whatever size it last saved. |
| `ue-focus-keeper` | With no window manager, when a focused submenu closes X focus falls to the root window; Wine reports the app as deactivated and Unreal closes the whole menu. This hands focus back to the last Unreal window. |
| `ue-region-bridge` (`ue-rgnwatch.exe` + `ue-shaper`) | Unreal keeps tooltip windows at a fixed size (512×92) and shows only a part of them with a window region (`SetWindowRgn`). Wine 11 did not apply the region as an X11 shape, so old tooltips stayed visible and overlapped. The watcher reads each region in Wine about 60 times a second and the shaper applies it. |
| `ue-clipboard-bridge` | A rootful Xwayland has no clipboard link to the desktop. Syncs **text** both ways with `wl-copy`/`wl-paste`. Unreal copies nodes and actors as text, so editor copy and paste works. |
| `ue-xdnd-drop`, `send-to-unreal`, `ue-drop-pending` | Drag and drop from a Wayland file manager cannot reach a rootful Xwayland. The file-manager action remembers the files; the drop key (sway: `Mod4+i`) replays them into the window under the mouse as a real XDND drag. The Content Browser imports them into the folder under the mouse. |

Importing files [L]: right-click files → **Send to Unreal (Pavlov)**, hover a Content Browser folder, press the drop key. Alternatively let Unreal auto-import a folder: with the editor closed, add to `<Modkit>/Saved/Config/WindowsEditor/EditorPerProjectUserSettings.ini`:
```ini
[/Script/UnrealEd.EditorLoadingSavingSettings]
bMonitorContentDirectories=True
bAutoCreateAssets=True
bPromptBeforeAutoImporting=False
+AutoReimportDirectorySettings=(SourceDirectory="P:/import/",MountPoint="/Game/Imported/",Wildcards=)
```
New files in `$PAVLOV_ROOT/import` are then imported into `/Game/Imported`. [L] Settings written; [?] the import itself was not tested, since the drop key covered the need.

## Desktop environments
| Session | Status | Notes |
|---|---|---|
| sway / SwayFX (wlroots) | [L] | Everything above. Workspace `UE_WORKSPACE` (default 5) holds the editor. |
| Other wlroots compositors (Hyprland, river, Wayfire…) | [?] | The nested display is plain rootful Xwayland, so it should work. `ue-xdisplay` uses `-fullscreen` (or `UE_XDISPLAY_SIZE`); bind `ue-drop-pending` to a key yourself. |
| KDE Plasma (Wayland) | [?] | As above. KWin is a full X11 window manager, so Unreal might also work on plain XWayland without the nested display; then remove the `Managed=N` AppDefaults key, or the editor's main window is unmanaged. |
| GNOME (Wayland) | [?] | As KDE. For the file-manager action use the Nautilus script. |
| X11 sessions (Xorg) | [?] | No rootful Xwayland: `ue-xdisplay` refuses. Run `wine` with the editor directly on the X server; a normal X window manager should place Unreal's popups. Remove the `Managed=N` key first. The focus and region helpers may still help. |

## Packaging (AutomationTool)
The Pavlov Workshop cooks and uploads through AutomationTool (UAT), a .NET 6 tool that compiles its scripts on first use. Under Wine that failed in two ways [L]:
1. **NuGet signatures.** `error NU3018: ... signing certificate is not trusted`, `NU3037: ... validity period has expired`, `NU3028`. Wine's .NET cannot validate nuget.org's signature chain. NuGet only verifies a package when it first extracts it into its cache, so `ue-nuget-prefetch` downloads each rejected package (exact version) with Linux `dotnet` into the prefix's cache (`drive_c/users/<user>/.nuget/packages`) and repeats until restore passes. The cache ended up with 146 packages.
   - The set Wine's .NET 6 restores differs from what a Linux SDK 10 restore of the same projects produces (Windows targeting packs, package pruning, an older `Newtonsoft.Json` chain pulling `System.*` 4.3.0 packages). That is why the script fetches exactly what Wine rejects instead of restoring the projects on Linux.
   - Never let a Linux `NUGET_PACKAGES` path reach the Wine process: Wine reads `/run/...` as `P:\run\...`, an empty cache, and every package fails (it also creates a stray folder tree there). The script runs UAT with a clean environment.
2. **Locale.** `error MSB4018: The "ResolveAssemblyReference" task failed unexpectedly ... CultureNotFoundException: en-us-posix is an invalid culture identifier`. .NET gets that name through Wine's ICU. `DOTNET_SYSTEM_GLOBALIZATION_USENLS=1` makes .NET use Wine's NLS functions instead; `setup-prefix.sh` puts it in the prefix's `HKCU\Environment` so every Wine program gets it.

[L] Result: `BUILD SUCCESSFUL`, `AutomationTool exiting with ExitCode=0` for `Turnkey -command=VerifySdk`, with `PavlovUGCPak.Automation` built. [?] A full cook and upload were not run.

## Problems and fixes
| Symptom | Cause | Fix |
|---|---|---|
| [L] Menus open in the middle of the screen (editor directly on the compositor's XWayland) | sway centres floating X11 windows on every configure request | Nested display (`pavlov-editor`) |
| [L] Menus close when moving through submenus quickly | X focus falls to root when a submenu closes | `ue-focus-keeper` |
| [L] Tooltips cramped and stacked on top of old ones | Window regions not applied as X shapes | `ue-region-bridge` |
| [L] Editor cut off, or maximized larger than its window | Wine used XRandR (monitor size) | `UseXRandR=N` |
| [L] Editor maximized to half the window | Wine session from an earlier launch kept the old size | Fresh session; close the Epic launcher before starting |
| [L] Editor exits with `X Error of failed request: BadWindow ... X_UnmapWindow` when another Wine program starts | [?] Explorer tray registry options `ShowSystray` / `NoTrayItemsDisplay` (set earlier to hide a tray box). Three crashes, none after removing them | Don't set them; `setup-prefix.sh` deletes them |
| [L] "Project file is out of date. Would you like to update it?" at start | `Build.bat -Mode=QueryTargets` fails in Wine's `cmd` (`Can't recognize 'dotnet "..\..\Engine\Binaries\DotNET\UnrealBuildTool\UnrealBuildTool.dll" ...'`), so `Unable to read target info`. Run directly with the bundled `dotnet.exe`, UBT works but reports `Unable to construct target rules` (no module source) | Harmless: **Not Now**. [?] What **Update** changes in `Pavlov.uproject` was not checked |
| [L] AutomationTool: `NU3018/NU3028/NU3037` | Signature validation under Wine | `ue-nuget-prefetch` |
| [L] AutomationTool: `MSB4018 ... en-us-posix` | Wine ICU locale name | `DOTNET_SYSTEM_GLOBALIZATION_USENLS=1` |
| [L] AutomationTool run by hand: `IOException: Invalid access at System.ConsolePal.SetConsoleOutputEncoding` | `-utf8output` with output redirected to a file | Leave out `-utf8output` when running UAT yourself |
| [L] Epic launcher window grey | Wine's Wayland driver can't show WebView2 | Use the X11 driver (`DISPLAY` set; `epic-wine` does) |
| [L] Epic launcher crashes on Develop or Fab (`Unhandled page fault` after DXVK creates a swapchain) | WebView2 GPU compositing | `WEBVIEW2_ADDITIONAL_BROWSER_ARGUMENTS="--disable-gpu --disable-gpu-compositing"` (`epic-wine`) |
| [L] No mouse cursor over the Epic launcher (clicks work) | `get_icon_ptr icon handle ... from other process`: WebView2 sets a cursor owned by another process | `cursor-overlay` draws one (`epic-wine` starts it) |
| [L] Small empty box (164×52) next to the launcher on sway | Wine's fallback tray window (sway has no XEmbed tray) | Harmless; move it to the scratchpad |
| [L] Drop refused (`drop refused here`) | Unreal's Slate ignores `DragOver` until the real cursor position changes | `ue-xdnd-drop` moves the cursor by a pixel during the drag |

## Tried and abandoned
[L] Don't retry these without a new idea:
- **Linux Unreal**: cannot load the Win64-only Modkit modules (see top).
- **Editor directly on the compositor's XWayland, sway**: menus centred; a helper moving them back fought sway in a loop (every animation frame is a configure request, sway re-centres each).
- **Same with `Managed=N`** and a helper handing the main window back to sway: menus placed right, but focus loss closed them, and Wine and X disagreed about the main window's position (clicks offset).
- **Turning popups into override-redirect behind Wine's back** (unmap, flag, remap): menus were placed right but closed early when moving through submenus [?] (probably the unmap seen as hiding).
- **Wine virtual desktop** (`explorer /desktop=…`): Wine requested fullscreen at 1920×1080 regardless of the size asked for (tested with Notepad and the Epic launcher; in the launcher, clicks did not register).
- **Wine Wayland driver** for the Epic launcher: grey window.

## For agents
- Logs: `$PAVLOV_ROOT/logs/editor-*.log` (Wine output, `WINEDEBUG=err+all`), `<Modkit>/Saved/Logs/Pavlov.log` (Unreal), `logs/focus-keeper.log`, `logs/region-bridge.log`, `logs/uat-verifysdk.log`; AutomationTool: `drive_c/users/<user>/AppData/Roaming/Unreal Engine/AutomationTool/Logs/`.
- Inspect the nested display: `DISPLAY=:2 XAUTHORITY=$XDG_RUNTIME_DIR/ue-xauth-2 tools/linux/bin/xwinlist unrealeditor` lists windows with override-redirect flag, geometry and type. Debug output: `FOCUS_DEBUG=1` (focus keeper), `SHAPER_DEBUG=1` (shaper), `XDND_DEBUG=1` (drop; `XDND_X`/`XDND_Y` force a drop point).
- Wine user-mode tools for Windows-side facts (window regions, real screen size, window placement) are easy with `winegcc`; see `src/ue-fitwin.c` and `src/ue-rgnwatch.c`.
- Be careful starting extra Wine GUI programs while the editor runs; the crash above happened exactly then (before the tray fix).
- `pkill -f PATTERN` also matches the shell running it when the pattern is in its own command line; use a bracket trick (`'[U]nrealEditor'`) or match exact names.
- Keep big files off small system disks: engine, prefix, NuGet and shader caches all go under `PAVLOV_ROOT`.
