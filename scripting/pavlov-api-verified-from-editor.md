# Pavlov Blueprint API

The modding API, read from the UE 5.1 editor by reflecting on the kit's classes (2026-11-10, extended 2026-11-21). Everything is **[E]** unless noted, and nothing was tested in game. Descriptions come from the developers' tooltips, which are occasionally wrong or copy-pasted.

- Full function and property lists: [native API compact reference](../native-api/native-api-compact.md) (268 classes and structs).
- Structs and enums: [structs and enums](pavlov-structs-and-enums.md). Gun and item settings: [gun and item properties](pavlov-gun-and-item-properties.md).
- How to put it together: [GameLogic, proxies and ModInitializer](gamelogic-proxies-and-modinitializer.md).

Python names in the compact reference are snake_case; the Blueprint node uses the same words in Title Case (`spawn_item_w_ref` is **Spawn Item WRef**).

## Native code and Blueprint

Pavlov's nodes are **native C++** in the closed modules `/Script/PavlovProxy` (modding API) and `/Script/Pavlov` (game). There are no function bodies to open; only signatures, defaults and tooltips. Edit-only C++ properties do not appear in Python's `dir()`, but `unreal.get_default_object(unreal.<Class>).get_editor_property('<name>')` reads them if you know the name.

The kit's `/Game` Blueprints (76 assets) are thin shells:

| Blueprint | Native parent | Own logic |
|---|---|---|
| `Gun_Base`, `HandGun_Base` | `/Script/Pavlov.Gun` | none |
| `Bullet_Base` | `/Script/Pavlov.Bullet` | ProjectileMovement stop/bounce stubs |
| `Magazine_Base` | `/Script/Pavlov.Magazine` | `bDestroyOnRelease`, `EmptyMesh`, `NormalMesh`, `PackMagSound`; `UpdateMesh` and `TryBreakDownMag` stubs |
| `Grenade_Base` | `/Script/Pavlov.Grenade` | none |
| `Item_PushBomb` | `/Script/Pavlov.PushBomb` | none |
| `BP_PavlovPawn` | `/Script/Pavlov.PavlovPawn` | `SetOnFire`, `IsOnFire`, loot events |
| `BP_PavlovController` | `/Script/Pavlov.PavlovItemController` | watch mesh and point light |
| `CMP_PushPlayerData` | `/Script/Pavlov.PushPlayerDataComponent` | none |
| `BP_PushBombObjective` | `/Script/Pavlov.PushBombObjective` | marker material variables |
| `CustomGameMode`, `PushGamemode` | Engine `GameMode` | `PushGamemode`: `PlayerEnteredBattle(PavPawn, bTPToBattle)`, `GetSpawnPoint(PavPawn)`, `EndPush(EPushWinCondition)` stubs |
| `MED_ReviveToolModern` | `MED_ReviveToolWW2` | empty child |
| `BP_BuyMenu` | `Actor` | has compile errors in this kit copy |

The real Blueprint logic to learn from is in `/CustomMapTools` (about 148 assets).

## Classes

| Class | Notes |
|---|---|
| `Pavlov_GameLogic` | `/Script/PavlovProxy`; parent `Info`; replicated, hidden in game |
| `Pavlov_GlobalInfo`, `Pavlov_PlayerInfo`, `Pavlov_PlayerProxy`, `Pavlov_ModInitializer` | `/Script/PavlovProxy` |
| `Pavlov_CustomItem` | Parent of custom non-gun items such as `ModItem_Flashlight` |
| `Pavlov_PushSettings` | Parent of `BP_PushSettings_Example` |
| `/Script/Pavlov.Gun` | Parent chain `Gun` → `VRGun` → `VRItem`; custom guns derive from it |

## `Pavlov_GameLogic`

Editable: `Definition`, `GlobalInfoClass` (default `Pavlov_GlobalInfo`), `PlayerInfoClass`, `PlayerProxyClass`, `EditorPostProcess`.

### Events to override

| Event | Notes |
|---|---|
| `on_custom_game_mode_init` | One-time setup |
| `on_assign_team(status) -> int` | Return a team id other than -1 to override assignment |
| `on_player_spawned` | |
| `on_player_killed(status, killer, headshot, killed_by_item)` | Suicide if `killer` is the player's own state. **Do not spawn here** |
| `on_player_joined_server`, `on_player_left_server` | Not called for bots |
| `on_round_begin` | Server and client; includes standby/prep |
| `on_round_end` | Called immediately; excludes end time |
| `on_round_state_changed(old, new)` | |
| `on_zombie_killed(killer, zombie, auto_spawned)` | |
| `on_custom_rcon_command` | |

### Main functions (server only)

| Function | Notes |
|---|---|
| `Spawn(Controller, Transform, bAsGhost) -> Pawn` | Custom game mode only |
| `GetSpawnTransform(Controller)` | Standard Pavlov spawn choice |
| `SpawnAndPosessPawns()` (engine spelling) | Default round-start spawning; custom only |
| `PostRoundCleanUp()` | Removes items, weapons and bodies, usually before spawning, with a delay; custom only |
| `GetRoundState()`, `SetRoundState(State)` | Set is custom only |
| `Get/SetGameModeProperties` | Custom only |
| `SpawnItem(Params)`, `SpawnItemWRef(Params)` | Hand, inventory or world; the WRef form returns the actor |
| `SpawnAttachments(Params) -> bool` | By gun reference, or gun item id plus player |
| `SpawnVehicleAsync(OnSpawnComplete, VehicleID, SpawnTransform, TeamID, DespawnTime) -> bool` | Replaces the deprecated `spawn_vehicle` |
| `SpawnChicken(Transform)`, `spawn_loot_crate(id)`, `spawn_loot_crate_at_transform(id, transform)` | |
| `GivePlayerCash`, `SetPlayerCash`, `GiveTeamCash`, `SetTeamCash`, `GiveEveryoneCash`, `SetEveryoneCash` | One pin is spelled `CashAmmount` |
| `SetPlayerTeam(PlayerState, TeamId)` | Kills the pawn if needed |
| `SetPlayerBuyingEnabled(PlayerState, Duration, BuyZoneMaxDistance)` | Cannot be permanent |
| `increment_player_score`, `increment_team_score` | Custom only |
| `set_player_vitality(player_state, health=-1, armour=-1, helmet=-1)` | -1 leaves a value unchanged |
| `set_movement_disabled` | Used for S&D freeze time; custom only |
| `KickPlayer(PlayerState, Reason, bBan)` | Ban lasts the session; custom only |
| `set_player_gag(player_state, enabled)`, `use_legacy_spawn_logic(bool)`, `SetFallDamage(bEnabled)` | |
| `get_player_hand(player_state, dominant)`, `get_pavlov_game_mode_type(world)` | |

**Zombies:** `SetZombiesToAutoSpawn`, `AddZombiesToAutoSpawn`, `GetZsToAutoSpawn`, `SetZombieAutoSpawnProperties` (defaults: batch time 2.5–4.0 s, batch 5, max 25), `ManuallySpawnZombies(Transforms, Amount)`, `KillAllZombies`, `GetZAliveCount`, `CleanupZombieBodies`, `set_z_body_count` (default 5), `SetCashPerZombieKill`.

**TTT:** `TTTPreventNormalRoundEnding`, `TTTRoundEndSoundEnabled`, `end_ttt_round_by_role(role)`.

## `Pavlov_PlayerProxy`

- **Inventory and ammo:** `AddAmmo`, `remove_ammo`, `HasAmmo`, `HasItem`, `get_all_items`, `get_all_inventory_items`, `get_held_item(dominant)`, `get_compatible_slot(item_id)`, `DropItem`, `DropHeld`, `DropAll`, `DisablePickup`.
- **Custom limited-ammo mode** (implement these): `custom_add_ammo`, `custom_get_ammo_amount`, `custom_give_ammo_for_buy`, `custom_remove_ammo`.
- **Health:** `get_player_vitality`, `revive_player`, `CanRevive`. A revived player's PlayerState has the tag `Revived` when OnSpawned fires. `set_painkiller_details(bottle, pills=25, heal_per_pill=2)`, `set_num_of_syringe_revives(syringe, n=2)`.
- **Skins:** `SetPlayerSkin(name)` takes a row from the Global Info skin table or a built-in name (`russian`, `nato`, `clown`, `prisoner`, `farmer`, `naked`). `GetPlayerSkin`, `GetSkinSkeleton`, `get_custom_hand`.
- **Other:** `GetPawn`, `set_player_cull_distance(15000)` (raising it costs performance), `set_voice_attenuation`, `leave_vehicle` (server), `is_lobby_leader`, `is_in_vehicle`.
- `BP_PlayerProxyExample` implements `ReceiveBeginPlay`, `OnSkinChanged`, `OnPlayerDeath` and `GetVoiceAttenuation`.

## `Pavlov_GlobalInfo`

Editable: `custom_item_table`, `player_skin_table`, `can_revive_enemies`, `disable_attachment_mode`, `disable_killfeed_beep`, `disable_voting`, `limited_ammo_type`.

- **Registration:** `AddGunToList(GunDetails)`, `AddSkinToList(AvatarId, PlayerSkin)`, `AddVehicleToList`, `AddItemToList`, `AddLootMeshToList` (call at BeginPlay on client and dedicated server).
- **Buy menu:** `set_buy_item_enabled(item_name, enabled)`: **run on the client**; the item must have been added first, and it also works on built-in items.
- **World:** `SetGrav` (default -981), `enable_prone`, `enable_vehicle_eject`, `set_limited_ammo_type`, `get_loot_mesh`, `get_name_from_item_class`, `on_global_info_initialized`.
- **TTT / Prop Hunt:** `AddTTTRole`, `AddTTTBuyItem`, `AddTTTFeedAlert`, `SetTTTPlayerRole`, `SetTTTEndScreenSubText`, `SetPHTaunt`, `SetPHTauntAttenuation`.

## `Pavlov_PlayerInfo`
An actor component: `GetPlayerState`, `GetTeam`, `GetVRDevice` (client only). Subclass it for per-player replicated data such as money.

## `Pavlov_CustomItem`
- Functions: `GetOwningPawn`, `GetItemState` (in world, hand or inventory), `Drop(bDestroy)`, `SetPickDisabled`.
- Events: `on_use` (trigger down), `on_used(just_picked)` (trigger released), `on_pickup(pawn, dominant)` and `on_drop` (**run on the owning client**), `can_pickup_item(pawn)` (client-side check).

## `ModBindingProxy` (`Get Mod Proxy`)
`add_avatar_skin(name, class)`, `get_avatar_skin_list`, `get_item_list`, `get_vehicle_list`, **`is_shack(world)`**, `is_comp_mode`, `is_team_switch_enabled`, `set_team_switch_enabled`, `update_equipment_details` (changes an already added item, except its buy-menu image and class), `skeletal_mesh_to_soft_path`, `vehicle_class_to_soft_path`. Delegates: `on_ttt_body_searched`, `on_ttt_role_assigned`.

## `Pavlov_Library` (static)
- `GetGameLogic` (can be invalid in rare cases), `GetGlobalInfo` (valid only if the GameLogic sets a class), `GetPlayerInfo`, `HasPlayerInfo`, `GetPlayerProxy(Pawn)`.
- Messages: `GetMsgHandler`, `add_msg_handler`, `SendMsg(Message, PlayerState)`, `SendAllMsg(Message)`.
- `GetCustomItemByClass`, `GetDayOfWeek` (use UTC), `log_to_console`, `fix_texture_guid` (engine upgrade bug), `is_community_server` (true in the editor).
- `PavlovProxyStatics`: `get_pavlov_player_status`, `get_pavlov_player_status_by_pawn`, `get_team_score`.

### Files (community dedicated servers only)
`save_string` / `load_string` and `save_string_array` / `load_string_array` (nodes **Save String to File**, **Load String from File**, …), stored in `Saved/Config/ModSave/`. `GetModerators` reads `mods.txt`; `GetWhitelist` reads `whitelist.txt` (`steamID #comment`).
- The `String` input of **Save String to File** is by reference, so a typed literal does not compile; connect a variable or node.
- Whether a file name may include a subfolder is unknown [?].

## `Pavlov_MsgHandler`
A component on a PlayerState. `local_send_message` (server or client), `get_messages` and `get/set_max_messages` (client only), `get_player_state`, delegate `on_message_received`. `send_message_to_team` is "not currently implemented". These messages are in-game only.

## HTTP (JsonUtils plugin)
HTTP comes from Vankrupt's `JsonUtils` plugin, not from Pavlov.

1. `Make Http Request` returns a `JsonUtilsRequest`. It is a pure node, so **store it in a variable**; each read creates a new request.
2. `Set URL`, `Set Verb` (`ERequestType`), `Set Content Type` (`EContentType`) or `Set Custom Content Type`, then `Set Content as String`, `Set Content as Json` or `Set Content` (bytes).
3. Bind **On Response Received** `(RequestObject, bSuccessful)`, then `Process Request`.
4. Read `Get Response Code` and `Get Response as String` from the response.

Whether requests leave a Shack dedicated server, or work from a client, is untested [?].

## Scoreboard and kill feed [D]
Both are actors. The scoreboard class is `/Game/UI/ScoreBoard/Scoreboard_Base.Scoreboard_Base_C`; it is game content absent from the Modkit's asset registry, so load it at runtime from a soft class path. The kill feed is `BP_Killfeed`.

## Player identity
`PavlovPlayerStatus.SteamId` is the only string player id. `PlayerState → Get Unique Id` returns `UniqueNetIdRepl`, which has no Blueprint to-string node.

## Definition assets
| Class | Properties |
|---|---|
| `Pavlov_Map` | `label`, `map`, `quest_map`, `thumbnail`, `compatibility`, `custom`, `custom_game_mode`, `custom_game_mode_label`, `map_url`, `unique_id`, `version` |
| `Pavlov_Mod` | `mod_initializer`, `unique_id`, `version` |
| `Pavlov_GameMode` | `game_logic_class`, `label`, `unique_id`, `version` |

## Other classes
Interaction: `Pavlov_InteractBox`, `Pavlov_InteractStaticMesh`, `Pavlov_InteractSkeletalMesh`, `Pavlov_InteractInterface`, `Pavlov_HandProxy`. Volumes and map actors: `Pavlov_AudioVolume` (reverb), `Pavlov_OutOfBoundsVolume`, `Pavlov_KillVolume`, `Pavlov_Ladder`, `Pavlov_BombSpot`. Push: `Pavlov_PushSettings`, `Pavlov_PushLoadoutProxy`, `Pavlov_PushSpawn`, `Pavlov_PushBombObjective`, `PushBomb`. Vehicles: `PavlovVehicle`, `_4w`, `_Simple`, `_Tank`, `Pavlov_VehicleSpawnerProxy`. Players: `PavlovPawn`, `PavlovPawnBase`, `PavlovPlayerController`, `PavlovItemController`, `AvatarSkin`.

## Community helper library [E]
DarkAt26's source plugin includes `FL_DarkAt26`, a Blueprint function library: webhook senders, `Get Players` (it returns `GameState.PlayerArray`), player-count helpers, item spawn and drop helpers, kill-feed and name-tag visibility, game-mode checks, `RotateMap`, `EndMatch` and delegate-binding wrappers. Using it makes your mod depend on that plugin. Read a helper's graph before relying on it.

## More nodes [E]
Names seen in the editor or example graphs; check signatures there.

| Area | Nodes |
|---|---|
| Players | Get Connected Pawns, Get Number of Players, Get Human Players, Get Number of Human Players, Get Display Name, Get Player Skin Id, Get Hands, Get Hand Controllers (LR), Drop Player Items, Set Player Input |
| Items and mods | Get Item Id, Get UGC Id, Get Map UGC Id |
| Rounds | Is First Round?, RestartGame, Init Spawned Player (PavlovPlayerStatus) |
| UI and sound | Set Killfeed Visibility, Set NameTag Visibility, Play Sound FX 2D |
| Events and data | Bind to OnCustomRconCommand, Make / Set / Get / Break PavlovGameModeProperties, Make GunDetails, Make BuyMenuItem |

## More kit example assets [E]
`PavExampleMap`, `BP_MGSpawner`, `RL_M1A1_Example`, `Rocket_M1A1_Example`, `Bullet_39mm_M4`, `CustomRocketBase`, `BP_BulletTester`, `BP_ScopeZeroing`, `BP_TriggerDiscipline`, `CMP_SoldierAvatar_Example`, `BP_FlyingHelmet_Example`, `BP_DestructibleWindow_Example`, `EditorTools/BP_ItemVisualizer`, `SM_PistolGrip`, `SM_RifleGrip`, `ModItem_Flashlight`, `ModItem_FOB`.
