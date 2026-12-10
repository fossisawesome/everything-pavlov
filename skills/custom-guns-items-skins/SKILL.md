---
name: custom-guns-items-skins
description: >-
  Use when making custom weapons, items, attachments, skins or audio for Pavlov: "add a custom gun",
  "rig a gun in Blender", "my gun imports tiny", "gun skin is a grey checkerboard", "no recoil",
  "hand pose", "gun LODs", "custom item", "player skin", "add sounds to my map".
---

# Custom guns, items and skins

## Read, in order
1. [Overview](../../items-guns-skins/custom-guns-items-and-skins.md): items, attachments, skins, textures, audio.
2. [Rigging a gun](../../items-guns-skins/rigging-guns.md)
3. [Building a gun](../../items-guns-skins/building-a-gun.md)
4. [LODs and hand poses](../../items-guns-skins/gun-lods-and-hand-poses.md)

As needed: [gun and item properties](../../scripting/pavlov-gun-and-item-properties.md), [guide index](../../community-and-modio/guide-index.md).

For a skin, item, attachment or sound, read only the overview and what it links.

## Workflow
1. Ask what is being made and whether a similar kit example exists.
2. Duplicate the closest kit example into the mod, as the build doc describes.
3. Gun: rig, build, register, then LODs and hand poses.
4. Test by spawning it by ID.

## Checks
- Bone, vertex group and socket names match the rigging and build docs exactly.
- Import scale checked against "Scale and skeleton pitfalls".
- Textures against "Texture sizes" in the overview.
- The item is registered and its ID does not clash.

## Common pitfalls
- Duplicating a base class where the doc says to duplicate an example.
- Fixing scale at import and leaving bones scaled.
- Much of the walkthrough is [D] from video captions. Say so.
- The custom item notes come from a UE4-era video.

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
