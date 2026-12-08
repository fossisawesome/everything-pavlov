# Troubleshooting

Symptom-to-fix lookup. Sources: pavlovwiki (Workshop_troubleshooting, Getting_Started FAQ, Quest_Troubleshooting) and mod.io "Failed to Package for Android". [V]

## Linux (Wine)
Editor, Epic launcher and AutomationTool problems under Wine: see "Problems and fixes" in [Linux setup](../getting-started/linux-setup.md#problems-and-fixes). [L]

## Packaging and upload

| Symptom | Fix |
|---|---|
| **Failed to Package for Android** | The popup is not the real error. In the Output Log, scroll up to the first `Error:`, `PackagingResults: Error:`, `Ensure condition failed` or `Unknown Cook Failure`. Usual suspects: corrupt WAV/OGG (BulkData / Invalid Payload), imported or skeletal meshes, materials, Blueprints with compile errors, migrated assets. Remove the newest assets one at a time. Fix Up Redirectors, Save All, restart. Delete `Saved` and `Intermediate` (never `Content`). |
| Cook console repeats the same text | Likely out of RAM ([setup](../getting-started/environment-setup.md#hardware)). |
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
| Migrated map is broken | Migrate into `Content`, move into the mod folder, Fix Up Redirectors, recompile all Blueprints. |

## In game

| Symptom | Fix |
|---|---|
| Textures or models missing | Assets outside the mod folder; unresolved redirectors; material does not compile for mobile. Shack material instances are the safe choice, though custom master materials also render on Quest [H]. |
| Weapons and items nearly black | Add reflection captures overlapping the play area ([map workflow](../mapping/map-making-workflow.md#required-and-common-actors)). |
| Grey checkerboard gun skin | Enable "Used with Skeletal Mesh" on the material. |
| Bots do not move | Nav Mesh Bounds Volume missing or edited; link separate areas with Nav Link Proxy. |
| Legacy bow kit breaks | Known incompatible with TTT, SND, HIDE, PUSH and PROPHUNT. |
| Quest app update loops or will not start | Delete app data, uninstall, reboot, reinstall; remove other branches and accounts; uninstall Live before RC; factory reset as a last resort. |

## Asking for help
Pavlov Discord (https://discord.gg/pavlov-vr), channels `#ue5-help`, `#shack-modding`, `#pc-modding`. Include the **first real error** from the Output Log.
