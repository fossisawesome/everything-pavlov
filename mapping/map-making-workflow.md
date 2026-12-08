# Map-making workflow

Building a Shack map from an empty level to an upload. Sources: pavlovwiki (Getting Started, Workshop_troubleshooting, Bot_Navigation), mod.io guides, MaJerati episodes 1–3 and the video [kg0hw5ni-O0](https://www.youtube.com/watch?v=kg0hw5ni-O0). [V] unless noted.

## Steps
1. **Pavlov Workshop → Create Mod**: type, name, description. This generates `UGC<id>`.
2. In that folder, create a level and save it **inside the mod folder**.
3. Add `BP_Sky_Sphere` (Engine content, or copy the sky from the `CustomMapTools` example map), a Directional Light and a Sky Light.
4. Open `definition`: set Label, link **Quest Map** to the level, set the Compatibility tags.
5. Place a **Pavlov Game Logic** actor: Definition = your definition; Global Info, Player Info and Player Proxy classes = the `Pavlov_*` classes or your subclasses.
6. Place `Pavlov_Spawn` actors.
7. Add the actors below, **Build** lighting, save.
8. Upload and go live: [publishing and testing](publishing-and-testing.md).

Field and class details: [architecture](../getting-started/architecture-and-concepts.md).

## Spawns (`Pavlov_Spawn`)

| Flag | Meaning |
|---|---|
| TeamID | -1 any; 0 Blue (defenders; Allies in WW2 TDM); 1 Red (attackers; Wehrmacht) |
| Dynamic | For Deathmatch: avoids spawning inside players |
| Only Team | Restricts the spawn to TeamID; needed for Search and Destroy |
| Special | Marks the S&D team spawn. **One per team**; it can spawn 5–10 players |

- A "Bad size" label means the spawn clips geometry: press **End** to snap to the floor, then raise it slightly.
- Missing or wrong spawns send players to the `Datacenter` map.
- A recommended layout is in the [Bean Seller guide](community-guide-bean-seller-map-making.md#spawns).

## Required and common actors

- **Lights:** all **Static**. Sky/Directional "Indirect Lighting Intensity" of 2–6 reads well in VR. The editor preview is inaccurate until you build.
- **Reflection captures** (required, or weapons render black): cover the playable area, with a large sphere capture plus smaller ones per room. Fallback trick: a very bright hidden room (about 10 m, 200k–300k light units).
- **S&D:** at least one bomb plant, up to two (`Is B`). The bomb sits at the base of the red arrow; leave about 5 units from walls.
- **KOTH:** `BP_KOTHObjectiveProxy` and optionally `BP_KOTHSettingsProxy` (enable "Show Plugin Content").
- **Materials:** physical materials set bullet behaviour (a **thin** variant lets bullets through). The Shack materials (`M_Shack_*`) are recommended, not required; custom master materials render on Quest [H].
- **Bots:** a **Nav Mesh Bounds Volume** over all walkable space; do not edit its details. **P** shows the navmesh. `Nav Link Proxy` joins separate areas (optionally one-way).
- **Blocking volumes:** invisible walls, ramps over stairs (stops VR camera hopping), smoothing narrow spots.
- **Pavlov Kill Volume:** 1000–2000 units below the map, and for hazards.
- **Pavlov Ladder Volume:** players stick to collidable surfaces inside it. Rectangular only; do not overlap.
- **Level Instances:** select actors → right-click → Level → Create Level Instance. Editing one updates every copy.

## Mode Blueprints in the kit [V]
`CustomMapTools/Content/Blueprints`: `BP_CTFProxy`, `BP_CTFSettings`, `BP_HNTObjectiveProxy` (Hide), `BP_PropVolume`, `Util_PropHuntOrganizer`, `BP_LootSpawnerProxy`, `BP_Door`, `BP_Destructible`, `BP_FireExtinguishVolume`, `BP_InstanceTool`, `BP_TraitorActionProxy`, `BPI_MatchRounds`, `BPFL_PavlovTemplate`, `TTTv2/ExampleTTTv2Items`, and the `Push` folder (`BP_PushSettings_Example`, `BP_PushLoadoutProxy_Example`, `BP_PushObjective_Example`, advanced and capture-area objectives).

Push walkthrough video: [jJfGH65y1J8](https://www.youtube.com/watch?v=jJfGH65y1J8) [D].

## Moving a map from another project
1. Right-click the level → **Migrate**, into the mod folder.
2. Right-click the content root → **Fix Up Redirectors**.
3. Open and recompile **all** Blueprints, restart, check the Output Log.

Move files in small groups. To copy a mod to a new id: rename the folder, fix up redirectors, recompile, then copy its `Content`.

## Gotchas
- The definition sits directly in the mod's content root. If you replace it, update every reference, including the level's Game Logic.
- Keep UV0 within 0–1 or textures look pixelated on Quest. Black patches after Build mean lightmap UV problems ([rendering](../quest-and-performance/ue51-rendering-materials-and-lighting.md); video [tdfxZ2XUYGE](https://www.youtube.com/watch?v=tdfxZ2XUYGE)).
- Errors in game or while packaging: [troubleshooting](../troubleshooting/troubleshooting.md).
