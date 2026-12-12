# Troubleshooting

Symptom-to-fix lookup. Sources: pavlovwiki (Workshop_troubleshooting, Getting_Started FAQ, Quest_Troubleshooting) and mod.io "Failed to Package for Android". [V]

## Packaging and upload

| Symptom | Fix |
|---|---|
| **Failed to Package for Android** | The popup is not the real error. In the Output Log, scroll up to the first `Error:`, `PackagingResults: Error:`, `Ensure condition failed` or `Unknown Cook Failure`. Usual suspects: corrupt WAV/OGG (BulkData / Invalid Payload), imported or skeletal meshes, materials, Blueprints with compile errors, migrated assets. Remove the newest assets one at a time. Fix Up Redirectors, Save All, restart. Delete `Saved` and `Intermediate` (never `Content`). |
| Cook console repeats the same text | Likely out of RAM ([setup](../getting-started/environment-setup.md#hardware)). |
| Local Android cook (UnrealEditor-Cmd cook commandlet) stalls: the log repeats `Cooked packages N Packages Remain M` with no progress, and `Exceeded max memory on all configured triggers: CookSettings.MemoryMinFreePhysical: Available physical memory XMiB is less than 2048MiB` | Out of RAM, for example an open editor using about 10 GB on a 16 GB PC. Close or restart the editor to free memory, then cook again [E] (Added 2026-12-09, UE 5.1.1 Modkit). Seen again as a garbage-collection loop near the end of the cook; cooking right after a fresh editor restart avoids it [E] (2026-12-10). |
| Cooked mod imports something under `/Game` or another mod's `UGC` folder | A cast, variable or spawn refers to a `/Game` Blueprint (for example `BP_PavlovController`) or to another mod. Find components by name instead of casting, and run the [local cook check](../scripting/building-a-gamemode-by-script.md#local-cook-check-before-every-upload) before uploading [E] (Added 2026-12-10). |
| Map file is only a few MB | Assets are outside the mod folder, or the cook failed. |
| mod.io **Send** button does nothing | Antivirus is blocking it; whitelist the editor. |
| Import stuck at 100% | Import into a different folder. |
| "preload dependency data … Event Driven Loader" | Use the newest Modkit, or disable event-driven loading in project settings. |

## Map does not appear or load

| Symptom | Fix |
|---|---|
| Not in the offline map list | The definition is in the mod folder; Game Logic is placed in the level and links the definition; the definition links the level (Shack: **Quest Map**); game-mode tags are right (untick Custom unless it is custom). |
| "Definition not found" | UGC id mismatch; definition not directly in the mod folder; several UGC folders; save and reopen the project. |
| Loads to the lobby | Definition link, or Game Logic missing. |
| Loads into `Datacenter` | Spawns missing or wrong for the mode; a dependency was removed or made private; (PC) the item is not public or unlisted. |
| Not visible on Shack at all | The mod is still hidden on mod.io, or has no Oculus file ([publishing](../mapping/publishing-and-testing.md)). |
| Old version keeps loading | Delete the map from the headset, open and close Shack, re-upload. Overwriting is not always enough. |
| **Network Checksum mismatch** | Server and client versions differ. Check the server has the current version, restart it, delete the cached map on the Quest (`Android/data/com.vankrupt.pavlovbeta/files/maps/`; old-kit folder names start `SVR_`, Modkit 3.0 names unconfirmed [?]), reboot the Quest, rejoin. |

## In editor

| Symptom | Fix |
|---|---|
| Actors vanish after Build All | Apply [EngineFix](../getting-started/environment-setup.md#enginefix-actors-vanish-after-build-all). |
| Large black areas after Build | Lightmap UV problem ([rendering](../quest-and-performance/ue51-rendering-materials-and-lighting.md)). |
| "Bad size" label on a spawn | The spawn clips geometry. Nudge it, check collision. |
| Invisible blockers in open space | Check collision, reload the project, nudge meshes and rebuild. |
| PIE error "Infinite loop detected", naming a different function each run, with no loop in the graph | An exec wire leads a node back into itself (exec cycle), for example the same node twice in a scripted chain ([pitfalls](../scripting/ue51-blueprint-reference.md#pitfalls)) [E] (Added 2026-12-10). |
| Compile error `Option 1: Unsupported type Wildcard` on a Select node | Every option pin has only a literal default. Wire one option from a typed node or variable, or use a Branch ([pitfalls](../scripting/ue51-blueprint-reference.md#pitfalls)) [E] (Added 2026-12-10). |
| Editor runs out of memory during scripted Blueprint rebuilds | Each scripted graph edit is an undo transaction. Clear the undo buffer every few hundred edits and restart between big rebuilds ([building by script](../scripting/building-a-gamemode-by-script.md#tooling)) [E] (Added 2026-12-10). |
| Placed actors do not replicate in a multiplayer PIE test; the log says "NOT Supported" | The level is an unsaved `/Temp` level. Save it first ([testing in the editor](../scripting/building-a-gamemode-by-script.md#testing-in-the-editor)) [E] (Added 2026-12-10). |
| Migrated map is broken | Migrate into `Content`, move into the mod folder, Fix Up Redirectors, recompile all Blueprints. |

## In game

| Symptom | Fix |
|---|---|
| Textures or models missing | Assets outside the mod folder; unresolved redirectors; material does not compile for mobile. Shack material instances are the safe choice, though custom master materials also render on Quest [H]. |
| Weapons and items nearly black | Add reflection captures overlapping the play area ([map workflow](../mapping/map-making-workflow.md#required-and-common-actors)). |
| Grey checkerboard gun skin | Enable "Used with Skeletal Mesh" on the material. |
| Default material on an Instanced Static Mesh; the log warns about the material's usage | Enable "Used with Instanced Static Meshes" (`bUsedWithInstancedStaticMeshes`, Python `used_with_instanced_static_meshes`) on the material [E] (Added 2026-12-10, UE 5.1.1 Modkit). |
| Grey checker default material on a mesh, fine in the editor | Search the cook log for `Failed to compile Material ... SF_VULKAN_ES31_ANDROID`. One known cause: a ComponentMask taking A from a TextureSample's RGB output; use the A pin ([rendering](../quest-and-performance/ue51-rendering-materials-and-lighting.md#compiles-on-pc-fails-for-android-e)) [E]. |
| Hitch when many instances of a script-built Blueprint update in one frame; its functions are far slower per call than similar ones | Duplicate local variables stacked by scripted graph rebuilds. Count repeated `VarName` entries in the exported function entry node and remove the copies ([editor pitfalls](../scripting/gamelogic-proxies-and-modinitializer.md#editor-pitfalls-e)) [E]. |
| Shots between points on an instanced mesh do nothing, shots near a point work | The hit-matching radius is less than half the spacing between points. Fall back to the nearest point within about 60 cm ([matching bullet hits](../scripting/pavlov-api-verified-from-editor.md#bullets-collision-and-damage)) [E] (Added 2026-12-10). |
| Bots do not move | Nav Mesh Bounds Volume missing or edited; link separate areas with Nav Link Proxy. |
| Legacy bow kit breaks | Known incompatible with TTT, SND, HIDE, PUSH and PROPHUNT. |
| Quest app update loops or will not start | Delete app data, uninstall, reboot, reinstall; remove other branches and accounts; uninstall Live before RC; factory reset as a last resort. |

## Asking for help
Pavlov Discord (https://discord.gg/pavlov-vr), channels `#ue5-help`, `#shack-modding`, `#pc-modding`. Include the **first real error** from the Output Log.
