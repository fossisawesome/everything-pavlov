# UE 5.1 rendering, materials and lighting on Quest

Engine behaviour behind the Shack rules, from Epic's UE 5.1 documentation (read 2026-11-10 and 2026-11-19, partly through summaries). Shack corresponds to Epic's **"Mobile Forward with HDR disabled" (mobile XR)** column. Where this page and [Shack constraints](shack-quest-constraints-and-performance.md) differ, the Shack page wins. "(report)" marks forum evidence.

## What mobile XR supports ([Epic](https://dev.epicgames.com/documentation/unreal-engine/rendering-features-for-mobile-games-in-unreal-engine?application_version=5.1))

| Area | Supported | Not supported |
|---|---|---|
| Anti-aliasing | MSAA | TAA, TSR |
| Post | Manual exposure | All post-process materials, bloom, grading, motion blur, DOF |
| Lighting | One directional light; baked lighting; point, spot and sky lights (no dynamic shadows for movable ones) | Rect lights at runtime, Lumen, ray tracing, SSR, SSGI, virtual shadow maps, light functions, distance fields |
| Environment | Sky Atmosphere, exponential height fog | Volumetric fog and clouds |
| Reflections | Box and sphere captures, planar, scene captures | Screen-space reflections |
| Materials | Surface and UI domains; most inputs | Deferred decal, post-process, volume and virtual-texture domains; refraction; anisotropy |
| Geometry | LODs, HLOD, mesh decals, precomputed visibility, cull distance volumes | Nanite |
| Particles | CPU and GPU simulation, CPU collision | Particle lights, GPU depth collision |

Shack narrows this further: no movable local lights, no shadows.

## Low dynamic range rendering
With mobile HDR off ([Epic](https://dev.epicgames.com/documentation/unreal-engine/performance-guidelines-for-mobile-devices-in-unreal-engine?application_version=5.1)):
- Scene colour is gamma-space and **clamped to 0–1**, so very bright emissives just read as white.
- Translucency blends in gamma space: additive glows look harsher than in the PC viewport.
- No post-processing. It is a read-only, cook-time setting.
- Epic's advice: prefer Unlit, do work in the vertex shader (Customized UVs).

## Previewing
**Settings → Preview Rendering Level → Android Vulkan** previews mobile shading without cooking; the Play menu has Mobile Preview. **Alt+8** shows shader complexity. It approximates a headset: always check on hardware.

## Textures
- Use **power-of-two** sizes; other sizes get no mips and never stream.
- Pack masks into channels (up to four per texture). **Turn sRGB off** on packed masks, and set the sampler to Linear Color.
- Use few samplers; avoid altering UVs in the pixel shader.

## Materials

### Properties ([Epic](https://dev.epicgames.com/documentation/unreal-engine/unreal-engine-material-properties?application_version=5.1))
- **Blend modes:** Opaque, Masked, Translucent, Additive, Modulate, AlphaComposite, AlphaHoldout.
- **Shading models:** Unlit uses only Emissive and Opacity and is cheapest; Default Lit is the normal lit model.
- **Two Sided** flips the normal on back faces; baked lighting is the same on both sides.
- **Translucent** has no dynamic lighting by default; Disable Depth Test is expensive.
- **Editor:** Window → Stats shows instruction counts and compile errors.
- **Usage flags:** a missing flag (for example "Used with Skeletal Mesh") makes the game show the default grid material. Materials on Instanced Static Mesh components need **Used with Instanced Static Meshes** (`bUsedWithInstancedStaticMeshes`; Python `used_with_instanced_static_meshes`), else the log warns and the default material shows [E] (Added 2026-12-10, UE 5.1.1 Modkit).
- **Mobile:** Float Precision Mode, Use Lightmap Directionality, Mobile High Quality BRDF, Use Alpha to Coverage (needs MSAA).
- **PBR ranges:** Metallic is 0 or 1; Roughness 0 mirror to 1 matte; Specular 0.5 (leave it); non-metal albedo about 0.02–0.81.
- **Quality levels** (`r.MaterialQualityLevel`): 0 Low, 1 High, 2 Medium, 3 Epic. A Quality Switch node branches on it. Which level Shack runs is unconfirmed.

### Compiles on PC, fails for Android [E]
A material that compiles in the editor (PC SM5) can still fail for `SF_VULKAN_ES31_ANDROID` at cook time. The cook log gives no reason, only `Failed to compile Material for platform SF_VULKAN_ES31_ANDROID, Default Material will be used in game`, and the mesh shows the grey checker default material (brownish-grey under map lighting; seen in game on a Quest [H]).
- **Known cause:** a **ComponentMask** taking **A** from a TextureSample's default (RGB) output. PC tolerates it; Android does not. Fix: wire the TextureSample's **A** pin directly.
- **Check:** after every cook, search the cook log for `Failed to compile Material`.
- **Bisect:** put cut-down copies of the material in a scratch folder inside the mod, cook once and see which copies fail. Delete the scratch folder afterwards, or it gets packaged.

Added 2026-12-09. Found by experiment in the UE 5.1.1 Pavlov Modkit, local Android (ASTC) cook.

### Instances
Instances override parameters only. Static switches add a shader permutation per combination, so use few. A **Dynamic Material Instance** changes parameters at runtime. Prefixes: `M_` parent, `MI_` instance.

### Useful nodes
- **Panner** scrolls UVs; expose speed as a parameter.
- **Material Functions** package reusable graph pieces.
- **Material Parameter Collections:** at most two per material ([details](../scripting/networking-and-gameplay-patterns.md#visual-effects-without-post-processing)).
- **Custom** (HLSL): see [HLSL on Quest](modkit-limits-and-workarounds.md#hlsl).

## Lighting

### Mobility
| Mobility | Meaning |
|---|---|
| **Static** | Baked. No runtime cost. **Use this on Shack** |
| Stationary | Baked indirect, dynamic direct; at most 4 overlapping. On Shack its direct light probably does not appear [?] |
| Movable | Fully dynamic. Local lights do not render on Shack |

- Baked static rect lights should show like any lightmap [?].
- Movable and dynamic objects are lit by the **volumetric lightmap, sampled once per object** at its bounds centre on mobile ([Epic](https://dev.epicgames.com/documentation/unreal-engine/volumetric-lightmaps-in-unreal-engine?application_version=5.1)). A long moving mesh gets one value; split it if that looks wrong.

### Building
- **Build → Build All Levels**; Preview quality while iterating, Production for release.
- Use CPU Lightmass. **GPU Lightmass** needs DX12, ray tracing and virtual-texture lightmap project settings, and ignores Lightmass World Settings ([Epic](https://dev.epicgames.com/documentation/unreal-engine/gpu-lightmass-global-illumination-in-unreal-engine?application_version=5.1)), so treat it as unavailable.
- Use a Lightmass Importance Volume around the playable area. A coarser Volumetric Lightmap Detail Cell Size saves memory (`stat MapBuildData` shows it).

### Lightmap UVs
A lightmap UV needs **no overlapping charts** and padding between them. In the Static Mesh Editor's Build Settings: Generate Lightmap UVs, Min Lightmap Resolution, Source index 0, Destination index 1. Then set Light Map Resolution and Light Map Coordinate Index to match.

### Reflections
Box and sphere captures are static and cheap and blend where they overlap. One large capture per area plus small ones near important surfaces. On mobile forward each object appears to use only its nearest capture [?], so a box capture per room works well.

## LODs and culling
- LODs switch by **screen size**, not distance; each can have its own materials.
- Culling, cheapest first: distance, frustum, precomputed visibility, dynamic occlusion (off on Shack).
- Cull Distance Volumes match actors by size and apply only if shorter than the actor's own Max Draw Distance.
- `stat initviews` shows culling; `FreezeRendering` freezes it for inspection.
- Precomputed visibility settings and limits: [workarounds](modkit-limits-and-workarounds.md#2-precomputed-visibility).

## Reported UE 5.1 problems on Quest (reports)
- 5.1.1 development builds crashing on Quest 3 with a Vulkan render-target assertion ([thread](https://communityforums.atmeta.com/discussions/dev-unreal/crash-on-assertion-failed-texture-getformat-vulkanrendertarget-cpp1439-on-quest-/1096090)).
- Decals failing with forward rendering and HDR off.
- GPU particles not rendering on standalone Quest ([thread](https://forums.unrealengine.com/t/niagara-gpu-particles-sim-on-meta-quest-2-3/1646543)).

These depend on Pavlov's own build; the practical exposure for a mod is missing features.

## Reference pages
Base: https://dev.epicgames.com/documentation/unreal-engine/ with `?application_version=5.1`: textures, unreal-engine-materials, physically-based-materials, instanced-materials, light-types-and-their-mobility, generating-lightmap-uvs, creating-and-using-lods, visibility-and-occlusion-culling, cull-distance-volumes, reflections-environment, using-the-mobile-previewer, custom-material-expressions.
