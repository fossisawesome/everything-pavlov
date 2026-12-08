# Custom guns, items, attachments and skins

Overview and everything that is not the gun walkthrough. Registration APIs: [Pavlov API](../scripting/pavlov-api-verified-from-editor.md); gun properties: [gun and item properties](../scripting/pavlov-gun-and-item-properties.md).

## Custom guns, in order
1. [Rig the mesh](rigging-guns.md).
2. [Build and register the gun](building-a-gun.md).
3. [Add LODs and hand poses](gun-lods-and-hand-poses.md).

Start from the kit's `PavExamples` (AK47 is the simplest). Other guides: [bolt-action rifles](../community-and-modio/guides/how-to-create-your-own-better-bolt-action-rifles.md).

## Custom items
Concepts from an older (UE4-era) [video guide](../community-and-modio/video-notes/custom-items-overview.md) that still match the kit's `ModItem_*` examples:
- Make a child of `Pavlov_CustomItem` in your mod.
- Set pickup offset and rotation, hold animation, inventory offset and slot rules.
- Override `OnUse`, `Un Use`, `On Pickup`, `On Drop`, `Can Pick Up Item`.
- Collision: Grabbable object type, block WorldStatic, overlap WorldDynamic, overlap events on.
- Replicate state with a Run-on-Server event and a **RepNotify** variable.
- Register in a data table with row struct `CustomItemData` (row name = item ID, column `CustomItemClass`) and spawn by ID.

## Attachments and grenades [V]
Subclass `CustomSightBase`, `CustomCantedBase`, `CustomGripBase`, `CustomSuppressorBase`, `CustomBayonetBase` or `CustomGrenadeBase`. Kit examples include a red dot, a scope with `ZeroingTableExample`, canted sight, vertical grip, suppressor, bayonet and grenades.

In game (wiki): hold the gun level in front of your chest to remove attachments; a rifle laser and flashlight cannot be combined; zeroing is red dot 25 m, holo 35 m, ACOG 75 m, 8× 100 m.

## Changing stock guns
A Mod Initializer can edit existing guns' stats ([video](https://www.youtube.com/watch?v=0eJ1j0JRF2Y)). Servers can use a balance table: `BalanceTableURL="vankruptgames/BalancingTable/main"` ([repository](https://github.com/vankruptgames/BalancingTable)).

## Texture sizes [V]
The Android profile caps the Weapon group at 2048 and WeaponNormalMap at 1024. 1024 colour and normal is a sensible gun budget; keep other items and props at 512.
- UV packing matters as much as resolution: automatic unwraps can use only about a quarter of the texture. Repack, shrink hidden faces, and stack mirrored parts.
- Packed masks (G = roughness, B = metallic): import with Masks compression, sRGB off.

## Skins
- **Gun skins:** paint in Substance Painter, Quixel Mixer or Blender using the community bake maps; see [SmallDvrkOne's skin system](../community-and-modio/guides/how-to-do-custom-weapon-skins.md). A grey checkerboard means the material lacks **Used with Skeletal Mesh**. Some guns (AK12, AK47) have two materials. Ship skins as content mods; never edit the game client.
- **Player skins:** rig to the UE4 Mannequin skeleton and register them ([proxies and Mod Initializer](../scripting/gamelogic-proxies-and-modinitializer.md)). Editing the default skin breaks when gore triggers.
- Skin and weapon boxes: [video](https://www.youtube.com/watch?v=Tti273LnaHc).

## Level audio
From [MaJerati's video](https://www.youtube.com/watch?v=SehhU3-X5fM) **[D]**:
- UE 5.1 imports **WAV**; convert MP3 or OGG first. Corrupt audio is a known cause of "Failed to Package for Android".
- Ambience: drag the wave into the level and tick **Looping**.
- Positional sound: make a **Sound Cue** with a looping Wave Player and place it.
- Attenuation: override per sound, or share a **Sound Attenuation** asset.
- Keep files small for Quest.
