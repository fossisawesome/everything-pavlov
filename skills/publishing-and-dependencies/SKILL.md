---
name: publishing-and-dependencies
description: >-
  Use when uploading, updating or testing a Pavlov mod on mod.io: "upload my map", "mod not showing in game",
  "fill in the definition", "add a dependency", "Network Checksum mismatch",
  "old version keeps loading", "how do I test on my headset".
---

# Publishing and dependencies

## Read, in order
1. [Publishing and testing](../../mapping/publishing-and-testing.md)
2. [Architecture and concepts](../../getting-started/architecture-and-concepts.md): "Definition fields" and "Mod types".
3. [Mods, dependencies and servers](../../getting-started/mods-dependencies-and-servers.md): dependencies and their security risk.
4. On failure: [troubleshooting](../../troubleshooting/troubleshooting.md).

## Workflow
1. Check the definition fields for the mod type.
2. Check all assets are in the mod folder and redirectors are fixed.
3. Upload for the right platform; set visibility and dependencies.
4. Test on the headset with the loop in "Testing on a headset".
5. For updates, follow "Updating a live mod".

Uploading and changing visibility publish content. The user does these, or confirms first.

## Checks
- The platform files table: the mod has the files Shack needs.
- Dependency rules: visibility and platform.
- Dependencies come from sources the user trusts.

## Common pitfalls
- Reading only the packaging popup instead of the Output Log.
- Testing against a cached old version.
- Leaving test content in the mod folder.
- Uploading without a local cook check: a cast to a `/Game` Blueprint or a reference to another mod becomes a broken dependency. See [local cook check](../../scripting/building-a-gamemode-by-script.md#local-cook-check-before-every-upload).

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
