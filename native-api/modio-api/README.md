# mod.io API quick reference

Pavlov VR on mod.io: game id **3959**. Base URL `https://api.mod.io/v1`. [Official docs](https://docs.mod.io).

## Authentication
Public data needs a free API key from https://mod.io/me/access, passed as `api_key=<key>`. Keep it out of your repository and logs.

## Endpoints (used 2026-11-10)
| Endpoint | Returns |
|---|---|
| `GET /games?name_id=pavlov` | Game details; mods are tagged Map, Mod or GameMode |
| `GET /games/3959/guides` | Guides, including HTML body |
| `GET /games/3959/guides/{id}/comments` | Guide comments |
| `GET /games/3959/mods` | Mods; filter with `tags=`, search `_q=`, sort `_sort=-downloads_total` |
| `GET /games/3959/mods/{id}/dependencies` | Dependencies |
| `GET /games/3959/mods/{id}/comments` | Mod comments |

Paginate with `_limit` (max 100) and `_offset`; totals are in `result_total`.

- A mod's UGC id is `UGC` plus its mod id.
- Platforms: `windows`, `linux` (PC client and server), `oculus` (Shack client), `mac` (Shack server).

Saved copies: [guides](../../community-and-modio/guide-index.md), [source plugins](source-plugins.md).
