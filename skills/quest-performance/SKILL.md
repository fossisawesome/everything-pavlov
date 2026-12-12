---
name: quest-performance
description: >-
  Use when a Pavlov Shack mod has to fit Meta Quest limits: "my map is too dark on Quest", "low FPS",
  "lag on Quest 2", "draw calls", "textures look pixelated", "can I use dynamic lights", "post-processing",
  "masked materials", "lightmap resolution", "particles on Shack", "how do I profile".
---

# Quest performance

## Read, in order
1. [Quest constraints](../../quest-and-performance/shack-quest-constraints-and-performance.md): what is allowed.
2. [Budgets and profiling](../../quest-and-performance/hardware-budgets-and-profiling.md): numbers and how to measure.
3. [Limits and workarounds](../../quest-and-performance/modkit-limits-and-workarounds.md): what a mod can and cannot change.

As needed: [rendering, materials and lighting](../../quest-and-performance/ue51-rendering-materials-and-lighting.md), [prop optimisation](../../mapping/prop-mesh-optimization-guide.md), [particles](../../scripting/vfx-cascade-particles.md), [modder statements](../../reference/modder-statements-2026-11.md).

## Workflow
1. Get the symptom, the headset and any measurements.
2. Check the plan against the constraints checklist first.
3. Over budget: measure before changing anything, using the profiling "Method".
4. Apply workarounds in the order the "Draw calls" section gives.
5. For a whole plan or asset list, use the `quest-perf-reviewer` agent.

## Checks
- The "Checklist" in Quest constraints.
- The draw call and triangle tables. The sources disagree; show both.
- Whether each proposed setting is one a mod can change ("Who controls a limit").

## Common pitfalls
- Applying PC or general Unreal advice that needs project settings.
- Trusting editor numbers as headset numbers.
- Trusting a clean editor material compile: Android can still fail at cook. Search the cook log for `Failed to compile Material` ([rendering](../../quest-and-performance/ue51-rendering-materials-and-lighting.md#compiles-on-pc-fails-for-android-e)).
- Calling a workaround proven: most are untested on a headset.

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
