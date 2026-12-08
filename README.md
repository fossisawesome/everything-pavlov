# Pavlov Shack modding knowledge base

Notes for building custom content for **Pavlov Shack** (the standalone Meta Quest version of Pavlov VR) with the official **Pavlov Modkit** (Unreal Engine 5.1.1). It covers the Modkit's workflow, the Blueprint API, Quest performance limits, custom guns and items, servers and RCON, and community research.

It is written for two readers: people learning the tools, and AI coding agents that need a fast, reliable map of the material.

---

## Start here

| If you want to... | Read |
|---|---|
| Set up the Modkit and editor | [getting-started/environment-setup.md](getting-started/environment-setup.md) |
| Run the Modkit on Linux (Wine) | [getting-started/linux-setup.md](getting-started/linux-setup.md) |
| Understand mods, content mods, GameLogic and the folder layout | [getting-started/architecture-and-concepts.md](getting-started/architecture-and-concepts.md) |
| Build a map | [mapping/map-making-workflow.md](mapping/map-making-workflow.md) |
| Publish and test a mod | [mapping/publishing-and-testing.md](mapping/publishing-and-testing.md) |
| Make a custom gun or item | [items-guns-skins/custom-guns-items-and-skins.md](items-guns-skins/custom-guns-items-and-skins.md) |
| Keep a mod within Quest limits | [quest-and-performance/shack-quest-constraints-and-performance.md](quest-and-performance/shack-quest-constraints-and-performance.md) |
| Look up a Blueprint class, function or struct | [scripting/pavlov-api-verified-from-editor.md](scripting/pavlov-api-verified-from-editor.md) |
| Fix a build, upload or in-game problem | [troubleshooting/troubleshooting.md](troubleshooting/troubleshooting.md) |
| See what is still unknown | [reference/gaps-and-open-questions.md](reference/gaps-and-open-questions.md) |
| Use with Claude Code | [Use with Claude Code](#use-with-claude-code) |
| Let the skills learn from use | [Self-improvement](#self-improvement) |

Agents: start with [AGENTS.md](AGENTS.md), a task-to-file router with working rules.

---

## Folder map

| Folder | Contents |
|---|---|
| `getting-started/` | Setup (Windows and Linux), architecture, dependencies and dedicated servers |
| `mapping/` | Map workflow, publishing and testing, mesh optimisation, a community map guide |
| `scripting/` | GameLogic and Mod Initializer, Pavlov API, gun and item properties, networking patterns, Blueprint reference, VFX |
| `items-guns-skins/` | Rigging and building guns, LODs and hand poses, items, skins, audio |
| `quest-and-performance/` | Shack constraints, limits and workarounds, rendering reference, hardware budgets and profiling |
| `servers-and-rcon/` | IDs, game modes, maps and RCON |
| `troubleshooting/` | Errors and fixes |
| `community-and-modio/` | Guide index, sources and videos, notable mods, our video notes (`video-notes/`), and third-party community guides (`guides/`) |
| `native-api/` | Large reference dumps of native classes and example graphs; mod.io API |
| `reference/` | Shack history and official statements, modder statements, open questions |
| `tools/linux/` | Scripts and helper programs for running the Modkit under Wine on Linux |

Every file is listed in [MANIFEST.md](MANIFEST.md).

## Self-improvement

The skills and agents improve from use, and so do the docs they route to. The loop is:

1. **Notice.** A skill or agent finds a wrong, missing or outdated fact, a broken link, or a pitfall that recurs. Read-only agents list it under `Gaps:`.
2. **Fix the source.** In a clone, `kb-maintainer` corrects the doc with a tag and the date, and updates [gaps and open questions](reference/gaps-and-open-questions.md).
3. **Fix the router.** `kb-maintainer` then checks the skills and agents that route to that doc, so links and pitfalls stay correct.
4. **Record.** The change goes in [CHANGELOG.md](CHANGELOG.md) under Unreleased.
5. **Repeat.** Three or more findings on the same workflow step: the changelog gets a proposed rewrite of that step. A person reviews it, and the next release ships it.

The loop only changes what you review. It does not edit an installed plugin (updates overwrite it), and it does not push or publish. Every change is a normal commit to be reviewed. Facts stay in the docs; skills change only their routing, checks and pitfalls.

## Use with Claude Code

One plugin bundles the skills, the sub-agents and these docs. The skills say when to act, what to read and how to check the work. They route to the docs and don't contain the facts themselves.

### Install

```
/plugin marketplace add fossisawesome/everything-pavlov
/plugin install pavlov-shack-modding@everything-pavlov
```

To update, refresh the marketplace inside Claude Code, then update the plugin from a terminal:

```
/plugin marketplace update everything-pavlov
```

```
claude plugin update pavlov-shack-modding@everything-pavlov
```

Restart Claude Code or run `/reload-plugins` afterwards. A new release reaches you only when the plugin version has changed.

From a local clone, either load it for one session:

```
claude --plugin-dir path/to/everything-pavlov
```

or add the clone as a marketplace and install from it:

```
/plugin marketplace add path/to/everything-pavlov
/plugin install pavlov-shack-modding@everything-pavlov
```

Opening the clone as a project loads `CLAUDE.md`, and so the `AGENTS.md` router, but not the skills or agents. An installed plugin does not load `CLAUDE.md`; the skills link to the docs and rules themselves.

### Skills

Claude picks a skill from your request. To call one yourself, type `/pavlov-shack-modding:<name>`.

| Skill | Helps with | Example request |
|---|---|---|
| `modkit-setup` | Branch, engine, mod folders, the `definition` asset | "Which Modkit branch do I need for Quest?" |
| `map-making` | Mapping workflow, spawns, collision | "Set up spawns for Search and Destroy" |
| `gamelogic-scripting` | GameLogic, proxies, ModInitializer, replication | "Make a custom game mode with respawns" |
| `pavlov-api-lookup` | Classes, functions, properties, structs | "Is there a node that gives a player an item?" |
| `custom-guns-items-skins` | Rigging, building, LODs, hand poses, skins | "Add a custom gun" |
| `quest-performance` | Shack constraints, budgets, materials, lighting | "My map is too dark on Quest" |
| `publishing-and-dependencies` | Definition fields, mod.io upload, dependencies, testing | "My map isn't showing in game" |
| `servers-and-rcon` | IDs, game modes, RCON, dedicated servers | "Add a map to my server rotation" |
| `troubleshooting` | Build, cook, upload and in-game errors | "Failed to Package for Android" |

### Agents

| Agent | Returns | Tools | Edits files |
|---|---|---|---|
| `api-verifier` | Each API name in a draft with its tag, or "not found" | Read, Grep, Glob | No (read-only) |
| `quest-perf-reviewer` | Issues by severity, with the doc behind each rule | Read, Grep, Glob | No (read-only) |
| `troubleshooter` | Likely cause, fix and confidence level | Read, Grep, Glob | No (read-only) |
| `kb-maintainer` | The finding added to the docs with a tag | Read, Grep, Glob, Edit, Write | **Yes** |

Ask for one by name, or mention it as `@agent-pavlov-shack-modding:<name>`.

### Example prompts
- "Review my map plan for Quest performance: a two-floor facility, 40 props, 12 materials."
- "Check every Pavlov node name in this GameLogic outline."
- "My Android cook failed. Here is the Output Log."

### Limits
- Answers are only as good as these docs.
- [D] and [?] facts are flagged, not verified.
- Almost nothing is headset-tested.
- Check API names in the editor.
- Don't copy or upload a single skill folder on its own. It needs the docs next to it.

### Contributing a skill or agent
- **Skill:** `skills/<name>/SKILL.md`. Frontmatter `name` (same as the folder) and `description` (when to use it, with phrases a modder would type). Body: workflow, docs to read in order, checks, pitfalls. Under about 150 lines. Link docs relative to the skill folder (`../../mapping/...`).
- **Agent:** `agents/<name>.md`. Frontmatter `name`, `description` and `tools`, then the system prompt. Give it the fewest tools it needs. Write doc paths as `${CLAUDE_PLUGIN_ROOT}/...`, because an agent runs in the user's project, not in this repository.
- **Rules:** facts stay in the docs. Keep the fact tags and never present [D] or [?] as verified. Follow [AGENTS.md](AGENTS.md). Never invent class names, properties, cvars or menu paths. Don't copy text from `community-and-modio/guides/`.
- **Version:** bump `version` in `.claude-plugin/plugin.json` for every release, including doc-only changes, or installed users get nothing.
- **Findings:** use `kb-maintainer` to add them. Run it from a clone (either method above); it won't edit an installed copy.
- **Check:** run `claude plugin validate .` before a pull request. A warning about the root `CLAUDE.md` is expected.

### Licence
The skills and agents are CC BY-SA 4.0, like the docs. The community guides and their images in `community-and-modio/guides/` are third-party material and are not covered.

## How facts are tagged

| Tag | Meaning |
|---|---|
| **[V]** | Verified in kit config, official documentation, patch notes or the store |
| **[E]** | Read in the Unreal editor from classes, Blueprints or assets |
| **[D]** | From a video or community guide; not tested |
| **[H]** | Checked on a Quest headset |
| **[L]** | Done and working on a Linux machine; the file lists that machine |
| **[?]** | Unverified or inferred |

Most of this was researched in late 2026. The game and kit change, so re-check details against your build. Very little has been tested on a headset.

## Licence

The documentation is licensed under [Creative Commons Attribution-ShareAlike 4.0](LICENSE) (CC BY-SA 4.0): you may share and adapt it, including commercially, if you credit the author and license changes the same way.

**Not covered:** the community guides and their images in `community-and-modio/guides/` are third-party material whose authors hold the rights.

Pavlov, Pavlov Shack, the Pavlov Modkit and Unreal Engine belong to their respective owners. This project is independent and unaffiliated.
