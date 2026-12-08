# Mods, dependencies and community servers

Making and sharing mods, and configuring a dedicated server. Mod types and dependency rules: [architecture](architecture-and-concepts.md#mod-types-modkit-30-v).

## Creating a mod [V]
Source: mod.io "Modkit 3.0 FAQ and Best Practices".

- **Content mod:** Create Mod (type Mod) → add a `Pavlov_ModInitializer` → set it in the definition → add content → upload.
- **Gamemode:** Create Mod (type Gamemode) → make a `Pavlov_GameLogic` (leave its definition blank) with your own proxy and global info classes → assign it in the definition → upload. It cannot load on a map with **Custom** ticked.

### Sharing assets between mods
1. Create a Mod and put the shared assets in it.
2. Create the Map and place those assets in its level.
3. Upload the mod, then the map.
4. Set the mod public, add it as a dependency on the map's mod.io page, then set the map public.

This keeps map re-uploads small.

## Dedicated server (`Game.ini`) [V]
Source: pavlovwiki `Setting_up_a_dedicated_server`. **Server binaries are Linux only.**

Install with SteamCMD app **622970**, branch `-beta shack` (live) or `-beta shack_beta` (release candidate).

Path: `/home/steam/pavlovserver/Pavlov/Saved/Config/LinuxServer/Game.ini`

```ini
[/Script/Pavlov.DedicatedServer]
bEnabled=true
ServerName="..."          ; about 35 characters; the profanity filter may hide a server
ServerKey=<your key>      ; required since Update 31, see below
MaxPlayers=10             ; Shack: 10 or fewer recommended, maximum 24
bSecured=true
bCustomServer=true        ; needed for the modding save/HTTP functions and writing the blacklist
bEnableBots=false
bCompetitive=false        ; Search and Destroy only
bWhitelist=false
RefreshListTime=120
LimitedAmmoType=0
TickRate=90               ; leave as is
TimeLimit=60
AFKTimeLimit=300
Password=0000
BalanceTableURL="vankruptgames/BalancingTable/main"
MapRotation=(MapId="UGC1758245796", GameMode="GUN")
MapRotation=(MapId="datacenter", GameMode="SND")
MapRotation=(MapId="UGC3249319", GameMode="UGC3262731")   ; custom Gamemode mod
AdditionalMods=UGC3462586                                  ; content mod loaded on every map
```

- **Server key:** generate it at https://api-key.vankrupt.net/ with your own game account (Quest: in-game username and 6-digit PIN) and add it as `ServerKey=`. The wiki's parameter list still calls it `ApiKey`. The server's host account is responsible for the server, so do not give your key to someone else's host.
- A map or mod id is its mod.io resource id prefixed with `UGC`. Gamemodes **cannot** go in `AdditionalMods`.
- Shack maps: create `Saved/maps`; rotating to a map (RCON or `Game.ini`) downloads it. The mod must be published for the Mac and Oculus platforms.
- `mods.txt`, `blacklist.txt` and `whitelist.txt` also live in `Saved/Config`.
- Default ports: 7777 (game), 8177, 9100 (RCON). Community Docker image: https://github.com/XavierSJC/pavlov-vr-server. Hosts named by the wiki: Arctic VR, Horde (Shack).
- Hardware (wiki): about 2 GB RAM for 10 players, 4 GB for 24 with content mods; the server is effectively single-threaded.
- Replays: `bRecordReplays=true`. What `bSecured` does for Quest since the 2026 anti-cheat is unknown [?].
- Multiple instances, competitive mode (`-COMPETITIVE=1`), systemd supervision and auto-update scripts: see the wiki page.

## RCON commands for mod testing [V]
- `UGCAddMod UGC<id>`, `UGCRemoveMod`, `UGCClearModList`, `UGCModList` (the map must rotate to apply changes).
- `SwitchMap <map> <mode>`, for example `SwitchMap UGC3247570 UGC3267976` (map plus custom Gamemode).
- `ItemList`, `GiveItem`, `SetPlayerSkin`.

Full list: [IDs, RCON and game modes](../servers-and-rcon/reference-ids-rcon-and-gamemodes.md).

## Security: a dependency runs code on your server [V]
In July 2026 a popular "[MOD] Tools" mod was found to contain a paid backdoor (ban, kick and fly for non-staff), and the author's mods were made private on 24 July 2026. A map that depends on it can fail to load (players land in `Datacenter`), so remove the dependency. A "Tools Blocker" mod was published as a mitigation. Audit your dependencies.
