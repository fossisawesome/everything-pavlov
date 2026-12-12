# Open questions

Things these docs could not establish. If you test one, please contribute the result with the game version and device.

## Needs a headset
**Rendering**
- Do precomputed visibility volumes cull in a mod map?
- Does Execute Console Command accept render cvars such as `r.AllowOcclusionQueries 1`?
- Which device profile and view distance scale does Quest 3 get? UE 5.1 has no Quest 3 profile of its own, so probably the same as Quest 2.
- Does a lit custom master material render correctly? A normal-mapped one? A DefaultLit, Fully Rough material with an emissive floor on movable instanced static meshes cooks for Android; its headset rendering is untested.
- Which material quality level does the game use?
- Do static rect lights, dithered fades, translucent billboards and Texture2DArray materials behave?
- Are the texture group caps (for example Weapon 2048) applied by the game?
- Foveation level, Application SpaceWarp state and eye buffer size per headset.
- Does Update 34.3's shader pre-compilation cover mod materials?

**Cost**
- What do widget Redraw Time and switching off scene captures actually save?
- Draw call, GPU and memory figures for typical effects (fake bloom, planar shadows).
- What is the CPU cost on Quest of calling **Update Instance Transform** on Instanced Static Mesh components every frame (for example about 50 instances per frame, only the last call passing `bMarkRenderStateDirty`)? Unmeasured ([pitfalls](../scripting/ue51-blueprint-reference.md#pitfalls)).

**Gameplay**
- Do the old PC-era rules still hold: spawn flags, invisible wall minimum 45 cm and 76°, complex collision for bullets, kill volume under the map?
- Does the community `DOT_Volume` trigger when a pawn only touches its edge?
- Is there a call that tells Quest 2 from Quest 3?
- Does a bullet send point or any damage to a non-pawn actor it hits, or only fire its Hit event? Does that Hit event fire on the dedicated server? ([bullets, collision and damage](../scripting/pavlov-api-verified-from-editor.md#bullets-collision-and-damage))
- Does **Launch Character** on a `PavlovPawn` launch the player on the Quest when called on the server? It compiles and works in editor Simulate ([PavlovPawn movement](../scripting/pavlov-api-verified-from-editor.md#bullets-collision-and-damage)).
- Does `SetPlayerVitality` change health, armour and helmet in game, and does `SpawnItem` with `bSpawnInWorld` place an item in the world? Both compile in the Modkit ([nodes checked by building Blueprints](../scripting/pavlov-api-verified-from-editor.md#nodes-checked-by-building-blueprints)).
- Does a camera attached to the avatar's `head` bone (the [death camera pattern](../scripting/networking-and-gameplay-patterns.md#cameras-and-the-players-head)) work in a Shack build? The avatar is None in the editor, so only a game test can tell.
- Does a component attached to `PavlovPawn.GetHeadCamera` follow room-scale walking on Quest? One player report says no [?]. Placing effects each frame from the Player Camera Manager works on Quest [H]; whether the `TG_PostUpdateWork` tick group is needed for it is untested ([effects that follow the head](../scripting/networking-and-gameplay-patterns.md#cameras-and-the-players-head)).
- Does a world-space WidgetComponent attached to the `Watch` component of the non-dominant controller draw on Quest ([display on the watch](../scripting/wrist-menu-tutorial-notes.md#display-on-the-watch))?
- Does setting `PavlovPlayerController.bRestoreEquipment` true in `OnPlayerSpawned` restore a player's last equipment in a custom game mode? (It is Blueprint-writable: a Set node compiles.) ([spawning and respawn](../scripting/pavlov-api-verified-from-editor.md#spawning-and-respawn))
- Do the item ids `ppsh_drum` and `thompson_drum` spawn on Shack ([item IDs](../servers-and-rcon/reference-ids-rcon-and-gamemodes.md#item-ids))?
- What does `PavlovPawn.AddHitSlow()` do? Called every 0.2 s on the server it gave no noticeable slow (2026-12-08). How else can a mod slow a player?

## Needs a server
- Does the dedicated server build navmesh and run AI MoveTo or Behavior Trees for a mod map?
- Can a mod map stream sublevels or level instances in sync?
- How to read each player's head pose on the server.
- Which Pavlov actors are client-owned and can carry Server RPCs. Known to work: a mod actor spawned per PlayerController and owned by it carried a reliable Server RPC on Shack [H] ([RPCs](../scripting/networking-and-gameplay-patterns.md#rpcs-epic)). Pavlov's own pawn, proxy and PlayerInfo are unchecked.
- What `bSecured` and the 2026 anti-cheat do on Shack.
- Does a map-wide manager actor at the world origin without `bAlwaysRelevant` actually stop replicating to distant clients on a Shack server, and does setting it fix that? ([relevancy](../scripting/networking-and-gameplay-patterns.md#update-rate-relevancy-priority))

## Publishing and platforms
- Can a hidden mod be loaded for private testing? Can the kit stage an Android pak locally?
- Does the mod.io upload cook with the same settings as the local kit (including ASTC block size)?
- Android mod pak format and cooked size.
- Which other material graph patterns compile on PC SM5 but fail for `SF_VULKAN_ES31_ANDROID`? Only one is known ([ComponentMask on a TextureSample's RGB output](../quest-and-performance/ue51-rendering-materials-and-lighting.md#compiles-on-pc-fails-for-android-e)). Can the cook be made to print the reason?
- Do edits to base `/Game` assets reach players, or only the mod folder's contents?
- Do Quest mods run on Steam Frame, and can those players join Quest servers?

## Pavlov API
- Native function bodies are not readable; behaviour comes from reflection and example graphs.
- How GameLogic and round states map to UE GameMode and GameState.
- Which PC features and item IDs are missing on Shack (no official list).
- Which of the wiki's UE 4.21 frameworks have been ported.
- When the low-quality (`LQ`) effect variants are chosen, and how `P_*` and `P_*_Shack` particle systems differ.
- Some example graphs are only partly read; see the [example graph notes](../native-api/example-graphs-gamemodes.md).

## Editor tooling
- How to test possession and avatar logic in the editor. `PlayerController.possess` from Python leaves a Simulate controller without a pawn, and `GetAvatarComponent` returns None outside the game ([pawn camera, avatar and head](../scripting/pavlov-api-verified-from-editor.md#pawn-camera-avatar-and-head)).
- How to screenshot a running Simulate (PIE) world from remote Python. `take_high_res_screenshot` and `HighResShot` captured the editor viewport instead ([editor pitfalls](../scripting/gamelogic-proxies-and-modinitializer.md#editor-pitfalls-e)). A single widget can be rendered to a PNG from C++ ([building by script](../scripting/building-a-gamemode-by-script.md#testing-in-the-editor)), but not the world.
- Why a Server RPC on an actor owned by a client's PlayerController never reached the server in a one-process PIE session (dedicated server plus clients), when the same pattern works in game.
- How to test Pavlov pawn and GameLogic logic in a multiplayer PIE session: its clients get a `DefaultPawn` ([testing in the editor](../scripting/building-a-gamemode-by-script.md#testing-in-the-editor)).
