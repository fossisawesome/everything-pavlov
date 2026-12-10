# Editor properties by class

Properties declared by Pavlov and VRFramework gameplay classes, including edit-only ones, read from the UE 5.1.1 Modkit on 2026-11-10. **[E]**

Format: `- Name (type, category[, editable/BPvisible]) = default`. Actor and VRItem properties are omitted. Typos such as `Threashold`, `Outter` and `Nerver` are the real property names.

Defaults for 35 classes were re-checked against class default objects (`unreal.get_default_object(cls).get_editor_property(name)`). Not re-checked: properties that Python cannot read, and the structs `VehicleInfo`, `SightZeroing` and `EquipmentDefinition`.

## Rocket (Pavlov) - parent: Bullet -> VRBullet -> Actor
Blueprintable, replicates=True. Own properties (declaredIn Rocket):
- bDebugRocket (Bool, none; not editable) = False
- bIsTankRound (Bool, Bullet; edit) = False
- MinDamage (Float, Bullet; edit) = 10.0
- DamageInnerRadius (Float, Bullet; edit) = 100.0
- DamageOuterRadius (Float, Bullet; edit) = 300.0
- DamageFalloff (Float, Bullet; edit) = 0.5
- SmokeTrailFX (Object/particle, Bullet; edit+BP) = None
- SmokeTrailFXLQ (Object, Bullet; edit+BP) = None (LQ = low-quality variant by name)
- SmokeTrail (Object, Bullet; BP read-only) = None (runtime)
- bIsLocalCopy (Bool, none; not editable) = False
Inherited Bullet/VRBullet properties that matter for a rocket (not own, shown for context): Damage=100, VehicleDamage=100, Penetration=50, ImpactForce=20, MaxLifeSpan=5.0, Drag=0, FalloffModifier=1, MinFalloffDist=500, MaxFalloffDist=4000, bUseTracer=False, TracersLength=4, TracerGirth=0.025, TracerTimeScaleSpeed=2.5, bAuthDmg=False, WoundScale=1, WoundRate=2, bShouldSlow=False, bPassiveDamage=False, BlockDamagePercentage=0, EffectScale=1, per-surface impact FX (Default/Headshot/Flesh/Glass/Metal/Wood/Concrete/Carpet/Fabric/Water/Dirt ImpactFX, struct Particle+Sound, all empty), BuzzingSound/PenetrationSound = None. Default components: Collision (Sphere, root), BuzzingVolume (Sphere), ProjectileMovement, TracerMesh (SphereMesh).
**What a modder would set:** MinDamage, DamageInnerRadius, DamageOuterRadius, DamageFalloff (radial blast), bIsTankRound, plus SmokeTrailFX / SmokeTrailFXLQ for the trail effects; Damage/VehicleDamage come from the inherited VR Bullet category.

## Pavlov_Spawn (PavlovProxy) - parent: PlayerStart -> NavigationObjectBase -> Actor
Blueprintable. Own properties (all category "Spawn", edit+BP):
- TeamId (Int) = 0
- bDynamic (Bool) = False
- bOnlyTeam (Bool) = False
- bSpecial (Bool) = False
Inherited from PlayerStart: PlayerStartTag (Name) = None. Default components: Arrow, CollisionCapsule (root), Sprite, Sprite2. SpawnCollisionHandlingMethod default AdjustIfPossibleButDontSpawnIfColliding, bReplicates=False.
**What a modder would set:** TeamId per spawn point; bOnlyTeam to restrict the spawn to that team; bDynamic / bSpecial flags (meaning not stated by the data beyond the names).

## Pavlov_PushSpawn (PavlovProxy) - parent: PlayerStart -> NavigationObjectBase -> Actor
Blueprintable. Own properties (category "PushSpawn", edit+BP):
- TeamId (Int) = 0
- ObjectiveId (Int) = 0  (note: Pavlov_PushBombObjective.ObjectiveId defaults to -1; presumably matched by value)
Same components and defaults as Pavlov_Spawn (bReplicates=False).

## Pavlov_PushBombObjective (PavlovProxy) - parent: Actor
Flags: blueprintable, replicates=True (default), bAlwaysRelevant=False.
- OnPushObjectiveStateChanged (multicast delegate, PushBombObjective; not editable)
- OnSwitchedTeams_Server (multicast delegate, PushBombObjective; not editable)
- RootComp (Object/SceneComponent, Components; edit+BP) = default subobject "Root"
- MeshComponent (Object/StaticMeshComponent, Components; edit+BP) = default subobject "Mesh"
- ObjectiveId (Int, PushBombObjective; edit+BP) = -1
- ObjectiveMarker (Enum EObjectiveMarker, PushBombObjective; edit+BP) = A
- BombExplosionTime (Float, PushBombObjective; edit+BP) = 60.0
- BombExplosionRadius (Float, PushBombObjective; edit+BP) = 750.0
- BombExplosionOutterRadius (Float, PushBombObjective; edit+BP) = 3000.0 (sic spelling)
- ArrowComponent (Object, none; not editable) = default subobject "Arrow"
- TextComponent (Object/TextRenderComponent, none; not editable) = default subobject "Text"

## PushBombObjective (Pavlov) - parent: VRItem
Flags: blueprintable, replicates=True, bAlwaysRelevant=True, bPickDisabled default True, bNerverDestroyForInactivity default True (VRItem overrides). Root = BombOverlap box.
- OnPushBombObjectiveStateChanged (multicast delegate)
- MeshComponent (Object/StaticMeshComponent, Components; edit+BP) = subobject "Mesh"
- BombOverlap (Object/BoxComponent, PushBombObjective; edit+BP) = subobject "BombOverlap" (root)
- TextComponent (Object/TextRenderComponent, Components; edit+BP) = subobject "Text"
- ObjectiveId (Int; edit+BP) = -1
- ObjectiveMarker (Enum EObjectiveMarker; edit+BP) = A
- BombExplosionTime (Float; edit+BP) = 60.0
- BombTimerAlpha (Float; read-only, BP-visible) = 0.0
- Damage (Float; edit+BP) = 200.0
- MinDamage (Float; edit+BP) = 50.0
- DamageFalloff (Float; edit+BP) = 0.5
- DamageOuterRadius (Float; edit+BP) = 3000.0
- KillRadius (Float; edit+BP) = 750.0
- ObjectiveArmed (Object, PushBombObjective|FX; edit+BP) = None
- ExplosionFX (Object, FX; edit+BP) = None
- ExplosionFXLQ (Object, FX; edit+BP) = None  (LQ = low-quality variant of ExplosionFX)
- ExplosionSound (Object, FX; edit+BP) = None
- DestroyedFX (Object, FX; edit+BP) = None
- ObjectiveState (Enum EPushObjectiveState; read-only, BP-visible) = Inactive
- PushObjectiveProxy (Object; read-only, BP-visible) = None
- AttachedPushBomb (Object; read-only, BP-visible) = None
- Internal (not editable/BP): BombTimer (TimerHandle), DestroyedFXComp, ObjectiveArmedAudioComp, PlantInstigator, PlantedTime (0.0)

## PushBomb (Pavlov) - parent: VRItem
Own properties:
- BombState (Enum EBombState, Bomb; read-only, BP-visible) = StandBy
- BombCheckTimer (TimerHandle; internal)
Notable defaults vs other VRItems: bPickDisabled=False, bNerverDestroyForInactivity=False, bCanBePocketed=True, InventorySlots=Item.InventoryFilter.Chest, bAlwaysRelevant=False.

## VRHandleComponent (VRFramework) - parent: BoxComponent (not Blueprintable, BlueprintType; usable as a component)
Own properties (all category "VR Handle" unless noted). E=editable, BP=blueprint visible.
- GrabbedBy (WeakObject; internal) = None
- SequenceRefComp (Object; internal) = None
- LinearRange (Float; E+BP) = 5.0
- MinInput (Float; E) = 0.0
- MaxInput (Float; E) = 1.0
- bUseVectorInput (Bool; E) = False
- bUseRotation (Bool; E) = False
- bInheritSocketRotation (Bool; E) = False
- bApplyOffsetRelative (Bool; E) = False
- bGrabByTrigger (Bool; E) = True
- bGripToggle (Bool; E+BP) = False
- RotationType (Enum EVRHandleRotationType; E) = AroundAxisX
- GrabSound (Object; E) = None
- GrabSoundThreashold (Float; E) = 0.1 (sic)
- UngrabSound (Object; E) = None
- UngrabSoundThreashold (Float; E) = 0.25 (sic)
- bHapticEnabled (Bool; E) = True
- HapticMode (Enum EVRHandleHapticMode; E) = LinearX
- HapticPulseDuration (Float; E) = 0.01
- HapticPulseStep (Float; E) = 0.01
- HapticInputReference (Float; E) = 1.0
- MinHapticAmp (Float; E) = 0.2
- MaxHapticAmp (Float; E) = 0.8
- SequenceRefCompName (String; E) = ""
- SequenceRefBone (Name; E) = None
- SequenceRightHand (Struct VRHandleSequenceSetup {Sequence, Offset, RotationOffset}; E) = (None, 0, 0)
- SequenceLeftHand (Struct VRHandleSequenceSetup; E) = (None, 0, 0)
- Delegates (not editable): OnInputReceived, OnVectorInputReceived, OnRotationInputReceived, OnHandleGrab, OnHandleUngrab
Inherited BoxComponent defaults of note: BoxExtent=(32,32,32); CollisionProfile OverlapAllDynamic (all channels incl. Grabbable overlap); bHiddenInGame=True; bGenerateOverlapEvents=True; component tick can tick.
What a modder would set: BoxExtent (grab volume), LinearRange/MinInput/MaxInput (travel and output range), bUseRotation + RotationType (rotary vs linear handle), bGrabByTrigger / bGripToggle (grab input), Grab/Ungrab sounds, haptic settings, SequenceRight/LeftHand (hand pose sequence) with SequenceRefCompName/Bone. Bind OnInputReceived / OnHandleGrab events in Blueprint.

## TwoHandGripComponent (Pavlov) - parent: BoxComponent (not Blueprintable, BlueprintType)
No own reflected properties (propertyCount 169, all inherited from BoxComponent/Shape/Primitive/Scene/ActorComponent). Defaults: BoxExtent=(32,32,32), CollisionProfile OverlapAllDynamic, bHiddenInGame=True, component tick cannot tick.
What a modder would set: only transform and BoxExtent (the second-hand grip volume placed on a gun); no tunables are exposed.

## PavlovPawnBase (Pavlov) - parent: VRPawn (-> Character -> Pawn -> Actor)
No own properties declared in PavlovPawnBase (all listed are VRPawn/Character/Pawn). Default subobjects: Pivot (Scene), HeadCamera (VRCameraComponent), Mesh (SkeletalMesh "CharacterMesh0"), CharMoveComp, CollisionCylinder (root), Arrow.
VRPawn props (for reference): Pivot, HeadCamera (E+BP), InventoryLogic, Inventory, Ladder, bTeleporting, LeftController, RightController (read-only BP), delegates OnMenuPressed/OnTriggerPressed/OnGripPressed/OnTrackpadPressed.
Notable defaults: bUseControllerRotationYaw=True, BaseEyeHeight=64, CrouchedEyeHeight=32, NetPriority=3, tick group TG_LastDemotable, bReplicates=True, bReplicateMovement=False.

## PavlovPawn (Pavlov) - parent: PavlovPawnBase
Own properties (category "Pavlov Pawn" unless noted):
- Avatar (Object, PavlovPawn; E+BP) = None
- SelectionComponent (Object, PavlovPawn; E+BP) = None
- AvatarSkin (Object; internal) = None
- AvatarSkinInfo (Struct PlayerAvatar {AvatarSkinClass, CustomMesh}; read-only, BP) = (None, "")
- RadioChannel (Byte; internal) = 0
- Armour (Int; read-only, BP) = 0
- HelmetArmour (Int; read-only, BP) = 0
- TeamId (Int; read-only, BP) = 0
- Delegates (not editable): OnVoiceChanged, OnRadioToggle, OnAvatarSkinChanged, OnFlashed, OnOwnerImpactDamage, OnGrenadeCooked, OnPawnKilled
- FootStepSneak / FootStepWalk / FootStepRun / FootStepLand (Object; E+BP) = None
- FootStepInterval (Float; E) = 0.5
- MinFootStepInterval (Float; E) = 0.0
- SneakSpeedMul (Float; E) = 0.0
(Inspect output truncated at 200 props; Actor tail properties omitted, no own props affected.)

## PavlovVehicle  (`/Script/Pavlov.PavlovVehicle`)
Parent: WheeledVehiclePawn (-> Pawn -> Actor). Own properties as read via PavlovVehicle_Tank's CDO (defaults shown are the Tank's CDO values). **Verified correction:** the base `PavlovVehicle` CDO differs from the Tank in two values: `MaxHealth` = **400.0** (Tank 1000.0) and `bAutoEject` = **true** (Tank false); all other values listed here are identical on both. E = editable, BP = blueprint-visible.

Vehicle (category `Vehicle`)
- MaxSeats (Int, Vehicle, E/BP) = 1
- SeatOccupantClasses (Array, Vehicle, E/BP) = empty
- VehicleInteriorClasses (Map, Vehicle, E/BP) = empty
- VehicleMaxVelocity (Float, Vehicle, E/BP) = 1500.0
- CriticalTime (Float, Vehicle, E/BP) = 15.0
- VehicleDespawnTime (Float, Vehicle, read-only/BP) = 300.0
- ExplosionDamageSocket (Name, Vehicle, E/BP) = turret
- DestroyedVehicleMesh (Object, Vehicle, E/BP) = None
- DestroyedVehicleRelativeRot (Rotator, Vehicle, E/BP) = (P=0,Y=-90,R=0)
- DestroyImpulse (Vector, Vehicle, E/BP) = (0,0,250)
- SurfaceFX (Object, Vehicle, E) = None
- bEngineOn (Bool, Vehicle, read-only/BP) = false
- bIsVehicleOccupied (Bool, Vehicle, read-only/BP) = false
- DamageHitMap (Map, Vehicle, E/BP) = empty
- VehicleExplosionDamageClass (Object, Vehicle, E/BP) = None
- bAutoEject (Bool, Vehicle, E/BP) = false

Vehicle|Health
- MaxHealth (Float, E) = 1000.0
- RepairHealthAmount (Float, E) = 50.0
- VehicleDamageState (Enum EVehicleDamageState, read-only/BP) = Normal

Vehicle|Sounds (all E/BP unless noted)
- EngineOffDelay (Float) = 2.0
- EngineFadeTime (Float) = 1.5
- EngineStartSound, EngineStopSound, EnterVehicleSound, ExitVehicleSound (Object) = None
- VehicleCriticalSound, VehicleCriticalSoundLQ, VehicleDestroyedSound, VehicleDestroyedSoundLQ (Object) = None
- RepairSound, ZombieHitSound, HitPlayerSound, CriticalDamageAlarm, HitSound (Object) = None
- MinHitSpeed (Float) = 5.0 ; MaxHitSpeed (Float) = 12.0 ; HitTimeThreshold (Float) = 1.0

Vehicle|FX (E, not BP)
- DestroyFXSocket (Name) = None
- VehicleCriticalFX, VehicleCriticalFXLQ, VehicleDestroyedFX, VehicleDestroyedFXLQ (Object) = None

Vehicle|ExitProperties (E/BP)
- bEnableDebug (Bool) = false ; ExitPoints (Int) = 4 ; ExitRadius (Float) = 200.0 ; PawnRadius (Float) = 40.0 ; ExitAngle (Float) = 90.0 ; ExitZHeight (Float) = 200.0

Delegates: OnVehicleDamageStateChanged (cat Vehicle|Firing), OnEnterExitVehicle (cat Vehicle).
Runtime/internal (not editable, no category): Occupants (Array), TeamId (Int, default -1), Health (Float, default 1000), timer handles EngineOff/CriticalDamage/OutOfBounds/Despawn/FlipEject, LastFlipAlpha=1, KilledByInstigator, KilledByActor, bOutOfBounds, bHasBeenOccupied, LastHitTime, CriticalSoundComp, CriticalFXComp.
Inherited from WheeledVehiclePawn: Mesh (SkeletalMeshComponent), VehicleMovementComponent (Tank CDO: `TankVehicleMovement` subobject `VehicleMovementComp`). Mesh CDO subobject name is `VehicleMesh`.

The `LQ` suffix on sound/FX properties (e.g. VehicleCriticalSoundLQ, VehicleDestroyedFXLQ) is a low-quality variant; the data does not state when it is used.

## PavlovVehicle_Tank  (`/Script/Pavlov.PavlovVehicle_Tank`)
Parent: PavlovVehicle. Own properties:

Vehicle
- RedrawTime (Float, E/BP) = 5.0
- TurretRotation (Vector2D, read-only/BP) = (0,0) ; TurretAudioTurnSpeed (Float, read-only/BP) = 0 ; MachineGunRotation (Rotator, read-only/BP) = 0

Vehicle|Tracks
- TankTrackSpeed (Float, E) = 0.5 ; TankTrackOffset (Float, E) = 1.0 ; TrackMaterialIndex (Int, E) = 0
- TrackInstance (Object, read-only/BP) = None

Vehicle|Turret
- MinMaxTurretPitch (Vector2D, E/BP) = (-15, 15)
- TurretYawSpeedMinMax (Vector2D, E) = (5, 15) ; TurretPitchSpeedMinMax (Vector2D, E) = (2.5, 5)
- TurretYawSpeed (Float, read-only/BP) = 5.0 ; TurretPitchSpeed (Float, read-only/BP) = 2.5

Vehicle|Firing
- TurretBulletClass (Object, E) = None
- TurretDamageClass (Object, E) = class `/Script/Pavlov.Gun`
- TurretSocket (Name, E) = Turret ; TurretCooldown (Float, E) = 0.85
- TurretFireMontage (Object, E/BP) = None ; LastTurretFireTime (Float, read-only/BP) = 0
- GunnerBulletClass, GunnerDamageClass (Object, E) = None
- GunnerShellClass (Object, E/BP) = None
- GunnerSocket (Name, E) = Gunner ; GunnerShellSocket (Name, E/BP) = GunnerShellEjectionSocket
- GunnerFireRate (Float, E) = 0.75 ; GunnerConeAngle (Vector2D, E) = (1.5, 1.0)
- GunnerCooldown (Float, E) = 5.0 ; GunnerHeatBuildup (Float, E) = 0.15
- GunnerHeat (Float, read-only/BP) = 0 ; bGunnerOverheating (Bool, read-only/BP) = false
- Timer handles GunnerFire_Handle, GunneCooldown_Handle (sic)
- Delegates: OnGunnerOverheat, OnTurretFired, OnGunnerFired

Vehicle|Sounds (E/BP)
- TurretFireSound, TurretFire2DTailSound, GunnerFireSound, GunnerFire2DTailSound, GunnerOverheatSound (+ `LQ` variants of each) (Object) = None
- EngineSoundRPMScale (Float) = 1.0 ; RPMSoundAccelSpeed (Float) = 0.9 ; RPMSoundDecelSpeed (Float) = 5.0
- EngineSoundMaxRPMs (Float) = 0 ; EngineSoundIdleRPMs (Float) = 0
- TurretTurnSocket (Name) = Turret ; TurretTurnLoopSound, TurretTurnEndSound (Object) = None
- EngineRPMs (Float, read-only/BP) = 0

Vehicle|FX (E, not BP)
- TurretFireFX, TurretFireFXLQ, GunnerFireFX, GunnerFireFXLQ (Object) = None
- GunnerMuzzleFlashDuration (Float) = 0.1

Internal (not editable): TurretInput, bWasTurretMoving, TimeSinceRedraw, LastTransform, LeftTrackOffset, RightTrackOffset, LastSoundRPM, TurretYaw, bTurretEmpty (default true), TurretTurnAudioComp, OverheatSoundComponent, GunnerFireFXComponent, GunnerFireFX_Handle.

Inspect output was truncated at 200 properties (267 total); only trailing Actor properties were cut.

## AttachmentGrip  (`/Script/Pavlov.AttachmentGrip`)
Parent: Attachment (-> VRItem). Own properties (all category `Attachment`, editable, NOT blueprint-visible):
- VerticalRecoilMul (Float) = 1.0
- SideToSideRecoilMul (Float) = 1.0
- GripSequence (Object) = None
- AvatarGripSequence (Object) = None
- AvatarGripOffset (Transform) = identity

What a modder would set: VerticalRecoilMul / SideToSideRecoilMul to scale the gun's recoil when the grip is attached; GripSequence / AvatarGripSequence / AvatarGripOffset for the hand pose (and avatar hand pose/offset) used when holding the grip.

### Attachment base (shared by Grip/Canted/Accessory/Bayonet; declared in `Attachment`)
- bGunTickActive (Bool, Attachment, read-only/BP) = false
- bNeedsGunTick (Bool, E) = false (Bayonet CDO: true)
- bLocalGunTickOnly (Bool, E) = false (Bayonet CDO: true)
- AttachOffset (Vector, E) = 0
- Compatibility (Int, E) = 1
- AttachSound, DettachSound, EnterSlideModeSound (Object, E) = None
- AttachmentSlot (Byte, E) = 0
- bAttaching (Bool, read-only/BP) = false
- bCanSlide (Bool, E) = false
- RailSpacer (Float, E) = 2.5
- SlideGun (Object, read-only/BP) = None ; SlideHaptics (Float, read-only, no category) = 0
- SlideSound (Object, E) = None
- SlideHapticsLimit (Float, E/BP) = 2.5
- AttachDistance (Float, E/BP) = 10.0
CDO notes: Attachment actors default bReplicates=true, bNetUseOwnerRelevancy=true, NetUpdateFrequency=1, bReplicateMovement=true, RootComponent=None (root comes from Blueprint). Inventory default InventorySlots = tag `Item.InventoryFilter.Chest` (VRItem).

## AttachmentCanted  (`/Script/Pavlov.AttachmentCanted`)
Parent: Attachment. Own properties:
- CompatibleSights (Int, Attachment, E) = 0
- bCantedRight (Bool, Attachment, read-only/BP) = true

## AttachmentAccessory  (`/Script/Pavlov.AttachmentAccessory`)
Parent: Attachment. Own properties:
- bAttachmentAccessoryOn (Bool, Attachment, read-only/BP) = false
- MinToggleTime (Float, Attachment, read-only/BP) = 0.4
- ToggleAttachmentSound (Object, Attachment, E/BP) = None
- PowerUpSound (Object, Attachment, E/BP) = None
- PowerDownSound (Object, Attachment, E/BP) = None
- Internal: LastToggleTime=0, bLocalPlayer, bPredicting, Drop_Handle (TimerHandle), LastGun

## AttachmentAccessory_Bayonet  (`/Script/Pavlov.AttachmentAccessory_Bayonet`)
Parent: AttachmentAccessory. Own properties:
- BayonetMesh (Object, Components, E/BP) = SkeletalMeshComponent subobject `BayonetMesh` (also the RootComponent)
- BayonetVelocity (Vector, Attachment|Bayonet, read-only/BP) = 0
- StabStartSocket (Name, Attachment|Bayonet, E/BP) = StabStart
- StabEndSocket (Name, Attachment|Bayonet, E/BP) = StabEnd
- SlashSoundFX, StabSoundFX, SwingSoundFX (Object, Attachment|Bayonet, E/BP) = None
- SwingSoundFrequency (Float, E/BP) = 1.0
- SwingSoundVelocity (Vector2D, E/BP) = (200, 675)
- bDoubleSidedBayonet (Bool, E/BP) = false
- bRotatedOnGun (Bool, E/BP) = false
- Internal: LastLocation, LastDmgTime, bBloody, LastSwingSound, PreviousForcedLodModel (Int)
- CDO tick: bCanEverTick=true, starts disabled

## ReviveTool  (`/Script/Pavlov.ReviveTool`)
Parent: VRItem. No own properties exposed (153 total = VRItem + Actor only).

## Painkillers  (`/Script/Pavlov.Painkillers`)
Parent: VRItem. No own properties exposed (153 total = VRItem + Actor only).

## AmmoBox  (`/Script/Pavlov.AmmoBox`)
Parent: VRItem. Own properties (category `AmmoBox`):
- AmmoCount (Int, read-only/BP) = 0
- MaxAmmoCount (Int, E) = 0
- PurchaseAmmoCount (Int, E/BP) = 30
- SurfaceFX (Object, E) = None
- AmmoType (Enum EAmmoType, E) = AmmoRifle

## LimitedAmmoComponent (/Script/Pavlov) - parent ActorComponent
- AmmoCounterClass (Object, none; not editable, not BP-visible) = None
- AmmoCounter (Object, none; not editable, not BP-visible) = None
- Class flags: blueprintable; bReplicates default True (inherited default); functionCount 41.

## LimitedAmmoBoxesComponent - parent LimitedAmmoComponent
- No own properties (only AmmoCounterClass/AmmoCounter inherited, both None). Blueprintable.

## LimitedAmmoBoxlessComponent - parent LimitedAmmoComponent
- MaxAmmoLimits (Map, LimitedAmmo; editable, BP-visible) = empty
- AmmoCount (Array, no category; not editable, not BP-visible) = (0,0,0,0,0,0,0) (7 entries)
- Has 1 extra function vs base (42).

## LimitedAmmoCustomComponent - parent LimitedAmmoComponent
- No own properties (inherits AmmoCounterClass/AmmoCounter = None). Blueprintable.

## GestureComponent - parent ActorComponent
- Gestures (Array, Gestures; not editable, BP-visible) = empty
- OnGesturePerformed (MulticastInlineDelegate, Gestures; not editable, not BP-visible assignable flag) = ()
- Defaults: ticks (bCanEverTick=True, start enabled, allowed on dedicated server); bReplicates=False. Not Blueprintable (blueprintType only).

## Pavlov_InteractBox  (parent: BoxComponent; module PavlovProxy; component, Blueprintable)
Own properties (both multicast delegates, not editable, not BP-visible as properties):
- OnInteractBoxClient (MulticastInlineDelegate, PavlovAPI|InteractBox) = ()
- OnInteractBoxServer (MulticastInlineDelegate, PavlovAPI|InteractBox) = ()
Notable CDO defaults inherited from BoxComponent/Primitive (as set by this class): BoxExtent=(32,32,32); bHiddenInGame=True; bGenerateOverlapEvents=True; CollisionEnabled=QueryOnly, ObjectType=WorldDynamic; responses: WorldDynamic=Overlap, everything else Ignore (incl. Pawn, Bullet, Grabbable); CastShadow=False; Mobility=Movable.

## Pavlov_KillVolume  (parent: TriggerVolume; PavlovProxy; NOT Blueprintable)
- DeathSound (Object, KillVolume, editable/BP-visible) = None
Defaults: bHidden=True; bColored=True; BrushColor=(R=100,G=255,B=100); DefaultUpdateOverlapsMethodDuringLevelStreaming=AlwaysUpdate.

## Pavlov_OutOfBoundsVolume  (parent: Volume; PavlovProxy; NOT Blueprintable)
- AllowedTeamId (Int, OutOfBounds, editable/BP-visible) = -1
- DamageMultiplier (Float, OutOfBounds, editable/BP-visible) = 1.0
- bOnlyUsedInPush (Bool, no category, not editable) = True
- ObjectiveId (Int, OutOfBounds|Push, editable/BP-visible) = -1
- OutOfBoundsBillboard (Object/BillboardComponent, Components, editable/BP-visible) = default subobject "OutOfBoundsMarker"
Defaults: bHidden=True.

## Pavlov_AudioVolume  (parent: Volume; PavlovProxy; NOT Blueprintable)
- bForceOutdoor (Bool, Pavlov Audio Volume, editable, not BP-visible) = False
- ReverbType (Enum EPavlovReverbType, Pavlov Audio Volume, editable) = None
- FootstepModifier (Enum EPavlovFootstepModifier, Pavlov Audio Volume, editable) = None
- ReverbSubmixes (Map, no category, not editable) = ()
Defaults: bHidden=True.

## Pavlov_Ladder  (parent: Actor; PavlovProxy; Blueprintable)
- Volume (Object/BoxComponent, Pavlov_Ladder, editable/BP-visible) = default subobject "Volume"
- ClimbSpeed (Float, Ladder, editable, not BP-visible) = 150.0
Root = SceneComponent "Pivot". bReplicates=False.

## Pavlov_BombSpot  (parent: Actor; PavlovProxy; Blueprintable)
- bIsB (Bool, BombSpot, editable, not BP-visible) = False  (False = A site, True = B site is implied by name only)
- ArrowComponent (Object, no category, not editable) = subobject "Arrow" (root)
- MeshComponent (Object/StaticMeshComponent, Components, editable) = subobject "Mesh"
- TextComponent (Object/TextRenderComponent, not editable) = subobject "Text"

## PavlovPlayerController (parent: PlayerController, /Script/Pavlov)
Own properties (all non-editable; BP-visible where noted):
- AuthTimeout (Float, none; not editable/not BP) = 10.0
- bBuyingEnabled (Bool, Pavlov Player Controller; BP-visible, read-only) = False
- bHasEquipmentSnapshot (Bool, Pavlov Player Controller; BP-visible, read-only) = False
- bRestoreEquipment (Bool, Pavlov Player Controller; BP-visible, read-write: a `Set` node on it compiles, 2026-12-10) = False. The first dump listed it read-only; see [spawning and respawn](../scripting/pavlov-api-verified-from-editor.md#spawning-and-respawn).
- OnBuyingChanged (multicast delegate, Pavlov Player Controller)
- OnTeamKilled (multicast delegate, Pavlov Player Controller)
- OnHeadsetScaleChanged (multicast delegate, Pavlov Player Controller)
Class defaults of note: bOnlyRelevantToOwner=True, NetPriority=3.0, bHidden=True.

## PavlovItemController (parent: VRItemController -> VRController, /Script/Pavlov)
Own properties (none editable; BP-visible, category "Pavlov Controller"):
- bBypassMovement (Bool) = False
- TouchPadXValue (Float) = 0.0
- TouchPadYValue (Float) = 0.0
- Selection (Object) = None
- bDominant (Bool) = False
- OnSnapTurn (multicast delegate)
- OnBuywheelChanged (multicast delegate)
Parent VRController editable (category VRController): Mesh (SkeletalMeshComponent), MotionController (VRMotionControllerComponent), GrabVolume (SphereComponent), GrabConstraint (PhysicsConstraintComponent), TeleportMesh (StaticMeshComponent), Stick (VRStickComponent); AvatarHandOffset = (0,0,0), AvatarHandRotationOffset = (0,0,0).
Notable VRItemController/VRController defaults: DropHoldDuration=0.4, bHideMesh=True, bAllowItemUse=True, bTeleportEnabled=True, ParabolaAngle=-45, ParabolaDistance=6000, ParabolaIterations=100, ParabolaSides=6, ParabolaRadius=2.5, MenuSpawnDistance=500, HandType=Left, Mode=Normal.

## RecoilSimulator (parent: Info, /Script/Pavlov)
- SceneComp (Object, RecoilSimulator; editable, BP) = SceneComponent subobject
- GunComp (Object, RecoilSimulator; editable, BP) = SceneComponent subobject
- GunClass (Object, Gun Test; editable, BP) = None
- TestGun (Object; not editable) = None
- bEnableSimulation (Bool, Gun Test; editable, BP) = False
- bTwoHandGripped (Bool, Gun Test; editable, BP) = False
- bFullAuto (Bool, Gun Test; editable, BP) = False
- RoundsToFire (Int, Gun Test; editable, BP) = 3
- Runtime state (non-editable): DynamicRecoil (Vector), DynamicRecoilSaved (Vector), CounterRecoilTimer, DynamicPivotRecoil, DynamicPivotRecoilSaved, CounterPivotRecoilTimer, RecoilRatio (Floats) = 0
Actor defaults: bHidden=True, bCanBeDamaged=False, ticks (bCanEverTick=True).

## VehicleSpawner (parent: Actor, /Script/Pavlov)
- SpawnMarker (Object, Components; editable, BP) = BillboardComponent
- ArrowComp (Object, Components; editable, BP) = ArrowComponent
- VehicleSpawnList (Array, VehicleSpawner; editable, BP) = empty
- VehicleRespawnTime (Float, VehicleSpawner; editable, BP) = 60.0
- InitialRespawnTime (Float, VehicleSpawner; editable, BP) = 5.0
- VehicleTeamID (Int, VehicleSpawner; editable, BP) = -1
- VehicleDespawnTime (Float, VehicleSpawner; editable, BP) = 300.0
- bOnlySpawnInPush (Bool, VehicleSpawner|Push; editable, BP) = False
- ObjectiveId (Int, VehicleSpawner|Push; editable, BP) = -1
- SpawnVehicle_Handle (TimerHandle), LastSpawnedVehicle (Object): non-editable runtime

## VehicleSeat (parent: SceneComponent, /Script/Pavlov; not Blueprintable, BlueprintType)
All category "Vehicle", editable + BP-visible:
- SeatIndex (Int) = -1
- bExitRight (Bool) = False
- CameraOffset (Float) = 70.0
- SeatBounds (Vector2D) = (40, 40)
- MaxZDistance (Float) = 20.0
- ThirdPersonSeatOffset (Vector) = (10, 0, 30)
- PelvisOffset (Rotator) = (Pitch=74.230659, Yaw=-82.346558, Roll=-83.623070)
- SeatAnim (Object) = None

## VehicleInfo (STRUCT, TableRowBase row struct, /Script/Pavlov)
- VehicleClass (SoftObject, VehicleInfo) = null

## SightZeroing (STRUCT, TableRowBase row struct, /Script/Pavlov; class lookup failed, struct lookup OK)
- ZeroDefault (Int, SightZeroing) = 1  (tooltip: 0 = 25m, 1 = 50m, 2 = 100m)
- ZeroAt25m (Float) = 0
- ZeroAt50m (Float) = 0
- ZeroAt100m (Float) = 0

## EquipmentDefinition (STRUCT, no parent, /Script/Pavlov; class lookup failed, struct lookup OK)
All category EquipmentDefinition:
- Primary (Object) = null
- Secondary (Object) = null
- Knife (Object) = null
- Nades (Array) = [] (tooltip: Deprecated)
- Other (Object) = null (tooltip: Deprecated)
- Inventory (Array) = [] (tooltip: "Added sequencially in the first available slot")
- bByBuyMenu (Bool) = false
- bBundle (Bool) = false

## Not found / skipped
- Nothing failed to resolve. SightZeroing, EquipmentDefinition and VehicleInfo are structs (class lookup returns CLASS_NOT_FOUND; they were read with kind=struct).
- PushBombObjective (Pavlov, VRItem child) and Pavlov_PushBombObjective (PavlovProxy, Actor child) are two different classes; both are above.
- PavlovVehicle was not inspected standalone; its own properties come from the PavlovVehicle_Tank inspect (defaults are the Tank CDO's). The Tank reply was truncated at 200 of 267 properties (only trailing Actor noise was cut).
- Huge inherited Chaos vehicle properties were skipped by request.
