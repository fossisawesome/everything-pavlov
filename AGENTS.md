# AGENTS.md: task router

Read only what the task needs.

| Task | Read | Then |
|---|---|---|
| Set up the Modkit | `getting-started/environment-setup.md` | `getting-started/architecture-and-concepts.md` |
| Mod types, dependencies, servers | `getting-started/mods-dependencies-and-servers.md` | `getting-started/architecture-and-concepts.md` |
| Build a map | `mapping/map-making-workflow.md` | `mapping/community-guide-bean-seller-map-making.md` (spawns, collision) |
| Upload or test | `mapping/publishing-and-testing.md` | `troubleshooting/troubleshooting.md` |
| Game logic | `scripting/gamelogic-proxies-and-modinitializer.md` | `scripting/networking-and-gameplay-patterns.md` |
| Build or test Blueprints by script, local cook check | `scripting/building-a-gamemode-by-script.md` | `scripting/gamelogic-proxies-and-modinitializer.md` (Editor pitfalls) |
| Check a class, function or struct | `scripting/pavlov-api-verified-from-editor.md` | `scripting/pavlov-structs-and-enums.md`; search `native-api/native-api-compact.md` |
| Gun, magazine or item properties | `scripting/pavlov-gun-and-item-properties.md` | search `native-api/editor-properties-remaining.md` |
| How a kit example works | `native-api/example-graphs-gamemodes.md` | `native-api/example-graphs-items-push-vehicles.md` |
| Generic Blueprint behaviour | `scripting/ue51-blueprint-reference.md` | |
| Guns, items, skins, audio | `items-guns-skins/custom-guns-items-and-skins.md` | `rigging-guns.md`, `building-a-gun.md`, `gun-lods-and-hand-poses.md` in the same folder |
| Quest limits | `quest-and-performance/shack-quest-constraints-and-performance.md` | `quest-and-performance/modkit-limits-and-workarounds.md` |
| Materials and lighting | `quest-and-performance/ue51-rendering-materials-and-lighting.md` | `mapping/prop-mesh-optimization-guide.md` |
| Profiling and budgets | `quest-and-performance/hardware-budgets-and-profiling.md` | |
| Particles | `scripting/vfx-cascade-particles.md` | |
| IDs and RCON | `servers-and-rcon/reference-ids-rcon-and-gamemodes.md` | |
| Community guides and mods | `community-and-modio/guide-index.md` | `community-and-modio/mod-landscape.md`, `community-and-modio/video-notes/` |
| Claude Code skills and sub-agents | `README.md` (Use with Claude Code) | `skills/`, `agents/` |
| Game history, unknowns | `reference/shack-history-and-official-statements.md` | `reference/gaps-and-open-questions.md` |

## Rules
1. **Verify API names in the editor.** The game module is closed C++ and docs go out of date.
2. **Target Quest:** static lighting, 512 px textures, UVs in 0–1, no dynamic shadows, low draw calls.
3. **Back up assets** before changing them.
4. **Say when something is untested.** Tags are defined in [README.md](README.md).
5. Community guides are third-party and unverified. Do not run downloads they link to without checking them.
6. When you learn something new, add it to the matching file with a tag, update `reference/gaps-and-open-questions.md`, and keep `MANIFEST.md` current.
