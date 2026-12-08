# Mods, libraries and tutorials worth knowing

Public Shack-compatible packs, community tools and video tutorials found on mod.io, pavlovwiki and YouTube on 2026-11-19. Download counts and versions are from that date; contents were not opened or tested. **Dependencies run code on your server**, so [audit them](../getting-started/mods-dependencies-and-servers.md#security-a-dependency-runs-code-on-your-server-v).

## Official asset packs (Quest builds)
- [Vankrupt Doors Pack](https://mod.io/g/pavlov/m/doorspack): door props.
- [Vankrupt Interiors and Outdoor Pack](https://mod.io/g/pavlov/m/vankrupt-interiors-and-outdoor-pack2).

## Source plugins
Download with **Window → Pavlov Workshop → Download Source Plugin → Add To Project**, then restart.

| Mod | Offers |
|---|---|
| [DarkAt26](https://mod.io/g/pavlov/m/darkat26) | Bipod and zoom components, function library |
| [Kori Utils](https://mod.io/g/pavlov/m/kori-core) | Nametag, scoreboard, killfeed and player-speed helpers. Includes an unrenamed copy of DarkAt26's library, so using both can conflict |
| [LCAM Permissions Manager](https://mod.io/g/pavlov/m/lcam-permissions-manager-source) | Permissions |
| [SCI Mod Source](https://mod.io/g/pavlov/m/sci) | Large function library and interactive systems |

More: [source plugin list](../native-api/modio-api/source-plugins.md).

## Role systems
On Shack, public role frameworks extend the stock TTT mode ([CGNik's](https://mod.io/g/pavlov/m/cgniks-ttt-roles), [PlaysVR's](https://mod.io/g/pavlov/m/playsvrs-ttt-roles)). Other asymmetric modes need their own GameLogic.

## Old community tools
pavlovwiki's [Community_Modkit_Tools](https://pavlovwiki.com/index.php?title=Community_Modkit_Tools&action=raw) (spawners, advanced movement, shops, push and bomb-spot packs) are marked **UE 4.21 only**. [Community_Gamemodes](https://pavlovwiki.com/index.php?title=Community_Gamemodes&action=raw) lists game modes.

## Typical sizes
In the mod.io index of 2026-11-10 the median content mod was 0.4 MB; the largest Quest content packs seen were about 260 MB ([Blood and Iron Assets](https://mod.io/g/pavlov/m/modification)) and 200 MB ([Zombies_PropMeshes](https://mod.io/g/pavlov/m/zombies-propmeshes)). Splitting a small map from a large content pack lets you update logic without a big re-download.

## Videos
Indexed with notes in [sources and videos](sources-and-video-index.md). Additional ones:

| Topic | Video |
|---|---|
| "Modkit Tutorials" series, 2025–26: custom game mode, scoreboard, ban system, wrist menu, economy, fly tool, fixes | [Pt. 2](https://www.youtube.com/watch?v=l07dlmnvQG4), [3](https://www.youtube.com/watch?v=XXz7yv9OIFY), [4](https://www.youtube.com/watch?v=nul36x-gPRk), [5](https://www.youtube.com/watch?v=vuOMaY9G9KQ), [6](https://www.youtube.com/watch?v=yojmhUMP3YQ), [7](https://www.youtube.com/watch?v=0Frywq9assc), [8](https://www.youtube.com/watch?v=Jw6Bnzdvkk8) |
| Same series: [pathfinding AI](https://www.youtube.com/watch?v=bvfHtrbH4Ao), [camera system](https://www.youtube.com/watch?v=b2DugtGIzCw) | [Summarised](../scripting/networking-and-gameplay-patterns.md#ai-characters-and-cameras) |
| Beginner Shack map (2025, 2026) | [TheBlueBanana](https://www.youtube.com/watch?v=OzOJ2KGEE64), [Pijen Hub](https://www.youtube.com/watch?v=Jmm4e_I0AKs) |
| Basic map; CS:GO map porting; item spawner; geometry tips | [8t0_CakWzio](https://www.youtube.com/watch?v=8t0_CakWzio), [k14H89N_vrk](https://www.youtube.com/watch?v=k14H89N_vrk), [0xSr-5iuq44](https://www.youtube.com/watch?v=0xSr-5iuq44), [CnhYGGZeeWg](https://www.youtube.com/watch?v=CnhYGGZeeWg) |
| Skins and helmets | [gakaga](https://www.youtube.com/watch?v=9S_ckWbUfXc), [Waxylotl](https://www.youtube.com/watch?v=USFE7cdQUf0) |
| Keycard door (MaJerati, 2026) | [9PrRyTpZhPk](https://www.youtube.com/watch?v=9PrRyTpZhPk) |

Beginner videos often use large custom textures and non-Shack materials: fine for getting a map to load, poor for Quest performance.
