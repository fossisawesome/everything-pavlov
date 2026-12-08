# Example game-mode Blueprints

How the kit's `GL_*` example game modes work, read from their graphs in the UE 5.1.1 Modkit. **[E]** means read from the graph. Comment boxes in the originals could not be read. Native function bodies are closed.

Assets (all under `/CustomMapTools/Examples/`): `GL_Base`, `KOTH/GL_KOTH` (+ `KOTH/BP_HillObjective`), `Zombies/GL_Zombies`, `Advanced/GL_Advanced`, `GunGame/GL_GunGame`, `Items/FOB/GL_FobExample`, `SingleRespawnMode/GL_SingleRespawn`, `DeathMatch/GL_Deathmatch`, `DeathMatch/GL_TeamDeathmatch`. (There is no `/PavExamples` content root: it is `/CustomMapTools/Examples`.)

Inheritance [E]: every GL_* derives from `GL_Base`, which derives from native `/Script/PavlovProxy.Pavlov_GameLogic`. `GL_TeamDeathmatch` derives from `GL_Deathmatch` instead.

---

## 1. GL_Base (the shared parent) [E]

Variables: `RespawnTime` (double, public, category GameLogicSettings, default **5.0**), `RespawnLoop_Handle` (TimerHandle), `PlayersReqToStart` (int, public, default **1**).

**Event wiring (EventGraph)**
- `Event On Player Spawned (PlayerStatus)` -> calls the Blueprint function `PlayerSpawned(PlayerStatus) -> Successful`. Children override that *function*, not the event.
- `Event On Player Killed (PlayerStatus, Killer, bHeadshot, KilledByItem)` -> calls function `PlayerKilled(...) -> Successful`. Same pattern.
- `StartRespawnLoop` (custom event): `Set Timer by Event(Delegate = Create Event -> RespawnLoopBody, Time = 1.0, Looping = true)` then `Set RespawnLoop_Handle`. So respawn runs **once per second**, not per death.
- `StartWaitForPlayersLoop` (custom): `Set Timer by Event(Delegate = WaitForPlayersLoopBody, Time = 1.0, Looping = false)`. Because it is non-looping, the body re-arms itself.
- `WaitForPlayersLoopBody` (custom): `Enough Players to Start(PlayerCountToStart = PlayersReqToStart)` -> Branch: true -> `Set Round State(State = StandBy)`; false -> `Start Wait for Players Loop` (poll again in 1 s).
- Eight unreached nodes sit in the EventGraph [E, "not reached from any event"]: calls to the Blueprint's own `RespawnPlayer`, `RespawnPlayers`, `GetPlayers`, `GetAliveCount`, `RespawnLoopBody`, `StopRespawnLoop`, `KillAllAlivePlayers`, `IsRoundState?`, laid out as examples with no incoming exec. They are not part of the live flow. The function name chosen in each `Create Event` node (the timer targets of `StartRespawnLoop` and `StartWaitForPlayersLoop`) is **not exposed** by either tool (only `StartWaitForPlayersLoop`'s target `WaitForPlayersLoopBody` is visible, as an event node wired to the delegate); by name and layout `StartRespawnLoop` runs `RespawnLoopBody` (inferred, not read).

**Functions**
- `GetPlayers() -> Array<PlayerState>` (4 nodes) is a thin wrapper used by every loop below.
- `RespawnPlayer(PlayerState, CheckRespawnTime) -> Respawned?`: `Is Valid(PlayerState)` (else return false) -> `Get Pavlov Player Status(PlayerState)` -> Branch on `bSucceeded` -> Branch on `Select(Index = CheckRespawnTime; Option0 = bDead; Option1 = bDead AND DeadTime >= RespawnTime)` -> `Get Spawn Transform(Controller)` -> `Spawn(Controller, Transform, bAsGhost = false)`. So **"respawn" = Get Spawn Transform + Spawn on the controller**, only if the player is dead (and, if asked, dead long enough, using `PavlovPlayerStatus.DeadTime`).
- `RespawnPlayers(CheckRespawnTime, OnlyTeam, TeamID)`: For Each over `Get Players`; per player the same status/dead/team test, then `Get Spawn Transform` + `Spawn`.
- `RespawnLoopBody()`: For Each over `Get Players` -> `Get Pavlov Player Status` -> `bSucceeded` -> `AND` (dead and `DeadTime >= RespawnTime`) -> `Get Spawn Transform(Break.Controller)` -> `Spawn(bAsGhost = false)`.
- `GetAliveCount(OnlyTeam, TeamId) -> AliveCount`: For Each over players, `Get Pavlov Player Status`, Branch on `Select(OnlyTeam: NOT bDead  /  (NOT bDead) AND TeamId == TeamId)`, `Increment Int` on local `L_AliveCount`.
- `StopRespawnLoop()` (4 nodes; clears the timer in `RespawnLoop_Handle`, per the node count and name; not step-read).
- `KillAllAlivePlayers()`: For Each over players -> status -> Branch (alive and `bSucceeded`) -> `Apply Damage(DamagedActor = status.Pawn, BaseDamage = 99999)`. **The kill-all is plain engine Apply Damage on the pawn**, not a Pavlov API.
- `EnoughPlayersToStart(PlayerCountToStart) -> HasEnough`: returns `Length(GetPlayers()) >= PlayerCountToStart` [E]. `GetPlayers` is `Game State -> Get Player Array` (engine `GameStateBase`), i.e. **all PlayerStates, including dead players and spectators**. `PlayersReqToStart` and `RespawnTime` live in variable category `GameLogicSettings`.
- Base `PlayerSpawned` and `PlayerKilled` just `return false` [E]; children override them.
- Alive/dead tests everywhere use `PavlovPlayerStatus.bDead`; the respawn gate is `bDead AND DeadTime >= RespawnTime` (float compare). `RespawnPlayers` adds an `OnlyTeam` filter on `TeamId == TeamID`. `KillAllAlivePlayers` damages only players whose `Pawn` is valid and `bDead` is false.
- `IsRoundState?(RoundState) -> bool` (4 nodes; compares the current round state).
- `WasRevived?(PlayerState) -> Revived`: `Is Valid` -> `Actor Has Tag(PlayerState, "Revived")` [E, literal confirmed] -> if present, `Remove Item "Revived"` from `Get Tags` and return true, else false (invalid PlayerState also false). **Revive is flagged by an actor tag on the PlayerState** that the game sets; the mod clears it after reading.

Why it matters: this is the only shared scaffold. The two engine round-state calls it uses are `Set Round State` and the `On Round State Changed` event; every game-mode below re-uses `RespawnLoopBody`, `StartWaitForPlayersLoop`, `KillAllAlivePlayers`, `IsRoundState?`, `GetAliveCount`.

---

## 2. GL_KOTH (King of the Hill) + BP_HillObjective [E]

GL_KOTH derives from GL_Base. Own variables: `HillObjectives` (Array<BP_HillObjective>), `ScoreToWin` (int, **default 0, and nothing in the graph ever sets it**), `ActiveObjective`, `HillTimer_Handle`. `RespawnTime` is overridden to **7.0**; `PlayersReqToStart` stays 1.

**Events**
- `Event On Custom Game Mode Init` -> `Set Game Mode Properties(Make PavlovGameModeProperties false false true 16000 300 3300 false false 5.0 false false 60 10 true true 900)` [E, literal output]: `bNoTeams` false, `bAlwaysScore` false, **`bForceNoScoring` true**, `MaximumCash` 16000, `CashKillReward` 300, `CashTeamKillPenalty` 3300, `bIncrementTeamScore` false, `bAutoRespawn` false, `RespawnMaxDelay` 5.0, `bKeepBodies` false, `bKeepPawnIfAlive` false, `InactivityThreashold` 60, `InactivityDormantThreashold` 10, `bDynamicSpawns` true, `bSpawnGhostOnLogin` true, **`RoundDuration` 900**. `bForceNoScoring = true` here means the engine does not score by itself and the mod scores via `Increment Team Score`.
- `Event BeginPlay`: `Parent: BeginPlay` -> `Switch Has Authority` -> **Authority only**: `Delay 1.0` -> `Get All Actors Of Class(BP_HillObjective)` -> `Set HillObjectives` -> `Assign Hill Score Tick`: the hill's `HillScoreTick` event dispatcher is bound to GL_KOTH's `HillScoreTick(ControlTeam)` function via `Create Event`. (The pin for the bound function name is not visible through the bridge, but the only function with signature `(int ControlTeam)` is `HillScoreTick`.) The assign targets the output of `Set HillObjectives`; see Gotchas.
- `Event On Round State Changed(OldState, NewState)` -> `Switch on EPavlovRoundState(NewState)`:
  - **Starting** -> `Delay 1.0` -> `Start Wait for Players Loop` -> `Reset Team Scores`.
  - **StandBy** -> `Spawn and Posess Pawns` -> `Set Movement Disabled(true)` -> `Delay 5.0` -> `Set Round State(Started)`. So the 5 s countdown is a Blueprint delay; movement is frozen during it.
  - **Started** -> `Set Movement Disabled(false)` -> `Start Respawn Loop` -> `Start Hill Objective Timer`.
  - **Ended** -> `End Round Clear Hill` -> `Stop Respawn Loop` -> `Delay 5.0` -> `Kill All Alive Players` -> `Delay 2.0` -> `Post Round Clean Up` -> `Set Round State(Starting)`. This is the **full round loop**: Starting -> StandBy -> Started -> Ended -> Starting.
- `StartHillObjectiveTimer` (custom): picks the next hill: `Find Item(ActiveObjective in HillObjectives)`, `Last Index`, and a Branch: if `index >= last index` wrap to element 0 else `index + 1` (`Get (a copy)`), `Set ActiveObjective`. Then `Start Hill Objective` on it and `Set Timer by Event(EndHillObjective, Time = 60.0, not looping)` -> `Set HillTimer_Handle`. **Hills rotate every 60 s.**
- `EndHillObjective` (custom, the timer's target): `End Hill Objective` on `ActiveObjective` -> Branch on `Is Round State?(Started)` -> if still Started, `Start Hill Objective Timer` again.

**Functions**
- `HillScoreTick(ControlTeam)`: Branch on `Is Round State?` (default input is Started) -> `Increment Team Score(TeamId = ControlTeam, Score = 1)` -> `Get Team Score(ControlTeam)` -> Branch `score >= ScoreToWin` -> `Set Round State(Ended)`. Called every hill tick (1 s by default) by the hill.
- `PlayerSpawned(PlayerStatus)`: `Is Valid(status.PlayerState)` (else return false) -> three `Spawn Item` calls [E, literals]: (1) `Select(Random Integer in Range 0..1, "ak47", "ar")` (index 0 = `ak47`, 1 = `ar`) with `bDominantHand true, bSpawnInInventory false, InventorySlot 0, bSpawnInWorld false, identity Transform, bSpawnWithMagazine true`; (2) `Id "knife"`, `bDominantHand false`, `bSpawnInInventory true` (slot and the rest at pin defaults); (3) `Id "m9"`, `bDominantHand false`, `bSpawnInInventory true`, `InventorySlot 1` (the rest at pin defaults). Return true. (Earlier text said the knife/m9 used `bSpawnWithMagazine false` and listed the select as "ar"/"ak47": the read-out shows magazine only for the primary and the select order above.)
- `PlayerKilled(PlayerStatus, Killer, ...)`: `Increment Player Score(PlayerState = Killer, Score = 1)`.
- `ResetTeamScores()`: for team 0 and 1: `Get Team Score` then `Increment Team Score(Score = score * -1)` (subtract to zero), then For Each player: `Get Pavlov Player Status` -> `Increment Player Score(Score = status.Score * -1)`. **There is no "set score" in the API; zeroing is done by incrementing by the negative.**
- `EndRoundClearHill()`: `Clear and Invalidate Timer by Handle(HillTimer_Handle)` -> `End Hill Objective` on the active hill.

**BP_HillObjective** (an Actor, not a GameLogic) [E]: components `Root`, `Hill` (static mesh, used for overlap). Variables: `HillScoreTick` (event dispatcher), `IsActive` (replicated), `ControlTeam` (int, replicated, default **-1**), `HillTimer_Handle`, `ObjectiveTickRate` (double, public, default **1.0**).
- `StartHillObjective`: `Set IsActive = true` (RepNotify) -> `Set ControlTeam = -1` -> `Set Timer by Event(TickHillObjective, Time = ObjectiveTickRate, looping)` -> `Flush Net Dormancy`.
- `EndHillObjective`: `IsActive = false`, `ControlTeam = -1`, clear timer, `Flush Net Dormancy`.
- `TickHillObjective`: if `IsActive`: `Get Overlapping Actors` of `Hill` -> For Each -> `Cast To Character` -> `Get Player Info` (character -> player info object) -> `Is Valid` -> `Get Team` -> `Switch on Int`: 0 -> `L_Team0Count++`, 1 -> `L_Team1Count++`. After the loop `Compare Int(Team0Count, Team1Count)`: `>` sets `ControlTeam = 0`, `<` sets `ControlTeam = 1`, `==` sets `ControlTeam = -1`; each then `Call HillScoreTick(ControlTeam)` and `Flush Net Dormancy`.
- `OnRep_ControlTeam` [E]: `Set Material(Hill, slot 0, ...)` where the material is `Select(ControlTeam == -1, neutral, Select(index = ControlTeam, option0, option1))`: **-1 -> `/CustomMapTools/Examples/KOTH/M_KOTH`**, **team 0 -> `MI_KOTH_Red`**, **team 1 -> `M_KOTH_Blue`**. (The red/blue assets are named inconsistently: `MI_` vs `M_`.)
- `OnRep_IsActive` [E]: `Set Hidden in Game(Hill, NOT IsActive)`. So an inactive hill is hidden, not just disabled.
- Both OnRep functions are plain RepNotify functions, not events. The setters are `Set with Notify` nodes (read from the graph); that Blueprint calls the OnRep on the server too is engine behaviour, not read here.
- Server/client split: the objective actor replicates `IsActive` and `ControlTeam`; the scoring runs on the server through the dispatcher. `Flush Net Dormancy` is called after every state change because the actor is dormant.

**KOTH gotchas [E]**
1. `ScoreToWin` (the read-out shows only a getter in `HillScoreTick` and no setter anywhere; the default 0 is verified against the class defaults [E]; the variable is not Blueprint-public) has no setter in the graph, so `Team Score >= 0` is true after the first tick: the round ends on the first scoring tick unless the variable is changed in the asset. The example shipped this way; a mod that copies it must set `ScoreToWin` (and make it editable).
2. On a tied hill (`==` branch) `ControlTeam = -1` is still passed to `HillScoreTick`, so GL_KOTH calls `Increment Team Score(TeamId = -1)` each tick. What the engine does with team -1 is not documented.
3. The event graph contains two orphaned `Get Team Score` calls (team 0, team 1) feeding a `Compare Int`, with no exec input: leftover prototype of a score-based win check.
4. The `Assign Hill Score Tick` call's target is the "Output_Get" of `Set HillObjectives` (an array), so the graph reader shows the target as the array pin; the real engine behavior (bind on each hill in the array, or only one) was not provable from the graph. Treat it as "bound on the hills".
5. Round state is changed with `Set Round State` from the Blueprint (`Started`, `Ended`, `Starting`); the native engine does not advance Ended -> Starting itself in these examples.

---

## 3. GL_Zombies [E]

Parent GL_Base. Own variable: `CurrentRound` (int, private, default 0). `RespawnTime` 5.0, `PlayersReqToStart` 1. Functions overridden: `PlayerSpawned`, `PlayerKilled`. Extra event: `Event On Zombie Killed(Killer, Zombie, bAutoSpawned)`.

**Zombie-specific Pavlov_GameLogic calls seen** (all on self): `Set ZBody Count(BodyCount)`, `Cleanup Zombie Bodies`, `Set Cash Per Zombie Kill(Cash)`, `Set Zombie Auto Spawn Properties(BatchTimeMin, BatchTimeMax, ZBatchSize, MaxZCount)`, `Set Zombies to Auto Spawn(TotalZombies)`, `Add Zombies to Auto Spawn(Amount) -> TotalAmountToSpawn`, `Get Zs to Auto Spawn`, `Get ZAlive Count`, `Kill All Zombies`, `Manually Spawn Zombies`, `Spawn Loot Crate(LootCrateID)`, `Set Player Team(PlayerState, TeamId)`, `Set Player Buying Enabled(PlayerState, Duration, BuyZoneMaxDistance)`, `Get Round State`.

**Events**
- `Event BeginPlay`: `Parent: BeginPlay` -> `Delay 2.5` -> `Set ZBody Count(5)`.
- `Event On Custom Game Mode Init` -> `Set Game Mode Properties`. Values differing from the KOTH ones: `bForceNoScoring` false, `CashKillReward` **0**, `bIncrementTeamScore` **true**, `RoundDuration` **600**; MaximumCash 16000, CashTeamKillPenalty 3300, bAutoRespawn false, bDynamicSpawns true, bSpawnGhostOnLogin true.
- `Event On Round State Changed` -> `Switch on EPavlovRoundState`:
  - **Starting**: `Delay 3.0` -> `Start Wait for Players Loop`.
  - **StandBy**: `Start Respawn Loop` -> `CurrentRound++` -> `Set Cash Per Zombie Kill(CurrentRound * 15)` -> `Cleanup Zombie Bodies` -> `Delay 5.0` -> `Set Round State(Started)`.
  - **Started**: `Set Zombie Auto Spawn Properties(BatchTimeMin 5.0, BatchTimeMax 7.0, ZBatchSize = Clamp(CurrentRound*3, 1, 10), MaxZCount = Clamp(CurrentRound*5, 5, 60))` -> `Set Zombies to Auto Spawn(TotalZombies = CurrentRound * 25)`. So wave n has 25n zombies, spawned in batches every 5-7 s, at most 5n (max 60) alive.
  - **Ended**: `Stop Respawn Loop` -> `Set Zombies to Auto Spawn(0)` -> `Delay 5.0` -> `Kill All Zombies` -> `Delay 2.0` -> `Post Round Clean Up` -> `Set Round State(Starting)`.
- `Event On Zombie Killed`: Branch on `Get Round State == Started` -> `Get Zs to Auto Spawn` and `Get ZAlive Count` -> `Branch (toSpawn + alive <= 0)` -> `Set Round State(Ended)` -> `Spawn Loot Crate(LootCrateID "SMG3")`. **Wave cleared = round Ended = next StandBy increments CurrentRound.** A loot crate (ID `SMG3`) drops each cleared wave.
- `Event On Player Killed` -> `Player Killed` function; if it succeeded: `Retriggerable Delay 1.0` -> Branch (`Get Alive Count <= 0` AND `Is Round State?` Started) -> `Set Round State(Ended)`. So all players dead = round ended (the same Ended path, which also bumps the round; see gotchas).
- A leftover chain (not exec-connected, among 14 unreached nodes): `Make Literal Float 3.0` -> `To String (Float)` -> `Append(A = "pv.ZombieDamage ", B = that string)` -> `Execute Console Command` [E, literals read via `inspect_graph info=pins`]. So the command text would be `pv.ZombieDamage 3.000000`: a **zombie-damage console variable named `pv.ZombieDamage`**, a leftover of experimentation that never runs. The same unreached set holds an `Add Zombies to Auto Spawn`, `Cleanup Zombie Bodies`, `Get ZAlive Count`, `Get Zs to Auto Spawn`, `Kill All Zombies`, `Manually Spawn Zombies`, `Set ZBody Count`, `Set Zombie Auto Spawn Properties`, `Set Zombies to Auto Spawn` call (palette/test nodes).

**Functions**
- `PlayerSpawned` [E, literals]: `Set L_PlayerState` -> `Set Player Team(PlayerState)` (TeamId left at its pin default: the read-out passes no value, so it is the default; probably 0, consistent with a co-op team) -> `Set Player Buying Enabled(Duration 99999.0, BuyZoneMaxDistance 999999.0)` (buy anywhere, effectively permanently) -> Branch `Actor Has Tag(PlayerState, "Revived")`: true = `Remove Item "Revived"` from Tags, `Spawn Item(Make PavlovItemSpawnParams "1911", player)` (all other fields at pin defaults), return true (a revived player only gets a 1911); false = `Spawn Item WRef(Make PavlovItemSpawnParams "de", player)` (other fields at pin defaults) -> if `bSuccessful`: `Spawn Attachments(Make PavlovAttachmentSpawnParams(AttachmentsId = ["reddot"], WeaponToAttachTo = the spawned item))`, then return true either way. **So a fresh Zombies player gets a `de` with the single attachment `reddot`**; `bAttachById` is at its default (earlier text said false; not shown in the read-out). Earlier text also listed `bDominantHand true, bSpawnWithMagazine false` for these spawns: the read-out shows only the defaults.
- `PlayerKilled`: Branch `Is Round State?` (Started) -> `Add Zombies to Auto Spawn(Amount = CurrentRound)` (a dead player makes more zombies spawn) -> true/false return.

**Zombies gotchas [E]**
1. Ended is reached from two paths (wave cleared, all players dead), and `CurrentRound` is only incremented in StandBy, so a wipe still advances the wave number; the example never resets `CurrentRound` to 0 or restarts at round 1.
2. `Spawn Item WRef` is the variant that returns the spawned actor and `bSuccessful`; `Spawn Item` does not.
3. `Set Player Team(0)` is called on every spawn, so the example is single-team.
4. The unreached console-command chain is `pv.ZombieDamage 3.000000` (see above); it never runs, so there is no live zombie-damage tuning in this example.
5. `Event On Player Killed` checks `GetAliveCount(OnlyTeam = false) <= 0` after a `Retriggerable Delay 1.0`; the delay is retriggerable, so a burst of deaths ends the round only once, 1 s after the last death.
6. Game-mode init literal [E]: `Make PavlovGameModeProperties false false false 16000 0 3300 true false 5.0 false false 60 10 true true 600` (bNoTeams false, bForceNoScoring false, CashKillReward 0, bIncrementTeamScore true, RoundDuration 600), matching the values listed above.

---

## 4. GL_GunGame [E]

Parent GL_Base; `RespawnTime` 4.0. Variables: `GGPlayerData` (Map<string, int>: SteamId -> current weapon level), `GGWeapons` (Array<name>, default order: lmga, antitank, autoshotgun, ak47, awp, p90, ar, uzi, sawedoff, smg, mp5, shotgun, kar98, de, revolver, sock, m9, 1911, taser; the last entry is the final weapon), `ShuffleWeaponOrder` (bool, default false).

- Game mode properties [E, literal]: `Make PavlovGameModeProperties true false false 0 0 0 true false 5.0 false false 5 2 true true 900`: `bNoTeams` true, MaximumCash / CashKillReward / CashTeamKillPenalty all 0, `bIncrementTeamScore` true, `RespawnMaxDelay` 5.0, `InactivityThreashold` 5, `InactivityDormantThreashold` 2, `bDynamicSpawns` true, `bSpawnGhostOnLogin` true, `RoundDuration` 900.
- Round state: Starting: `Delay 1` -> `Start Wait for Players Loop` -> `Clear` GGPlayerData -> if `ShuffleWeaponOrder` then `Shuffle(GGWeapons)`. StandBy: `Delay 5` -> `Set Round State(Started)`. Started: `Spawn and Posess Pawns` -> `Start Respawn Loop`. Ended: `Stop Respawn Loop` -> `Delay 5` -> `Kill All Alive Players` -> `Delay 2` -> `Post Round Clean Up` -> `Set Round State(Starting)`.
- `DeclareWinner(PlayerState)` (custom event): only does `Set Round State(Ended)`. The winner is passed in but not used; no announcement API is called.
- `PlayerSpawned` [E]: break the status (PlayerState, SteamId, Pawn). `Map Find(GGPlayerData, SteamId)`: found -> `L_CurrentScore` = value; not found -> `Map Add(GGPlayerData, SteamId)` (no value pin set, so the new level is the default 0). Then `Set Player Vitality(PlayerState, 100, 100, 0)`, then `Spawn Item(Make PavlovItemSpawnParams "knife", player, bDominantHand false, bSpawnInInventory true, InventorySlot 0, bSpawnInWorld false, identity Transform, bSpawnWithMagazine true)`, then `if Is Valid Index(GGWeapons, ClampScore(L_CurrentScore))` -> `Spawn Item(GGWeapons[ClampScore(level)], player, bDominantHand true, bSpawnInInventory false, slot 0, false, identity, true)`; return true (the other branch also returns true). So a spawn gives **a knife plus exactly one gun**. A `Get Player Proxy` node in the graph is unconnected.
- `PlayerKilled` (77 nodes) [E]:
  1. Guard: `Is Round State?("Started") AND Is Valid(Killer)`, else return false. `Get Pavlov Player Status(Killer)` must succeed, else return false. `Map Find(GGPlayerData, killer SteamId)` must succeed, else return false; found -> `L_KillerCurrentScore` and `L_KillerSid` are set.
  2. **Suicide / self-kill** (`Killer == victim PlayerState`): `L_KillerCurrentScore--`, `Map Add(killerSid, ClampScore(result))`, return true (no weapon spawn).
  3. **Knife kill** (`KilledByItem == "knife"`, name equality): `L_KillerCurrentScore += 2` (not clamped), then the **victim** is looked up by SteamId; if found, victim level `--` and `Map Add(victim SteamId, ClampScore(result))`. Falls through to step 5.
  4. **Gun kill:** `KilledByCorrectWeapon(KilledByItem, KillerCurrentScore)` (true only if the index is valid and `KilledByItem == GGWeapons[killerScore]`). If true: `L_KillerCurrentScore++`, then step 5 **without** demoting the victim. If false (wrong weapon): nothing changes and it jumps straight to the winner check in step 5 (which, since the level did not move, re-spawns the current level's weapon).
  5. `Map Add(GGPlayerData, killerSid, L_KillerCurrentScore)` (unclamped, so it can exceed the list), then if `killerScore > LastIndex(GGWeapons)` -> `DeclareWinner(Killer)` and return true; else `Spawn Item(GGWeapons[killerScore], Killer)` (struct defaults: dominant hand, etc.) and return true.
  So: **only knife kills demote the victim (-1) and give the killer +2; a correct-weapon gun kill gives +1 and no demotion**.
- Helpers [E]: `ClampScore(Score)` returns `Clamp(Score, 0, LastIndex(GGWeapons))`; `KilledByCorrectWeapon(KilledByItem, KillerCurrentScore)` returns false if the index is invalid, else `KilledByItem == GGWeapons[KillerCurrentScore]` (name compare).
- `GGWeapons` default order (`lmga, antitank, autoshotgun, ak47, awp, p90, ar, uzi, sawedoff, smg, mp5, shotgun, kar98, de, revolver, sock, m9, 1911, taser`) is the class default (19 entries), and `ShuffleWeaponOrder` is false. (It is a private variable; the default is only changed by editing the asset.)
- Gotchas: progress lives in a Blueprint Map keyed by SteamId, not in the engine score. `KilledByItem` is the item ID name and must equal the ID in `GGWeapons`. The map is cleared on Starting. A mismatch between the killing item and the level's weapon silently does nothing but re-spawn the current weapon.

## 5. GL_Advanced (remote config over HTTP) [E, partly]

Parent GL_Base. Variables: `PrimaryWeaponsList` (array<string>, default ak47, ar), `SecondaryWeaponsList` (default 57), `SpawnCash` 2500, `bEnableBuying` false. Functions: `RequestGameModeProperties`, `OnGameModePropertiesReceived(Request, bSuccessful)`, `RequestWeaponList`, `OnWeaponListReceived`, `MakeJsonWeaponList`, `PlayerSpawned`.

- `Event BeginPlay`: `Switch Has Authority` -> Authority: `Delay 1` -> `Is Community Server` -> if true `Request Weapon List`.
- `Event On Custom Game Mode Init`: `Is Community Server` -> true: `Request Game Mode Properties`; false: `Set Game Mode Properties` with literal defaults (bNoTeams false, MaximumCash 16000, CashKillReward 300, bIncrementTeamScore true, InactivityThreashold 60, bDynamicSpawns true, RoundDuration 900). So HTTP config is fetched only on a community server; otherwise built-in values apply.
- `RequestGameModeProperties`: `Make Http Request` (JsonUtils) -> `Set L_Request` -> `Set URL "https://raw.githubusercontent.com/Mark-Dey/PavModAPITest/master/GameModeProperties.json"` -> `Bind Event to On Response Received` (Create Event, intended for `OnGameModePropertiesReceived`) -> `Process Request`. `RequestWeaponList` is identical with URL `https://raw.githubusercontent.com/Mark-Dey/PavModAPITest/master/SpawnEquipment/PlayerLoadout.json`. [E, via `blueprint.read_graph_as_code`, which does show string literals; the earlier "not readable" claim was wrong]
- `OnWeaponListReceived(Request, bSuccessful)`: if `bSuccessful` and `Get Response as Json` valid -> `Set L_MainObj`; then four independent guarded reads (each `if field present`): `Get Array Field as Strings "PrimaryWeaponList"` -> `Set PrimaryWeaponsList`; `"SecondaryWeaponList"` -> `Set SecondaryWeaponsList`; `Get Int Field "SpawnCash"` -> `Set SpawnCash`; `Get Bool Field "BuyingEnabled"` -> `Set bEnableBuying`. JSON parse failure: `Log to Console(Get Response as String)`. HTTP failure: `Log to Console` of "({StatusCode}) Request for GameMode Props Failed". Each branch tests the getter's boolean `ReturnValue` (field present), not the value, so a present 0/false does override.
- `OnGameModePropertiesReceived(Request, bSuccessful)`: first sets `L_GameModeProperties` to the built-in default struct (same literals as the non-community branch). If successful and JSON valid: `Get Bool Field "NoTeams"` -> `Set Members in PavlovGameModeProperties(bNoTeams)`; `Get Int Field "RoundDuration"` -> `Set Members(RoundDuration)`; then `Set Game Mode Properties(L_GameModeProperties)`. Failures log the status code, and in every non-success path (bad JSON, HTTP failure) it still calls `Set Game Mode Properties` with the defaults, so the mode always initializes. Only two fields (`NoTeams`, `RoundDuration`) are remotely configurable. Three nodes (`GetResponseAsString`, `StringToJsonValueArray`, a `Get Request`) are unconnected leftovers.
- `MakeJsonWeaponList()` is an authoring helper, not called from any event: builds a JSON object with `PrimaryWeaponList` = ak47, ar, awp, lmga, mp5, p90, aug; `SecondaryWeaponList` = de, revolver; `SpawnCash` 750; `BuyingEnabled` true; `Save Json to File "Json\PlayerLoadout"` and prints success. It documents the exact JSON schema the loadout URL should serve.
- `PlayerSpawned(PlayerStatus)`: `Spawn Item` with Id = `String to Name(PrimaryWeaponsList[Random Integer(Length)])` for the player; a second `Spawn Item` from `SecondaryWeaponsList` into the inventory (`bSpawnInInventory` false, `bUseInventorySlot` true, slot = `Select(bRightHanded, 1, 0)`); `Set Player Cash(SpawnCash)`; if `bEnableBuying` -> `Set Player Buying Enabled(30 s, 1000)`; return true. The index is `Random Integer(Max = Length)`, which in Unreal returns 0..Length-1 (assumed from engine behavior, not verified here); an empty list would give an invalid index, so the lists must be non-empty.
- Round state: Starting: `Delay 1` -> `Start Wait for Players Loop`. StandBy: `Delay 5` -> `Set Round State(Started)`. Started: `Delay 1` -> `Spawn and Posess Pawns` -> `Start Respawn Loop`. Ended: `Stop Respawn Loop` -> `Delay 5` -> `Get Game Mode` -> `Cast To GameMode` -> `End Match` (engine call; this example ends the match instead of looping to Starting).

## 6. GL_SingleRespawn [E]

Parent GL_Base. Public variables: `RoundDuration` 900, `StartingCashPerRound` 4500, `TeamBased?` false; `PlayersReqToStart` overridden to 0.
- Game mode properties: `bNoTeams` is wired directly to the `TeamBased?` variable. That looks inverted (TeamBased? = true would set bNoTeams = true); treat it as a bug in the example. `RoundDuration` = variable, `InactivityThreashold` 30, `bDynamicSpawns` false, CashKillReward 300, bIncrementTeamScore true.
- Round state: Starting: `Delay 1` -> `Start Wait for Players Loop`. StandBy: `Delay 1` -> `Set Everyone Cash(StartingCashPerRound)` -> `Set Movement Disabled(true)` -> `Spawn and Posess Pawns` -> `Delay 5` -> `Set Round State(Started)`. Started: `Set Movement Disabled(false)`. Ended: `Delay 3` -> `Set Round State(Starting)`. There is no `Start Respawn Loop`: dying means no respawn that round.
- `Event On Player Killed`: `Parent: On Player Killed` -> if `Is Round State?` (Started): `Retriggerable Delay 1.0` -> Branch on `Select(TeamBased?, ...)` [E, literals]: **TeamBased? true** -> `GetAliveCount(OnlyTeam true, 0) <= 0 OR GetAliveCount(true, 1) <= 0` (one team wiped); **false** -> `GetAliveCount(false) <= 1` (last player standing) -> `Set Round State(Ended)`. Note it calls the *parent* `On Player Killed` event, which in GL_Base calls the (empty) `PlayerKilled` override.
- Game-mode init literal [E]: `Make PavlovGameModeProperties TeamBased? false false 16000 300 3300 true false 5.0 false false 30 10 false true RoundDuration` (first argument is the `TeamBased?` variable: see the inversion note above; `bDynamicSpawns` false, `bSpawnGhostOnLogin` true).
- `PlayerSpawned(PlayerStatus)` [E]: `Set Player Vitality(PlayerState, 100)` (other vitality arguments at defaults) -> `Spawn Item("knife", player, bDominantHand false, bSpawnInInventory true)` -> `Spawn Item("m9", player)` (all other fields at pin defaults) -> `Set Player Buying Enabled(PlayerState, 15.0 s, 750.0)` -> return true. So each player spawns with a knife and an `m9` and a 15-second, 750-unit buy window; cash comes from `Set Everyone Cash(StartingCashPerRound)` in StandBy (`StartingCashPerRound` default 4500).

## 7. GL_FobExample [E]

Parent GL_Base. Variable `FOBs` (Map<int TeamId, S_FobInfo>; `S_FobInfo` holds one array of FOB items). Uses the custom item `ModItem_FOB`. Functions: `GetRespawnFob(TeamID) -> Found, SpawnLocation`, `FobDeployed(FobItem)`, `FobDestroyed(FobItem, TeamId)` (empty), `PlayerSpawned`.
- `PlayerSpawned`: `Spawn Item(Id "FOB")` (default params), then `Spawn Item(Id "57", bSpawnInInventory false, bUseInventorySlot true, slot 1)`; return true. So every spawn gives the FOB item and a pistol in inventory slot 1.
- `OnCustomGameModeInit`: `Set Game Mode Properties(Make PavlovGameModeProperties false false true 16000 300 3300 true false 5.0 false false 60 10 false true 900)` (positional literal values; third bool is true here, `bDynamicSpawns` false). `EventTick` and `EventBeginPlay` exist but are empty.
- Round state (differs slightly from the others): Starting: `Delay 3` -> `Start Wait for Players Loop`. StandBy: `Spawn and Posess Pawns` -> `Delay 5` -> `Set Round State(Started)`. Started: `Start Respawn Loop` only. Ended: `Stop Respawn Loop` -> `Delay 5` -> `Kill All Alive Players` -> `Delay 2` -> `Post Round Clean Up` -> `Set Round State(Starting)` (this one loops back, unlike Deathmatch/Advanced which call End Match).
- Overrides `Event Respawn Loop Body`: For Each over `Get Players` -> `Get Pavlov Player Status` -> dead and `DeadTime >= RespawnTime` -> `Get Respawn Fob(TeamId)`; if found: `Spawn(Controller, To Transform(Vector = SpawnLocation))`; else the normal `Get Spawn Transform` + `Spawn`.
- `FobDeployed`: `Is Valid(FobItem)` -> `Find` `FOBs[FobTeamID]` -> `Add Unique(FobItem)` into that team's array, or `Make S_FobInfo` and `Add` to the map.
- `GetRespawnFob`: `Find` the team's entry, `Length > 0`, `Shuffle`, then For Each With Break: `Is Valid`, `Is Fob Safe` (method on the FOB item), `Get Distance To`; the first safe fob wins and its location is returned.
- Details: in `GetRespawnFob` a `Get Distance To` node is present but unconnected (not used, so the first safe FOB after shuffling wins, not the nearest). If no FOB or none safe, it returns `Found=false` and `(0,0,0)`; the respawn loop then falls back to the normal `Get Spawn Transform`. `FobDeployed` ends with `Map Add(TeamId, Make S_FobInfo(array))`; `Is Fob Safe` and `Get Fob Team ID` are methods on `ModItem_FOB`.
- Respawn loop body gate: `bDead AND DeadTime >= GetRespawnTime` (from `GameLogicSettings`).

## 8. GL_Deathmatch / GL_TeamDeathmatch [E]
- `GL_Deathmatch`: derives GL_Base, public `bNoTeams` default true. `OnCustomGameModeInit`: `Set Game Mode Properties(Make ... bNoTeams(variable) false false 16000 300 3300 true false 5.0 false false 60 10 true true 900)` (positional literals; the first is the `bNoTeams` variable). Round state: Starting: `Delay 1` -> `Start Wait for Players Loop`. StandBy: `Delay 5` -> `Set Round State(Started)`. Started: `Delay 1` -> `Spawn and Posess Pawns` -> `Start Respawn Loop`. Ended: `Stop Respawn Loop` -> `Delay 5` -> `Get Game Mode` -> `Cast To GameMode` -> `End Match`. A second chain (`Kill All Alive Players` -> `Delay` -> `Post Round Clean Up` -> `Set Round State`) exists in the graph but is not wired from any event (dead code left from a looping variant).
- `PlayerSpawned(PlayerStatus)`: `Break PavlovPlayerStatus`; `Set Player Buying Enabled(60 s, 1000)`; `Spawn Item` primary weapon = `Select(TeamId == 0, "ak47", "ar")` (extra positional params after the player: true, false, 0, false, a zero-transform string, true; field names not shown by the tool, see the `PavlovItemSpawnParams` struct in doc 19); `Spawn Item(Id "knife", bSpawnInInventory false, bUseInventorySlot true, slot Select(bRightHanded,1,0))`; `Spawn Item WRef` sidearm = `Select(TeamId == 0, "sock", "57")` into the opposite-hand slot; if it succeeded `Spawn Attachments(["supp_pistol"], WeaponToAttachTo = item)`; return true. So team 0 gets `ak47` and `sock`, team 1 gets `ar` and `57`, both get a knife and a suppressor (`supp_pistol`) on the sidearm. In free-for-all (`bNoTeams`) all players are on team 0, hence all get ak47 + sock.
- `GL_TeamDeathmatch`: derives GL_Deathmatch and overrides only the default `bNoTeams = false`; its event graph has empty `EventBeginPlay` and `EventTick` stubs. It is the minimal example of changing one default to change the mode.

## Cross-cutting patterns confirmed from the graphs [E]
1. One round loop everywhere: Starting (Delay, `Start Wait for Players Loop`) -> StandBy (`Spawn and Posess Pawns`, freeze, 5 s delay) -> `Set Round State(Started)` -> Ended (`Stop Respawn Loop`, `Kill All Alive Players`, `Post Round Clean Up`) -> `Set Round State(Starting)`. The logic Blueprint calls `Set Round State` itself; nothing in these graphs relies on the engine advancing states.
2. Authority: BeginPlay work uses `Switch Has Authority` (KOTH, Advanced).
3. Scoring: `Increment Team Score` and `Increment Player Score` exist but there is no "set"; reset by adding the negative. GunGame keeps its own map.
4. Loadouts: `Spawn Item` with `PavlovItemSpawnParams`; `Id` is the item ID name (ar, ak47, knife, m9, de, 1911); `bSpawnInInventory` plus `InventorySlot` for holstered items; `Spawn Item WRef` returns the actor so `Spawn Attachments` can follow.
5. Revive: the PlayerState carries tag `Revived`; spawn code checks it, removes it, and gives a reduced loadout.
6. Countdowns are plain engine `Delay` nodes inside event handlers.

## Variable defaults, all game-logic examples [E, class defaults]
| Blueprint | Own variable defaults | `RespawnTime` | `PlayersReqToStart` |
|---|---|---|---|
| GL_Base | (none beyond these two; `RespawnLoop_Handle` timer) | **5.0** | **1** |
| GL_Deathmatch | `bNoTeams` **true** | 5.0 | 1 |
| GL_TeamDeathmatch | `bNoTeams` **false** (inherited, overridden) | 5.0 | 1 |
| GL_KOTH | `ScoreToWin` **0** (confirmed again; private), `HillObjectives` empty, `ActiveObjective` None | **7.0** | 1 |
| GL_Zombies | `CurrentRound` 0 | 5.0 | 1 |
| GL_GunGame | `GGWeapons` (19 names, order above), `ShuffleWeaponOrder` false, `GGPlayerData` empty | **4.0** | 1 |
| GL_SingleRespawn | `RoundDuration` **900**, `StartingCashPerRound` **4500**, `TeamBased?` **false** | 5.0 | **0** |
| GL_Advanced | `PrimaryWeaponsList` (`ak47`, `ar`), `SecondaryWeaponsList` (`57`), `SpawnCash` **2500**, `bEnableBuying` **false** | 5.0 | 1 |
| GL_FobExample | `FOBs` empty map | 5.0 | 1 |
| BP_HillObjective | `IsActive` false, `ControlTeam` -1, `ObjectiveTickRate` **1.0** | n/a | n/a |

`GL_Zombies` and the other modes show 5.0 as the `GL_Base` default; the per-mode values above are overrides stored in each class. Because `GL_SingleRespawn.TeamBased?` defaults to false and is wired straight into `bNoTeams`, that mode runs with `bNoTeams = false` (teams on) by default, i.e. the apparent inversion is invisible with default settings but flips if a mapper sets `TeamBased?` to true.

- The push-mode, vehicle, mine, knife/bandage and repair-tool Blueprints are not GL_* assets and are covered in [example-graphs-items-push-vehicles.md](example-graphs-items-push-vehicles.md).

## What could not be read
- Comment text.
- The target of each `Create Event` node (for example GL_Base's `StartRespawnLoop` timer); inferred from names and signatures.
- `Make Pavlov Game Mode Properties` and `Make Pavlov Item Spawn Params` values are listed positionally (order at the top); unlisted trailing fields were not shown.
- Native function bodies.
