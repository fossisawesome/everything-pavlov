# Community example: damage-over-time volume

`DamageVolumeExample.zip` was shared by a community member in the Pavlov Discord `#shack-modding` on 2025-10-06. The notes below come from the asset files' names and tooltips [E]; the graphs were not opened and it was not tested in game [?].

## Assets
| Asset | Role |
|---|---|
| `DOT_Volume` | Placeable actor with a box (overlap events on, `PawnBlock` profile) that reacts to a `PavlovPawn` entering or leaving |
| `DOT_CMP` | Component added to the pawn; applies damage on a timer |

## Parameters on `DOT_Volume`
| Parameter | Meaning |
|---|---|
| Damage Amount | Damage per hit |
| Damage Interval | Time between hits |
| Start Immediately | Hit on entry; otherwise wait one interval |
| Damage ID | Damage source. Volumes with the same ID do not stack; different IDs both apply |
| Immunity tags | Pawns with a matching tag take no damage |

## Behaviour
1. On overlap: cast to `PavlovPawn`, skip immune pawns, and add a `DOT_CMP` for this Damage ID if there is none.
2. `DOT_CMP` calls **Apply Damage** every interval.
3. On end overlap, damage stops only if the pawn is in no other volume with the same ID. The component also removes itself when the pawn is killed.

## Installing
Add the assets to a project content folder, move them into your mod folder **in the editor**, then Fix Up Redirectors.

## One report
A user said the volume did nothing after upload and guessed the pawn's centre must be inside it. Unconfirmed. If it does not trigger, make it larger than the walkable area and check collision and **Generate Overlap Events** on both sides.
