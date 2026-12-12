# Pavlov structs and enums

**[E]**: read from the UE 5.1 editor, 2026-11-10. Companion to the [API reference](pavlov-api-verified-from-editor.md).

## Structs

**`PavlovPlayerStatus`** (from `Get Pavlov Player Status` and most player events), in pin order:
`PlayerState` (may go stale), `Controller`, `Pawn` (can be null), `SteamId` (64-bit id as a string), `Cash`, `Score`, `TeamId`, `Health`, `Armour`, `bHelmet`, `bDead`, `bCanBuy`, `bCrouching`, `bGagged`, `bRightHanded`, `DeadTime`, `AliveTime`.

**`PavlovGameModeProperties`** (16 fields, defaults in brackets):

| Field | Meaning |
|---|---|
| `bNoTeams` | Free-for-all: everyone team 0, no team-kill penalties |
| `bAlwaysScore` | Score even at round start, end and warmup |
| `bForceNoScoring` | You do all scoring |
| `MaximumCash` (16000), `CashKillReward` (300), `CashTeamKillPenalty` (3300) | Economy |
| `bIncrementTeamScore` (true) | |
| `bAutoRespawn` (false), `RespawnMaxDelay` (5) | Respawn works only while the round state is Started |
| `bKeepBodies` | Until clean-up |
| `bKeepPawnIfAlive` | Survivors are teleported and healed instead of respawned |
| `InactivityThreashold` (60) | Seconds before an unused item is destroyed |
| `InactivityDormantThreashold` (10) | Seconds before network sleep; keep it lower than the above |
| `bDynamicSpawns` | Random safe spawns |
| `bSpawnGhostOnLogin` | |
| `RoundDuration` | Seconds from Started to Ended; 0 = no limit |

**`PavlovItemSpawnParams`:** `Id` (default `knife`), `Player`, `bDominantHand` (true), `bSpawnInInventory`, `InventorySlot` (0 left, 1 right, 2 back, 3–16 quick slots), `bSpawnInWorld` (overrides player and inventory; uses `Transform`), `Transform`, `bSpawnWithMagazine`, `bSpawnWithDefaultAttachments` (true).

**`PavlovAttachmentSpawnParams`:** `AttachmentsId` (name array), `WeaponToAttachTo` (must accept them), `bAttachById`, `AttachToGunId`, `Player`.

**`GunDetails`** (15 members, example defaults): `GunName` (this is the item id), `MagazineCount` (3), `Cost` (1500), `BuyMenuDetails`, `KillBonus`, `BaseDamage` (50), `ArmourDamage` (10), `ArmourPenetration` (60), `HelmetDamage` (100), `HelmetBleed` (75, percent of health lost when a helmet pops), `Penetration` (100), `GunClass`, `FalloffModifier` (1, damage multiplier at maximum falloff), `MinFalloffDist` (500), `MaxFalloffDist` (4000).

| Struct | Members |
|---|---|
| `BuyMenuItem` | `BuyMenuCategory` (default `NotPurchasable`), `TeamId` (-1 any), `Cost` (500), `BuyMenuImage` |
| `PlayerSkin` | `PlayerMesh` (skeletal mesh), `HandMesh` (`EGloves`, default `BareHands`) |
| `CustomItemData` | `CustomItemClass`. In a data table the **row name is the item id** (kit rows `FOB`, `flashlight`) |
| `VehicleList` | `VehicleID`, `VehicleSoftObjectPath` |
| `ItemList` | `ItemName`, `ItemClass`, `BuyMenuDetails` |
| `Message` | `Sender`, `Message` |
| `S_TTTv2MenuItem` | `ForTeams`, `Icon`, `Description` |

To hide a built-in-style item by default, give it a buy-menu category and call `SetBuyItemEnabled(false)`.

## Enums

Python exposes them without the `E` prefix (`unreal.PushWinCondition`).

| Enum | Values (from 0) |
|---|---|
| `PavlovRoundState` | STARTING, STAND_BY, STARTED, ENDED. Native path `/Script/PavlovProxy.EPavlovRoundState`; Blueprint pin defaults use `Starting`, `Started`, `Ended` ([round state nodes](pavlov-api-verified-from-editor.md#round-state-nodes)) [E] |
| `PavlovGameModeType` | CUSTOM, DEATHMATCH, TEAM_DEATHMATCH, SEARCH_AND_DESTROY, LAST_MAN_STANDING, SIEGE, GUN_GAME, CAPTURE_THE_FLAG, TTT, JAILBREAK, ZOMBIE_COOP, THE_HIDDEN, PUSH, PROP_HUNT, OITC, INFECTION, HUNT, TUTORIAL, NONE (18), KOTH (19), TANK_TDM, WW2_GUN_GAME (21) |
| `BuyMenuCategory` | NOT_PURCHASABLE, HEAVY, SMG, RIFLE, GEAR, UPGRADE, PISTOL |
| `Gloves` | BARE_HANDS, NATO_GLOVES, RUSSIAN_GLOVES, CUSTOM |
| `VRDevice` | STEAM_VR_VIVE, STEAM_VR_OCULUS, STEAM_VR_INDEX, STEAM_VR_WMR, OCULUS, **OCULUS_QUEST (5)** |
| `EVRPlatform` | STEAM_VR_VIVE, STEAM_VR_OCULUS, STEAM_VR_INDEX, STEAM_VR_WMR, STEAM_VR_HPWMR, STEAM_VR_FOCUS3, OCULUS, **OCULUS_QUEST (7)**, NVGR, STEAM_VR_COSMOS |
| `VRGunFireMode` | SEMI, AUTOMATIC, MANUAL, BURST |
| `VRGunChamberState` | EMPTY, LIVE_ROUND, EMPTY_SHELL |
| `ProxyItemState` | IN_WORLD, IN_HAND, IN_INVENTORY |
| `TTTPreventRoundEnd` | NORMAL, PREVENT_ALL, ALLOW_TRAITORS_WIN_ONLY, ALLOW_ALL_EXCEPT_INNOCENTS |
| `PavlovFootstepModifier` | NONE, CREAKY, BROKEN_GLASS, LEAVES, WET |
| `PavlovReverbType` | NONE, PARKING_GARAGE, WAREHOUSE, TUNNEL |
| `VRHandleHapticMode` | LINEAR_X, LINEAR_Y, LINEAR_Z, COMBINED |
| `VRHandleRotationType` | AROUND_AXIS_X, AROUND_AXIS_Y, AROUND_AXIS_Z |
| `EAmmoType` | AMMO_RIFLE, AMMO_SNIPER, AMMO_PISTOL, AMMO_SHOTGUN, AMMO_SPECIAL, AMMO_SMG, OTHER |
| `ELimitedAmmoType` | UNLIMITED, LIMITED_GENERIC, LIMITED_SPECIFIC, CUSTOM, LIMIT_SPECIAL_ONLY, BOXLESS_MODE |
| `EGrenadeType` | GRENADE, SMOKE, FLASH, OTHER |
| `EGrenadeState` | SAFE_WITH_PIN, SAFE, COOKING, DETONATED |
| `EMagSlideMode` | INSERT, REMOVE_GRAB, REMOVE_BUTTON |
| `EMagSlideAxis` | X, Y, Z |
| `EHands` | NON_DOMINANT, DOMINANT, BOTH |
| `EPushWinCondition` | OUT_OF_TIME, OUT_OF_TICKETS_ATTACKERS, OUT_OF_TICKETS_DEFENDERS, SITES_DESTROYED |
| `EPushObjectiveState` | INACTIVE, ACTIVE, ARMED, DESTROYED |
| `EPushHipSlot` | NONE, KNIFE, MEDKIT, AMMO_CRATE, REPAIR_TOOL |
| `EPushDialog` | NONE, PUSH_REVIVED, PUSH_LOW_HEALTH, PUSH_LOW_AMMO, PUSH_MINE_DEPLOYED, PUSH_AMMO_DEPLOYED, PUSH_MEDKIT_DEPLOYED, PUSH_OUT_OF_BOUNDS, PUSH_CHANT, PUSH_GRENADE_OUT, PUSH_SMOKE_OUT |
| `EBombState` | STAND_BY, ARMED, PLANTED, DETONATING, DETONATED, DEFUSED |
| `EObjectiveMarker` | A to F |
| `EMineType` | NONE, ANTI_TANK_MINE, ANTI_PERSONNEL_MINE |
| `ELauncherState` | UNLOADED, LOADED, COCKED |
| `EVehicleDamageState` | NORMAL, LIGHT, MEDIUM, HEAVY, CRITICAL, DESTROYED |
| `EHitFeedbackType` | BODY, BODY_ARMOR, HELMET, HEADSHOT |
| `EHoldingAnim` | GENERIC_GRIP1, GENERIC_GRIP2, PILL_GRIP, RIFLE_GRIP, PISTOL_GRIP, GRENADE_GRIP, AMMO_BOX_GRIP, MAGAZINE_GRIP, VERTICAL_GRIP, SUPPRESSOR_GRIP |
| `EInteractType` | GRABBED, TRIGGER |
| `EGestureType` | ANGULAR_PITCH, ANGULAR_YAW, ANGULAR_ROLL, ANGULAR_VELOCITY_PITCH, ANGULAR_VELOCITY_YAW, ANGULAR_VELOCITY_ROLL, LINEAR_VELOCITY_X, LINEAR_VELOCITY_Y, LINEAR_VELOCITY_Z |
| `ERotationHandleOffset` | NONE, GRAB_LOCATION, SPECIFIED_STARTING_ANGLE |
| `EDay` | MONDAY to SUNDAY |
| `EVRControllerMode` | NORMAL, TELEPORT, MENU |
| `EVRGrabState` | EMPTY, GRABBING, GRABBED, DISABLED, CUSTOM1–CUSTOM4 (4–7) |
| `EVRHapticType` | BUTTON1, BUTTON2, INTERACT_BEGIN, INTERACT_END, SLOW_PULSE, CUSTOM1, CUSTOM2, CUSTOM4 (7; there is no CUSTOM3) |
| `EVRQuadrantButton` | LEFT, UP, RIGHT, DOWN |
| `EVRQuickSlotType` | LEFT, RIGHT, BACK, CHEST |

`VRDevice` and `EVRPlatform` are different enums with different numbers for Quest. Do not mix them.
