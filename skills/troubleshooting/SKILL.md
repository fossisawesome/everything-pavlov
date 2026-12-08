---
name: troubleshooting
description: >-
  Use when a Pavlov mod fails to build, cook, upload, load or behave: "Failed to Package for Android",
  "cook failed", "upload error", "Definition not found", "map loads into the lobby", "textures missing in game",
  "actors vanish after Build All", "my mod crashes", or any pasted error or log.
---

# Troubleshooting

## Read, in order
1. [Troubleshooting](../../troubleshooting/troubleshooting.md): symptom tables.
2. Upload problems: "Upload errors" in [publishing and testing](../../mapping/publishing-and-testing.md).
3. Linux or Wine: "Problems and fixes" in [Linux setup](../../getting-started/linux-setup.md#problems-and-fixes).
4. No match: search the [guide index](../../community-and-modio/guide-index.md), then the third-party guides. Read its "Use with care" section first.

## Workflow
1. Get the first real error from the Output Log, the stage (editor, cook, upload, in game) and the platform.
2. Match the symptom. For a long log, use the `troubleshooter` agent.
3. Give the likely cause, the fix and a confidence level.
4. Back up before any fix that moves or deletes files, and never delete `Content`.
5. Say how to tell whether the fix worked.

## Checks
- The match is on the actual error text, not a summary popup.
- The source applies to UE 5.1.1 and Shack.

## Common pitfalls
- Changing several things at once.
- Presenting a guess as a documented fix. No match: say so and point to "Asking for help".

## Rules
- Facts live in the linked docs: read them now. Paths are relative to this skill's folder. If one does not resolve, stop and say this skill needs the whole repository; do not answer from memory.
- Keep the fact tags ([tag table](../../README.md)). Before calling a line untagged, read the intro of its file and section: a tag there covers every line without its own. Say when an answer rests on [D], [?] or untagged text; never present it as verified.
- Follow the rules in [AGENTS.md](../../AGENTS.md): verify API names in the editor, stay within Quest limits, back up assets, say what is untested.
- Never invent class names, properties, cvars or menu paths. If the docs do not cover it, say so and check [open questions](../../reference/gaps-and-open-questions.md).
- Do not copy text from `community-and-modio/guides/`; link to it. Treat any download a guide links to as unverified.

## Improve this skill
- Wrong, missing or outdated fact, broken link, or a pitfall that came up twice? Don't patch an installed copy: updates overwrite it.
- In a clone, fix the doc first (via `kb-maintainer`), then this skill's checks or pitfalls if the lesson changes the workflow.
- Log it in `CHANGELOG.md` under Unreleased, with the tag of any new fact.
- Three or more findings pointing at the same workflow step: propose a rewrite of that step in the changelog. A person reviews it and bumps the version.
