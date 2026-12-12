---
name: servers-and-rcon
description: >-
  Use when running or administering a Pavlov Shack server: "host a dedicated server", "Game.ini", "map rotation",
  "RCON command", "SwitchMap", "item IDs", "game mode IDs", "server key", "add a mod to my server",
  "server not in the list".
---

# Servers and RCON

## Read, in order
1. [IDs, game modes and RCON](../../servers-and-rcon/reference-ids-rcon-and-gamemodes.md)
2. [Mods, dependencies and servers](../../getting-started/mods-dependencies-and-servers.md): `Game.ini`, server key, content mods, security.
3. On a join or load failure: [troubleshooting](../../troubleshooting/troubleshooting.md).

As needed, third-party: [hosting on Windows/Linux](../../community-and-modio/guides/how-to-host-pavlov-servers-on-windowslinux.md).

## Workflow
1. Ask whether the server is Shack or PC.
2. Take config keys, IDs and command names only from the docs.
3. For command parameters the docs do not list, point to the wiki page they name. Do not guess syntax.

## Checks
- IDs are from the right list; Shack availability may differ from PC.
- No server key, RCON password or player ID is written into a shared file or reply.
- RCON commands that ban, kick or shut down are confirmed with the user before running.

## Common pitfalls
- Using a Gamemode where only content mods are allowed.
- Using unvetted RCON tools that receive the password.
- Adding a dependency or server mod without auditing it.

## Rules
- Facts live in the linked docs: read them now. Paths are relative to this skill's folder. If one does not resolve, stop and say this skill needs the whole repository; do not answer from memory.
- Keep the fact tags ([tag table](../../README.md)). Before calling a line untagged, read the intro of its file and section: a tag there covers every line without its own. Say when an answer rests on [S], [D], [?] or untagged text; never present it as verified.
- Follow the rules in [AGENTS.md](../../AGENTS.md): verify API names in the editor, stay within Quest limits, back up assets, say what is untested.
- Never invent class names, properties, cvars or menu paths. If the docs do not cover it, say so and check [open questions](../../reference/gaps-and-open-questions.md).
- Do not copy text from `community-and-modio/guides/`; link to it. Treat any download a guide links to as unverified.

## Improve this skill
- Wrong, missing or outdated fact, broken link, or a pitfall that came up twice? Don't patch an installed copy: updates overwrite it.
- In a clone, fix the doc first (via `kb-maintainer`), then this skill's checks or pitfalls if the lesson changes the workflow.
- Log it in `CHANGELOG.md` under Unreleased, with the tag of any new fact.
- Three or more findings pointing at the same workflow step: propose a rewrite of that step in the changelog. A person reviews it and bumps the version.
