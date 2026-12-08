# Optimising props for Quest: methods, measurement and checks

This guide describes a general method for cutting the cost of a prop (triangles, texture memory, UV waste) on Quest, and how to check that the result looks as good as the original. Each prop needs its own test.

## Goal and rules

**Every prop is its own case.** Do not carry a method or a verdict from one prop to another. Pick the method per prop and test it against that prop's own original. Ship a change only if it measures better.

Cap textures at 512 px for props unless the prop is a firearm (see [quest-and-performance/shack-quest-constraints-and-performance.md](../quest-and-performance/shack-quest-constraints-and-performance.md)).

## How to measure (do this before trusting any number)

- Render three versions from the same 8 directions with flat lighting and texture colour only: the **full-resolution original** (reference), the **original as it ships now**, and the **new mesh and texture**. Compare the mean colour error of "now" and "new" against the reference. Lower is better.
- Texels per cm alone misleads. A layout with twice the density can still render worse after a re-bake.
- Use a very small near clip plane (about 0.2 mm). A near clip of 10 cm clips the fronts of small props, and good results then look bad.
- A texture that is already 512 px cannot be beaten by a re-bake of the same size.
- Bake into a fresh image. A leftover image with the same name makes Blender save the new one under a numbered name, and the old one gets scored instead.
- Check the surface distance (about 0 mm) and the UV drift (under 1 texel) after cleanup-only changes.

## Methods

| Method | What it does | Use when |
|---|---|---|
| A. Cleanup only | Weld vertices (0.01 mm), remove degenerate and loose geometry, limited dissolve at 0.25 degrees (not across UV or material seams), triangulate. Copy the original normals. UVs, texture and material are untouched. | The default. It is lossless, so check it first. |
| A+. Shift UVs by a whole tile | Method A plus an integer UV shift. The same texels, with no resampling. | UVs sit outside 0-1 by one tile. Per-face shifts are possible on wrap textures with tile-line cuts. |
| B. Re-layout | Keep the artist's UV islands, scale each by how much paint detail it has, repack them (concave pack, 2 px padding), bake at 8x from the full-resolution texture, then downscale to 512. | The original packs loosely (low UV coverage). |
| C. Full re-unwrap | Ray-cast visibility, hand-style seams, stack identical islands, collapse flat-colour islands into small swatches, bake. Can merge several material slots into one texture. | You need one material, and a small loss in sharpness is acceptable. |
| D. Two materials | Flat-colour faces keep their plain-colour slot. Only the textured faces get a new 512 texture. | The original has a flat slot plus a textured slot. |
| E. Shared atlas repack | Several meshes that share a mostly empty texture: the union of their UV islands is repacked in texture space with one scale, and the source is resampled (no bake). The result is a new texture and material instance, so other users of the old texture keep working. | Several props share a sparse atlas. |

## Typical outcomes
- Props that pack loosely gain most from method B.
- Props whose texture is already at the cap gain little from a re-bake; method A usually gives the saving.
- Small, detailed, heavily labelled props may not get sharper at 512 px. The only gain left is more texels, which costs memory.
- Score wall-mounted props from the front only, not from a full ring of views.
- Test a downscale per texture: pixel-sharp text and thin edge strips can lose more than the memory saved is worth.

## Step by step (per prop)

1. Export the source from Unreal: the render data for LOD0, and the texture at its source resolution. The original import FBX is best if it still exists. An FBX exported from Unreal can have wrong UVs.
2. Check the UV range (outside 0-1?), texture size, material slots and triangle count. Record the shipped texture size against the source size.
3. Run method A and measure. Run B (and C or D when slots matter) only if the UV coverage or slot count suggests a gain. Measure each against that prop's original.
4. Back up the Unreal assets. Then create a 512 texture in the Project 01 texture group (sRGB) and a material instance that copies the mesh's own material instance with the texture parameter swapped. Reuse the original instance for method A.
5. Re-import the FBX over the mesh, then restore what the import changes:
   - Set the static material slots back to exactly the wanted slots. Importing appends slots.
   - Restore light map resolution, minimum light map resolution, the generated light map UV settings (source 0, destination 1) and the light map coordinate index.
   - Set the import source file in code before a script re-imports, or a "Select Source File Index" dialog blocks the script.
   - Collision (UCX) must be in the FBX. Check the asset registry tags: triangles, materials, collision primitives.
6. Log the change: what changed, which assets, the backup, the measurements, and whether it was tested in game.

## Pitfalls

- Cutting islands automatically (ring splits, strips) can shred the layout and leave streaks. Check with and without.
- Packing with overlap merging keeps already-overlapping islands on top of each other, so paint lands on the wrong part. Turn it off unless the islands were stacked on purpose.
- Joining two objects whose UV layers have different names leaves one object's faces at UV (0,0).
- `StaticMesh.get_static_mesh_description()` crashed the UE 5.1 editor. Use asset registry tags (`Triangles`, `Vertices`, `UVChannels`, `Materials`, `CollisionPrims`) and `StaticMeshEditorSubsystem`.
- An FBX exported from Unreal imports with Metallic = 1, which makes a Blender diffuse-colour bake black. Set Metallic to 0.
- Re-importing over a static mesh can append a material slot. Reset `static_materials` and call `StaticMeshEditorSubsystem.set_lod_material_slot`.
- Limited dissolve can shift tiling UVs even when it saves only a few triangles. Measure UV drift before calling a cleanup lossless.
- A texture's **Maximum Texture Size** setting keeps the full source in the asset; only the cooked file shrinks.
- Dark streaks that appear lit but not unlit are a normals problem: copy the original normals per corner.
- The flat render error of a noisy texture is dominated by half-texel shifts. Look at the renders too.
