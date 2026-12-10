# GameLogic, proxies and ModInitializer

How to script Pavlov mods. Everything is Unreal Blueprint on the classes in the closed Pavlov modules; there is no text scripting. Function details: [API reference](pavlov-api-verified-from-editor.md). **The kit's example Blueprints are the best reference: open them.**

## Kit examples
In `Plugins/CustomMapTools/Content` (enable **Show Plugin Content**).

| Asset | Shows |
|---|---|
| `Blueprints/Pavlov_GameLogic_Example` | Calls almost every API once |
| `Examples/GL_Base` | Respawn loop; `RespawnTime` 5, `PlayersReqToStart` 1. Parent of most examples |
| `Examples/DeathMatch/GL_Deathmatch`, `GL_TeamDeathmatch` | Free-for-all and team scoring |
| `Examples/GunGame/GL_GunGame` | Progressive weapons; the cleanest round cycle |
| `Examples/KOTH/GL_KOTH`, `BP_HillObjective` | Scoring zones |
| `Examples/SingleRespawnMode/GL_SingleRespawn` | Round elimination |
| `Examples/Zombies/GL_Zombies` | Waves |
| `Examples/Advanced/GL_Advanced` | Advanced features |
| `Examples/Proxies/*` | `BP_PlayerProxyExample`, `BP_HandProxyExample`, `CMP_GlobalInfoExample`, `CMP_PlayerInfoExample` |
| `Examples/Items/FOB/` | `GL_FobExample`, `ModItem_FOB`: replicated custom item that is a respawn point (uses an EQS query) |
| `Examples/Items/Flashlight/ModItem_Flashlight` | Smallest custom item |
| `Examples/Items/CustomItemTableExample` | Item registration through a data table |
| `Examples/Items/HandPoses/` | `GM_PoseTester`, grip sequences |
| `Examples/PlayerSkinTable` | Skin data table |
| `Examples/TTTv2/Mod_Initializer_TTTRoles_Example` | Registering roles |
| `PavExamples/Mod_Initializer_Example` | Registering guns, skins, avatar skins; binding events |
| `PavExamples/Guns/`, `Attachments/`, `Grenades/`, `AvatarSkins/`, `Destructible/`, `Items/`, `Mines/`, `Vehicles/`, `Push/` | Custom content examples |

## A custom GameLogic
1. Create a Blueprint child of `Pavlov_GameLogic` (or of `GL_Base`).
2. In a map: assign it in the level and set Definition and the info and proxy classes. In a **Gamemode mod**: leave Definition blank in the Blueprint and assign the GameLogic in the mod's definition.
3. Drive the round yourself. Round states are Starting → Standby → Started → Ended, and **a new round begins only if you set the state again after Ended**.

Typical flow:

| Where | Do |
|---|---|
| `On Custom Game Mode Init` | Make and **Set Game Mode Properties** |
| `On Round State Changed` → Starting | Reset per-player data; wait for enough players |
| → Standby | Delay, **Spawn And Posess Pawns**, start the respawn loop, freeze movement if wanted |
| → Ended | Stop respawns, delay, **Post Round Clean Up**, set the next state |
| `On Player Spawned` | Set team, give items and cash |
| `On Player Killed` | Check remaining players per team. Do not spawn here |

The video [VM0ZFpByeMA](https://www.youtube.com/watch?v=VM0ZFpByeMA) (MaJerati) walks through this; their assets: https://github.com/MaJerati1/xplat_Pavlov_MaJerati-Assets [D].

### What the kit example does [E]
- **BeginPlay** (server): starts a match timer that ends the match, and a respawn loop.
- **Respawn loop:** for each `PlayerState`, if dead and `DeadTime` is past the delay, **Get Spawn Transform** then **Spawn**.
- **Round events:** `Round Interface Call` sends `Round Starting`, `Round Stand By`, `Round Started` and `Round Ended` to every actor implementing `BPI_MatchRounds`, so level actors can react.
- **Spawn setup:** a pawn tagged `Revived` gets 50 health; otherwise team 0, then **Spawn Item** for `flashlight` (slot 4), `ammo_smg` (slot 5), `grenade`, and `mp5` (back) with attachments `reddot`, `supp_rifle`, `grip_vertical`, plus cash and buying.
- Custom Player Info and Proxy components are attached with `Add Player Info` / `Add Player Proxy`.
- `Add Msg Handler` and `Assign On Message Received` handle messages.

## ModInitializer (content mods)
1. Add a `Pavlov_ModInitializer` Blueprint to the mod.
2. **Set it in the mod definition** (`mod_initializer`). If this is empty, the mod never runs.
3. Override **`OnModInitialized`**. Its `GlobalInfo` output is used for registration.

It exists on client and server and is not replicated.

**Registration** (as in `Mod_Initializer_Example`):

| Node | Registers |
|---|---|
| `Add Skin to List(AvatarId, PlayerSkin)` | Player skin |
| `Add Gun to List(GunDetails)` | Gun; `GunName` is the item id, `GunClass` your Blueprint |
| `Add Avatar Skin(name, AvatarSkin class)` on **Get Mod Proxy** | Avatar cosmetic |
| `Update Equipment Details` | Changes stats of an existing item |

**Reacting to the game without owning the GameLogic:** call `Pavlov_Library → Get Game Logic`, check Is Valid, then bind the GameLogic's delegates:

| Delegate | Event signature |
|---|---|
| On Player Spawned / Joined Server / Left Server | `(PlayerStatus: PavlovPlayerStatus)` |
| On Player Killed | `(PlayerStatus, Killer: PlayerState, bHeadshot, KilledByItem)` |
| On Round State Changed | `(OldState, NewState)` |
| On Assign Team | `(Status, TeamId)` |
| On Custom Rcon Command | `(RconCommand: String)` |

`OnZombieKilled` and `OnTTTKillWinCheck` also exist. These are native multicast delegates: use the **Bind Event to On … Delegate** nodes.

Keep the ModInitializer thin: put logic in components or an actor it spawns. Whether a ModInitializer-spawned actor runs on a dedicated server is untested [?].

## Replication pattern
- Keep per-player state (money and so on) in a **Player Info** subclass with replicated variables; a tutorial found the Player Proxy unreliable for this [D].
- Persistent state uses RepNotify, not multicast ([networking patterns](networking-and-gameplay-patterns.md)).
- Server-side interaction: Begin Overlap → Switch Has Authority → cast to Pawn → Get Player State → Branch.
- **Flashlight example** [E]: `On Use` → Do Once → check owning pawn → toggle a replicated `LightOn` (OnRep updates the light) → Delay 0.5 → reset Do Once.

## Items
- Two routes: `Pavlov_CustomItem` children (registered by data table or Add To List, with `OnUse`), or raw `VRItem` Blueprints placed or spawned by class (the kit's `Item_RepairTool` and many tutorial items).
- Item ids work with RCON `GiveItem`, spawners and the buy menu. RCON `ItemList` lists built-in and current-map items (truncated). Mod authors usually list their ids on mod.io.

## Player skins
1. Make a `Pavlov_PlayerProxy` child. From BeginPlay: **Switch Has Authority → Delay 1 s → Set Player Skin**.
2. Copy `PlayerSkinTable` into your mod and add rows (name → skeletal mesh on the UE4 mannequin skeleton `SK_Mannequin`).
3. Set your proxy class in the GameLogic, and a Global Info class that references your table.

## Money
Put functions (add, spend, check) on your Player Info class. A Run on Server event with PlayerState and amount calls **Set Player Cash**. Widgets cast to your Player Info. See video [aubVoeG8geQ](https://www.youtube.com/watch?v=aubVoeG8geQ) [D].

## In-world menus
From the pavlovwiki "Replacing the scoreboard" guide (by HTHazard) [V]:
- An interactor actor with a **Widget Interaction** component (pointer index 10, distance about 750), driven by the `ScoreBoardLeft` and `TriggerRight` inputs, pointer key left mouse button.
- A menu actor with a Widget component hosting your UMG.
- In the player proxy, a non-replicated event calls a **Run on Owning Client** event that spawns both and attaches them to the hands; destroy them on `OnPlayerDeath`. The GameLogic calls it from `OnPlayerSpawned`.

Also: [wrist menu](wrist-menu-tutorial-notes.md).

## More recipes
| Topic | Source |
|---|---|
| Teleporters, volumes, multi-use triggers | [MaJerati guide](../community-and-modio/video-notes/majerati-proxies-skins-teleports.md) |
| Money, keycards, skins, lighting | [MaJerati guide](../community-and-modio/video-notes/majerati-setup-money-keycards-skins.md) |
| GameLogic and publishing | [MaJerati guide](../community-and-modio/video-notes/majerati-gamelogic-and-publishing.md) |
| Round states and Global Info (UE4-era video) | [overview](../community-and-modio/video-notes/game-logic-and-global-info.md) |
| Audio and 3D audio | [video notes](../items-guns-skins/custom-guns-items-and-skins.md#level-audio) |
| Loot and vehicle spawner with previews (KENNITHH) | video [1TYkJzv6-XI](https://www.youtube.com/watch?v=1TYkJzv6-XI) |
| Hover highlight | mod.io guide on the `VRSelection` component: selection overlay material, Activate/Deactivate with haptics, interact box events |

## Community frameworks
Most are UE 4.21-era and may not work on Shack; check each: visual loot spawner (KENNITHH), Advanced Movement (Yoshi), Advanced Bomb Spot, Launch Pads (Xandon), Push Advanced Pack (Golden), Custom Shops (Zetch505), Skin Box, Bow and Arrow, Kill Confirmed, Zombies, Parkour, Custom CTF (supports Shack), Gravel Wars, VIP escort, Infection (Coomzy `Pavlov-PMF`, Skeedard), Prison Break; Shack: Showdown, PavZ/PavZ2 (PavlovScore Discord).

## Editor pitfalls [E]
- Blueprints using Pavlov game nodes compile cleanly in the Modkit.
- Reparenting an Actor Blueprint (such as a ModInitializer) to `ActorComponent` leaves graphs that cannot be removed; deleting that copy crashed the editor once. Make a new asset instead.
- After changing a variable's type on an exposed-on-spawn value, rebuild the `Spawn Actor` node; refreshing keeps the old pin.
- Python: `set_collision_response_to_channel` on a Blueprint component template (from the SCS) did not carry into spawned actors. Set the responses at runtime instead, in BeginPlay with **Set Collision Response to Channel**, which works. Added 2026-12-08, UE 5.1.1 Modkit.
- **Scripted Blueprint builds can stack duplicate locals.** `FBlueprintEditorUtils::AddLocalVariable` does not fail when the function entry node already has a local of that name; it appends another. Rebuilding a function graph by script (clearing its nodes, keeping the graph) therefore adds a copy of every local on each rebuild. One actor Blueprint reached about 6,000 duplicate locals across 80 functions, and every call of those functions became slow (a small update function took about 1.2 ms per call, roughly 100× similar functions), seen in game as a hitch when many instances updated in one frame. Check: export the function entry node and count repeated `VarName` entries. Fix: keep one entry per name in `UK2Node_FunctionEntry::LocalVariables` and recompile; check for an existing local before adding one. Added 2026-12-09, UE 5.1.1 Modkit.
- Python `unreal.AutomationLibrary.take_high_res_screenshot` and the `HighResShot` console command, run from a script, captured the editor viewport, not the Simulate (PIE) world. They are not a reliable way to screenshot a running Simulate from remote Python. Added 2026-12-09, UE 5.1.1 Modkit.
- **Editor memory.** Building several large Blueprints by script twice in one editor session ran out of memory; restart the editor between builds, and clear the undo buffer every few hundred scripted edits ([building a game mode by script](building-a-gamemode-by-script.md#tooling)). A local cook started while the editor held about 10 GB went into a garbage-collection loop near the end (`MemoryMinFreePhysical` < 2048 MiB); cook right after a fresh editor restart ([troubleshooting](../troubleshooting/troubleshooting.md#packaging-and-upload)). Added 2026-12-10, UE 5.1.1 Modkit.
