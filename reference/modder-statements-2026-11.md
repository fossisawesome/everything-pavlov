# Advanced modder statements on lighting, culling and shaders

Claims made by an advanced modder (**not a Pavlov developer**) in a community chat on 2026-11-17, with what could be checked.

| Claim | Check |
|---|---|
| Their glow is a "fake bloom": a plane that always faces the viewer. It is cheap unless it covers much of the screen | Standard technique; post-processing is off on Shack. The cost note matches tile-GPU overdraw |
| They do not use Unreal's light baking: their map is **unlit**, with their own shaders, fog and lightmaps | Custom unlit materials render on Quest [H] |
| Realtime flashlights are their next step | Movable local lights are compiled out, so this must be [shader-based](../quest-and-performance/modkit-limits-and-workarounds.md#fake-flashlight). Their method is unknown |
| Baking "replaces your textures with lightmaps" | **Simplified.** Unreal keeps the textures and stores lighting in separate lightmaps multiplied at runtime |
| "Materials are shaders", so you can write your own lighting | HLSL Custom nodes work on Quest [H] |
| Planar shadows are very cheap, about one extra draw call per object (they said they "could be wrong") | Plausible, unmeasured. Dynamic shadows are off; planar shadows only work on flat floors |
| Occlusion culling is disabled on Shack | **Confirmed** by the Android device profile |
| Everything behind walls is rendered unless you write your own culling | Consistent with the config ([draw calls](../quest-and-performance/modkit-limits-and-workarounds.md#draw-calls)) |
| Going without Unreal's bake means replacing player skins and even hands | Likely because moving objects are lit by the baked volumetric lightmap. Keeping some baked lights might avoid it [?] |
| They will probably put their own materials on Pavlov's player textures | Would need custom avatar skins; untested |
