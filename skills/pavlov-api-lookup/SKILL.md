---
name: pavlov-api-lookup
description: >-
  Use when checking a Pavlov Blueprint class, function, property, struct or enum: "is there a node for",
  "what does Pavlov_GameLogic expose", "what's the property called", "how do I give a player an item",
  "what fields does this struct have", "does this function exist".
---

# Pavlov API lookup

## Search, in order
1. [Pavlov API verified from the editor](../../scripting/pavlov-api-verified-from-editor.md): start here.
2. [Structs and enums](../../scripting/pavlov-structs-and-enums.md); for guns and items, [gun and item properties](../../scripting/pavlov-gun-and-item-properties.md).
3. Grep [native API compact reference](../../native-api/native-api-compact.md).
4. Grep [editor properties by class](../../native-api/editor-properties-remaining.md).

**Never read files 3 and 4 whole.**

## Searching the large files
1. Read only the first few lines for the naming and line format.
2. Find a class: Grep `^## <ClassName>\b` with line numbers.
3. Read from that line with `offset` and `limit`, up to the next `## `.
4. Find a member: Grep it case-insensitively in both spellings, `snake_case` and Title Case or PascalCase (`spawn_item`, `SpawnItem`, `Spawn Item`).
5. For inherited members, repeat for each parent class named in the heading.

## Answer format
For each name: exact spelling, owning class, signature or type, tag (a file-level tag applies unless a line says otherwise), source file.

## Checks
- A name not found in all four places is reported as **not found**, not guessed.
- Reflection shows that a member exists, not how it behaves in game. Say so.
- Tell the user to confirm in the editor before relying on it.

## Common pitfalls
- Searching for the Blueprint node title only.
- Missing a member because it belongs to a parent class.
- Treating a tooltip as tested behaviour.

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
