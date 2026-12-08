# Native API: Pavlov, PavlovProxy and VRFramework

Reflection dump from Unreal's Python API in the UE 5.1.1 Modkit (2026-11-10): every type in `/Script/Pavlov`, `/Script/PavlovProxy` and `/Script/VRFramework`, plus some related types. **[E]**

Python names are `snake_case`; the Blueprint node uses the same words in Title Case. Methods: `name(args) -> return : description`. Properties: `name (type) = default : tooltip`. Only what is visible to Blueprint appears. This file is large: **search it, do not read it whole.**

## ActionGunState  (base VRGunState, /Script/Pavlov)
Properties (5):
- `action` (float) = 0.0 : Action: The action ratio is a 0.0 to 1.0 where 1.0 is open and 0.0 is closed
- `on_action_changed` (OnGunActionChangedSignature) = <Multicast delegate 'OnGunActionChangedSignature' (0x00000B19F7969148) <Unbound>> : On Action Changed
- `on_close_action` (OnGunCloseActionSignature) = <Multicast delegate 'OnGunCloseActionSignature' (0x00000B19F7969168) <Unbound>> : On Close Action
- `on_open_action` (OnGunOpenActionSignature) = <Multicast delegate 'OnGunOpenActionSignature' (0x00000B19F7969158) <Unbound>> : On Open Action
Methods (3):
- `close_action() -> None` : This could be represented as clossing the bolt
- `open_action() -> None` : This cold be represented as pulling the bolt out
- `set_action(new_value) -> None` : Set Action

## AmmoBox  (base VRItem, /Script/Pavlov)
Properties (3):
- `ammo_count` (int32) = 0 : Ammo Count
- `purchase_ammo_count` (int32) = 30 : Purchase Ammo Count: Used in Vanilla GMs when buying weapons
Methods (4):
- `get_ammo_type() -> AmmoType` : Get Ammo Type
- `on_ammo_count_changed() -> None` : On Ammo Count Changed
- `remove_ammo(remove_amount) -> bool` : Remove Ammo
- `set_ammo_count(new_ammo_count) -> None` : Set Ammo Count

## AsyncLoadLootMesh  (base StructBase, /Script/PavlovProxy)
Properties (1):

## AttachProxy  (base Actor, /Script/Pavlov)
Properties (3):
- `attach_info` (AttachProxyInfo) = {attach_parent: None, local_offset: {rotati : Attach Info - `} : Bayonet Velocity
- `double_sided_bayonet` (bool) = False : Double Sided Bayonet
- `rotated_on_gun` (bool) = False : Rotated on Gun: Instead of using the forward vector for slashes well use the right vector, may need to expand on this setting later on
- `slash_sound_fx` (SoundBase) = None : Slash Sound FX
- `stab_end_socket` (Name) = Name("StabEnd") : Stab End Socket
- `stab_sound_fx` (SoundBase) = None : Stab Sound FX
- `stab_start_socket` (Name) = Name("StabStart") : Stab Start Socket
- `swing_sound_frequency` (float) = 1.0 : Swing Sound Frequency: Amount of time till we can play the Swing sound if it was just played
- `swing_sound_fx` (SoundBase) = None : Swing Sound FX
- `swing_sound_velocity` (Vector2D) = {x: 200.000000, y: 675.000000} : Swing Sound Velocity: X = Stab min velocity to trigger swing sound, Y = Swing min velocity to trigger swing sound
Methods (1):
- `on_switch_to_blood() -> None` : For switching the material to the bloody variant

## AttachmentCanted  (base Attachment, /Script/Pavlov)
Properties (2):
- `canted_right` (bool) = True : Canted Right
Methods (1):
- `on_flip_canted_sight(right_handed) -> None` : On Flip Canted Sight

## AttachmentGrip  (base Attachment, /Script/Pavlov)
Properties (1):

## AttachmentSight  (base Attachment, /Script/Pavlov)
Properties (1):
Methods (5):
- `apply_zeroing(delta) -> None` : Apply Zeroing
- `debug_fov_angle() -> float` : Debug FOVAngle
- `get_lense_mesh() -> (MeshComponent, material_index=int32)` : Get Lense Mesh
- `on_scope_exploit(exploit) -> None` : On Scope Exploit
- `set_scope_active(active) -> None` : Set Scope Active

## AttachmentSuppressor  (base Attachment, /Script/Pavlov)
Properties (1):

## AvatarInfo  (base TableRowBase, /Script/Pavlov)
Properties (2):
- `avatar_component_class` (type(Class) = None : Avatar Component Class

## AvatarSkin  (base ActorComponent, /Script/Pavlov)
Properties (5):
- `is_ww2_skin` (bool) = False : Is WW2Skin: Used to quickly determine if the players type is a ww2 character
- `mesh_components` (Array[MeshComponent]) = <Array object at 0x000002364B3D5EF0> : Mesh Components: All the meshes used by the skin 0 is always the base mesh
- `pipe_offset` (float) = 2.0999999046325684 : Pipe Offset
- `skull_socket` (Name) = Name("None") : Skull Socket: The socket where the skull is attached to for gore purposes
Methods (8):
- `add_used_component(component) -> None` : Registers the mesh towards the used components for cleaning purposes
- `create_child_skeletal_mesh_component(skeletal_mesh) -> SkeletalMeshComponent` : Created a child skeletal mesh with masterpose enabled
- `get_base_mesh_component() -> SkeletalMeshComponent` : Get Base Mesh Component
- `get_pawn() -> PavlovPawn` : Get Pawn
- `remove_used_component(component) -> None` : Registers the mesh towards the used components for cleaning purposes
- `set_render_to_custom_depth(enabled) -> None` : Set Render to Custom Depth
- `set_stencil_value(value) -> None` : Set Stencil Value
- `update() -> None` : Update

## BeltFedGunState  (base VRGunState, /Script/Pavlov)
Properties (1):

## Bomb  (base VRItem, /Script/Pavlov)
Properties (21):
- `allow_use_by_anyone` (bool) = False : Allow Use by Anyone: If true, enemy team can also pick the bomb and interact with it
- `auto_reset_bomb` (bool) = True : Auto Reset Bomb
- `bomb_drop_handle` (TimerHandle) = {} : Bomb Drop Handle
- `code` (str) = '' : Code
- `damage` (float) = 100.0 : Damage
- `damage_falloff` (float) = 0.5 : Damage Falloff
- `damage_inner_radius` (float) = 100.0 : Damage Inner Radius
- `damage_outer_radius` (float) = 300.0 : Damage Outer Radius
- `detonator_delay` (float) = 45.0 : Detonator Delay
- `last_drop_location` (Vector) = {x: 0.000000, y: 0.000000, z: 0.000000} : Last Drop Location
- `mesh` (SkeletalMeshComponent) = <Default__Bomb:Mesh>: Mesh
- `min_damage` (float) = 10.0 : Min Damage
- `next_digit` (int32) = 0 : Next Digit
- `occluded` (bool) = False : Occluded: Occlusion check only by the local player and if the bomb is droped
- `on_bomb_defused` (OnBombDefusedSignature) = <Multicast delegate 'OnBombDefusedSignature' (0x00000B19F7957728) <Unbound>> : On Bomb Defused
- `on_bomb_detonation` (OnBombDetonationSignature) = <Multicast delegate 'OnBombDetonationSignature' (0x00000B19F7957718) <Unbound>> : On Bomb Detonation
- `reset_to_nav_time` (float) = 7.5 : Reset to Nav Time: the amount of time we wait after the bomb is dropped to check if its in a valid area
- `state` (BombState) = <BombState.STAND_BY: 0> : State
- `timer` (int32) = 0 : Timer
- `wire_states` (Array[bool]) = <Array object at 0x000002364B3D5EF0> : Wire States
Methods (1):
- `on_player_occlusion_change(new_occluded) -> None` : On Player Occlusion Change

## BombPlantSpot  (base VRItem, /Script/Pavlov)
Properties (7):
- `collision` (BoxComponent) = <Default__BombPlantSpot:Collision>: Collision
- `is_b` (bool) = False : Is B: By default a plant spot is assigned to the A site, this makes it otherwise
- `mesh` (StaticMeshComponent) = <Default__BombPlantSpot:Mesh>: Mesh
- `on_bomb_planted` (OnBombPlantedSignature) = <Multicast delegate 'OnBombPlantedSignature' (0x00000B19F790EFF0) <Unbound>> : On Bomb Planted
- `planted_here` (bool) = False : Planted Here
- `spot_enabled` (bool) = False : Spot Enabled
Methods (2):
- `reset_spot() -> None` : Reset Spot
- `set_spot_enabled(enabled) -> None` : Set Spot Enabled

## Bullet  (base VRBullet, /Script/Pavlov)
Properties (9):
- `armour_damage` (float) = 0.0 : Armour Damage
- `armour_penetration` (float) = 0.0 : Armour Penetration
- `falloff_modifier` (float) = 1.0 : Falloff Modifier
- `helmet_bleed` (float) = 0.0 : Helmet Bleed
- `helmet_damage` (float) = 0.0 : Helmet Damage
- `max_falloff_dist` (float) = 4000.0 : Max Falloff Dist
- `min_falloff_dist` (float) = 500.0 : Min Falloff Dist
- `sphere_mesh` (StaticMeshComponent) = <Default__Bullet:TracerMesh>: Sphere Mesh
Methods (1):
- `get_bullet_mesh() -> StaticMeshComponent` : Get Bullet Mesh

## BuyMenuItem  (base StructBase, /Script/PavlovProxy)
Properties (5):
- `buy_menu_category` (BuyMenuCategory) = <BuyMenuCategory.NOT_PURCHASABLE: 0> : Buy Menu Category: Only use NotPurchaseable if you intend for this item to never be available via the buy menu, if you intend for this to be hidden in the buy menu to begin with then give it a categor
- `buy_menu_image` (Texture) = None : Buy Menu Image
- `cost` (int32) = 500 : Cost
- `team_id` (int32) = -1 : Team Id: -1 = any team can purchase this item, 0 = only team 0 can purchase this item etc

## ChamberComponent  (base PhysicsConstraintComponent, /Script/Pavlov)
Properties (5):
- `allow_removal` (bool) = False : Allow Removal: Resets when the removal has completed
- `chamber_index` (int32) = 0 : Chamber Index
- `mag_slide_info` (MagSlideInfo) = {mag_slide_insert: False, slide_start_socket: : Mag Slide Inf} : Lever Scale
- `pin_pull_ratio` (float) = 0.0 : Pin Pull Ratio
- `pin_scale` (Vector) = {x: 0.000000, y: 0.000000, z: 0.000000} : Pin Scale
- `pull_pin_vector` (Vector) = {x: 0.000000, y: 0.000000, z: 0.000000} : Pull Pin Vector
- `should_simulate_ring` (bool) = False : Should Simulate Ring

## GrenadeLever  (base Actor, /Script/Pavlov)
Properties (2):
- `grenade_lever_mesh` (StaticMeshComponent) = <Default__GrenadeLever:GrenadeLever>: Grenade Lever Mesh

## Gun  (base VRGun, /Script/Pavlov)
Properties (23):
- `accessory` (AttachmentAccessory) = None : Accessory
- `accessory_grip_sequence` (AnimSequence) = None : Accessory Grip Sequence: Used when no grip is attached to the weapon but we have an accessory, if nullptr will use normal magnetic grip sequence
- `accessory_socket` (Name) = Name("Accessory") : Accessory Socket
- `additional_hand_offset` (Vector) = {x: 0.000000, y: 0.000000, z: 0.000000} : Additional Hand Offset: Gun's local space, will be added to the PickLocation for rendering purposes
- `attach_mode_time` (float) = 0.0 : Attach Mode Time
- `attachment_mode_hold_time` (float) = 1.2999999523162842 : Attachment Mode Hold Time: Amount of time you have to hold the gun sideways to enter attachment mode
- `attachment_mode_range` (Vector2D) = {x: 0.735000, y: 0.950000} : Attachment Mode Range: amount the gun needs to be point to left (x) and up (y) higher == more in scale with X/Y value lower is loser range
- `canted` (AttachmentCanted) = None : Canted
- `canted_socket` (Name) = Name("Canted") : Canted Socket
- `default_attachments` (GunAttachmentSetup) = {suppresor_class: None, sight_class: Non : Default Attachment} : Item Pick Offset
- `item_pick_rotation_offset` (Rotator) = {pitch: 0.000000, yaw: 0.000000, roll: 0.000000} : Item Pick Rotation Offset
- `item_sequence` (AnimSequence) = None : Item Sequence
- `right` (bool) = True : Right
- `scene_comp` (SceneComponent) = <Default__ItemVisualizer:SceneComp>: Scene Comp
- `vr_item_class` (type(Class) = None : VRItem Class
Methods (2):
- `get_item_values() -> None` : Gets the values from the selected vritems blueprints
- `save_item_values() -> None` : Sets the values inside the blueprint for the selected VRItem, youre still required to hit the save all button after this!

## KOTHObjectiveProxy  (base Actor, /Script/PavlovProxy)
Properties (6):
- `can_spawn_loot_crate` (bool) = True : Can Spawn Loot Crate: If we should allow a loot crate to spawn at this objectives location (only spawns in limited ammo modes)
- `hill_mesh` (StaticMeshComponent) = <Default__KOTHObjectiveProxy:HillMesh>: Hill Mesh
- `hill_root` (SceneComponent) = <Default__KOTHObjectiveProxy:HillRoot>: Hill Root
- `max_points_to_award` (int32) = 100 : Max Points to Award: If this many points are awarded in total the hill will go inactive
- `max_seconds_active` (int32) = 120 : Max Seconds Active: If the hill has been active longer than this time period then it will go inactive

## KOTHSettingsProxy  (base Actor, /Script/PavlovProxy)
Properties (4):
- `limited_ammo_type` (LimitedAmmoType) = <LimitedAmmoType.LIMIT_SPECIAL_ONLY: 4> : Limited Ammo Type: Limited ammo mode to use
- `score_to_win` (int32) = 300 : Score to Win: This is the total required seconds inside a hill that a team must achieve in order to win the match
- `use_random_order` (bool) = False : Use Random Order: If this is true then the next active objective will be choosen at random, if its false it will look for the furthest objective away from the last active one

## Knife  (base VRItem, /Script/Pavlov)
Properties (8):
- `blade_proxy` (BoxComponent) = <Default__Knife:BladeProxy>: Blade Proxy
- `blade_velocity` (Vector) = {x: 0.000000, y: 0.000000, z: 0.000000} : Blade Velocity
- `bloody` (bool) = False : Bloody
- `grab_cooldown` (bool) = False : Grab Cooldown
- `latest_instigator` (Controller) = None : Latest Instigator
- `mesh` (SkeletalMeshComponent) = <Default__Knife:KnifeMesh>: Mesh
- `throw_velocity` (Vector) = {x: 0.000000, y: 0.000000, z: 0.000000} : Throw Velocity
Methods (8):
- `enable_ticking() -> None` : Enable Ticking
- `get_alternative_stab_sound() -> SoundCue` : Get Alternative Stab Sound
- `get_kill_confirmation_sound2d() -> SoundCue` : Only plays on latest instigator client, if null will not play the kill confirmation sound
- `has_spawned_proxy() -> bool` : Has Spawned Proxy
- `on_bloody_changed(new_bloody) -> None` : On Bloody Changed
- `on_knife_throw() -> None` : runs on owning client + server
- `set_bloody(enabled) -> None` : Set Bloody
- `start_knife_throw() -> None` : Start Knife Throw

## KnifeDamage  (base TableRowBase, /Script/Pavlov)
Properties (2):
- `body_part_damage` (float) = 15.0 : Body Part Damage

## LazyLoadedObjects  (base StructBase, /Script/VRFramework)
Properties (1):

## LimitedAmmoBoxesComponent  (base LimitedAmmoComponent, /Script/Pavlov)
Properties (1):

## LimitedAmmoBoxlessComponent  (base LimitedAmmoComponent, /Script/Pavlov)
Properties (2):
- `max_ammo_limits` (Map[AmmoType, int32]) = <Map object at 0x000002364B3D5E70> : Max Ammo Limits
Methods (1):
- `add_ammo_box(ammo_type, amount) -> bool` : Add Ammo Box

## LimitedAmmoComponent  (base ActorComponent, /Script/Pavlov)
Properties (1):
Methods (13):
- `add_ammo(ammo_type, amount) -> int32` : Adds ammo to the inventory
- `add_bulk_ammo(bulk_ammo) -> None` : Add Bulk Ammo
- `get_ammo_amount(ammo_type) -> int32` : Returns how much ammo we have
- `get_ammo_class_from_name(ammo_id) -> type(Class)` : gets the class from the ammo id
- `get_ammo_class_from_type(ammo_type) -> type(Class)` : gets the class from the ammo type, cheaper lookup is by ammoid this just converts to ammo id then does the lookup
- `get_ammo_type_from_name(ammo_id) -> AmmoType or None` : checks if we can get the ammo type from the name and returns it
- `get_ammo_type_name(ammo_type) -> Name` : Conversion to find the itemid for the ammo type
- `get_gun_ammo_type(gun) -> AmmoType` : Get Gun Ammo Type
- `give_ammo_for_buy(gun, ammo_limit=-1) -> bool` : gives the amount of mags specified in the balancing table, if the ammo limit is > 0 then well cap at MagMaxAmmo * AmmoLimit
- `has_ammo_of_type(ammo_type) -> bool` : Checks if we have any amount of ammo of this type
- `mag_to_ammo(mag) -> bool` : Mag to Ammo
- `player_died(pawn) -> None` : Player Died
- `remove_ammo(ammo_type, remove_amount) -> int32` : Removes ammo from the inventory, returns the amount removed

## LimitedAmmoCustomComponent  (base LimitedAmmoComponent, /Script/Pavlov)
Properties (1):

## LoadoutProxy  (base StructBase, /Script/PavlovProxy)
Properties (16):
- `armour` (float) = 0.0 : Armour
- `grenades` (Array[Name]) = <Array object at 0x000002364B3D5E70> : Grenades: Grenades to spawn for player
- `health` (float) = 100.0 : Health
- `helmet` (bool) = False : Helmet
- `knife_slot` (PushHipSlot) = <PushHipSlot.KNIFE: 1> : Knife Slot: Item for non dominant hip slot
- `loadout_title` (Name) = Name("ChangeMe") : Loadout Title: Used to identify this loadout, you can name it whatever youd like
- `max_player_multiplier` (float) = 0.20000000298023224 : Max Player Multiplier: Used to scale the MaxPlayersWithLoadout based on the # of people on one team, MaxPlayerWithLoadout + (NumberOfPlayerOnTeam * MaxPlayerMultiplier) = amount of loadouts available 
- `max_players_with_loadout` (int32) = 4 : Max Players with Loadout: The maximum number of players that can have a loadout at one time
- `primary_back` (Name) = Name("None") : Primary Back
- `primary_hand` (Name) = Name("None") : Primary Hand
- `secondary` (Name) = Name("None") : Secondary: Pistol Slot
- `spawn_with_default_attachments` (bool) = True : Spawn with Default Attachments
- `spawn_with_meds` (bool) = False : Spawn with Meds
- `spawn_with_mine` (MineType) = <MineType.NONE: 0> : Spawn with Mine
- `spawn_with_syringe` (bool) = False : Spawn with Syringe

## LootMeshList  (base StructBase, /Script/PavlovProxy)
Properties (3):
- `item_name` (Name) = Name("None") : Item Name
- `loot_mesh_soft_object_path` (str) = '' : Loot Mesh Soft Object Path

## MagSlideInfo  (base StructBase, /Script/VRFramework)
Properties (9):
- `mag_goal_rot_offset` (Rotator) = {pitch: 0.000000, yaw: 0.000000, roll: 0.000000} : Mag Goal Rot Offset: Goal rotation offset to lerp to (is a relative rotation offset from the goal socket!)
- `mag_slide_axis` (MagSlideAxis) = <MagSlideAxis.Z: 2> : Mag Slide Axis: Relative axis from the magazine socket that the mag will be moving, Z in most cases unless loaded from the side
- `mag_slide_bounds` (Vector) = {x: 10.000000, y: 10.000000, z: 10.000000} : Mag Slide Bounds: Relative amount were allowed to move in X,Y,Z prior to misaligning and bailing out of the reload. *Note: The MagSlideAxis used for the reload isnt taken into account since its auto c
- `mag_slide_insert` (bool) = False : Mag Slide Insert: Slides the mag into the gun, only compatible with guns that have the appropriate setup (mostly bottom loaded mags)
- `reload_speed_multiplier` (float) = 5.0 : Reload Speed Multiplier
- `slide_end_socket` (Name) = Name("Magazine") : Slide End Socket
- `slide_goal_threshold` (float) = 1.0 : Slide Goal Threshold: Amount of leniency we should allow from the mag goal location
- `slide_start_socket` (Name) = Name("MagInsert") : Slide Start Socket

## Magazine  (base VRMagazine, /Script/Pavlov)
Properties (1):

## MapValidator  (base Actor, /Script/Pavlov)
Properties (1):
Methods (1):
- `assign_item_avatar_animations() -> None` : Assign Item Avatar Animations

## Message  (base StructBase, /Script/PavlovProxy)
Properties (3):
- `message` (Text) = Text("") : Message
- `sender` (str) = '' : Sender

## ModBindingProxy  (base ActorComponent, /Script/Pavlov)
Properties (3):
- `on_ttt_body_searched_delegate` (OnTTTBodySearched) = <Multicast delegate 'OnTTTBodySearched' (0x00000B19F76EC7D8) <Unbound>> : On TTTBody Searched Delegate
- `on_ttt_role_assigned_delegate` (OnTTTRoleAssigned) = <Multicast delegate 'OnTTTRoleAssigned' (0x00000B19F76EC7C8) <Unbound>> : On TTTRole Assigned Delegate
Methods (12):
- `add_avatar_skin(avatar_skin_name, new_skin_class) -> None` : Adds the avatar skin to the list of available avatar skins, it can then be set by the Id provided
- `get_avatar_skin_list(world_context_object) -> Array[Name]` : Get Avatar Skin List
- `get_item_list(world_context_object) -> Array[Name]` : Get Item List
- `get_mod_proxy(world_context_object) -> ModBindingProxy` : Get Mod Proxy
- `get_vehicle_list(world_context_object) -> Array[Name]` : Get Vehicle List
- `is_comp_mode(world_context_object) -> bool` : Is Comp Mode
- `is_shack(world_context_object) -> bool` : Is Shack
- `is_team_switch_enabled(world_context_object) -> bool` : Is Team Switch Enabled
- `set_team_switch_enabled(world_context_object, enabled) -> None` : Set Team Switch Enabled
- `skeletal_mesh_to_soft_path(skeletal_mesh) -> str` : Skeletal Mesh to Soft Path
- `update_equipment_details(world_context_object, equipment_details) -> None` : Updates the properties for a item thats already been added. The Buy menu image and the class cannot be change!
- `vehicle_class_to_soft_path(vehicle_class) -> str` : Vehicle Class to Soft Path

## OnAsyncLoad  (base StructBase, /Script/VRFramework)
Properties (2):
- `on_async_load_object` (OnAsyncLoadObject) = <Delegate 'OnAsyncLoadObject' (0x00000B1A73753E60) <Unbound>> : On Async Load Object

## OnAvatarSkinChangedSignature  (base MulticastDelegateBase, (name-matched))
Properties (1):

## OnLoadedLootMesh  (base DelegateBase, (name-matched))
Properties (1):

## OnTTTBodySearched  (base MulticastDelegateBase, (name-matched))
Properties (1):

## OnTTTKillWinCheck  (base MulticastDelegateBase, (name-matched))
Properties (1):

## OnTTTRoleAssigned  (base MulticastDelegateBase, (name-matched))
Properties (1):

## Painkillers  (base VRItem, /Script/Pavlov)
Properties (1):
Methods (2):
- `get_num_of_pills() -> int32` : Get Num Of Pills
- `set_painkiller_details(pill_amount, heal_amount_per_pill) -> bool` : Set Painkiller Details

## PavlovAttachmentSpawnParams  (base StructBase, /Script/PavlovProxy)
Properties (6):
- `attach_by_id` (bool) = False : Attach by Id: If we should lookup the weapon from the player, if false the WeaponToAttachTo will be used
- `attach_to_gun_id` (Name) = Name("None") : Attach to Gun Id: Attach to a weapon on the player by Id
- `attachments_id` (Array[Name]) = <Array object at 0x000002364B3D5F70> : Attachments Id: The attachment Ids to spawn
- `player` (PlayerState) = None : Player: The player to give the attachment to if using Attach By ID
- `weapon_to_attach_to` (Actor) = None : Weapon to Attach To: If you have a reference to the weapon use this method, make sure its a valid Pavlov Weapon that accepts the attachment or it will fail

## PavlovGameModeProperties  (base StructBase, /Script/PavlovProxy)
Properties (17):
- `always_score` (bool) = False : Always Score: Even at round end/start and warm times
- `auto_respawn` (bool) = False : Auto Respawn: Auto respawn on death, see respawn delay. NOTE: auto respawns only works while the round is in started state
- `cash_kill_reward` (int32) = 300 : Cash Kill Reward: Cash awared by killing other players
- `cash_team_kill_penalty` (int32) = 3300 : Cash Team Kill Penalty: Cash penalty to be substracted on TK
- `dynamic_spawns` (bool) = False : Dynamic Spawns: Spawns players randomly free of inmediate harm
- `force_no_scoring` (bool) = False : Force No Scoring: Any scoring will have to be done manually
- `inactivity_dormant_threashold` (int32) = 10 : Inactivity Dormant Threashold: How long in seconds is an inactive item good to go to network-sleep, must be lower than destruction threadshold
- `inactivity_threashold` (int32) = 60 : Inactivity Threashold: How long in seconds is an inactive item good for destruction
- `increment_team_score` (bool) = True : Increment Team Score: Increments team score on kills
- `keep_bodies` (bool) = False : Keep Bodies: Keeps ragdoll bodies until CleanUp is called
- `keep_pawn_if_alive` (bool) = False : Keep Pawn if Alive: If player is alive, pawn gets teleported to spawn area and health is restored
- `maximum_cash` (int32) = 16000 : Maximum Cash: Maximum cash that a player can have
- `no_teams` (bool) = False : No Teams: Makes this game mode free for all, and everyone is put into team 0, no tk penalties apply
- `respawn_max_delay` (float) = 5.0 : Respawn Max Delay
- `round_duration` (int32) = 0 : Round Duration: Will transition from Round Started to Round Ended
- `spawn_ghost_on_login` (bool) = False : Spawn Ghost on Login

## PavlovItemController  (base VRItemController, /Script/Pavlov)
Properties (8):
- `bypass_movement` (bool) = False : Bypass Movement: For touchpad movement only
- `dominant` (bool) = False : Dominant: Is this hand the domiant one? the non-dominant spawns the menu
- `on_buywheel_changed` (OnBuyWheelChanged) = <Multicast delegate 'OnBuyWheelChanged' (0x00000B19F7958F90) <Unbound>> : On Buywheel Changed
- `on_snap_turn` (OnSnapTurnSignature) = <Multicast delegate 'OnSnapTurnSignature' (0x00000B19F7958F80) <Unbound>> : On Snap Turn
- `selection` (VRItem) = None : Selection
- `touch_pad_x_value` (float) = 0.0 : Touch Pad XValue
- `touch_pad_y_value` (float) = 0.0 : Touch Pad YValue
Methods (7):
- `force_two_hand_grip() -> None` : Force Two Hand Grip
- `get_finger_point_location() -> Vector` : Get Finger Point Location
- `get_opposite_hand_controller() -> PavlovItemController` : Get Opposite Hand Controller
- `is_two_hand_grip_enabled() -> bool` : Is Two Hand Grip Enabled
- `is_wheel_enabled() -> bool` : Is Wheel Enabled
- `release_two_hand_grip() -> None` : Release Two Hand Grip
- `set_wheel_enabled(enabled) -> None` : Set Wheel Enabled

## PavlovItemSpawnParams  (base StructBase, /Script/PavlovProxy)
Properties (10):
- `dominant_hand` (bool) = True : Dominant Hand
- `id` (Name) = Name("knife") : Id
- `inventory_slot` (int32) = 0 : Inventory Slot: if bSpawnInInventory is true, Inventory slots: 0 left, 1 right 2 back quick slots 3-16
- `player` (PlayerState) = None : Player
- `spawn_in_inventory` (bool) = False : Spawn in Inventory
- `spawn_in_world` (bool) = False : Spawn in World: This will override player/inventory params
- `spawn_with_default_attachments` (bool) = True : Spawn with Default Attachments
- `spawn_with_magazine` (bool) = False : Spawn with Magazine: if its a weapon should we spawn it w/ a magazine
- `transform` (Transform) = {rotation: {x: 0.000000, y: 0.000000, z: 0.000000 : Transform} : Avatar Skin Info
- `foot_step_land` (SurfaceFXAsset) = None : Foot Step Land
- `foot_step_run` (SurfaceFXAsset) = None : Foot Step Run
- `foot_step_sneak` (SurfaceFXAsset) = None : Foot Step Sneak
- `foot_step_walk` (SurfaceFXAsset) = None : Foot Step Walk
- `helmet_armour` (int32) = 0 : Helmet Armour
- `on_avatar_skin_changed` (OnAvatarSkinChangedSignature) = <Multicast delegate 'OnAvatarSkinChangedSignature' (0x00000B19CE446298) <Unbound>> : On Avatar Skin Changed
- `on_flashed` (OnFlashed) = <Multicast delegate 'OnFlashed' (0x00000B19CE4462A8) <Unbound>> : On Flashed
- `on_grenade_cooked` (OnGrenadeCooked) = <Multicast delegate 'OnGrenadeCooked' (0x00000B19CE4462C8) <Unbound>> : On Grenade Cooked: Authority only
- `on_owner_impact_damage` (OnOwnerImpactDamage) = <Multicast delegate 'OnOwnerImpactDamage' (0x00000B19CE4462B8) <Unbound>> : On Owner Impact Damage
- `on_pawn_killed` (OnPawnKilled) = <Multicast delegate 'OnPawnKilled' (0x00000B19CE4462E8) <Unbound>> : On Pawn Killed
- `on_radio_toggle` (OnRadioToggleSignature) = <Multicast delegate 'OnRadioToggleSignature' (0x00000B19CE446288) <Unbound>> : On Radio Toggle
- `on_voice_changed` (OnVoiceChangedSignature) = <Multicast delegate 'OnVoiceChangedSignature' (0x00000B19CE446278) <Unbound>> : On Voice Changed
- `selection_component` (VRSelectionComponent) = None : Selection Component
- `team_id` (int32) = 0 : Team Id: Automatically updated from the player state if any
Methods (32):
- `add_ammo(ammo_id, amount) -> None` : Workshop! Only works on custom maps/modes right now but could bypass this by loading the limited ammo type from elsewhere
- `add_and_set_avatar_skin(avatar_skin_name, new_skin_class) -> None` : Adds the avatar skin if its not added yet, sets the players skin to the specified class, server only! deprecated: Add and Set Avatar Skin has been deprecated, please use GetModProxy->AddAvatarSkin and PavlovPawn's SetAvatarSkin
- `add_avatar_skin(avatar_skin_name, new_skin_class) -> None` : Adds the avatar skin to the list of available avatar skins, only need to call this once on the server deprecated: Add Avatar Skin has been deprecated, please use GetModProxy->AddAvatarSkin
- `add_hit_slow() -> None` : Add Hit Slow
- `can_listen_to_radio() -> bool` : If the local player able to listen to this channel
- `can_revive() -> bool` : Checks if the pawn can be revived, works on client or server!
- `disable_pickup(disabled) -> None` : Disabled the client from using grab to pickup or 2 hand items
- `drop_equipment() -> None` : Drop Equipment
- `enable_item_use(enable_use=True) -> None` : prevents items from having used called for hands, CLIENT SIDE ONLY
- `get_ammo_amount(ammo_id) -> int32` : Workshop! Returns how much ammo we have based on the limited ammo type
- `get_avatar_skin() -> AvatarSkin` : Get Avatar Skin
- `get_health() -> float` : Get Health
- `get_holding_item_by_name(item_name) -> VRItem` : Returns any item that pawn is holing in the hands by its name
- `get_item_of_class(item_class, skip_hands=False, sub_class=False) -> VRItem` : Returns the first item instance that the player directly has either in hands or inventory
- `get_limited_ammo_component() -> LimitedAmmoComponent` : Get Limited Ammo Component
- `get_vehicle_occupant() -> VehicleOccupant` : Get Vehicle Occupant
- `get_weapon_ammo_type(weapon) -> Name` : Workshop! Get the ammo type for the weapon, will return none if it doesnt use ammo
- `give_item(params) -> VRItem` : The non deprecated give function
- `give_item_inventory(params) -> VRItem` : Give Item Inventory
- `is_carrying_bomb() -> bool` : Is Carrying Bomb
- `is_dead() -> bool` : Is Dead
- `is_sprinting() -> bool` : Is Sprinting
- `load_equipment(definition) -> None` : Load Equipment
- `remove_ammo(ammo_id, remove_amount) -> int32` : Workshop! Removes ammo based on the limited ammo type
- `replenish_player_ammo(spawn_knife=True) -> None` : Replenish Player Ammo
- `revive_pawn() -> bool` : Revives the pawn if possible will call "CanRevive" so its not needed prior to this If true it will destroy this pawn If the pawn is revived it will add "Revive" to the playerstates tags to allow additional logic on spawn (if necessary)
- `set_avatar_skin(new_skin_class, custom_mesh="None") -> None` : (Replicated) Changes player avatar, call on server only
- `set_player_skin(player_skin) -> None` : Sets the player skin using the avatar table mainly used for modders
- `spawn_hit_feedback_sound(type) -> AudioComponent` : Utility function to spawn the 2D sound hit feedback
- `toggle_radio(enabled) -> None` : Toggle Radio
- `wear_helmet() -> None` : Wear Helmet
- `wear_kevlar(with_helmet) -> None` : Wear Kevlar

## PavlovPawnBase  (base VRPawn, /Script/Pavlov)
Properties (1):
Methods (2):
- `get_dominant_controller() -> PavlovItemController` : Get Dominant Controller
- `get_non_dominant_controller() -> PavlovItemController` : Get Non Dominant Controller

## PavlovPlayerController  (base PlayerController, /Script/Pavlov)
Properties (7):
- `buying_enabled` (bool) = False : Buying Enabled: UPROPERTY(BlueprintReadOnly, Category="Pavlov Player Controller", Replicated) class AVoiceRouter* VoiceRouter; UPROPERTY(BlueprintReadOnly, Category="Pavlov Player Controller") class A
- `has_equipment_snapshot` (bool) = False : Has Equipment Snapshot: UPROPERTY(BlueprintReadWrite, Category="Pavlov Player Controller") bool bSkipHeadsetScale; //HMD haptic, note only plays on PSVR for time being till more HMDs support this UPRO
- `on_buying_changed` (OnBuyingChangedSignature) = <Multicast delegate 'OnBuyingChangedSignature' (0x00000B19F7AD15E0) <Unbound>> : On Buying Changed
- `on_headset_scale_changed` (OnHeadsetScaleChangedSignature) = <Multicast delegate 'OnHeadsetScaleChangedSignature' (0x00000B19F7AD1600) <Unbound>> : On Headset Scale Changed
- `on_team_killed` (OnTeamKilledSignature) = <Multicast delegate 'OnTeamKilledSignature' (0x00000B19F7AD15F0) <Unbound>> : On Team Killed
- `restore_equipment` (bool) = False : Restore Equipment
Methods (6):
- `buy(equipment_name) -> None` : Buy
- `enter_vehicle(vehicle, seat=-1) -> None` : Can call this on the client or the server it will handle the replication for you
- `is_in_vehicle() -> bool` : Is in Vehicle
- `leave_vehicle() -> None` : Better to call this on the client so we can stop sending input before the cmps destroyed, Can call this on the client or the server it will handle the replication for you
- `set_buying_disabled() -> None` : Set Buying Disabled
- `set_buying_enabled(for_duration, buy_zone_max_distance=0.000000) -> None` : Set Buying Enabled

## PavlovPlayerStatus  (base StructBase, /Script/PavlovProxy)
Properties (18):
- `alive_time` (float) = 0.0 : Alive Time
- `armour` (int32) = 0 : Armour
- `can_buy` (bool) = False : Can Buy
- `cash` (int32) = 0 : Cash
- `controller` (Controller) = None : Controller: This is guaranteed to be a valid reference
- `crouching` (bool) = False : Crouching
- `dead` (bool) = False : Dead
- `dead_time` (float) = 0.0 : Dead Time
- `gagged` (bool) = False : Gagged
- `health` (int32) = 0 : Health
- `helmet` (bool) = False : Helmet
- `pawn` (Pawn) = None : Pawn: This might be null from time to time
- `player_state` (PlayerState) = None : Player State: This is guaranteed to be a valid reference at query time, but could become invalid overtime
- `right_handed` (bool) = False : Right Handed
- `score` (int32) = 0 : Score
- `steam_id` (str) = '' : Steam Id: SteamId as a stringified 64bit unsigned integer
- `team_id` (int32) = 0 : Team Id

## PavlovProxyStatics  (base BlueprintFunctionLibrary, /Script/PavlovProxy)
Properties (1):
Methods (3):
- `get_pavlov_player_status(player_state) -> (player_status=PavlovPlayerStatus, succeeded=bool)` : Proxy: Gets a player status by player state. Returns false if player status was not found (very rare cases)
- `get_pavlov_player_status_by_pawn(pawn) -> (player_status=PavlovPlayerStatus, succeeded=bool)` : Proxy: convinience wrapper for GetPavlovPlayerStatus
- `get_team_score(world_context_object, team_id) -> int32` : Proxy:

## PavlovSimpleVehicleMovement  (base ChaosWheeledVehicleMovementComponent, /Script/Pavlov)
Properties (4):
- `left_wheels` (Array[int32]) = <Array object at 0x000002364B3D5E70> : Left Wheels: Index of the left wheels in the wheels array
- `right_wheels` (Array[int32]) = <Array object at 0x000002364B3D5E70> : Right Wheels: Index of the right wheels in the wheels array
- `turn_torque_bone` (Name) = Name("Reference") : Turn Torque Bone
Methods (5):
- `set_turn_torque(turning_torque) -> None` : Set Turn Torque
- `set_wheel_braking_torque(right, brake_torque) -> None` : Set Wheel Braking Torque
- `set_wheel_drive_and_brake_torque(right, drive_torque, brake_torque) -> None` : Set Wheel Drive and Brake Torque
- `set_wheel_drive_torque(right, drive_torque) -> None` : Set Wheel Drive Torque
- `set_wheel_info(right, wheels_state) -> None` : Set Wheel Info

## PavlovVehicle  (base WheeledVehiclePawn, /Script/Pavlov)
Properties (43):
- `auto_eject` (bool) = True : Auto Eject: Automatically ejects the pawn from their seat if the vehicle is flipped over for a duration of time
- `critical_damage_alarm` (SoundCue) = None : Critical Damage Alarm
- `critical_time` (float) = 15.0 : Critical Time: Amount of time before we blow up once we reach critical damage
- `damage_hit_map` (Map[Name, float]) = <Map object at 0x000002364B3D5E70> : Damage Hit Map: If hit is == to bone name then it will multiply the incoming damage by the float
- `destroy_impulse` (Vector) = {x: 0.000000, y: 0.000000, z: 250.000000} : Destroy Impulse
- `destroyed_vehicle_mesh` (StaticMesh) = None : Destroyed Vehicle Mesh
- `destroyed_vehicle_relative_rot` (Rotator) = {pitch: 0.000000, yaw: -90.000000, roll: 0.000000} : Destroyed Vehicle Relative Rot: Just being used due to the destroyed mesh not being X facing forward, will remove this later on once we get new meshes
- `enable_debug` (bool) = False : Enable Debug: Enable debugging for vehicle
- `engine_fade_time` (float) = 1.5 : Engine Fade Time
- `engine_off_delay` (float) = 2.0 : Engine Off Delay: Sounds
- `engine_on` (bool) = False : Engine On: Used to determine if we should play the sounds for the vehicle movement + triggers On/Off sound
- `engine_start_sound` (SoundCue) = None : Engine Start Sound
- `engine_stop_sound` (SoundCue) = None : Engine Stop Sound
- `enter_vehicle_sound` (SoundCue) = None : Enter Vehicle Sound
- `exit_angle` (float) = 90.0 : Exit Angle: The max angle to find exit locations (default 90 Min 45 max 120)
- `exit_points` (int32) = 4 : Exit Points: Number of points to trace to per side of vehicle (default 4) dont increase this too much!
- `exit_radius` (float) = 200.0 : Exit Radius: Max radius around the vehicle to find an exit point, adjust this based on the width/length of the vehicle
- `exit_vehicle_sound` (SoundCue) = None : Exit Vehicle Sound
- `exit_z_height` (float) = 200.0 : Exit ZHeight: If we cant find a valid seat location try to find a spot up to this high from the vehicles root to place the pawn
- `explosion_damage_socket` (Name) = Name("turret") : Explosion Damage Socket: The socket to calculate the explosion damage from when this vehicle is killed (make it towards the center of the vehicle but off the ground, its a 350.0f radius from this loca
- `hit_player_sound` (SoundCue) = None : Hit Player Sound: Plays when the bumper hits a player
- `hit_sound` (SoundCue) = None : Hit Sound
- `hit_time_threshold` (float) = 1.0 : Hit Time Threshold: Amount of time that should pass before another hit sound can be played
- `is_vehicle_occupied` (bool) = False : Is Vehicle Occupied: Used to determine if we should generate overlap events or not
- `max_hit_speed` (float) = 12.0 : Max Hit Speed: max speed in mph that will set ImpactSpeed to 1.0f for hit sound
- `max_seats` (int32) = 1 : Max Seats: Maximum number of seats for this vehicle
- `min_hit_speed` (float) = 5.0 : Min Hit Speed: Min speed in mph that the vehicle must be traveling to generate a hit sound
- `on_enter_exit_vehicle` (OnEnterExitVehicle) = <Multicast delegate 'OnEnterExitVehicle' (0x00000B19F7959EB8) <Unbound>> : On Enter Exit Vehicle
- `on_vehicle_damage_state_changed` (OnVehicleDamageStateSignature) = <Multicast delegate 'OnVehicleDamageStateSignature' (0x00000B19F7959EA8) <Unbound>> : On Vehicle Damage State Changed
- `pawn_radius` (float) = 40.0 : Pawn Radius: the radius to use when trying to find a safe location for the pawn, this should include a bit of padding
- `repair_sound` (SoundCue) = None : Repair Sound
- `seat_occupant_classes` (Array[type(Class) = <Array object at 0x000002364B3D5F70> : Seat Occupant Classes: Add an element per each seat and set the cooresponding VehicleOccupant Component to spawn for that seat
- `vehicle_critical_sound` (SoundCue) = None : Vehicle Critical Sound
- `vehicle_critical_sound_lq` (SoundCue) = None : Vehicle Critical Sound LQ
- `vehicle_damage_state` (VehicleDamageState) = <VehicleDamageState.NORMAL: 0> : Vehicle Damage State: The current damage state for the vehicle
- `vehicle_despawn_time` (float) = 300.0 : Vehicle Despawn Time
- `vehicle_destroyed_sound` (SoundCue) = None : Vehicle Destroyed Sound
- `vehicle_destroyed_sound_lq` (SoundCue) = None : Vehicle Destroyed Sound LQ
- `vehicle_explosion_damage_class` (type(Class) = None : Vehicle Explosion Damage Class
- `vehicle_interior_classes` (Map[int32, type(Class) = <Map object at 0x000002364B3D5F70> : Vehicle Interior Classes: map of classes, int is == to the seat, class specified will spawn for the occupant client side
- `vehicle_max_velocity` (float) = 1500.0 : Vehicle Max Velocity: If we go above this velocity well reset the angular/linear velocity to correct issues where the vehicles get launched into outter space, note this is only setup on TankVehicleMov
- `zombie_hit_sound` (SoundCue) = None : Zombie Hit Sound
Methods (28):
- `can_enter_vehicle(pavlov_pawn, seat=-1) -> bool` : checks if the pawn can enter the vehicle, can specify the seat youd like to enter or leave it -1 and it will see if a seat is available
- `clear_bumpers(direction) -> None` : Checks if players are in bumpers, if so calls a multicast to pushe them away/kill them (generally called when were starting to move in case we were blocked)
- `does_seat_exit_right(seat) -> bool` : Does Seat Exit Right
- `find_empty_seat() -> int32` : Find Empty Seat
- `get_driver() -> VehicleOccupant` : Could return a nullptr if the driver is invalid
- `get_driver_seat() -> int32` : Get Driver Seat
- `get_exit_location(right) -> Vector` : Get Exit Location
- `get_health() -> float` : Only available for the server client will return 0, use VehicleDamageState if you want a replicated health state
- `get_movment_velocity() -> Vector` : Get Movment Velocity
- `get_occupant(seat) -> VehicleOccupant` : Get Occupant
- `get_occupant_seat(occupant) -> int32` : Get Occupant Seat
- `get_occupants() -> Array[VehicleOccupant]` : Get Occupants
- `get_seat(seat) -> VehicleSeat` : Get Seat
- `get_seat_exit_location(right) -> Vector or None` : Get Seat Exit Location
- `get_team_id() -> int32` : Get Team Id
- `get_vehicle_audio_components() -> Array[AudioComponent]` : Get Vehicle Audio Components
- `get_vehicle_engine_audio_components() -> Array[AudioComponent]` : Get Vehicle Engine Audio Components
- `get_vehicle_interior(seat) -> type(Class)` : Get Vehicle Interior
- `has_driver() -> bool` : Has Driver
- `is_driver(occupant) -> bool` : Is Driver
- `is_local_player_in_seat(seat) -> bool` : Is Local Player in Seat
- `is_local_player_in_vehicle() -> bool` : Only meant to be run on the client, mainly meant to be used for playing sounds
- `is_seat_empty(seat) -> bool` : Is Seat Empty
- `is_vehicle_disabled() -> bool` : Is Vehicle Disabled
- `is_vehicle_empty() -> bool` : Checks if there are no occupants in the vehicle
- `repair_vehicle() -> bool` : Repair Vehicle
- `seat_vehicle_team_id(new_team_id=-1) -> None` : Sets the TeamId to determine who can enter the vehicle, -1 = any player can enter
- `try_flip_vehicle() -> None` : Try Flip Vehicle

## PavlovVehicleAnimInstance  (base VehicleAnimationInstance, /Script/Pavlov)
Properties (3):
- `kmph` (float) = 0.0 : KMPH
- `rpm` (float) = 0.0 : RPM

## PavlovVehicleMovementComponent  (base ChaosWheeledVehicleMovementComponent, /Script/Pavlov)
Properties (2):
- `max_mph` (float) = 0.0 : Max MPH

## PavlovVehicle_4w  (base PavlovVehicle, /Script/Pavlov)
Properties (3):
- `rpm_sound_accel_speed` (float) = 3.0 : RPMSound Accel Speed: Speed at which we interp the RPM values for the sound while accelerating
- `rpm_sound_decel_speed` (float) = 5.0 : RPMSound Decel Speed: Speed at which we interp the RPM values for the sound while decelerating

## PavlovVehicle_Simple  (base PavlovVehicle, /Script/Pavlov)
Properties (1):

## PavlovVehicle_Tank  (base PavlovVehicle, /Script/Pavlov)
Properties (39):
- `engine_rp_ms` (float) = 0.0 : Engine RPMs: bit of a workaround to get reverse rpms working, we scale the movement speed by this value
- `engine_sound_idle_rp_ms` (float) = 0.0 : Engine Sound Idle RPMs
- `engine_sound_max_rp_ms` (float) = 0.0 : Engine Sound Max RPMs: store max rpms on begin play so we dont have to retrieve them on tick
- `engine_sound_rpm_scale` (float) = 1.0 : Engine Sound RPMScale: Max value to use when scaling the RPMs for the sound default 1 ex. 0-1 scale 1 = max rpms
- `gunne_cooldown_handle` (TimerHandle) = {} : Gunne Cooldown Handle
- `gunner_fire2d_tail_sound` (SoundCue) = None : Gunner Fire 2DTail Sound
- `gunner_fire2d_tail_sound_lq` (SoundCue) = None : Gunner Fire 2DTail Sound LQ
- `gunner_fire_handle` (TimerHandle) = {} : Gunner Fire Handle
- `gunner_fire_sound` (SoundCue) = None : Gunner Fire Sound
- `gunner_fire_sound_lq` (SoundCue) = None : Gunner Fire Sound LQ
- `gunner_heat` (float) = 0.0 : Gunner Heat: Current heat amount on the barrel
- `gunner_overheat_sound` (SoundCue) = None : Gunner Overheat Sound
- `gunner_overheat_sound_lq` (SoundCue) = None : Gunner Overheat Sound LQ
- `gunner_overheating` (bool) = False : Gunner Overheating
- `gunner_shell_class` (type(Class) = None : Gunner Shell Class: Shell class to spawn on gunner fire
- `gunner_shell_socket` (Name) = Name("GunnerShellEjectionSocket") : Gunner Shell Socket: Name of the socket to spawn the turret shell at
- `last_turret_fire_time` (float) = 0.0 : Last Turret Fire Time
- `machine_gun_rotation` (Rotator) = {pitch: 0.000000, yaw: 0.000000, roll: 0.000000} : Machine Gun Rotation
- `min_max_turret_pitch` (Vector2D) = {x: -15.000000, y: 15.000000} : Min Max Turret Pitch: Minimum and maximum turret pitch values
- `on_gunner_fired` (OnGunnerFiredSignature) = <Multicast delegate 'OnGunnerFiredSignature' (0x00000B19F7AD2158) <Unbound>> : On Gunner Fired
- `on_gunner_overheat` (OnGunnerOverheatSignature) = <Multicast delegate 'OnGunnerOverheatSignature' (0x00000B19F7AD2138) <Unbound>> : On Gunner Overheat: Delegates
- `on_turret_fired` (OnTurretFiredSignature) = <Multicast delegate 'OnTurretFiredSignature' (0x00000B19F7AD2148) <Unbound>> : On Turret Fired
- `redraw_time` (float) = 5.0 : Redraw Time: Amount of time between seat widget updates
- `rpm_sound_accel_speed` (float) = 0.8999999761581421 : RPMSound Accel Speed: Speed at which we interp the RPM values for the sound while accelerating
- `rpm_sound_decel_speed` (float) = 5.0 : RPMSound Decel Speed: Speed at which we interp the RPM values for the sound while decelerating
- `track_instance` (MaterialInstanceDynamic) = None : Track Instance
- `turret_audio_turn_speed` (float) = 0.0 : Turret Audio Turn Speed: This is only replicated for the vehicle turning sounds since it cant be calculated without replicating some form of input
- `turret_fire2d_tail_sound` (SoundCue) = None : Turret Fire 2DTail Sound
- `turret_fire2d_tail_sound_lq` (SoundCue) = None : Turret Fire 2DTail Sound LQ
- `turret_fire_montage` (AnimMontage) = None : Turret Fire Montage
- `turret_fire_sound` (SoundCue) = None : Turret Fire Sound
- `turret_fire_sound_lq` (SoundCue) = None : Turret Fire Sound LQ
- `turret_pitch_speed` (float) = 2.5 : Turret Pitch Speed
- `turret_rotation` (Vector2D) = {x: 0.000000, y: 0.000000} : Turret Rotation: X = Yaw, Y = Pitch
- `turret_turn_end_sound` (SoundCue) = None : Turret Turn End Sound
- `turret_turn_loop_sound` (SoundCue) = None : Turret Turn Loop Sound
- `turret_turn_socket` (Name) = Name("Turret") : Turret Turn Socket: Socket to attach the turret turn sounds to
- `turret_yaw_speed` (float) = 5.0 : Turret Yaw Speed
Methods (12):
- `can_fire_turret() -> bool` : Tank Guns
- `fire_tank_turret() -> bool` : Fire Tank Turret
- `get_turret_rotation() -> Vector2D` : Get Turret Rotation
- `is_gunner_overheated() -> bool` : Is Gunner Overheated
- `is_turret_moving() -> bool` : Really only meant to be called server side as its based on server side inputs
- `is_turret_pitch_limit_reached(turret_pitch_input) -> bool` : If you pass in 0.0f it will return true, Can be used client side
- `set_machine_gun_rotation(mg_rot) -> None` : Set Machine Gun Rotation
- `set_turret_input(add_rotation) -> None` : Input
- `set_turret_turn_rate(fov_alpha) -> None` : Set Turret Turn Rate
- `start_gunner_fire() -> bool` : Start Gunner Fire
- `stop_gunner_fire() -> None` : Stop Gunner Fire
- `update_seat_widget() -> None` : Update Seat Widget

## Pavlov_AudioVolume  (base Volume, /Script/PavlovProxy)
Properties (1):

## Pavlov_BombSpot  (base Actor, /Script/PavlovProxy)
Properties (1):

## Pavlov_CustomItem  (base Actor, /Script/PavlovProxy)
Properties (13):
- `exclude_slots` (Array[uint8]) = <Array object at 0x000002364B3D5E70> : Exclude Slots: The inventory slots that this item should be excluded from, 0=left 1=right 2=back 3-16=Vest
- `flip_roll_pick` (bool) = False : Flip Roll Pick: If we should flip the roll offset based on which hand the items in
- `flip_y_axis_pick` (bool) = False : Flip YAxis Pick: Similar to pick roll but flips they Y to mirror the offset
- `flip_yaw_pick` (bool) = False : Flip Yaw Pick: If we should flip the yaw offset based on which hand the items in
- `holding_anim` (HoldingAnim) = <HoldingAnim.GENERIC_GRIP1: 0> : Holding Anim: Default hand pose when holding this item
- `inventory_disabled` (bool) = False : Inventory Disabled: Prevents the item from being put into the inventory if true (not replicated this is a default on the item)
- `inventory_offset` (Transform) = {rotation: {x: 0.000000, y: 0.000000, z: 0.000000 : Inventory} : Pick Offset: The vector offset (in hand)
- `pick_rotation_offset` (Rotator) = {pitch: -60.000000, yaw: 0.000000, roll: 0.000000} : Pick Rotation Offset: The rotation offset (in hand)
- `pick_sound` (SoundCue) = None : Pick Sound
- `self_destroy_delay` (float) = 0.0 : Self Destroy Delay: How long to wait to self-destroy after drop if nobody pickup, 0 means no self destroy
Methods (9):
- `can_pickup_item(pawn) -> bool` : Called by client prior to picking up the item to validate client side that they can pick it up IE. if player is on team 0 etc
- `drop(destroy) -> None` : Drops the item if held/in inventory optionally can destroy it.
- `get_item_state() -> ProxyItemState` : Checks if the item is dropped
- `get_owning_pawn() -> Pawn or None` : Gets the owning pawn if one is available
- `on_drop() -> None` : Called when the Client drops the item
- `on_pickup(pawn, dominant) -> None` : Gets called on the items owning client
- `on_use() -> None` : Called when the player presses Trigger down with item in hand
- `on_used(just_picked) -> None` : Called when the trigger is released
- `set_pick_disabled(disabled) -> None` : Set Properties

## Pavlov_CustomItem_OnDropItem  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_CustomItem_OnGetPawn  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_CustomItem_OnGetState  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_CustomItem_OnPickDisabled  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_GameLogic  (base Info, /Script/PavlovProxy)
Properties (11):
- `editor_post_process` (PostProcessComponent) = <Object '/Script/PavlovProxy.Default__Pavlov_GameLogic:EditorPostProcess' (0x00000B19F75FC : Editor Post Process
- `on_assign_team_delegate` (OnAssignTeam) = <Multicast delegate 'OnAssignTeam' (0x00000B19F7739548) <Unbound>> : On Assign Team Delegate
- `on_custom_rcon_command_delegate` (OnCustomRconCommand) = <Multicast delegate 'OnCustomRconCommand' (0x00000B19F7739528) <Unbound>> : On Custom Rcon Command Delegate: Delegate for Mods since they cant hook into these functions in the gamelogic
- `on_player_joined_server_delegate` (OnPlayerJoined) = <Multicast delegate 'OnPlayerJoined' (0x00000B19F7739578) <Unbound>> : On Player Joined Server Delegate
- `on_player_killed_delegate` (OnPlayerKilled) = <Multicast delegate 'OnPlayerKilled' (0x00000B19F7739558) <Unbound>> : On Player Killed Delegate
- `on_player_left_server_delegate` (OnPlayerLeft) = <Multicast delegate 'OnPlayerLeft' (0x00000B19F7739588) <Unbound>> : On Player Left Server Delegate
- `on_player_spawned_delegate` (OnPlayerSpawned) = <Multicast delegate 'OnPlayerSpawned' (0x00000B19F7739538) <Unbound>> : On Player Spawned Delegate
- `on_round_state_changed_delegate` (OnRoundStateChanged) = <Multicast delegate 'OnRoundStateChanged' (0x00000B19F7739568) <Unbound>> : On Round State Changed Delegate
- `on_ttt_kill_win_check_delegate` (OnTTTKillWinCheck) = <Multicast delegate 'OnTTTKillWinCheck' (0x00000B19F77395A8) <Unbound>> : On TTTKill Win Check Delegate: This delegate runs when a player is killed by another player. You can add special win conditions or events that happen when one role kills another.
- `on_zombie_killed_delegate` (OnZombieKilled) = <Multicast delegate 'OnZombieKilled' (0x00000B19F7739598) <Unbound>> : On Zombie Killed Delegate
Methods (59):
- `add_zombies_to_auto_spawn(amount) -> int32` : Adds zombies to auto spawn amount, will return the current amount set.
- `cleanup_zombie_bodies() -> None` : Clean up all dead zombies
- `end_ttt_round(winning_team=-1) -> None` : TTT deprecated: Replace EndTTTRound with EndTTTRoundByRole
- `end_ttt_round_by_role(winning_role) -> None` : End TTTRound by Role
- `get_game_mode_properties() -> PavlovGameModeProperties` : Server-Only, Returns the all the game mode properties, ONLY available in custom gamemode!
- `get_pavlov_game_mode_type(world_context_object) -> PavlovGameModeType` : Returns the current server game mode
- `get_player_hand(player_state, dominant) -> Actor` : Returns the dominant/nondominant hand
- `get_round_state() -> PavlovRoundState` : UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Pavlov API") void SetPlayerSkin(APlayerState* PlayerState, FName SkinName);// Round Utilities
- `get_spawn_transform(controller) -> Transform` : Server-Only, returns the standard pavlov spawn transform based on many variables and checks
- `get_z_alive_count() -> int32` : Gets the current number of zombies alive in the level
- `get_zs_to_auto_spawn() -> int32` : Gets the total number of zombies left to auto spawn
- `give_everyone_cash(cash_ammount) -> None` : Server-Only: Gives everyone cash, additive
- `give_player_cash(player_state, cash_ammount) -> None` : Server-Only: Gives player cash, additive
- `give_team_cash(team_id, cash_ammount) -> None` : Server-Only: Gives a team cash, additive
- `increment_player_score(player_state, score) -> None` : Server-Only: Increments player score ONLY available in custom gamemode!
- `increment_team_score(team_id, score) -> None` : Server-Only: Increments the team score (can be negative too) ONLY available in custom gamemode!
- `kick_player(player_state, reason, ban) -> None` : Server-Only, kicks a player from the server or/and lobby if any, ban is only valid for the session, match end or map rotation resets it, ONLY available in custom gamemode!
- `kill_all_zombies() -> None` : Kill all alive zombies in the level
- `manually_spawn_zombies(random_locations, amount) -> (successful=bool, zombies=Array[Character])` : Manually spawns the amount of zombies at the locations provided, Amount must be > 0 and transforms provided must not be blocked If returns successful it will provide the Zombies spawned in the array, note zombies spawned may be less than re
- `on_assign_team(status) -> int32` : Assigns the team id. Set teamid other than -1 to override otherwise it's unchanged
- `on_custom_game_mode_init() -> None` : Server-Only, called if the map is set to have a custom gamemode, let's you customize some of the properties at boot time before anyone joins.
- `on_custom_rcon_command(rcon_command) -> None` : On Custom Rcon Command
- `on_player_joined_server(player_status) -> None` : Server-Only, called when a new player joins the server. No-Bots
- `on_player_killed(player_status, killer, headshot, killed_by_item) -> None` : Server-only, called when a player is killed, if killer is equal to PlayerStatus.PlayerState then it's a suicide DON'T SPAWN CALL HERE
- `on_player_left_server(player_status) -> None` : Server-Only, called when a player leaves the server. No-Bots
- `on_player_spawned(player_status) -> None` : Server-only, called when a player spawns
- `on_round_begin() -> None` : Server/Client, Includes standby/prep duration if any
- `on_round_end() -> None` : Server/Client, Called imediatly, does not include round end time
- `on_round_state_changed(old_state, new_state) -> None` : On Round State Changed
- `on_zombie_killed(killer, zombie, auto_spawned) -> None` : Called whenever a zombie is killed, the PlayerState for the killer could be invalid
- `post_round_clean_up() -> None` : Server-Only: it's a force cleanup of items/weapons and bodies, usually called before SpawnAndPossessPawns with a delay, ONLY available in custom gamemode!
- `set_cash_per_zombie_kill(cash) -> None` : Set the amount of damage zombies should deal per hit
- `set_everyone_cash(cash_ammount) -> None` : Server-Only: Set everyone cash, overrides what ever value is set
- `set_fall_damage(enabled) -> None` : Server-Only, global fall damage flag, can be used for maps where jumping from tall structures shouldn't be lethal
- `set_game_mode_properties(properties) -> None` : Server-Only, ONLY available in custom gamemode!
- `set_movement_disabled(disabled) -> None` : Server-Only, global movement disable flag used in Search & Destroy as freeze time, ONLY available in custom gamemode!
- `set_player_buying_enabled(player_state, duration, buy_zone_max_distance) -> None` : Server-Only, sets the player buying enabled by duration and BuyZone Distance, it can't be always enabled
- `set_player_cash(player_state, cash_ammount) -> None` : Server-Only: Set player cash, overrides what ever value is set
- `set_player_gag(player_state, enabled) -> None` : Server-Only, Mutes the player for any voice communication
- `set_player_team(player_state, team_id) -> None` : Server-Only, Set the player team id, killing the pawn if necessary
- `set_player_vitality(player_state, health=-1, armour=-1, helmet=-1) -> None` : Server-Only: Sets the player pawn vitality if -1 then ignore and leave it as it is
- `set_round_state(state) -> None` : ONLY available in custom gamemode!
- `set_team_cash(team_id, cash_ammount) -> None` : Server-Only: Set team cash, overrides what ever value is set
- `set_z_body_count(body_count=5) -> None` : Sets the Max zombie body count (default 5)
- `set_zombie_auto_spawn_properties(batch_time_min=2.500000, batch_time_max=4.000000, z_batch_size=5, max_z_count=25) -> None` : Set the auto spawn properties for zombie batches
- `set_zombies_to_auto_spawn(total_zombies) -> None` : Sets the amount of zombies to auto spawn in total, it will keep auto batching zombies based on your Auto Spawn Properties
- `spawn(controller, transform, as_ghost) -> Pawn` : Spawn a bot or player into a defult pawn or a ghost if bAsGhost is true. The transform can be gather with a GetSpawnTransform function or decided by you completly ONLY available in custom gamemode!
- `spawn_and_posess_pawns() -> None` : Server-Only: Default logic to spawn pawns at round starting, you can use your own regardless, ONLY available in custom gamemode!
- `spawn_attachments(params) -> bool` : Gives the player/gun the attachment specified, can pass the gun actor reference or can use the guns ItemId + Player reference to find the weapon
- `spawn_chicken(spawn_transform) -> Character` : Spawn Chicken
- `spawn_item(params) -> None` : Server-Only: Spawn an item in a player's hand, inventory or world
- `spawn_item_w_ref(params) -> (successful=bool, item=Actor)` : Server-Only: Spawn an item in a player's hand, inventory or world. Returns a generic actor ref of the item spawned (check if its valid before using it)
- `spawn_loot_crate(loot_crate_id) -> None` : Spawn a loot crate at a random location in the world thats navigable
- `spawn_loot_crate_at_transform(loot_crate_id, spawn_transform) -> Actor or None` : Spawns a loot crate at the transform specified (note: scale is ignored)
- `spawn_vehicle(vehicle_id, spawn_transform, team_id=-1) -> Actor` : Vehicles deprecated: Replace SpawnVehicle with SpawnVehicleAsync
- `spawn_vehicle_async(on_spawn_complete, vehicle_id, spawn_transform, team_id=-1, despawn_time=300.000000) -> bool` : Spawns the VehicleID at the transform specified, can return invalid if the VehicleID was incorrect or the spawn was blocked
- `ttt_prevent_normal_round_ending(prevent_round_end) -> None` : TTTPrevent Normal Round Ending
- `ttt_round_end_sound_enabled(enabled) -> None` : TTTRound End Sound Enabled
- `use_legacy_spawn_logic(legacy) -> None` : Use Legacy Spawn Logic

## Pavlov_GameMode  (base DataAsset, /Script/PavlovProxy)
Properties (5):
- `game_logic_class` (Class) = None : Game Logic Class: Game logic to spawn for this gamemode, this class is required!
- `label` (Text) = Text("My GameMode") : Label
- `unique_id` (str) = '' : Unique Id: UGC id for the mod
- `version` (int32) = 1 : Version

## Pavlov_GlobalInfo  (base ActorComponent, /Script/PavlovProxy)
Properties (8):
- `can_revive_enemies` (bool) = True : Can Revive Enemies
- `custom_item_table` (DataTable) = None : Custom Item Table: Data Table containg CustomItems for runtime lookup
- `disable_attachment_mode` (bool) = False : Disable Attachment Mode
- `disable_killfeed_beep` (bool) = False : Disable Killfeed Beep
- `disable_voting` (bool) = False : Disable Voting: If voting is disabled, SERVER ONLY!
- `limited_ammo_type` (LimitedAmmoType) = <LimitedAmmoType.UNLIMITED: 0> : Limited Ammo Type
- `player_skin_table` (DataTable) = None : Player Skin Table: Data Table containg PlayerSkins for runtime lookup
Methods (26):
- `add_gun_to_list(gun) -> bool` : Add Gun to List
- `add_item_to_list(item) -> bool` : TODO: make this client + server sided for lookup purposes
- `add_loot_mesh_to_list(loot_mesh) -> bool` : Should call on client/dedi on begin play
- `add_skin_to_list(avatar_id, player_skin) -> None` : Add Skin to List
- `add_ttt_buy_item(item) -> None` : Add TTTBuy Item
- `add_ttt_feed_alert(player_state, new_feed) -> bool` : Add TTTFeed Alert
- `add_ttt_role(ttt_role) -> None` : Add TTTRole
- `add_vehicle_to_list(vehicle) -> bool` : Add Vehicle to List
- `enable_prone(enabled) -> None` : Enable Prone
- `enable_vehicle_eject(enabled) -> None` : When a 4 wheeled vehicle is flipped it will kick everyone out of the vehicle
- `get_all_ttt_players_info() -> Array[TTTPlayerInfo]` : This function only works in TTT, bSuccessful in the struct will be true if we were able to find the players info
- `get_loot_mesh(loot_id, on_loot_mesh_loaded) -> bool` : Get Loot Mesh
- `get_name_from_item_class(class_) -> Name` : Get Name from Item Class
- `get_ph_auto_taunt_time() -> int32` : Returns -1 by default, amount of time for PH autotaunt
- `get_ph_taunt_attenuation() -> SoundAttenuation` : Get PHTaunt Attenuation
- `get_ph_taunts() -> Pavlov_PHTaunts` : Get PHTaunts
- `get_ttt_player_info(player_state) -> (TTTPlayerInfo, successful=bool)` : This function only works in TTT, bSuccessful in the struct will be true if we were able to find the players info
- `give_ttt_credits(player_state, num_of_credits) -> bool` : Give TTTCredits
- `on_global_info_initialized() -> None` : On Global Info Initialized
- `set_buy_item_enabled(item_name, enabled=True) -> None` : Enabled/Disables purchasing of a specific item, The item/gun must have been added to the list first in order to show up in the buy menu (see AddItemToList/AddGunToList). This can be used to enable/disable vanilla items from the buy menu. Ru
- `set_grav(gravity) -> None` : = -981.0f
- `set_limited_ammo_type(ammo_type) -> None` : Sets the limited ammo type, can be changed during runtime
- `set_ph_taunt(taunt) -> None` : Set PHTaunt
- `set_ph_taunt_attenuation(attenuation) -> None` : Set PHTaunt Attenuation
- `set_ttt_end_screen_sub_text(sub_text) -> None` : Set TTTEnd Screen Sub Text
- `set_ttt_player_role(player_state, role) -> bool` : Set TTTPlayer Role

## Pavlov_GlobalInfo_OnAddGun  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_GlobalInfo_OnAddItem  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_GlobalInfo_OnAddLootMesh  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_GlobalInfo_OnAddSkin  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_GlobalInfo_OnAddTTTFeedAlert  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_GlobalInfo_OnAddTTTItem  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_GlobalInfo_OnAddTTTRole  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_GlobalInfo_OnAddVehicle  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_GlobalInfo_OnGetAllTTTPlayersInfo  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_GlobalInfo_OnGetItemName  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_GlobalInfo_OnGetLootMesh  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_GlobalInfo_OnGetTTTPlayerInfo  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_GlobalInfo_OnLimitedAmmoModeChanged  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_GlobalInfo_OnProneEnabled  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_GlobalInfo_OnSetBuyItemEnabled  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_GlobalInfo_OnSetTTTEndScreenSubText  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_GlobalInfo_OnSetTTTPlayerRole  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_GlobalInfo_OnTTTGiveCredits  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_GlobalInfo_OnVehicleEjectEnable  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_HandProxy  (base SphereComponent, /Script/PavlovProxy)
Properties (2):
- `dominant_hand` (bool) = False : Dominant Hand
Methods (3):
- `get_overlapping_interact_interface() -> Object` : Returns the current object were overlapping with the interact interface (may be invalid if there isnt one)
- `get_player_proxy() -> Pavlov_PlayerProxy` : * Gets the player proxy that owns this hand
- `replicate_interact_server(interact_type, interact_obj) -> None` : Replicates the interaction to the server (From Client->Server) Will call the server interact function on the interact box specified

## Pavlov_InteractBox  (base BoxComponent, /Script/PavlovProxy)
Properties (3):
- `on_interact_box_client` (OnInteractBoxSignature) = <Multicast delegate 'OnInteractBoxSignature' (0x00000B19F76BC328) <Unbound>> : On Interact Box Client: Automagically calls this for the player, makes it very easy to setup blueprints and add the event for this component
- `on_interact_box_server` (OnInteractBoxServerSignature) = <Multicast delegate 'OnInteractBoxServerSignature' (0x00000B19F76BC338) <Unbound>> : On Interact Box Server: Automagically calls this for the player, makes it very easy to setup blueprints and add the event for this component
Methods (2):
- `interact_client(interact_type, hand_proxy, interact_obj) -> None` : Setup to automagically call binds
- `interact_server(interact_type, hand_proxy, interact_obj) -> None` : Interact Server

## Pavlov_InteractInterface  (base Interface, /Script/PavlovProxy)
Properties (1):
Methods (2):
- `interact_client(interact_type, hand_proxy, interact_obj) -> None` : add UObject* to this InteractedWith var
- `interact_server(interact_type, hand_proxy, interact_obj) -> None` : Interact Server

## Pavlov_InteractSkeletalMesh  (base SkeletalMeshComponent, /Script/PavlovProxy)
Properties (3):
- `on_interact_sk_client` (OnInteractSKSignature) = <Multicast delegate 'OnInteractSKSignature' (0x00000B19F766D978) <Unbound>> : On Interact SKClient: Automagically calls this for the player, makes it very easy to setup blueprints and add the event for this component
- `on_interact_sk_server` (OnInteractSKServerSignature) = <Multicast delegate 'OnInteractSKServerSignature' (0x00000B19F766D988) <Unbound>> : On Interact SKServer: Automagically calls this for the player, makes it very easy to setup blueprints and add the event for this component
Methods (2):
- `interact_client(interact_type, hand_proxy, interact_obj) -> None` : Setup to automagically call binds
- `interact_server(interact_type, hand_proxy, interact_obj) -> None` : Interact Server

## Pavlov_InteractStaticMesh  (base StaticMeshComponent, /Script/PavlovProxy)
Properties (3):
- `on_interact_sm_client` (OnInteractSMSignature) = <Multicast delegate 'OnInteractSMSignature' (0x00000B19F7955F00) <Unbound>> : On Interact SMClient: Automagically calls this for the player, makes it very easy to setup blueprints and add the event for this component
- `on_interact_sm_server` (OnInteractSMServerSignature) = <Multicast delegate 'OnInteractSMServerSignature' (0x00000B19F7955F10) <Unbound>> : On Interact SMServer: Automagically calls this for the player, makes it very easy to setup blueprints and add the event for this component
Methods (2):
- `interact_client(interact_type, hand_proxy, interact_obj) -> None` : Setup to automagically call binds
- `interact_server(interact_type, hand_proxy, interact_obj) -> None` : Interact Server

## Pavlov_KillVolume  (base TriggerVolume, /Script/PavlovProxy)
Properties (2):
- `death_sound` (SoundCue) = None : Death Sound

## Pavlov_Ladder  (base Actor, /Script/PavlovProxy)
Properties (2):
- `volume` (BoxComponent) = <Default__Pavlov_Ladder:Volume>: Volume

## Pavlov_Library  (base BlueprintFunctionLibrary, /Script/PavlovProxy)
Properties (1):
Methods (24):
- `add_msg_handler(player_state) -> Pavlov_MsgHandler or None` : Adds a Message handler to the supplied playerstate, will return the current message handler if it has one already
- `add_player_info(player_info_class, player_state) -> Pavlov_PlayerInfo or None` : Manually add PlayerInfo to player If the player already one it will just return it (only needs to be done once when the player first spawns, it gets added to the playerstate)
- `add_player_proxy(player_proxy_class, pawn) -> Pavlov_PlayerProxy or None` : Adds the player proxy to the player pawn, will check if they have one first and return it prior to adding
- `fix_texture_guid() -> None` : Fixes an engine bug when upgrading projects to ue5
- `get_custom_item_by_class(item, custom_item_class) -> (Pavlov_CustomItem, successful=bool)` : Returns the custom item if it matches the class specified, if no class is provided it will return the custom item if one is available
- `get_day_of_week(date_time) -> Day` : Returns the Day of the week from the DateTime provided, to get the same day of week for everyone use UTC time
- `get_game_logic(world_context_object) -> Pavlov_GameLogic` : Gets the game logic can return invalid in rare cases
- `get_global_info(world_context_object) -> Pavlov_GlobalInfo` : Gets a ref to the GlobalInfo, Will only be valid if a GlobalInfoClass is specified in the GameLogic. By default it will have one unless you set it to none
- `get_moderators(world_context_object) -> (successful=bool, mods=Array[str])` : Loads mods steam IDs from mods.txt (Used on custom servers only)
- `get_msg_handler(player_state) -> Pavlov_MsgHandler` : Gets the message handler from the playerstate, it could return an invalid ref if not found
- `get_player_info(player_state) -> Pavlov_PlayerInfo` : Gets the playerinfo from the playerstate, will return invalid if its not added
- `get_player_proxy(pawn) -> Pavlov_PlayerProxy` : Gets the player proxy for this pawn, can return invalid if the player doesnt have one or if you pass an invalid ref to character
- `get_whitelist(world_context_object) -> (successful=bool, whitelist=Array[str])` : Loads the whitelist.txt file from the server (Used on custom servers only) Use format when saving list (steamID #Comment), everything after the # will not be included ex. 76561197971330188 #MarkDey
- `has_msg_handler(player_state) -> bool` : Checks if the playerstate has a message handler
- `has_player_info(player_state) -> bool` : Checks if the player has a valid playerinfo cmp
- `has_player_proxy(pawn) -> bool` : Checks if the pawn has a player proxy
- `is_community_server(world_context_object) -> bool` : Determines if the map is running on a player run dedi server or a pavlov server, Will always return true in the editor
- `load_string_array(world_context_object, file_name="Default") -> Array[str] or None` : ONLY WORKS ON CUSTOM DEDI SERVERS!!! Loads array of strings from file, each line will be an array element Loads from \Saved\Config\ModSave\* location
- `load_string_from_file(world_context_object, file_name="Default") -> str or None` : ONLY WORKS ON CUSTOM DEDI SERVERS!!! Loads string from file Loads from \Saved\Config\ModSave\* location
- `log_to_console(log_msg, error) -> None` : * Will log to the console as a warning or error (Mainly meant for Custom Servers where its called on the server only)
- `save_string_array(world_context_object, save_array, file_name="Default", allow_overwrite=False) -> Array[str] or None` : ONLY WORKS ON CUSTOM DEDI SERVERS!!! Saves an array of text to a file separating each array element onto separate lines, Dont use Enter to space out string elements as they will create new elements on import Saves to \Saved\Config\ModSave\*
- `save_string_to_file(world_context_object, string, file_name="Default", allow_overwrite=False) -> str or None` : ONLY WORKS ON CUSTOM DEDI SERVERS!!! Saves a string to a file Saves to \Saved\Config\ModSave\* location
- `send_all_msg(msg, world_context_object) -> Message` : Sends the msg to every playerstate
- `send_msg(msg, player_state) -> Message` : Sends a message to the player state specified

## Pavlov_Map  (base DataAsset, /Script/PavlovProxy)
Properties (13):
- `compatibility` (int32) = 7 : Compatibility: This is a filter for the map browser by game mode
- `custom` (bool) = False : Custom
- `custom_game_mode` (bool) = False : Custom Game Mode: Forces the server to load a bare bone game mode, everything else should be implemented by the GameLogic * Should be used with "Custom" filter ticked in for filtering purposes
- `custom_game_mode_label` (str) = '' : Custom Game Mode Label: For display purposes only in the server browser
- `hidden` (bool) = False : Hidden: Should this map shown in the map combo boxes?
- `label` (Text) = Text("My Map") : Label: User friendly label, ie "My Map"
- `map` (World) = None : Map: The actual umap (level) to load
- `map_url` (str) = '' : Map URL
- `quest_map` (World) = None : Quest Map
- `thumbnail` (Texture2D) = None : Thumbnail: Thumbnail 512x512
- `unique_id` (str) = '' : Unique Id: Published id if this is a workshop map, otherwise user-generated
- `version` (int32) = 1 : Version: Version # for this mod/map

## Pavlov_Mod  (base DataAsset, /Script/PavlovProxy)
Properties (4):
- `mod_initializer` (Class) = None : Mod Initializer: actor on the server when the mod is initialized (override OnModInitialized function in mod initializer), can be left empty if it is content only
- `unique_id` (str) = '' : Unique Id: UGC id for the mod
- `version` (int32) = 1 : Version

## Pavlov_ModInitializer  (base Info, /Script/PavlovProxy)
Properties (1):
Methods (1):
- `on_mod_initialized(global_info) -> None` : On Mod Initialized

## Pavlov_MsgHandler  (base ActorComponent, /Script/PavlovProxy)
Properties (2):
- `on_message_received` (OnMessageReceived) = <Multicast delegate 'OnMessageReceived' (0x00000B19F76EC5E0) <Unbound>> : On Message Received
Methods (6):
- `get_max_messages() -> int32` : * Gets the number of max messages Client side only!
- `get_messages() -> Array[Message]` : * Returns all messages Client side only!
- `get_player_state() -> PlayerState` : Gets the Msg handlers playerstate
- `local_send_message(msg) -> Message` : * Will send a message to the owning player can be called server or client side
- `send_message_to_team(msg, team_id) -> Message` : * Not currently implemented!
- `set_max_messages(max) -> None` : * Sets the max messages + removes old messages at index > max ONLY call this on the client! (wont do anything if you call it on the server)

## Pavlov_OutOfBoundsVolume  (base Volume, /Script/PavlovProxy)
Properties (5):
- `allowed_team_id` (int32) = -1 : Allowed Team Id: Only players with this TeamID will be allowed to enter the area, if this is set to -1 it will damage all players
- `damage_multiplier` (float) = 1.0 : Damage Multiplier: multiplies the base damage amount by this value, Base damage = 15
- `objective_id` (int32) = -1 : Objective Id: If > -1 this out of bounds volume will only become active once the objectives w/ the same Id are active
- `out_of_bounds_billboard` (BillboardComponent) = <Object '/Script/PavlovProxy.Default__Pavlov_OutOfBoundsVolume:OutOfBoundsMarker' (0x00000 : Out Of Bounds Billboard

## Pavlov_PHTaunts  (base DataAsset, /Script/PavlovProxy)
Properties (2):
- `taunts` (Array[SoundCue]) = <Array object at 0x000002364B3D5E70> : Taunts: Taunts will be played in random order, this is a list of all the taunts that a player will be assigned
Methods (1):
- `get_random_taunt() -> SoundCue` : Get Random Taunt

## Pavlov_PlayerInfo  (base ActorComponent, /Script/PavlovProxy)
Properties (2):
- `radio_channel` (int32) = -1 : Radio Channel
Methods (5):
- `disable_fall_sound() -> None` : * Disables the fall sound for the duration of the players session on the server
- `get_player_state() -> PlayerState` : Get Player State
- `get_team() -> int32` : * Gets the current TeamId for this player/playerstate
- `get_vr_device() -> VRDevice` : returns the vr device the client is currently using, do not run this on the server its only meant for client side
- `set_radio_channel(new_radio_channel) -> None` : If set to -1 it will use the teamId rather than the radio channel

## Pavlov_PlayerInfo_OnDisableFallSound  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerInfo_OnGetTeamId  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerInfo_OnGetVRDevice  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerProxy  (base Actor, /Script/PavlovProxy)
Properties (2):
- `hands_proxy` (HandsProxy) = {non_dominant_hand: None, dominant_hand: None} : Hands Proxy
Methods (40):
- `add_ammo(ammo_id, amount_to_add) -> None` : Adds ammo to the pawns inventory, will stack ammo first if possible. If set to unlimited this will do nothing If set to LimitedGeneric this will add to the first box found or will give the player the ammo amount if they have no ammo If set 
- `can_revive() -> bool` : Checks if we can revive this player
- `custom_add_ammo(ammo_id, amount) -> int32` : For Custom Limited Ammo mode, allows the modder to specify all of the ammo values/implementations (RUNS ON THE SERVER)
- `custom_get_ammo_amount(ammo_id) -> int32` : For Custom Limited Ammo mode, allows the modder to specify all of the ammo values/implementations (RUNS ON THE OWNING CLIENT + SERVER)
- `custom_give_ammo_for_buy(ammo_id, gun_id, mag_max_ammo) -> bool` : For Custom Limited Ammo mode, allows the modder to specify all of the ammo values/implementations (RUNS ON THE SERVER)
- `custom_remove_ammo(ammo_id, remove_amount) -> int32` : For Custom Limited Ammo mode, allows the modder to specify all of the ammo values/implementations (RUNS ON THE SERVER)
- `disable_pickup(disable_pickup) -> None` : * Prevents the player from picking up items while this is true *
- `drop_all(destroy_items=False, inventory_only=False) -> None` : Drops all the items/weapons the player has on them including ones in their hand
- `drop_held(hand=Hands.DOMINANT, destroy_items=False) -> None` : Drops the held item(s) from both hands
- `drop_item(item, destroy, from_hands_only) -> bool` : Drops the item if one is found, can remove it from hands only (if the item is held) or from any slot
- `get_all_inventory_items() -> Array[InventoryItem]` : Gets all the items in the players inventory
- `get_all_items() -> Array[PlayerItem]` : Gets all items the player currently has in inventory + in hand
- `get_compatible_slot(item_id) -> uint8 or None` : Gets the first slot available that is compatible with the specified item
- `get_custom_hand(skin_name) -> SkeletalMesh` : Get Custom Hand
- `get_held_item(dominant_hand) -> (has_item=bool, item=PlayerItem)` : Gets the item in the dominant/nondominant hand
- `get_num_of_painkiller_pills(painkillers) -> int32 or None` : Gets the amount of painkillers in the bottle NumOfPainkillers: The amount of painkillers in the bottle, Max 25 pills
- `get_num_of_syringe_revives(syringe) -> int32 or None` : Gets the num of revives for the syringe specified NumOfRevives: Amount of revives the syringe has left
- `get_pawn() -> Pawn` : Gets the player associated with this player proxy, can call this on client or server. Make sure to check if return is valid
- `get_player_skeleton() -> SkeletalMeshComponent` : Gets the players skeletal mesh component
- `get_player_skin() -> Name` : Gets the current skin ("None" is default)
- `get_player_vitality() -> PlayerVitality` : Gets the current vitality of the owning player
- `get_skin_skeleton() -> SkeletalMeshComponent` : ONLY returns the custom skeletons specified in the global info if the player is currently using one
- `get_voice_attenuation() -> SoundAttenuation` : Clients run this to determine what the players voice attenuation should be, if its not set it will just use the default attenuation
- `get_weapon_ammo_id(weapon) -> Name or None` : Get the ammoId for the weapon, if its not a weapon it will return false
- `get_weapon_attachments(weapon) -> Array[Name] or None` : Get the itemIds for current attachments on the weapon, if its not a weapon it will return false
- `has_ammo(ammo_id) -> int32 or None` : Checks if we have the amount of ammo specified If set to Unlimited/LimitedGeneric this will search for any ammo type and total their amounts If set to LimitedSpecifiec this will search for the total amount of the specified ammo type
- `has_item(item_id) -> (has_item=bool, item=Actor)` : Checks if the player has the item name specified
- `is_in_vehicle() -> bool` : Checks if the player is currently in a vehicle, can be called on any client + server return - If the player is in a vehicle
- `is_lobby_leader() -> bool` : Checks if the local player is the lobby leader will return false on custom servers, can only be run on the owning client
- `is_pickup_disabled() -> bool` : * Checks if the player has pickup disabled (Can ONLY check this on the owning client or the server, does not replicate to other players) *
- `leave_vehicle() -> None` : Forces the player to leave the vehicle if theyre in one, must be called from the server
- `on_player_death(killed_actor) -> None` : Called off multicast when the player dies
- `on_skin_changed(skin) -> None` : Called when the skin is changed
- `remove_ammo(ammo_id, amount) -> int32` : Remove the specified amount of ammo from the players inventory, will always remove ammo found of the type and return the amount removed If set to unlimited this will return false If set to LimitedGeneric this will remove from all ammo types
- `revive_player() -> bool` : Revives this player if possible, will call CanRevive automatically so no need to call it prior (its mainly for client side validation) If the player is revived their playerstate will have tag "Revived" when OnSpawned is called, make sure to
- `set_num_of_syringe_revives(syringe, num_of_revives=2) -> bool` : Sets the num of revives for the syringe specified NumOfRevives: Amount of revives the syringe has left
- `set_painkiller_details(painkillers, num_of_painkillers=25, heal_per_painkiller=2.000000) -> bool` : Sets the amount of painkillers in the bottle + the heal amount per painkiller (over 3 heal ticks) NumOfPainkillers: The amount of painkillers in the bottle, Max 25 pills HealPerPainkiller: The amount of health to gain per painkiller (this g
- `set_player_cull_distance(cull_distance=15000.000000) -> None` : Sets the players Cull Distance (This value gets squared for you, the distance you input is the # of cm a char should replicate) Note raising this can cause performance issues as there will be more overhead, raise with caution)
- `set_player_skin(skin) -> None` : Sets the skin for the player, will load it from the table you specified in the Pavlov_GlobalInfo or will use a pavlov skin if one is specified (ie. russian, nato, clown, prisoner, farmer, naked)
- `set_voice_attenuation(attenuation) -> None` : Set Voice Attenuation

## Pavlov_PlayerProxy_OnAddAmmo  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerProxy_OnCanRevive  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerProxy_OnDisablePickup  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerProxy_OnDropHeldItems  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerProxy_OnDropItem  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerProxy_OnDropItems  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerProxy_OnGetAmmoId  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerProxy_OnGetAttachments  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerProxy_OnGetCompatibleSlot  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerProxy_OnGetInventorySlotVis  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerProxy_OnGetNumOfSyringeRevives  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerProxy_OnGetNumPainkillerPills  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerProxy_OnGetSkinSkeleton  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerProxy_OnHasAmmo  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerProxy_OnHasItem  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerProxy_OnIsInVehicle  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerProxy_OnIsLobbyLeader  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerProxy_OnIsPickupDisabled  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerProxy_OnLeaveVehicle  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerProxy_OnRemoveAmmo  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerProxy_OnRevivePlayer  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerProxy_OnSetAttenuation  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerProxy_OnSetPainkillerDetails  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerProxy_OnSetPlayerSkin  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PlayerProxy_OnSetSyringeRevives  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PushBombObjective  (base Actor, /Script/PavlovProxy)
Properties (10):
- `bomb_explosion_outter_radius` (float) = 3000.0 : Bomb Explosion Outter Radius: Max distance to apply falloff bomb damage, must be > BombExplosionRadius
- `bomb_explosion_radius` (float) = 750.0 : Bomb Explosion Radius: Bomb kill radius, anyone inside this distance will be killed regardless of if theyre behind a wall
- `bomb_explosion_time` (float) = 60.0 : Bomb Explosion Time: The amount of time it takes for the bomb to blow up
- `mesh_component` (StaticMeshComponent) = <Default__Pavlov_PushBombObjective:Mesh>: Mesh Component
- `objective_id` (int32) = -1 : Objective Id: All Objectives w/ this ID become active at the same time, Match starts at 0 and counts upward. Any value below 0 will be ignored
- `objective_marker` (ObjectiveMarker) = <ObjectiveMarker.A: 0> : Objective Marker: The letter that will show up above this objective, it is recommended to use a unique one per each objective w/ the same ObjectiveId
- `on_push_objective_state_changed` (OnPushObjectiveStateChanged) = <Multicast delegate 'Pavlov_PushBombObjective_OnPushObjectiveStateChanged' (0x00000B19F773 : On Push Objective State Changed
- `on_switched_teams_server` (OnSwitchedTeams_Server) = <Multicast delegate 'Pavlov_PushBombObjective_OnSwitchedTeams_Server' (0x00000B19F773AE38) : On Switched Teams Server
- `root_comp` (SceneComponent) = <Default__Pavlov_PushBombObjective:Root>: Root Comp
Methods (2):
- `get_active_objective_id() -> int32` : Get Active Objective ID
- `get_objective_state() -> PushObjectiveState` : Get Objective State

## Pavlov_PushBombObjective_OnGetActiveObjectiveID  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PushBombObjective_OnGetObjectiveState  (base DelegateBase, (name-matched))
Properties (1):

## Pavlov_PushBombObjective_OnPushObjectiveStateChanged  (base MulticastDelegateBase, (name-matched))
Properties (1):

## Pavlov_PushBombObjective_OnSwitchedTeams_Server  (base MulticastDelegateBase, (name-matched))
Properties (1):

## Pavlov_PushLoadoutProxy  (base Info, /Script/PavlovProxy)
Properties (3):
- `push_loadout` (Array[LoadoutProxy]) = <Array object at 0x000002364B3D5E70> : Push Loadout: The loadouts that the player can choose from, Limited to 6 total
- `team_id` (int32) = -1 : Team Id: The team Id for this loadout room, if set to -1 both teams will use the PushLoadout specified
Methods (1):
- `on_loadout_taken(loadout_slot, pawn) -> Transform or None` : Allows additional items to be spawned when a loadout is selected etc, to manually choose the spawn location return true and set the SpawnTransform for the player otherwise it will be selected automatically if false

## Pavlov_PushSettings  (base Info, /Script/PavlovProxy)
Properties (14):
- `attacker_loadout_location` (PushLoadoutLocation) = {override_loadout_location: False, load : Attacker Loadout Lo} : Loadout Spawn Location
- `override_loadout_location` (bool) = False : Override Loadout Location

## PushLootLocker  (base Actor, /Script/Pavlov)
Properties (12):
- `bomb_mesh` (SkeletalMeshComponent) = <Default__PushLootLocker:BombMesh>: Bomb Mesh
- `knife_mesh` (SkeletalMeshComponent) = <Default__PushLootLocker:KnifeMesh>: Knife Mesh
- `loadout_count` (PushLoadoutCount) = {num_of_loadouts: 0, max_loadouts: 0} : Loadout Count
- `loadout_id` (Name) = Name("None") : Loadout Id
- `locker_mesh` (SkeletalMeshComponent) = <Default__PushLootLocker:LockerMesh>: Locker Mesh
- `meds_mesh` (SkeletalMeshComponent) = <Default__PushLootLocker:MedsMesh>: Meds Mesh
- `mine_mesh` (SkeletalMeshComponent) = <Default__PushLootLocker:MineMesh>: Mine Mesh
- `primary_back_mesh` (SkeletalMeshComponent) = <Default__PushLootLocker:PrimaryBackMesh>: Primary Back Mesh
- `primary_hand_mesh` (SkeletalMeshComponent) = <Object '/Script/Pavlov.Default__PushLootLocker:PrimaryHandWeaponMesh' (0x00000B19F7AC7800 : Primary Hand Mesh
- `secondary_mesh` (SkeletalMeshComponent) = <Default__PushLootLocker:SecondaryMesh>: Secondary Mesh
- `syringe_mesh` (SkeletalMeshComponent) = <Default__PushLootLocker:SyringeMesh>: Syringe Mesh
Methods (5):
- `can_grab_locker() -> bool` : Can Grab Locker
- `get_loadout_room() -> PushLoadout` : Get Loadout Room
- `grab_locker(pav_pawn) -> bool` : Grab Locker
- `on_locker_state_changed(open) -> None` : On Locker State Changed
- `setup_mesh(item_name, sk_comp) -> bool` : Setup Mesh

## PushManagerComponent  (base ActorComponent, /Script/Pavlov)
Properties (15):
- `active_objective_id` (int32) = -1 : Active Objective Id
- `attacker_tickets` (int32) = -1 : Attacker Tickets
- `bomb_objectives` (Array[PushBombObjective]) = <Array object at 0x000002364B3D5E70> : Bomb Objectives
- `defender_tickets` (int32) = -1 : Defender Tickets
- `grace_period` (int32) = 20 : Grace Period: Amount of time between spawn points changing for attackers + defenders out of bounds volumes becoming active
- `last_objective_id` (int32) = -1 : Last Objective Id
- `loadout_refresh_time` (float) = 45.0 : Loadout Refresh Time: Amount of time til we check if the lockers can be opened again, runs on timer continuously
- `max_attacker_tickets` (int32) = -1 : Max Attacker Tickets
- `move_spawn_time` (DateTime) = {} : Move Spawn Time
- `on_grace_period_ended` (OnGracePeriodEnded) = <Multicast delegate 'OnGracePeriodEnded' (0x00000B19F7A79588) <Unbound>> : On Grace Period Ended
- `team0_loadout` (PushLoadout) = None : Team 0Loadout
- `team1_loadout` (PushLoadout) = None : Team 1Loadout
- `tickets_per_wave` (int32) = 100 : Tickets Per Wave
- `win_condition` (PushWinCondition) = <PushWinCondition.OUT_OF_TIME: 0> : Win Condition
Methods (8):
- `award_attackers_tickets_per_wave() -> int32` : Award Attackers Tickets Per Wave
- `check_loadout_availability() -> None` : Check Loadout Availability
- `initialize_push(objective_id, attack_tickets, defend_tickets, max_attack_tickets, wave_tickets, locker_refresh_time, team0_loadout_room, team1_loadout_room) -> None` : Initialize Push
- `is_spawn_grace_period() -> bool` : Server only
- `remove_ticket(attackers) -> int32` : removes one from the specified teams tickets, will return how many tickets they have left
- `set_active_objective_id(objective_id) -> None` : Set Active Objective Id
- `set_grace_period(grace_time) -> None` : Set Grace Period
- `set_tickets(attackers, tickets) -> bool` : Set Tickets

## PushPlayerDataComponent  (base ActorComponent, /Script/Pavlov)
Properties (7):
- `allowed_mine` (MineType) = <MineType.NONE: 0> : Allowed Mine
- `dialog_queue` (PushDialog) = <PushDialog.NONE: 0> : Dialog Queue
- `hip_slot_item_class` (type(Class) = None : Hip Slot Item Class
- `hip_slot_type` (PushHipSlot) = <PushHipSlot.NONE: 0> : Hip Slot Type
- `loadout_id` (Name) = Name("None") : Loadout Id
- `player_dialog` (PushPlayerDialog) = None : Player Dialog
Methods (9):
- `clear_queue(fade_current=False, chant_in_queue=False) -> None` : Clear Queue
- `get_push_player_data(pawn) -> PushPlayerDataComponent` : Get Push Player Data
- `hip_slot_used() -> None` : Hip Slot Used
- `load_dialog_asset(player_skin) -> None` : Load Dialog Asset
- `play_chant(chant_index) -> None` : Play Chant
- `play_dialog(push_dialog) -> None` : Play Dialog
- `play_dialog_from_head(dialog_cue) -> AudioComponent` : Play Dialog from Head
- `play_dialog_replicated(push_dialog) -> None` : Play Dialog Replicated
- `set_dialog_asset(dialog) -> None` : Set Dialog Asset

## PushPlayerDialog  (base DataAsset, /Script/Pavlov)
Properties (17):
- `ammo_deployed` (SoundCue) = None : Ammo Deployed
- `chants` (Array[PushChant]) = <Array object at 0x000002364B3D5EB0> : Chants
- `death_sound` (SoundCue) = None : Death Sound
- `dialog_buffers` (Map[PushDialog, float]) = <Map object at 0x000002364B3D5E70> : Dialog Buffers: Once the sound of this type has been played, it will wait X seconds to play the next sound in the queue
- `dialog_priority` (Map[PushDialog, int32]) = <Map object at 0x000002364B3D5E70> : Dialog Priority: Lower # = higher priority, default if not inside this map is 999 priority
- `grenade_out` (SoundCue) = None : Grenade Out
- `low_ammo` (SoundCue) = None : Low Ammo
- `low_health` (SoundCue) = None : Low Health
- `medkit_deployed` (SoundCue) = None : Medkit Deployed
- `mine_deployed` (SoundCue) = None : Mine Deployed
- `objective_complete` (SoundCue) = None : Objective Complete
- `objective_lost` (SoundCue) = None : Objective Lost
- `oof_sound` (SoundCue) = None : Oof Sound
- `out_of_bounds` (SoundCue) = None : Out Of Bounds
- `revived` (SoundCue) = None : Revived
- `smoke_out` (SoundCue) = None : Smoke Out
Methods (5):
- `get_chant_by_index(chant_index) -> PushChant` : Get Chant by Index
- `get_dialog_buffer(dialog_type) -> float` : Get Dialog Buffer
- `get_dialog_by_type(dialog_type) -> SoundCue` : Get Dialog by Type
- `get_dialog_priority(dialog_type) -> int32` : Get Dialog Priority
- `get_random_chant_index() -> int32` : Get Random Chant Index

## RecoilSimulator  (base Info, /Script/Pavlov)
Properties (8):
- `enable_simulation` (bool) = False : Enable Simulation
- `full_auto` (bool) = False : Full Auto
- `gun_class` (type(Class) = None : Gun Class
- `gun_comp` (SceneComponent) = <Default__RecoilSimulator:GunComp>: Gun Comp
- `rounds_to_fire` (int32) = 3 : Rounds to Fire
- `scene_comp` (SceneComponent) = <Default__RecoilSimulator:SceneComp>: Scene Comp
- `two_hand_gripped` (bool) = False : Two Hand Gripped: simulate gripping the gun with one or two hands
Methods (1):
- `fire_weapon() -> None` : Fire Weapon

## ReplicatedWheelState  (base StructBase, /Script/Pavlov)
Properties (3):
- `brake_torque` (float) = -1.0 : Brake Torque: Wheel Brake Torque
- `drive_torque` (float) = -1.0 : Drive Torque: Wheel Drive Torque

## ReviveTool  (base VRItem, /Script/Pavlov)
Properties (1):
Methods (2):
- `get_num_of_revives() -> int32` : Get Num Of Revives
- `set_num_of_revives(amount_of_revives) -> bool` : Set Num Of Revives

## RevolverGunState  (base VRGunState, /Script/Pavlov)
Properties (3):
- `cylinder_open` (bool) = False : Cylinder Open
- `on_revolver_cylinder_changed` (OnRevolverCylinderChangedSignature) = <Multicast delegate 'OnRevolverCylinderChangedSignature' (0x00000B19F7969748) <Unbound>> : On Revolver Cylinder Changed
Methods (1):
- `set_cylinder(open) -> None` : Set Cylinder

## RifleGunState  (base ActionGunState, /Script/Pavlov)
Properties (1):

## RockerLauncherGunState  (base VRGunState, /Script/Pavlov)
Properties (3):
- `launcher_state` (LauncherState) = <LauncherState.UNLOADED: 0> : Launcher State
- `on_launcher_state_changed` (OnLauncherStateChanged) = <Multicast delegate 'OnLauncherStateChanged' (0x00000B19F796BE48) <Unbound>> : On Launcher State Changed
Methods (1):
- `set_launcher_state(state) -> None` : Set Launcher State

## Rocket  (base Bullet, /Script/Pavlov)
Properties (4):
- `smoke_trail` (ParticleSystemComponent) = None : Smoke Trail
- `smoke_trail_fx` (ParticleSystem) = None : Smoke Trail FX
- `smoke_trail_fxlq` (ParticleSystem) = None : Smoke Trail FXLQ
Methods (1):
- `on_detonation(decal_transform) -> None` : On Detonation

## RotationHandle  (base VRHandleComponent, /Script/Pavlov)
Properties (6):
- `center_socket` (Name) = Name("None") : Center Socket
- `handle_offset_type` (RotationHandleOffset) = <RotationHandleOffset.NONE: 0> : Handle Offset Type: Where we would like to calculate the rotation offset for the hand from, * None = its not taken into account (always showing delta of last movement) * GrabLocation = Alpha from init
- `on_handle_rotation` (VRHandleOnRotationSignature) = <Multicast delegate 'VRHandleOnRotationSignature' (0x00000B19F795B780) <Unbound>> : On Handle Rotation
- `starting_angle` (float) = 0.0 : Starting Angle: If using SpecifiedStartingAngle this will be the starting angle used for the rotation calculation
- `top_down_rotation` (bool) = True : Top Down Rotation

## Shell  (base Actor, /Script/Pavlov)
Properties (1):
Methods (3):
- `activate_shell(copy_shell_class) -> None` : Activate Shell
- `on_return_to_pool() -> None` : On Return to Pool
- `spawn_hit_effect(hit_result) -> None` : Spawn Hit Effect

## ShotConcurrencyQuality  (base StructBase, /Script/Pavlov)
Properties (1):

## SightZeroing  (base TableRowBase, /Script/Pavlov)
Properties (1):

## SoldierSkin  (base AvatarSkin, /Script/Pavlov)
Properties (2):
- `combined_player_meshes` (bool) = False : Combined Player Meshes

## StripperClipCosmetic  (base VRStripperClipCosmetic, /Script/Pavlov)
Properties (1):

## SurfaceFXAsset  (base DataAsset, /Script/Pavlov)
Properties (41):
- `carpet_particle` (ParticleSystem) = None : Carpet Particle
- `carpet_particle_low_quality` (ParticleSystem) = None : Carpet Particle Low Quality
- `carpet_sound` (SoundCue) = None : Carpet Sound
- `concrete_particle` (ParticleSystem) = None : Concrete Particle
- `concrete_particle_low_quality` (ParticleSystem) = None : Concrete Particle Low Quality
- `concrete_sound` (SoundCue) = None : Concrete Sound
- `default_particle` (ParticleSystem) = None : Default Particle
- `default_particle_low_quality` (ParticleSystem) = None : Default Particle Low Quality
- `default_sound` (SoundCue) = None : Default Sound
- `dirt_particle` (ParticleSystem) = None : Dirt Particle
- `dirt_particle_low_quality` (ParticleSystem) = None : Dirt Particle Low Quality
- `dirt_sound` (SoundCue) = None : Dirt Sound
- `fabric_particle` (ParticleSystem) = None : Fabric Particle
- `fabric_particle_low_quality` (ParticleSystem) = None : Fabric Particle Low Quality
- `fabric_sound` (SoundCue) = None : Fabric Sound
- `glass_particle` (ParticleSystem) = None : Glass Particle
- `glass_particle_low_quality` (ParticleSystem) = None : Glass Particle Low Quality
- `glass_sound` (SoundCue) = None : Glass Sound
- `metal_particle` (ParticleSystem) = None : Metal Particle
- `metal_particle_low_quality` (ParticleSystem) = None : Metal Particle Low Quality
- `metal_sound` (SoundCue) = None : Metal Sound
- `mud_particle` (ParticleSystem) = None : Mud Particle
- `mud_particle_low_quality` (ParticleSystem) = None : Mud Particle Low Quality
- `mud_sound` (SoundCue) = None : Mud Sound
- `snow_particle` (ParticleSystem) = None : Snow Particle
- `snow_particle_low_quality` (ParticleSystem) = None : Snow Particle Low Quality
- `snow_sound` (SoundCue) = None : Snow Sound
- `vehicle_particle` (ParticleSystem) = None : Vehicle Particle
- `vehicle_particle_low_quality` (ParticleSystem) = None : Vehicle Particle Low Quality
- `vehicle_sound` (SoundCue) = None : Vehicle Sound
- `water_particle` (ParticleSystem) = None : Water Particle
- `water_particle_low_quality` (ParticleSystem) = None : Water Particle Low Quality
- `water_sound` (SoundCue) = None : Water Sound
- `window_sound` (SoundCue) = None : Window Sound
- `wood_particle` (ParticleSystem) = None : Wood Particle
- `wood_particle_low_quality` (ParticleSystem) = None : Wood Particle Low Quality
- `wood_sound` (SoundCue) = None : Wood Sound
- `world_flesh_particle` (ParticleSystem) = None : World Flesh Particle
- `world_flesh_particle_low_quality` (ParticleSystem) = None : World Flesh Particle Low Quality
- `world_flesh_sound` (SoundCue) = None : World Flesh Sound
Methods (4):
- `get_particle_by_surface_type(surface_type) -> ParticleSystem` : Get Particle by Surface Type
- `get_sound_by_surface_type(surface_type) -> SoundCue` : Get Sound by Surface Type
- `get_vehicle_particle_system() -> ParticleSystem` : Get Vehicle Particle System
- `get_vehicle_sound() -> SoundCue` : Get Vehicle Sound

## TTTBuyMenuItem  (base StructBase, /Script/PavlovProxy)
Properties (6):
- `buy_menu_image` (Texture) = None : Buy Menu Image
- `cost` (int32) = 1 : Cost
- `description` (Text) = Text("") : Description
- `item_name` (Name) = Name("None") : Item Name
- `teams` (Array[int32]) = <Array object at 0x000002364B3D5E70> : Teams: -1 = all teams, 0 = innocents, 1 = traitors, 4 = lonewolfs, etc)

## TTTFeedData  (base StructBase, /Script/PavlovProxy)
Properties (3):
- `feed_message` (str) = '' : Feed Message
- `time` (float) = 10.0 : Time

## TTTPlayerInfo  (base StructBase, /Script/PavlovProxy)
Properties (12):
- `alive` (bool) = False : Alive
- `cause_of_death` (Name) = Name("None") : Cause Of Death
- `credits` (int32) = 0 : Credits
- `karma` (int32) = 1000 : Karma
- `karma_kicked` (bool) = False : Karma Kicked
- `missing` (bool) = False : Missing
- `player_state` (PlayerState) = None : Player State
- `role_name` (Name) = Name("None") : Role Name
- `team` (int32) = 0 : Team: 0 = Innocents, 1 = Traitors, 2 = Neutral (Can win with any team left alive), 3 = Jester, 4 = Lone Wolf
- `time_at_death` (DateTime) = {} : Time at Death
- `unique_id` (str) = 'None' : Unique ID

## TTTRoleDescriptor  (base StructBase, /Script/PavlovProxy)
Properties (28):
- `buy_menu` (bool) = False : Buy Menu
- `can_get_credit_rewards` (bool) = False : Can Get Credit Rewards: whether this role can get credit rewards when killing another team
- `can_loot_credits` (bool) = False : Can Loot Credits: This role can loot credits off dead bodies
- `can_see_missing_players` (bool) = False : Can See Missing Players: This role can see missing players in the scoreboard
- `can_see_real_time` (bool) = False : Can See Real Time: This role can see the real time left in the round
- `chance` (float) = 1.0 : Chance: The chance for the role to be selected. When the role is guaranteed, acts as the chance for the role to be in the round at all 0-1.0 (1.0 = 100%)
- `detective_role` (bool) = False : Detective Role: whether to select this role from the potential detectives pool, also affects karma loss for team killing
- `discover_text` (Text) = Text("") : Discover Text: used when a player IDs this role eg. "They were an Innocent."
- `gadget_restrictions` (Map[Name, bool]) = <Map object at 0x000002364B3D5F30> : Gadget Restrictions: sets restrictions for gadgets based on the role themself
- `head_role_visible_to_teams` (Array[int32]) = <Array object at 0x000002364B3D5F30> : Head Role Visible to Teams: -2 = show for everyone, -1 = show on death, The teams that can see the role above your head. Leave blank to never show
- `intro_text` (Text) = Text("") : Intro Text: Intro text that appears when assigned the role on round start
- `keep_kill_list` (bool) = False : Keep Kill List: On ID, also IDs everyone this role killed
- `limit` (int32) = -1 : Limit: Limits the role to this amount maximum. -1 = no limit
- `minimum_players` (int32) = 0 : Minimum Players: Minimum players required to have this role in the round
- `player_guaranteed_role` (float) = 0.0 : Player Guaranteed Role: Percentage of players that will be guaranteed to spawn as this role(eg. 0.13 == 13 % of players will spawn as this role).Set to 0.0 to not be a guaranteed role.
- `role` (Name) = Name("None") : Role
- `role_badge` (Texture) = None : Role Badge: The background behind the role image when IDing a corpse, can be left blank to use team colors
- `role_color` (LinearColor) = {r: 0.000000, g: 1.000000, b: 0.000000, a: 1.00 : Role Color } : Left Lever Rotation
- `right_lever_rotation` (Rotator) = {pitch: 0.000000, yaw: 0.000000, roll: 0.000000} : Right Lever Rotation
Methods (1):
- `get_mph() -> float` : Get MPH

## TankVehicleMovement  (base ChaosWheeledVehicleMovementComponent, /Script/Pavlov)
Properties (6):
- `max_mph` (float) = 0.0 : Max MPH
- `tank_left_trust_input` (float) = 0.0 : Tank Left Trust Input
- `tank_right_trust_input` (float) = 0.0 : Tank Right Trust Input
- `tank_throttle_input` (float) = 0.0 : Tank Throttle Input: Only used when bUseSteeringWheel == true
- `use_steering_wheel` (bool) = False : Use Steering Wheel

## TwoHandGripComponent  (base BoxComponent, /Script/Pavlov)
Properties (1):
Methods (3):
- `grabbed(controller) -> None` : Grabbed
- `un_grabbed(controller) -> None` : Un Grabbed
- `use_soft_grab_constraint() -> bool` : Use Soft Grab Constraint

## VRAsyncLoader  (base ActorComponent, /Script/VRFramework)
Properties (1):

## VRAvatarComponent  (base SkeletalMeshComponentBudgeted, /Script/VRFramework)
Properties (2):
- `velocity` (Vector) = {x: 0.000000, y: 0.000000, z: 0.000000} : Velocity

## VRBullet  (base Actor, /Script/VRFramework)
Properties (20):
- `block_damage_percentage` (float) = 0.0 : Block Damage Percentage: A percentage of health on
- `buzzing_penetration_sound` (SoundCue) = None : Buzzing Penetration Sound
- `buzzing_sound` (SoundCue) = None : Buzzing Sound
- `buzzing_volume` (SphereComponent) = <Default__VRBullet:BuzzingVolume>: Buzzing Volume
- `collision` (SphereComponent) = <Default__VRBullet:Collision>: Collision
- `damage` (float) = 100.0 : Damage
- `defer_impact_force` (bool) = False : Defer Impact Force: Whether defer the impact force to next tick
- `drag` (float) = 0.0 : Drag
- `effect_scale` (float) = 1.0 : Effect Scale
- `impact_force` (float) = 20.0 : Impact Force
- `max_life_span` (float) = 5.0 : Max Life Span
- `on_bullet_hit` (OnBulletHit) = <Multicast delegate 'OnBulletHit' (0x00000B19F790B818) <Unbound>> : On Bullet Hit
- `passive_damage` (bool) = False : Passive Damage: This could be used in conjuction with BlockDamage percentage
- `penetrates_thin_surfaces` (bool) = True : Penetrates Thin Surfaces
- `penetration` (float) = 50.0 : Penetration: Penetration in units, bellow this thickness will penetrate
- `penetration_sound` (SoundCue) = None : Penetration Sound
- `projectile_movement` (ProjectileMovementComponent) = <Default__VRBullet:ProjectileMovement>: Projectile Movement
- `should_slow` (bool) = False : Should Slow
- `vehicle_damage` (float) = 0.0 : Vehicle Damage
Methods (2):
- `on_impact(hit) -> None` : On Impact
- `use_custom_tracer() -> bool` : Use Custom Tracer

## VRBulletDamageEvent  (base PointDamageEvent, /Script/VRFramework)
Properties (1):

## VRBulletDamageType  (base DamageType, /Script/VRFramework)
Properties (1):

## VRBulletImpactEffect  (base StructBase, /Script/VRFramework)
Properties (1):

## VRBulletPenetrationInterface  (base Interface, /Script/VRFramework)
Properties (1):
Methods (1):
- `is_thin_surface(component) -> bool` : By default all bullets penetrate thin surfaces, passes the component hit by it

## VRCameraComponent  (base CameraComponent, /Script/VRFramework)
Properties (1):

## VRController  (base Actor, /Script/VRFramework)
Properties (22):
- `avatar_hand_offset` (Vector) = {x: 0.000000, y: 0.000000, z: 0.000000} : Avatar Hand Offset
- `avatar_hand_rotation_offset` (Rotator) = {pitch: 0.000000, yaw: 0.000000, roll: 0.000000} : Avatar Hand Rotation Offset
- `grab_constraint` (PhysicsConstraintComponent) = <Default__VRController:GrabConstraint>: Grab Constraint
- `grab_volume` (SphereComponent) = <Default__VRController:GrabVolume>: Grab Volume
- `grip_force_ratio` (float) = 0.0 : Grip Force Ratio
- `grip_hold_mode` (bool) = False : Grip Hold Mode: This is automatic switch based on input GripToggle vs GripHoldRelease/Pressed
- `grip_ratio` (float) = 0.0 : Grip Ratio
- `gripped` (bool) = False : Gripped
- `hand_type` (ControllerHand) = <ControllerHand.LEFT: 0> : Hand Type
- `handle` (VRHandleComponent) = None : Handle: Are we grabing a handle?
- `mesh` (SkeletalMeshComponent) = <Default__VRController:Mesh>: Mesh
- `mode` (VRControllerMode) = <VRControllerMode.NORMAL: 0> : Mode
- `motion_controller` (MotionControllerComponent) = <Default__VRController:MotionController>: Motion Controller
- `on_controller_mode_changed` (OnControllerModeChangedSignature) = <Multicast delegate 'OnControllerModeChangedSignature' (0x00000B19F7B35328) <Unbound>> : On Controller Mode Changed
- `on_grip_changed` (GripChangedSignature) = <Multicast delegate 'GripChangedSignature' (0x00000B19F7B352F8) <Unbound>> : On Grip Changed: Passes the new gripped value before changing it
- `on_quadrant_pressed` (OnQuadrantPressedSignature) = <Multicast delegate 'OnQuadrantPressedSignature' (0x00000B19F7B35318) <Unbound>> : On Quadrant Pressed
- `on_trigger_changed` (TriggerChangedSignature) = <Multicast delegate 'TriggerChangedSignature' (0x00000B19F7B35308) <Unbound>> : On Trigger Changed
- `stick` (WidgetInteractionComponent) = <Default__VRController:Stick>: Stick: UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true")) class UCustomMeshComponent* TeleportLineMesh;
- `teleport_mesh` (StaticMeshComponent) = <Default__VRController:TeleportMesh>: Teleport Mesh
- `trigger_ratio` (float) = 0.0 : Trigger Ratio
- `triggered` (bool) = False : Triggered
Methods (9):
- `generic_haptic() -> None` : Generic Haptic
- `get_hand_type() -> ControllerHand` : Returns if this is the right or left hand
- `get_pawn() -> VRPawn` : Get Pawn
- `get_pawn_controller() -> PlayerController` : Get Pawn Controller
- `play_haptic(type) -> None` : Play Haptic
- `play_haptic_effect(haptic_effect) -> None` : Play Haptic Effect
- `set_haptic_values(amplitude, frequency) -> None` : Set Haptic Values
- `stop_haptic_effect() -> None` : Stop Haptic Effect
- `un_grab() -> None` : used to ungrab vrhandles

## VRControllerAnimInstance  (base AnimInstance, /Script/VRFramework)
Properties (15):
- `default_sequence` (AnimSequence) = None : Default Sequence: Relative to the head
- `grip_ratio` (float) = 0.0 : Grip Ratio
- `gripped` (bool) = False : Gripped
- `has_pickup` (bool) = False : Has Pickup
- `head_location` (Vector) = {x: 0.000000, y: 0.000000, z: 0.000000} : Head Location
- `joint_location` (Vector) = {x: 0.000000, y: 0.000000, z: 0.000000} : Joint Location
- `right_hand` (bool) = False : Right Hand: False Means left hand
- `scale` (Vector) = {x: 1.000000, y: 1.000000, z: 1.000000} : Scale: Scale to flip X axis
- `sequence` (AnimSequence) = None : Sequence
- `sequence_override` (AnimSequence) = None : Sequence Override
- `sequence_ratio` (float) = 0.0 : Sequence Ratio: Unified grip and trigger ratios
- `should_point` (bool) = False : Should Point
- `shoulder_location` (Vector) = {x: 0.000000, y: 0.000000, z: 0.000000} : Shoulder Location
- `trigger_ratio` (float) = 0.0 : Trigger Ratio

## VRCustomInventoryOffset  (base StructBase, /Script/VRFramework)
Properties (1):

## VRGrabInterface  (base Interface, /Script/VRFramework)
Properties (1):
Methods (3):
- `grabbed(controller) -> None` : Grabbed
- `un_grabbed(controller) -> None` : Un Grabbed
- `use_soft_grab_constraint() -> bool` : Use Soft Grab Constraint

## VRGun  (base VRItem, /Script/VRFramework)
Properties (42):
- `additional_fire_modes` (Array[VRGunFireMode]) = <Array object at 0x000002364B3D5EF0> : Additional Fire Modes: Aditional fire modes, not including the default one
- `bolt_locked` (bool) = False : Bolt Locked
- `bullet_class` (type(Class) = None : Bullet Class
- `bullet_in_chamber` (bool) = False : Bullet in Chamber
- `bullet_spray` (int32) = 0 : Bullet Spray: 1 or lower means no spray, only a single bullet will be spawned
- `bullet_spray_recoil_curve` (CurveFloat) = None : Bullet Spray Recoil Curve: Input recoil factor, output BulletSpraySpread Multiplyer
- `bullet_spray_spread` (float) = 5.0 : Bullet Spray Spread: Bullet spread cone in degrees
- `burst_delay` (float) = 0.0 : Burst Delay: Delay between burts, to avoid spaming it
- `charging_handle` (VRHandleComponent) = None : Charging Handle
- `disable_cocking` (bool) = False : Disable Cocking: Disables cocking client-side
- `even_spread` (float) = 15.0 : Even Spread
- `fire_mode` (VRGunFireMode) = <VRGunFireMode.SEMI: 0> : Fire Mode: The fire mode, can be changed during runtime
- `fire_rate_timer` (float) = 0.0 : Fire Rate Timer
- `generic_flag1` (bool) = False : Generic Flag 1
- `generic_flag2` (bool) = False : Generic Flag 2
- `generic_flag3` (bool) = False : Generic Flag 3
- `generic_scalar1` (float) = 0.0 : Generic Scalar 1
- `generic_scalar2` (float) = 0.0 : Generic Scalar 2
- `generic_vector1` (Vector) = {x: 0.000000, y: 0.000000, z: 0.000000} : Generic Vector 1: Generics for animation purpuses
- `generic_vector2` (Vector) = {x: 0.000000, y: 0.000000, z: 0.000000} : Generic Vector 2
- `hammer_ratio` (float) = 0.0 : Hammer Ratio
- `hammer_ready` (bool) = True : Hammer Ready: Is the hammer ready? automatically if slide timer goes > 0.1f
- `handling3rdp_sound_class` (SoundClass) = None : Handling 3rdp Sound Class: Overrides sounds spawned in SpawnGunHandling function when in thirdperson
- `handling_sound` (SoundCue) = None : Handling Sound
- `limited_bullet_spray_spread_mul` (float) = 4.0 : Limited Bullet Spray Spread Mul: If the recoil pitch is close to the limit, multiply the spread by this
- `magazine` (VRMagazine) = None : Magazine
- `magazine_class` (type(Class) = None : Magazine Class: Only magazines of this tupe can be loaded into the gun
- `open_bolt` (bool) = False : Open Bolt
- `optimize_sk_tick_interval` (float) = 0.06599999964237213 : Optimize SKTick Interval: The tick interval of the SK animation when its not held in hand, this need to be decrease to 0.016f (60fps) if the animation needs to be visible to other players
- `previous_owner` (PlayerController) = None : Previous Owner: The last playercontroller to pick this gun, server only
- `recoil` (float) = 0.0 : Recoil
- `recoil_limit_threadshold` (float) = 1.0 : Recoil Limit Threadshold
- `slide_release_time` (float) = 0.17000000178813934 : Slide Release Time
- `slide_timer` (float) = 0.0 : Slide Timer
- `snap_trigger` (float) = 0.0 : Snap Trigger: Trigger ratio that resets to 0 when it reaches 1.0f
- `snap_trigger_smooth` (float) = 0.0 : Snap Trigger Smooth: Trigger ratio smooth, allows the smooth
- `state` (VRGunState) = None : State: The gun state, serializes from client to server if owning it, and vice versa otherwise
- `static_slider` (bool) = False : Static Slider
- `trigger_snapped` (bool) = False : Trigger Snapped
- `triggered` (bool) = False : Triggered
- `use_even_spread` (bool) = False : Use Even Spread
Methods (39):
- `attach_magazine(magazine_to_attach) -> None` : Attach Magazine
- `can_fire() -> bool` : Can Fire
- `can_load_chamber() -> bool` : Can Load Chamber
- `can_load_magazine(new_magazine) -> bool` : Can Load Magazine
- `can_release_bolt() -> bool` : Can Release Bolt
- `cock(ratio=1.000000) -> None` : Cock
- `cycle_fire_mode() -> None` : Cycle Fire Mode
- `fired() -> None` : Fired
- `force_gun_state_update() -> None` : Force Gun State Update
- `get_basis_transform() -> Transform` : Get Basis Transform
- `get_charging_handle() -> VRHandleComponent` : Get Charging Handle
- `get_local_magazine_offset() -> Vector` : Get Local Magazine Offset
- `get_muzzle_local_offset() -> Vector` : Get Muzzle Local Offset
- `get_recoil_time() -> float` : Pure/Constant
- `get_slide_time() -> float` : Get Slide Time
- `has_magazine() -> bool` : Has Magazine
- `is_indoor() -> bool` : Is Indoor
- `is_loaded() -> bool` : Is Loaded
- `is_owned_by_primary_player() -> bool` : Returns true if the current weapon is owned by the primary player in both client or server * VR framework doesn't support split screen so it's guaranteed that there's only one primary player
- `is_owned_locally() -> bool` : Is Owned Locally
- `is_suppressed() -> bool` : Is Suppressed
- `load_chamber() -> None` : Load Chamber
- `load_magazine(new_magazine, force=False) -> None` : Load Magazine
- `on_chamber_loaded() -> None` : On Chamber Loaded
- `on_fire_mode_changed() -> None` : On Fire Mode Changed
- `on_magazine_changed(has_magazine) -> None` : On Magazine Changed
- `on_magazine_merged() -> None` : On Magazine Merged
- `on_round_ejected(live) -> None` : On Round Ejected
- `on_snap_trigger_reset() -> None` : On Snap Trigger Reset
- `on_unload() -> None` : On Unload
- `pull_trigger() -> None` : Pull Trigger
- `quick_reload() -> None` : Quick Reload
- `quick_reload_impl() -> None` : Quick Reload Impl
- `release_bolt() -> None` : Release Bolt
- `release_magazine(mag=None) -> None` : Release Magazine
- `release_trigger() -> None` : Release Trigger
- `slap_bolt() -> None` : Slap Bolt
- `spawn_gun_handling_sound(sound_cue, local_offset, replicate=False) -> None` : Client to server - multicast replicated and other goodies
- `spawn_gun_handling_sound_at_component(sound_cue, component, replicate=False) -> None` : Spawn Gun Handling Sound at Component

## VRGunAnimInstance  (base VRControllerAnimInstance, /Script/VRFramework)
Properties (24):
- `active_chamber` (int32) = 0 : Active Chamber
- `bolt_locked` (bool) = False : Bolt Locked
- `chamber_state` (VRGunChamberState) = <VRGunChamberState.EMPTY: 0> : Chamber State
- `charging_handle_time` (float) = 0.0 : Charging Handle Time
- `fire_mode` (VRGunFireMode) = <VRGunFireMode.SEMI: 0> : Fire Mode
- `generic_flag1` (bool) = False : Generic Flag 1
- `generic_flag2` (bool) = False : Generic Flag 2
- `generic_flag3` (bool) = False : Generic Flag 3
- `generic_scalar1` (float) = 0.0 : Generic Scalar 1
- `generic_scalar2` (float) = 0.0 : Generic Scalar 2
- `generic_vector1` (Vector) = {x: 0.000000, y: 0.000000, z: 0.000000} : Generic Vector 1
- `generic_vector2` (Vector) = {x: 0.000000, y: 0.000000, z: 0.000000} : Generic Vector 2
- `hammer_time` (float) = 0.0 : Hammer Time
- `hide_compensator` (bool) = False : Hide Compensator
- `hide_iron_sight` (bool) = False : Hide Iron Sight
- `loaded` (bool) = False : Loaded
- `recoil_filter_curve` (CurveFloat) = None : Recoil Filter Curve
- `recoil_time` (float) = 0.0 : Recoil Time
- `slide_back_duration` (float) = 0.0 : Slide Back Duration
- `slide_filter_curve` (CurveFloat) = None : Slide Filter Curve
- `slide_time` (float) = 0.0 : Slide Time
- `snap_trigger` (float) = 0.0 : Snap Trigger
- `snap_trigger_smooth` (float) = 0.0 : Snap Trigger Smooth

## VRGunOnBulletPutSignature  (base MulticastDelegateBase, (name-matched))
Properties (1):

## VRGunOnBulletTakenSignature  (base MulticastDelegateBase, (name-matched))
Properties (1):

## VRGunOnChamberStateChangedSignature  (base MulticastDelegateBase, (name-matched))
Properties (1):

## VRGunOnClientUpdateSignature  (base MulticastDelegateBase, (name-matched))
Properties (1):

## VRGunOnDetonationSignature  (base MulticastDelegateBase, (name-matched))
Properties (1):

## VRGunState  (base ActorComponent, /Script/VRFramework)
Properties (7):
- `dirty` (bool) = False : Dirty: Marked as dirty, will be sent to server on the next tick
- `on_bullet_put` (VRGunOnBulletPutSignature) = <Multicast delegate 'VRGunOnBulletPutSignature' (0x00000B19F7A78E58) <Unbound>> : On Bullet Put
- `on_bullet_taken` (VRGunOnBulletTakenSignature) = <Multicast delegate 'VRGunOnBulletTakenSignature' (0x00000B19F7A78E48) <Unbound>> : On Bullet Taken
- `on_chamber_state_changed` (VRGunOnChamberStateChangedSignature) = <Multicast delegate 'VRGunOnChamberStateChangedSignature' (0x00000B19F7A78E28) <Unbound>> : On Chamber State Changed: Delegates
- `on_client_update` (VRGunOnClientUpdateSignature) = <Multicast delegate 'VRGunOnClientUpdateSignature' (0x00000B19F7A78E68) <Unbound>> : On Client Update
- `on_detonation` (VRGunOnDetonationSignature) = <Multicast delegate 'VRGunOnDetonationSignature' (0x00000B19F7A78E38) <Unbound>> : On Detonation
Methods (7):
- `get_bullet_count(empty_shells_too=False) -> uint8` : Returns how many bullets are loaded in all chambers
- `get_chamber_state(index=-1) -> VRGunChamberState` : Returns the chamber state
- `get_magazine_bullet_count() -> int32` : Return how many bullets are availble in the magazine if applicable
- `is_any_chamber_loaded() -> bool` : True if the ANY chamber has a live round
- `is_chamber_loaded(index=-1) -> bool` : True if the chamber has a live round
- `set_chamber_state(new_state, index=-1) -> None` : Sets the chamber state manually, usually the state changes this on it's own
- `set_random_chamber_state() -> uint8` : Set Random Chamber State

## VRHand  (base VRController, /Script/VRFramework)
Properties (1):

## VRHandAnimInstance  (base VRControllerAnimInstance, /Script/VRFramework)
Properties (1):

## VRHandleComponent  (base BoxComponent, /Script/VRFramework)
Properties (8):
- `grip_toggle` (bool) = False : Grip Toggle: ONLY USED ON Click Grip implementations (vive wands). Grab/Ungrab only happens when grip is pressed so vive users dont have to hold grip (currently only implemented when in a vehicle)
- `linear_range` (float) = 5.0 : Linear Range
- `on_handle_grab` (VRHandleOnGrabSignature) = <Multicast delegate 'VRHandleOnGrabSignature' (0x00000B19F7953748) <Unbound>> : On Handle Grab
- `on_handle_ungrab` (VRHandleOnUngrabSignature) = <Multicast delegate 'VRHandleOnUngrabSignature' (0x00000B19F7953758) <Unbound>> : On Handle Ungrab
- `on_input_received` (VRHandleOnInputReceivedSignature) = <Multicast delegate 'VRHandleOnInputReceivedSignature' (0x00000B19F7953718) <Unbound>> : On Input Received
- `on_rotation_input_received` (VRHandleOnRotationInputReceivedSignature) = <Multicast delegate 'VRHandleOnRotationInputReceivedSignature' (0x00000B19F7953738) <Unbou : On Rotation Input Received
- `on_vector_input_received` (VRHandleOnVectorInputReceivedSignature) = <Multicast delegate 'VRHandleOnVectorInputReceivedSignature' (0x00000B19F7953728) <Unbound : On Vector Input Received
Methods (5):
- `get_grabbed_by() -> VRController` : Get Grabbed By
- `grabbed(controller) -> None` : Grabbed
- `is_grabbed() -> bool` : Is Grabbed
- `un_grabbed(controller) -> None` : Un Grabbed
- `use_soft_grab_constraint() -> bool` : Use Soft Grab Constraint

## VRHandleOnGrabSignature  (base MulticastDelegateBase, (name-matched))
Properties (1):

## VRHandleOnInputReceivedSignature  (base MulticastDelegateBase, (name-matched))
Properties (1):

## VRHandleOnRotationInputReceivedSignature  (base MulticastDelegateBase, (name-matched))
Properties (1):

## VRHandleOnRotationSignature  (base MulticastDelegateBase, (name-matched))
Properties (1):

## VRHandleOnUngrabSignature  (base MulticastDelegateBase, (name-matched))
Properties (1):

## VRHandleOnVectorInputReceivedSignature  (base MulticastDelegateBase, (name-matched))
Properties (1):

## VRHandleSequenceSetup  (base StructBase, /Script/VRFramework)
Properties (1):

## VRInventory  (base Actor, /Script/VRFramework)
Properties (6):
- `head_pivot` (SceneComponent) = <Default__VRInventory:HeadPivot>: Head Pivot
- `left_ammo_pouch_highlight` (StaticMeshComponent) = <Object '/Script/VRFramework.Default__VRInventory:LeftAmmoPouchHighlight' (0x00000B19F7B3A : Left Ammo Pouch Highlight
- `mesh` (StaticMeshComponent) = <Default__VRInventory:Mesh>: Mesh: UVRInventoryPivot* Pivot; MODKITCHANGE
- `pivot` (SceneComponent) = <Default__VRInventory:Pivot>: Pivot
- `right_ammo_pouch_highlight` (StaticMeshComponent) = <Object '/Script/VRFramework.Default__VRInventory:RightAmmoPouchHighlight' (0x00000B19F7B3 : Right Ammo Pouch Highlight
Methods (4):
- `get_logic() -> VRInventoryLogic` : Get Logic
- `get_pawn() -> VRPawn` : Get Pawn
- `get_quick_slot_volume(type) -> PrimitiveComponent` : Get Quick Slot Volume
- `get_vest_volume() -> PrimitiveComponent` : Get Vest Volume

## VRInventoryLogic  (base VRItem, /Script/VRFramework)
Properties (2):
- `slots` (Array[VRInventorySlot]) = <Array object at 0x000002364B3D5EF0> : Slots: Only Exsist in the server
Methods (7):
- `drop_everything() -> None` : Drop Everything
- `get(slot, by_controller) -> bool` : Gets an item from the specific slot, setting it's parent or controller will remove it from the inventory
- `get_pawn() -> VRPawn` : Get Pawn
- `get_slot_name(slot) -> Name` : Get Slot Name
- `hide_inventory_slots(hide_inventory) -> None` : Hide Inventory Slots
- `put(slot, by_controller) -> bool` : Sets the parent to the inventory logic, thus clearing the controller
- `set(slot, item) -> None` : Set is a one way variation and can only be called in the server, always success replacing any existing pickup

## VRInventorySlot  (base StructBase, /Script/VRFramework)
Properties (3):
- `index` (uint8) = 0 : Index
- `pickup` (VRItem) = None : Pickup

## VRItem  (base Actor, /Script/VRFramework)
Properties (17):
- `avatar_sequence` (AnimSequence) = None : Avatar Sequence
- `controller` (VRItemController) = None : Controller
- `custom_trigger_thresholds` (Vector2D) = {x: -1.000000, y: -1.000000} : Custom Trigger Thresholds: Mainly used for PSVR, X = Trigger Press Threshold, Y = Trigger Release Threshold (note: all values should be >0 and <= 1, Y should always be less than X)
- `flip_roll_pick` (bool) = False : Flip Roll Pick: Wether or not flip the roll component based on handeness
- `flip_y_axis_pick` (bool) = False : Flip YAxis Pick: Same as flip roll but with the y component to mirror offsets
- `flip_yaw_pick` (bool) = False : Flip Yaw Pick: Wether or not flip the yaw component based on handeness
- `inventory_disabled` (bool) = False : Inventory Disabled
- `on_dropped` (VRItemOnDroppedSignature) = <Multicast delegate 'VRItemOnDroppedSignature' (0x00000B19F790CBC8) <Unbound>> : On Dropped
- `on_picked` (VRItemOnPickedSignature) = <Multicast delegate 'VRItemOnPickedSignature' (0x00000B19F790CBB8) <Unbound>> : On Picked
- `parent` (VRItem) = None : Parent: Parent in the attachment system
- `parent_slot` (uint8) = 0 : Parent Slot
- `pick_disabled` (bool) = False : Pick Disabled
- `pick_offset` (Vector) = {x: 0.000000, y: 0.000000, z: 0.000000} : Pick Offset
- `pick_rotation_offset` (Rotator) = {pitch: 0.000000, yaw: 0.000000, roll: 0.000000} : Pick Rotation Offset
- `selection_component` (VRSelectionComponent) = None : Selection Component
- `sequence` (AnimSequence) = None : Sequence
Methods (14):
- `can_get_picked_by(by_controller) -> bool` : Can Get Picked By
- `cycle() -> None` : This is called by taping the grip
- `get_avatar_sequence_animation() -> AnimSequence` : Get Avatar Sequence Animation
- `get_sequence_animation() -> AnimSequence` : Allows items to override the sequence animation if need be
- `on_drop() -> None` : On Drop
- `on_parent_changed(parent_item) -> None` : On Parent Changed
- `on_pick(by_controller) -> None` : On Pick
- `override_grip_sequence(grip_anim_sequence) -> None` : for seasonal item changes that require different poses, doesnt replicate, should be done when swapping the mesh
- `physicalize(enabled) -> None` : Physicalize
- `set_attach_parent(item, net_update=True, slot=0) -> None` : Only possible without a controller set, otherwise this is dettached
- `set_controller(new_controller, net_update=True) -> None` : Ihiretetly setting the picked/droped state
- `set_never_destroy_for_inactivity(never_destroy) -> None` : Set Never Destroy for Inactivity
- `use() -> None` : This is called by the trigger
- `used(just_picked) -> None` : This is called by the trigger release

## VRItemController  (base VRController, /Script/VRFramework)
Properties (2):
- `pickup` (VRItem) = None : Pickup
Methods (5):
- `drop() -> None` : Drops the pickup item
- `is_locally_owned() -> bool` : Is Locally Owned
- `is_two_hand_reload_enabled() -> bool` : Is Two Hand Reload Enabled
- `pick() -> None` : Picks the grabed or any overlaping VRItem
- `pick_manual(item) -> None` : Pick Manual

## VRItemControllerState  (base StructBase, /Script/VRFramework)
Properties (1):

## VRItemOnDroppedSignature  (base MulticastDelegateBase, (name-matched))
Properties (1):

## VRItemOnPickedSignature  (base MulticastDelegateBase, (name-matched))
Properties (1):

## VRLadder  (base Actor, /Script/VRFramework)
Properties (1):

## VRMagazine  (base VRItem, /Script/VRFramework)
Properties (25):
- `allow_mag_slap` (bool) = False : Allow Mag Slap
- `ammo_type` (AmmoType) = <AmmoType.AMMO_RIFLE: 0> : Ammo Type
- `bullets` (int32) = 17 : Bullets: Bullets currenttly in the magazine
- `easy_mag_slide` (bool) = False : Easy Mag Slide
- `easy_slide_curve` (CurveFloat) = None : Easy Slide Curve
- `flip_release_alpha` (bool) = False : Flip Release Alpha: Normally mags get extra release force if the guns upside down, if this mag ejects out the top we need to flip this calculation
- `gun` (VRGun) = None : Gun
- `initial_bullets` (int32) = 0 : Initial Bullets: If 0 or lower, MaxBullets will be used
- `mag_eject_multiplier` (float) = 1.0 : Mag Eject Multiplier: Adds extra mag eject force default 1
- `mag_half_slide_sound_threshold` (float) = 0.5 : Mag Half Slide Sound Threshold
- `mag_slide_half_sound` (SoundCue) = None : Mag Slide Half Sound
- `mag_slide_sequence` (AnimSequence) = None : Mag Slide Sequence
- `magazine_alpha` (float) = 0.0 : Magazine Alpha
- `max_bullets` (int32) = 17 : Max Bullets
- `merging` (bool) = False : Merging
- `obliterated` (bool) = False : Obliterated
- `recently_released` (bool) = False : Recently Released
- `slap_forward_threshold` (float) = 0.6800000071525574 : Slap Forward Threshold: the amount the mag has to be moving forward to slap the other mag out -1 = moving backwards 1= moving forward (.68 default)
- `slap_reinsert_time` (float) = 0.15000000596046448 : Slap Reinsert Time
- `slap_velocity_threshold` (float) = 90.0 : Slap Velocity Threshold: min velocity to mag slap default 90
- `slide_haptics` (HapticFeedbackEffect_Base) = None : Slide Haptics
- `start_mag_slide_sound` (SoundCue) = None : Start Mag Slide Sound
- `stripper_clip_class` (type(Class) = None : Stripper Clip Class: The stripper clip class to spawn (will use the mesh provided so you dont need to make a child, this is mainly here to allow us to have surfacefx hits)
- `stripper_clip_mesh` (StaticMesh) = None : Stripper Clip Mesh
Methods (9):
- `get_default_max_ammo() -> int32` : Get Default Max Ammo
- `is_full() -> bool` : Is Full
- `merge(magazine) -> None` : Merge
- `on_bullets_changed() -> None` : Called when the bullet variable changes
- `on_loaded_into_gun() -> None` : On Loaded Into Gun
- `on_released_from_gun() -> None` : On Released from Gun
- `on_slide_insert_finished(successful) -> None` : On Slide Insert Finished
- `on_slide_insert_start() -> None` : On Slide Insert Start
- `try_mag_slap(hit_mag) -> bool` : Try Mag Slap

## VRMagazineSlotComponent  (base BoxComponent, /Script/VRFramework)
Properties (13):
- `allow_refill` (bool) = False : Allow Refill: Usefull for shotgun style loading
- `cock_enabled` (bool) = False : Cock Enabled: If this true, the magazine slot will disable if the gun is not in open-cock position, * usefull for bolt action rifles or shotguns
- `gun` (VRGun) = None : Gun
- `mag_goal_rot_offset` (Rotator) = {pitch: 0.000000, yaw: 0.000000, roll: 0.000000} : Mag Goal Rot Offset: Goal rotation offset to lerp to (is a relative rotation offset from the goal socket!)
- `mag_slide_axis` (MagSlideAxis) = <MagSlideAxis.Z: 2> : Mag Slide Axis: Relative axis from the magazine socket that the mag will be moving, Z in most cases unless loaded from the side
- `mag_slide_bounds` (Vector) = {x: 10.000000, y: 10.000000, z: 10.000000} : Mag Slide Bounds: Relative amount were allowed to move in X,Y,Z prior to misaligning and bailing out of the reload. *Note: The MagSlideAxis used for the reload isnt taken into account since its auto c
- `mag_slide_insert` (bool) = True : Mag Slide Insert: Slides the mag into the gun, only compatible with guns that have the appropriate setup (mostly bottom loaded mags)
- `reload_speed_multiplier` (float) = 5.0 : Reload Speed Multiplier
- `slide_end_socket` (Name) = Name("Magazine") : Slide End Socket
- `slide_goal_threshold` (float) = 1.0 : Slide Goal Threshold: Amount of leniency we should allow from the mag goal location
- `slide_positive` (bool) = False : Slide Positive: Relative direction of goal from insert socket ie. is it above/below (will get stored during runtime dont need to set this)
- `slide_start_socket` (Name) = Name("MagInsert") : Slide Start Socket

## VRMenu  (base Actor, /Script/VRFramework)
Properties (5):
- `controller` (VRController) = None : Controller
- `damage` (float) = 0.0 : Damage
- `pivot` (SceneComponent) = <Default__VRMenu:Pivot>: Pivot
- `widget` (WidgetComponent) = <Default__VRMenu:Widget>: Widget
Methods (1):
- `close() -> None` : Closes the menu by changing the owner controller's mode to normal

## VRMotionControllerComponent  (base MotionControllerComponent, /Script/VRFramework)
Properties (1):

## VRMovementComponent  (base CharacterMovementComponent, /Script/VRFramework)
Properties (1):

## VRPawn  (base Character, /Script/VRFramework)
Properties (13):
- `head_camera` (CameraComponent) = <Default__VRPawn:HeadCamera>: Head Camera
- `inventory` (VRInventory) = None : Inventory: Only available client side, the logical state is handled by the authority pawn
- `inventory_logic` (VRInventoryLogic) = None : Inventory Logic: The inventory logical state
- `ladder` (Actor) = None : Ladder
- `left_controller` (VRController) = None : Left Controller
- `on_grip_pressed` (VRPawnOnGripPressedSignature) = <Multicast delegate 'VRPawnOnGripPressedSignature' (0x00000B19F724EE10) <Unbound>> : On Grip Pressed
- `on_menu_pressed` (VRPawnOnMenuPressedSignature) = <Multicast delegate 'VRPawnOnMenuPressedSignature' (0x00000B19F724EDF0) <Unbound>> : On Menu Pressed
- `on_trackpad_pressed` (VRPawnOnTrackpadPressedSignature) = <Multicast delegate 'VRPawnOnTrackpadPressedSignature' (0x00000B19F724EE20) <Unbound>> : On Trackpad Pressed
- `on_trigger_pressed` (VRPawnOnTriggerPressedSignature) = <Multicast delegate 'VRPawnOnTriggerPressedSignature' (0x00000B19F724EE00) <Unbound>> : On Trigger Pressed
- `pivot` (SceneComponent) = <Default__VRPawn:Pivot>: Pivot
- `right_controller` (VRController) = None : Right Controller
- `teleporting` (bool) = False : Teleporting
Methods (15):
- `drop_items() -> None` : Calls drop on both controllers if they're ItemControllers
- `get_avatar_component() -> VRAvatarComponent` : Get Avatar Component
- `get_avatar_scale() -> float` : Get Avatar Scale
- `get_crouch_ratio() -> float` : How much the pawn is crouching where 0.0 is not crouching at all
- `get_ground_location() -> Vector` : Returns the location on the ground in world space, usefull for NavMesh
- `get_head_camera() -> CameraComponent` : Get Head Camera
- `get_head_location() -> Vector` : Get Head Location
- `get_head_rotation() -> Rotator` : Get Head Rotation
- `get_moving_ratio() -> float` : Normalized and can be higher than 1.0 in the case of sprint functions
- `get_moving_speed() -> float` : Get Moving Speed
- `is_crouching() -> bool` : Is Crouching
- `is_in_vehicle() -> bool` : Is in Vehicle
- `is_moving() -> bool` : Is Moving
- `is_outdoors() -> bool` : Is Outdoors
- `is_prone() -> bool` : Is Prone

## VRSelectionComponent  (base ActorComponent, /Script/VRFramework)
Properties (6):
- `forced_master_pose_component` (Name) = Name("None") : Forced Master Pose Component
- `mesh_filter` (Array[Name]) = <Array object at 0x000002364B3D5F70> : Mesh Filter
- `mesh_filter_exclusive` (bool) = False : Mesh Filter Exclusive
- `proxy_mesh_material` (MaterialInterface) = None : Proxy Mesh Material
- `recursive` (bool) = False : Recursive

## VRStatics  (base BlueprintFunctionLibrary, /Script/VRFramework)
Properties (1):
Methods (6):
- `get_bone_transform(anim_sequence, track_index, time) -> Transform` : Get Bone Transform
- `get_bone_transform_relative_to_parent_bone(anim_sequence, child_bone_index, time) -> Transform` : Get Bone Transform Relative to Parent Bone
- `get_default_trigger_thresholds() -> Vector2D` : X= PressThreshold Y=ReleaseThreshold
- `get_vr_controller_type(hand_type) -> VRPlatform` : Get VRController Type
- `get_vr_platform() -> VRPlatform` : Get VRPlatform
- `is_oculus_touch() -> bool` : Is Oculus Touch

## VRStickComponent  (base WidgetInteractionComponent, /Script/VRFramework)
Properties (1):

## VRStripperClipCosmetic  (base Actor, /Script/VRFramework)
Properties (4):
- `eject_multiplier` (float) = 5.0 : Eject Multiplier
- `random_dir_multiplier` (float) = 2.5 : Random Dir Multiplier: Multiplier for random right to left values to make each reload a bit different
- `stripper_clip_mesh` (StaticMeshComponent) = <Object '/Script/VRFramework.Default__VRStripperClipCosmetic:StripperClip' (0x00000B19F7B3 : Stripper Clip Mesh

## VehicleBumper  (base BoxComponent, /Script/Pavlov)
Properties (10):
- `damage_velocity` (float) = 150.0 : Damage Velocity: Min velocity to apply damage to the pawn
- `front_bumper` (bool) = True : Front Bumper: Determines if which direction we should apply force
- `kill_velocity` (float) = 300.0 : Kill Velocity: Vehicle velocity required to kill a player on impact
- `launch_multiplier` (float) = 10.0 : Launch Multiplier: Amount to multiply the velocity by for the launch force, default = 10
- `max_launch_force` (float) = 1000.0 : Max Launch Force: Max amount of launch force to apply in any axis
- `max_z_launch` (float) = 20.0 : Max ZLaunch
- `minor_hit_damage_amount` (float) = 50.0 : Minor Hit Damage Amount: Amount of damage to apply on non killing hits
- `push_velocity` (float) = 50.0 : Push Velocity: Min velocity to push the pawn
- `truck_bed` (bool) = False : Truck Bed

## VehicleInfo  (base TableRowBase, /Script/Pavlov)
Properties (2):
- `vehicle_class` (Class) = None : Vehicle Class

## VehicleInterior  (base Actor, /Script/Pavlov)
Properties (7):
- `attach_socket` (Name) = Name("None") : Attach Socket
- `capture_scene` (bool) = False : Capture Scene: If true will spawn a scene capture on begin play
- `capture_socket` (Name) = Name("None") : Capture Socket: Socket to attach the capture to, will use the root component
- `capture_target` (TextureRenderTarget2D) = None : Capture Target: Render target for the capture
- `fov_min_max` (Vector2D) = {x: 30.000000, y: 120.000000} : FOVMin Max: Min/Max values for the capture FOV
- `fov_zoom_rate` (float) = 10.0 : FOVZoom Rate: Speed for zooming in/out
Methods (12):
- `get_scene_capture_parent() -> SceneComponent` : Scope
- `get_scope_fov() -> float` : Get Scope FOV
- `get_scope_fov_alpha() -> float` : 0-1 value 1 = MinMaxFOV.Y
- `get_scope_hidden_actors() -> Array[Actor]` : Pass in all the meshes that need to be hidden on this actor
- `gunner_socket_override() -> Name or None` : Gunner Socket Override
- `on_interior_intialized(vehicle, seat, vehicle_occupant) -> None` : On Interior Intialized
- `on_passenger_changed(entered_vehicle, seat, pav_pawn) -> None` : On Passenger Changed
- `on_scope_exploit(exploit) -> None` : On Scope Exploit
- `play_fire_haptics() -> None` : Play Fire Haptics
- `set_scope_active(active) -> None` : Set Scope Active
- `set_scope_fov(scope_fov) -> None` : Set Scope FOV
- `zoom_scope_fov(zoom_direction=0.000000) -> None` : Zoom Scope FOV

## VehicleList  (base StructBase, /Script/PavlovProxy)
Properties (3):
- `vehicle_id` (Name) = Name("None") : Vehicle ID
- `vehicle_soft_object_path` (str) = '' : Vehicle Soft Object Path

## VehicleOccupant  (base ActorComponent, /Script/Pavlov)
Properties (13):
- `can_be_damaged_in_seat` (bool) = True : Can be Damaged in Seat: If the pawn can be damaged by bullets while in this seat
- `can_pull_pin` (bool) = False : Can Pull Pin: If the pawn can pull grenade pins while in this seat
- `hide_inventory` (bool) = True : Hide Inventory: If we should hide the pawn when inside a vehicle
- `hide_pawn` (bool) = False : Hide Pawn: If we should hide the pawn when inside a vehicle
- `hide_vehicle` (bool) = False : Hide Vehicle: Used to hide the vehicle mesh upon entering if planning to spawn some other proxy for the vehicle (only works if spawning an interior)
- `ignore_seat_rot` (bool) = True : Ignore Seat Rot: Will allow the pawn to rotate around freely in the seat
- `seat_rotation_max` (float) = 90.0 : Seat Rotation Max: Maximum amount they can rotate before being snapped back to forward if bIgnoreSeatRot == false, default = 90 degrees (can rotate 90 left or right)
- `use_in_vehicle_sound_mix` (bool) = True : Use in Vehicle Sound Mix
- `use_movment_vignette` (bool) = True : Use Movment Vignette
- `use_seat_smooting` (bool) = True : Use Seat Smooting: Smooths rotations on bumpy surfaces
- `vehicle` (PavlovVehicle) = None : Vehicle
- `vehicle_interior` (VehicleInterior) = None : Vehicle Interior
Methods (8):
- `can_send_input() -> bool` : checks if the vehicle is valid and makes sure were not in the process of leaving the vehicle, wont check if were the driver
- `get_pawn() -> PavlovPawn` : Get Pawn
- `get_seat() -> int32` : If return == -1 the vehicle is invalid
- `get_seat_transform() -> Transform` : Used for 3rd person seat transform for the pelvis
- `get_vehicle() -> PavlovVehicle` : Get Vehicle
- `is_driver() -> bool` : Is Driver
- `on_entered_vehicle_client(entered_vehicle, seat) -> None` : On Entered Vehicle Client
- `on_leave_vehicle() -> bool` : ignore return bool just so this creates a function rather than an event, it gets destroyed after this is called

## VehicleOccupant_Prototyping  (base VehicleOccupant, /Script/Pavlov)
Properties (1):
Methods (5):
- `move_x(value) -> None` : Move X
- `steer_server(value) -> None` : Steer Server
- `throttle_server(value) -> None` : Throttle Server
- `trigger_axis_left(value) -> None` : Trigger Axis Left
- `trigger_axis_right(value) -> None` : Trigger Axis Right

## VehicleOccupant_Tank_Driver  (base VehicleOccupant, /Script/Pavlov)
Properties (5):
- `bind_trigger_input` (bool) = False : Bind Trigger Input
- `left_lever` (float) = 0.0 : Left Lever
- `right_lever` (float) = 0.0 : Right Lever
- `throttle_input` (float) = 0.0 : Throttle Input: 0-1 value, only used if the tanks movement cmp uses the steering wheel
Methods (4):
- `get_tank_movement_component() -> TankVehicleMovement` : Get Tank Movement Component
- `trigger_axis_left(value) -> None` : Trigger Axis Left
- `trigger_axis_right(value) -> None` : Trigger Axis Right
- `update_movement_input() -> None` : Update Movement Input

## VehicleOccupant_Tank_Gunner  (base VehicleOccupant, /Script/Pavlov)
Properties (1):
Methods (3):
- `left_trigger(pressed) -> None` : Left Trigger
- `right_trigger(pressed) -> None` : Right Trigger
- `set_machine_gun_rotation(mg_rot) -> None` : Set Machine Gun Rotation

## VehicleOccupant_Tank_Turret  (base VehicleOccupant, /Script/Pavlov)
Properties (3):
- `on_trigger_down` (OnTriggerDown) = <Multicast delegate 'OnTriggerDown' (0x00000B19F796C278) <Unbound>> : On Trigger Down
- `use_advanced_input` (bool) = True : Use Advanced Input
Methods (2):
- `add_turret_pitch(pitch) -> None` : Add Turret Pitch
- `add_turret_yaw(yaw) -> None` : Add Turret Yaw

## VehicleSeat  (base SceneComponent, /Script/Pavlov)
Properties (9):
- `camera_offset` (float) = 70.0 : Camera Offset: How high above the seat should the 1st person camera be
- `exit_right` (bool) = False : Exit Right: If false will exit from the left side if available
- `max_z_distance` (float) = 20.0 : Max ZDistance: Max distance we can move in Z before having the camera reset
- `pelvis_offset` (Rotator) = {pitch: 74.230659, yaw: -82.346558, roll: -83.62307 : Pelvis } : Seat Bounds: XY bounds of the seat
- `seat_index` (int32) = -1 : Seat Index: Index of this seat
- `third_person_seat_offset` (Vector) = {x: 10.000000, y: 0.000000, z: 30.000000} : Third Person Seat Offset

## VehicleSpawner  (base Actor, /Script/Pavlov)
Properties (10):
- `arrow_comp` (ArrowComponent) = <Default__VehicleSpawner:Arrow>: Arrow Comp
- `initial_respawn_time` (float) = 5.0 : Initial Respawn Time: Amount of time to wait to spawn the first vehicle, this will always be used when calling start vehicle spawner. This time will also be used if the vehicle fails to spawn
- `objective_id` (int32) = -1 : Objective Id: if > 0 spawns when the objective is active, -2 = spawns for every objective
- `only_spawn_in_push` (bool) = False : Only Spawn in Push
- `spawn_marker` (BillboardComponent) = <Default__VehicleSpawner:Billboard>: Spawn Marker
- `vehicle_despawn_time` (float) = 300.0 : Vehicle Despawn Time: amount of time till the vehicle despawns if no one is in it, once a player leaves the vehicle and it is empty the despawn time will begin (also once spawned) If set to a negative
- `vehicle_respawn_time` (float) = 60.0 : Vehicle Respawn Time: Amount of time to wait to spawn a vehicle, starts countdown after last spawned vehicle is destroyed
- `vehicle_spawn_list` (Array[Name]) = <Array object at 0x000002364B3D5F70> : Vehicle Spawn List: List of vehicles to spawn (will be randomized, not spawned in order)
- `vehicle_team_id` (int32) = -1 : Vehicle Team ID: Only works in team based modes, if set to -1 it will allow anyone to enter otherwise only members of that team can enter vehicles spawned by this spawner
Methods (2):
- `start_vehicle_spawner() -> None` : Vehicle spawner will not start spawning vehicles until this is called! Will always use the initial respawn time when calling this
- `stop_vehicle_spawner() -> None` : Stop Vehicle Spawner

## WebleyGunState  (base RevolverGunState, /Script/Pavlov)
Properties (1):

## Enums
- ENUM BuyMenuCategory [(name-matched)]: GEAR=4, HEAVY=1, NOT_PURCHASABLE=0, PISTOL=6, RIFLE=3, SMG=2, UPGRADE=5
- ENUM Gloves [(name-matched)]: BARE_HANDS=0, CUSTOM=3, NATO_GLOVES=1, RUSSIAN_GLOVES=2
- ENUM PavlovFootstepModifier [(name-matched)]: BROKEN_GLASS=2, CREAKY=1, LEAVES=3, NONE=0, WET=4
- ENUM PavlovGameModeType [(name-matched)]: CAPTURE_THE_FLAG=7, CUSTOM=0, DEATHMATCH=1, GUN_GAME=6, HUNT=16, INFECTION=15, JAILBREAK=9, KOTH=19, LAST_MAN_STANDING=4, NONE=18, OITC=14, PROP_HUNT=13, PUSH=12, SEARCH_AND_DESTROY=3, SIEGE=5, TANK_TDM=20, TEAM_DEATHMATCH=2, THE_HIDDEN=11, TTT=8, TUTORIAL=17, WW2_GUN_GAME=21, ZOMBIE_COOP=10
- ENUM PavlovReverbType [(name-matched)]: NONE=0, PARKING_GARAGE=1, TUNNEL=3, WAREHOUSE=2
- ENUM PavlovRoundState [(name-matched)]: ENDED=3, STAND_BY=1, STARTED=2, STARTING=0
- ENUM ProxyItemState [(name-matched)]: IN_HAND=1, IN_INVENTORY=2, IN_WORLD=0
- ENUM TTTPreventRoundEnd [(name-matched)]: ALLOW_ALL_EXCEPT_INNOCENTS=3, ALLOW_TRAITORS_WIN_ONLY=2, NORMAL=0, PREVENT_ALL=1
- ENUM VRDevice [(name-matched)]: OCULUS=4, OCULUS_QUEST=5, STEAM_VR_INDEX=2, STEAM_VR_OCULUS=1, STEAM_VR_VIVE=0, STEAM_VR_WMR=3
- ENUM VRGunChamberState [(name-matched)]: EMPTY=0, EMPTY_SHELL=2, LIVE_ROUND=1
- ENUM VRGunFireMode [(name-matched)]: AUTOMATIC=1, BURST=3, MANUAL=2, SEMI=0
- ENUM VRHandleHapticMode [(name-matched)]: COMBINED=3, LINEAR_X=0, LINEAR_Y=1, LINEAR_Z=2
- ENUM VRHandleRotationType [(name-matched)]: AROUND_AXIS_X=0, AROUND_AXIS_Y=1, AROUND_AXIS_Z=2
