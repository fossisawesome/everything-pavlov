# Pavlov Shack modding knowledge base

Notes for building custom content for **Pavlov Shack** (the standalone Meta Quest version of Pavlov VR) with the official **Pavlov Modkit** (Unreal Engine 5.1.1). It covers the Modkit's workflow, the Blueprint API, Quest performance limits, custom guns and items, servers and RCON, and community research.

It is written for two readers: people learning the tools, and AI coding agents that need a fast, reliable map of the material.

---

## Start here

| If you want to... | Read |
|---|---|
| Set up the Modkit and editor | [getting-started/environment-setup.md](getting-started/environment-setup.md) |
| Understand mods, content mods, GameLogic and the folder layout | [getting-started/architecture-and-concepts.md](getting-started/architecture-and-concepts.md) |
| Build a map | [mapping/map-making-workflow.md](mapping/map-making-workflow.md) |
| Publish and test a mod | [mapping/publishing-and-testing.md](mapping/publishing-and-testing.md) |
| Make a custom gun or item | [items-guns-skins/custom-guns-items-and-skins.md](items-guns-skins/custom-guns-items-and-skins.md) |
| Keep a mod within Quest limits | [quest-and-performance/shack-quest-constraints-and-performance.md](quest-and-performance/shack-quest-constraints-and-performance.md) |
| Look up a Blueprint class, function or struct | [scripting/pavlov-api-verified-from-editor.md](scripting/pavlov-api-verified-from-editor.md) |
| Fix a build, upload or in-game problem | [troubleshooting/troubleshooting.md](troubleshooting/troubleshooting.md) |
| See what is still unknown | [reference/gaps-and-open-questions.md](reference/gaps-and-open-questions.md) |

Agents: start with [AGENTS.md](AGENTS.md), a task-to-file router with working rules.

---

## Folder map

| Folder | Contents |
|---|---|
| `getting-started/` | Setup, architecture, dependencies and dedicated servers |
| `mapping/` | Map workflow, publishing and testing, mesh optimisation, a community map guide |
| `scripting/` | GameLogic and Mod Initializer, Pavlov API, gun and item properties, networking patterns, Blueprint reference, VFX |
| `items-guns-skins/` | Rigging and building guns, LODs and hand poses, items, skins, audio |
| `quest-and-performance/` | Shack constraints, limits and workarounds, rendering reference, hardware budgets and profiling |
| `servers-and-rcon/` | IDs, game modes, maps and RCON |
| `troubleshooting/` | Errors and fixes |
| `community-and-modio/` | Guide index, sources and videos, notable mods, our video notes (`video-notes/`), and third-party community guides (`guides/`) |
| `native-api/` | Large reference dumps of native classes and example graphs; mod.io API |
| `reference/` | Shack history and official statements, modder statements, open questions |

Every file is listed in [MANIFEST.md](MANIFEST.md).

## How facts are tagged

| Tag | Meaning |
|---|---|
| **[V]** | Verified in kit config, official documentation, patch notes or the store |
| **[E]** | Read in the Unreal editor from classes, Blueprints or assets |
| **[D]** | From a video or community guide; not tested |
| **[H]** | Checked on a Quest headset |
| **[?]** | Unverified or inferred |

Most of this was researched in late 2026. The game and kit change, so re-check details against your build. Very little has been tested on a headset.

## Licence

The documentation is licensed under [Creative Commons Attribution-ShareAlike 4.0](LICENSE) (CC BY-SA 4.0): you may share and adapt it, including commercially, if you credit the author and license changes the same way.

**Not covered:** the community guides and their images in `community-and-modio/guides/` are third-party material whose authors hold the rights.

Pavlov, Pavlov Shack, the Pavlov Modkit and Unreal Engine belong to their respective owners. This project is independent and unaffiliated.
