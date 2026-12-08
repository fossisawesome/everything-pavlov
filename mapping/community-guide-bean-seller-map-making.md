# Community guide: Bean Seller's map-making guide

Notes from the Google Doc "Pavlov Map Making Guide" by Bean Seller. It was written for **PC Pavlov on UE 4.21 with Steam Workshop**, and the author noted in February 2024 that it had not been updated for about five years. Everything here is [D] (stated by the guide, not tested); for Shack on UE 5.1 treat it as rules of thumb.

## What no longer applies
- The 4.21 / Steam Workshop flow (Create, Sync, Stage, Publish; `Content/CustomMaps/UGC<id>`) and the 4.15→4.21 porting steps. Use the [current workflow](map-making-workflow.md).
- PC performance targets (under 1000 draw calls, frame times under 10 ms, SteamVR graphs). Use the [Quest budgets](../quest-and-performance/shack-quest-constraints-and-performance.md).
- PC post-processing and tonemapper settings.

The ideas that still hold: one mod folder, the definition linked from the level's Game Logic, Fix Up Redirectors, Save All, and moving assets only inside the editor.

## Spawns

| Spawn | TeamID | Dynamic | Only Team | Special |
|---|---|---|---|---|
| T spawn (1) | 1 | no | yes | yes |
| Red spawns (5) | 1 | yes | yes | no |
| CT spawn (1) | 0 (may be -1) | no | yes | yes |
| Blue spawns (5) | 0 | yes | yes | no |
| Random spawns (10) | 0 | yes | no | no |

- T and CT spawns need about 4.5 m free to their right. Place them high and press **End**; too low and players fall through.
- Face S&D and TDM spawns toward the middle. Random spawns should not see each other. Keep spawns away from edges, since players may not stand in the centre of their play space.
- TDM players can use S&D spawns; Deathmatch and Gun Game players can use both.

## Pre-publish checklist
- All assets in the mod folder; redirectors fixed.
- All lights Static; lighting built without errors.
- At least 10 spawns.
- Walkable area covered by a reflection capture, nav mesh bounds and a Lightmass Importance Volume.
- A kill volume under the map (not above ground in S&D: survivors can teleport through it at round start).
- Definition links the level; Game Logic links the definition.
- S&D: a bomb spot and one Special spawn per team.

## Collision

| Behaviour | Example | Preset |
|---|---|---|
| Blocks walking, sight and bullets | Brick wall | `BlockAll` |
| Blocks walking only | Invisible wall | `InvisibleWall` |
| Blocks walking and sight, shootable | Thin wall | thin physical material or custom preset |
| Blocks nothing | Foliage | `NoCollision` |

- **Complex collision is for bullets, simple collision for players and grenades** (mesh setting "Use Complex And Simple"). Do not use the Pawn preset: it works in the editor but not in Pavlov.
- Stairs: keep their real collision and add a pawn-only ramp volume.
- An invisible wall must be at least **45 cm** high and steeper than **76°**, or it acts as a step or ramp. A hand inside it cannot fire, so keep it short.
- Trigger volumes block bullets by default; turn that off in their collision settings.
- To edit many placed copies: right-click → Select → All Matching.

## Lighting
- One Sky Light, one Directional Light (outdoors), any number of static point and spot lights.
- Iterate with Preview build quality and Static Lighting Level Scale (World Settings) raised toward 10; release at Production with 0.1.
- Snap a light to the camera view: right-click it → Snap Object to View.
- Lux reference: bright sunlight 111,000–120,000; overcast 1,000–2,000; sunrise or sunset 400; overcast sunset 40.

## Assets and materials
- No spaces in folder names; keep the project near the drive root.
- Wrong import scale: place at the origin, scale until right, copy those values into the mesh import settings and reimport.
- The guide's packed texture convention: `Spm` red = roughness, green = metallic, blue unknown.
- Use material instances: parameter changes preview instantly, material edits recompile.
- Rescale a whole map by parenting all actors to one actor and scaling it.

## Performance habits
- Avoid heavy Tick logic, on clients and on the server.
- Merge nearby actors that share materials (Window → Developer → Merge Actors, from a backup map). Each material is a draw call.
- Transparency costs far more than triangles on foliage; turn foliage shadows off.
- Fix z-fighting by offsetting one mesh by under 1 unit.
- `stat unit`, `stat scenerendering` and `profile gpu` find the worst offender.

## Design
Plan on paper first. Decide for each obstacle whether it can be walked over, shot or seen over, climbed, ramped or tunnelled. References: [worldofleveldesign.com CS:GO layouts](https://www.worldofleveldesign.com/categories/csgo-tutorials/csgo-how-to-design-gameplay-map-layouts.php), http://www.johnsto.co.uk/design/common-sense/

## Odds and ends
- Ladders work best with the ladder volume's edges lined up with the edges of the climbed surface.
- BSP brushes (Shift+1 place, Shift+5 edit) are a poor fit for Quest; prefer static meshes [?].
- Steam Audio (PC; unknown on Quest [?]): add Phonon Geometry and Phonon Material components to meshes. An actor tagged `phonon_proxy` (no collision, not visible, complex as simple) becomes the only occlusion geometry. Set transmission to 0.0 to block sound.
- The Steam-era thumbnail showed only about 12 characters of the map name; mod.io layouts differ.
- A `ServerFPS` actor plugin (built for 4.15) displays server frame rate: [download](https://drive.google.com/file/d/1X_vrpLdF9XfTJEr8vQuUEjPqQADIKfZN/view?usp=sharing).

## Resources the guide lists (not checked)
- Material guide: https://docs.google.com/document/d/1Fb9_KgCo0noxROKN4iT8ntTbx913e-t4Wc2nMRWPzNk/edit
- Meshes: https://sketchfab.com, https://free3d.com, https://3dwarehouse.sketchup.com, https://www.turbosquid.com/Search/3D-Models/free, http://www.cadnav.com/3d-models/
- Textures and materials: https://cc0textures.com/, https://texturehaven.com/, https://kronbits.itch.io/matriax-free-cg-textures, https://www.textures.com, https://texturemate.com, https://gumroad.com/l/OFbfj, https://shadermap.com/home/
- Sound: https://www.zapsplat.com/, https://opengameart.org, http://www.freesound.org
- General: https://itch.io/game-assets/free, https://vk.com/unreal4free, https://stevelois.com/tools-and-resources/ue4-resources
