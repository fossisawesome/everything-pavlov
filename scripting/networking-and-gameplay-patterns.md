# Networking and gameplay patterns (UE 5.1 Blueprint)

Multiplayer, client-side effects and common gameplay building blocks for Blueprint-only mods on Quest clients and Pavlov dedicated servers. Researched 2026-11-19 from Epic documentation and forum reports. **None of this was tested on a headset.**

Source weight: unmarked facts come from Epic UE 5.1 pages; **(current docs)** means no 5.1 page exists; **(report)** means a forum post, issue or search summary; **Recommendation** is advice built on the facts, not a source.

## Replication

### RPCs ([Epic](https://dev.epicgames.com/documentation/unreal-engine/rpcs-in-unreal-engine?application_version=5.1))
- Custom events become RPCs through their Replication setting: **Run on Server**, **Run on Owning Client**, **Multicast**. The actor must replicate.

| Called by | Multicast | Server RPC | Owning-client RPC |
|---|---|---|---|
| Server | server and all clients | server | the owning client (server if no client owns it) |
| Client | that client only | server **only if that client owns the actor**, else **dropped** | that client only |

- So a placed, unowned door or button **cannot** receive a Server RPC from a player. Either route the request through something the player owns (pawn, controller, proxy), or detect the interaction on the server (overlap or trace, then Switch Has Authority) with no RPC at all.
- A multicast replicates at most twice per actor net update.
- RPCs are unreliable unless **Reliable** is ticked. Too many reliable calls overflow the queue and **disconnect players**.

### State belongs in variables
- Epic prefers **RepNotify** over RPCs. Late joiners and players who regain relevancy receive replicated variables but never a multicast that already fired. Use multicasts only for one-off cosmetic events.
- In Blueprint, setting a RepNotify variable also runs OnRep on the server. Changing array elements or passing the variable by reference does not fire it. (report)
- Replication converges but may skip intermediate values (100 → 200 → 300 can arrive as 300). Replicate a final state or a counter.
- Meshes, materials, AnimBPs, particles, sounds and physics do not replicate: replicate the variables that drive them.

### Update rate, relevancy, priority
- `NetUpdateFrequency` examples from Epic: player characters 10 Hz, slow AI 5 Hz, background actors 2 Hz.
- Adaptive update frequency is off by default (`net.UseAdaptiveNetUpdateFrequency 1`, a server setting a mod does not control).
- Relevancy, in order: always relevant / owned by or instigated by the viewer; use owner relevancy; only relevant to owner; attached to a skeleton (follow the base); **hidden with a non-colliding root → not relevant**; distance (`NetCullDistanceSquared`).
- Net Priority is a ratio. Defaults: Actor 1.0, Pawn 3.0, PlayerController 3.0.

### Dormancy (current docs)
Dormant actors are skipped by replication, which Epic says can save milliseconds of server CPU when many actors rarely change.

| State | Use |
|---|---|
| `DORM_Never`, `DORM_Awake` | Not dormant |
| `DORM_Initial` | **Actors placed in the map only**. Never set it again after waking |
| `DORM_DormantAll` | Dormant on all connections (use for spawned actors) |
| `DORM_DormantPartial` | Not recommended |

- Wake **before** changing replicated properties: **Flush Net Dormancy** or **Force Net Update** (both exist as 5.1 Blueprint nodes, as does Set Net Dormancy).
- Setting a replicated variable in an Actor Blueprint flushes automatically; in an ActorComponent it does not (unconfirmed for 5.1; flushing explicitly is safe).
- Debugging: `net.DormancyValidate`, `LogNetDormancy`.
- **Replication Graph** needs C++ and engine config, so it is not available to mods.

### Recommendation: many doors
- Replicates on, **Replicate Movement off**, Net Update Frequency about 1–2, cull distance sized to the area.
- One replicated `DoorState` with RepNotify that plays the Timeline locally on every machine.
- `DORM_Initial`; the server calls Force Net Update, then sets the variable.
- No Tick and no per-door timers.

For private data (only the owner should see it), use a replication condition such as Owner Only on a client-owned actor (verify the dropdown in the editor [?]), or an owning-client RPC.

## Client-side visibility
- **`bHidden` replicates.** A client's `Set Actor Hidden In Game` on a replicated actor can be overwritten by the server ([UE-149710](https://issues.unrealengine.com/issue/UE-149710)), and a server-hidden actor with a non-colliding root stops being relevant.
- **Recommendation:** on replicated actors, hide **components** (Set Visibility) on the local client. Actor-level hiding is fine for non-replicated decor.
- For zone hiding, trigger on overlaps gated by "is this the locally controlled pawn", and skip the dedicated server with Is Dedicated Server. Do **not** gate on "not Has Authority": a non-replicated placed trigger has authority on every client.
- Tag zone actors and collect them into arrays once at BeginPlay.
- **Owner No See / Only Owner See** work per client by ownership (report).

## Tick, timers, pooling
- Tick order: `TG_PrePhysics`, `TG_DuringPhysics`, `TG_PostPhysics`, latent actions and timers, camera update, `TG_PostUpdateWork`. Use the last for effects that follow the final camera or hand pose.
- Timers are cancelled when their object is destroyed; setting a timer on the same handle replaces it; a rate of 0 clears it.
- **Recommendation:** timers or events for logic; a server-owned end time replicated for countdowns, with clients computing the remainder from Get Server World Time Seconds; disable Tick on idle actors.
- **Pooling:** pre-spawn cosmetic, non-replicated actors and reuse them. Pavlov pools its own shells.

## Visual effects without post-processing
Quest runs without mobile HDR, so full-screen and lighting effects must be geometry and materials. See also [Modkit limits and workarounds](../quest-and-performance/modkit-limits-and-workarounds.md).

- **Material Parameter Collections:** the cheapest global driver. A material can use at most **two**; each holds 1024 scalars and 1024 vectors. Changing the parameter count recompiles referencing materials; renaming a parameter breaks Blueprints that use it. ([Epic](https://dev.epicgames.com/documentation/unreal-engine/using-material-parameter-collections-in-unreal-engine?application_version=5.1))
- **Blink, flash, blackout:** `Start Camera Fade` needs mobile HDR (report). Options:
  - a global "darkness" scalar in an MPC read by your master materials (no extra overdraw);
  - a small inverted sphere or quad parented to the camera: unlit translucent, Disable Depth Test, opacity from one scalar, hidden when invisible. It costs a full-screen translucent pass per eye while shown, and one report saw frame rate halve (older engine).
- **Outlines (inverted hull):** a slightly larger copy of the mesh with flipped normals (made in Blender) and a one-sided unlit emissive material, or a World Position Offset push along normals. One extra draw call per outlined mesh. Untested.
- **Glow:** an additive camera-facing quad. Translucent Material Billboards reportedly vanish at some angles on mobile; a plane with a camera-facing material is safer.
- **Fake shadows:** a radial-gradient plane under characters (deferred decals do not exist here), or a flattened planar copy on flat floors.
- **Dither fades** show artefacts with forward MSAA (reports). Test first, or swap to a translucent instance during the fade.
- **Render targets:** `Draw Material to Render Target` re-binds the target on every call; batch with Begin/End Draw Canvas to Render Target. Scene captures render the scene again and are not usable for scopes on Quest.

## Line of sight ("is anyone looking?")
Do this on the **server**. `Was Actor Recently Rendered` is not a visibility test: it follows the frustum, returns true behind walls, and a dedicated server renders nothing.

Recommendation:
1. Run on a timer (about 0.1 s), not Tick.
2. For each player, compare `Dot(Normalize(Target - Head), Forward)` with the cosine of the half view angle plus a generous margin.
3. If inside, line trace from the head to a few points on the target; any clear trace means seen.

Reading each player's head pose on the server through Pavlov's API is unconfirmed [?].

## AI and animation
- AI controllers and Behavior Trees run only on the server.
- A door that blocks pathing needs a dynamic navmesh or a nav modifier. One report found dynamic navmesh not rebuilding on packaged dedicated servers, so a static navmesh plus a server-side door check is safer. Whether Pavlov servers build navigation for mod maps is untested [?].
- Animation: enable **Update Rate Optimizations** (15 Hz or lower at distance), fixed skeletal bounds, Fast Path in Anim Graphs, no Blueprint anim notifies. ([Epic](https://dev.epicgames.com/documentation/unreal-engine/animation-optimization-in-unreal-engine?application_version=5.1))
- On a dedicated server, skeletal meshes stop animating by default. Change **Visibility Based Anim Tick Option** only if hit detection or notifies need bones. (report)

## Audio
- **Sound Concurrency** assets cap voices: Max Count, Limit to Owner, Retrigger Time, ducking, and resolution rules (Prevent New, Stop Oldest, Stop Farthest…, Stop Lowest Priority…, Stop Quietest). ([Epic](https://dev.epicgames.com/documentation/unreal-engine/sound-concurrency-reference-guide?application_version=5.1))
- The reverb submix is disabled on Android (`au.DisableReverbSubmix=1`): bake reverb into the clips.
- Attenuation occlusion traces are available (`bEnableOcclusion`); no 5.1 cost figure was found.

## World-space UI
Widget Components: raise **Redraw Time** (0 redraws every frame) to 0.1–0.5 s, use Manually Redraw for static panels, avoid Draw at Desired Size.

## Streaming and procedural layouts
- `Load Stream Level` / `Unload Stream Level` work from a trigger; the sublevel must be listed in the Levels window.
- `Load Level Instance (by Name)` can place several copies of a level at runtime. Use the full package path, and give each instance the **same Optional Level Name Override on server and clients**. Load on the server first; replicate the room list so late joiners can rebuild.
- Editor **Level Instances** do not stream outside World Partition; **Packed Level Blueprints** merge static meshes into one efficient actor.
- Alternative: spawn replicated room Blueprints from the server. Simpler to network, but baked lighting cannot follow them and precomputed visibility ignores them.
- Whether a Pavlov mod can stream its own sublevels on Shack is **unknown** [?]. Prototype on a hosted server before relying on it.

## AI characters and cameras
From two community tutorials ([AI](https://www.youtube.com/watch?v=bvfHtrbH4Ao), [camera](https://www.youtube.com/watch?v=b2DugtGIzCw)) [D].

**Chasing AI:** use a **Character** parent (capsule, mesh and movement included) with Replicates and Replicate Movement on. On the server, find the nearest living player, get points with **Find Path to Location Synchronously**, and walk them with **AI MoveTo** so the Anim Blueprint sees a velocity. Point 0 is the AI's own position. Apply damage when close, with a cooldown.

**Camera views:** a non-replicated actor with a Camera (**Lock to HMD off**) and **Set View Target with Blend** on the local player controller; switch back to the pawn to exit. Show overlays with a world-space Widget component: a viewport widget showed in only one eye in VR.
