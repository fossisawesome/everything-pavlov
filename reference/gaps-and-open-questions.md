# Open questions

Things these docs could not establish. If you test one, please contribute the result with the game version and device.

## Needs a headset
**Rendering**
- Do precomputed visibility volumes cull in a mod map?
- Does Execute Console Command accept render cvars such as `r.AllowOcclusionQueries 1`?
- Which device profile and view distance scale does Quest 3 get? UE 5.1 has no Quest 3 profile of its own, so probably the same as Quest 2.
- Does a lit custom master material render correctly? A normal-mapped one?
- Which material quality level does the game use?
- Do static rect lights, dithered fades, translucent billboards and Texture2DArray materials behave?
- Are the texture group caps (for example Weapon 2048) applied by the game?
- Foveation level, Application SpaceWarp state and eye buffer size per headset.
- Does Update 34.3's shader pre-compilation cover mod materials?

**Cost**
- What do widget Redraw Time and switching off scene captures actually save?
- Draw call, GPU and memory figures for typical effects (fake bloom, planar shadows).

**Gameplay**
- Do the old PC-era rules still hold: spawn flags, invisible wall minimum 45 cm and 76°, complex collision for bullets, kill volume under the map?
- Does the community `DOT_Volume` trigger when a pawn only touches its edge?
- Is there a call that tells Quest 2 from Quest 3?

## Needs a server
- Does the dedicated server build navmesh and run AI MoveTo or Behavior Trees for a mod map?
- Can a mod map stream sublevels or level instances in sync?
- How to read each player's head pose on the server.
- Which Pavlov actors are client-owned and can carry Server RPCs.
- What `bSecured` and the 2026 anti-cheat do on Shack.

## Publishing and platforms
- Can a hidden mod be loaded for private testing? Can the kit stage an Android pak locally?
- Does the mod.io upload cook with the same settings as the local kit (including ASTC block size)?
- Android mod pak format and cooked size.
- Do edits to base `/Game` assets reach players, or only the mod folder's contents?
- Do Quest mods run on Steam Frame, and can those players join Quest servers?

## Pavlov API
- Native function bodies are not readable; behaviour comes from reflection and example graphs.
- How GameLogic and round states map to UE GameMode and GameState.
- Which PC features and item IDs are missing on Shack (no official list).
- Which of the wiki's UE 4.21 frameworks have been ported.
- When the low-quality (`LQ`) effect variants are chosen, and how `P_*` and `P_*_Shack` particle systems differ.
- Some example graphs are only partly read; see the [example graph notes](../native-api/example-graphs-gamemodes.md).

## Linux
From [Linux setup](../getting-started/linux-setup.md); everything there was done on one machine (CachyOS, SwayFX, Wine 11.23, AMD). Added 2026-12-08.
- mod.io login, cooking (Windows and Android) and uploading from the Pavlov Workshop under Wine.
- Other desktops: KDE Plasma, GNOME, Hyprland and X11 sessions; whether they need the nested display at all.
- NVIDIA and Intel GPUs; Proton instead of Wine; older Wine versions.
- Whether the editor crash with `X_UnmapWindow` (`BadWindow`) was caused by the Explorer tray registry options (three crashes before removing them, none after).
- What "Update" changes in `Pavlov.uproject` when the "Project file is out of date" prompt appears.
- The auto-import folder (`AutoReimportDirectorySettings`) under Wine.
