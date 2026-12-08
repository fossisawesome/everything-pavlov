# Gun LODs and hand poses

Companion to [building a gun](building-a-gun.md). From British Colonist's videos on [LODs](https://www.youtube.com/watch?v=tyzYy1YMMbk) and [hand poses](https://www.youtube.com/watch?v=txxWu3t-ROg) **[D, captions only]**, plus editor checks **[E]**.

## LODs
Important on Quest.
- **Video method:** a LOD settings asset linked in the video's pinned comment ([Google Drive](https://drive.google.com/file/d/1TVSn4D9gOWF2GqXjYJx1-c7CX5u71zLG/view?usp=sharing), third-party and not checked) placed in the project's `Content/Weapons` on disk; assign it as the mesh's LOD Settings, set 4 LODs and Generate.
- **Script method** [E]: `unreal.EditorSkeletalMeshLibrary.regenerate_lod(mesh, 3, False, False)` creates the lower LODs in one call. On a test gun with one bone per part, vertices went 23,548 → 7,835 → 4,131 without tearing.

## Hand poses
Hand poses are animation sequences used by guns, magazines and items. The kit has pose test props in `CustomMapTools/Examples/Items/HandPoses`. Written guide: [custom hand sequences](../community-and-modio/guides/custom-hand-sequence-guide.md).

**One sequence serves both hands**, so make poses that mirror well.

### First person
1. Open `/Game/Hands/Mesh/SK_Hand_Skeleton`.
2. Right-click the top bone `hand` → add your item as preview mesh.
3. Pose the hand, or start from a vanilla sequence (Preview Animation, then pause).
4. **Create Asset → Create Animation → Current Pose**. A duplicate name overwrites.

### Third person
1. Export the first-person sequence as FBX into the project's `Blender/AnimConverter/FirstPersonAnimations`.
2. Open the Blender file in `AnimConverter` and **Run Script**.
3. Import the result from `ThirdPersonAnimations` onto the **UE4 Mannequin skeleton** (`Content/MovementAnimsetPro`). The video says its two or so import warnings are expected.
4. Assign it as the avatar sequence and run **VR Item Update Avatar Anims** on the item.

### Skeleton details [E]
- `SK_Hand_Skeleton` has 32 bones and is shared by `SK_Hand_BR`, `NT` and `RU`. `hand` is the top bone; `root` is its child and carries the finger chains, thumb and arm; the five `*_tip` bones hang off `hand`.
- A gun pose is authored with the **gun's origin on `hand`**; only `root` and the tips carry the placement. MP5 example: grip `root` (-5.32, 2.96, -1.69), two-hand (22.92, 0.28, 3.61).
- `3rdPersonPoses` use the mannequin skeleton, not the hand skeleton.
- `GripSocket` defaults to `Grip`, which on `SK_MP5` is at the foregrip. Whether a custom gun needs it is unknown [?].
- Fingers bend with roll and run along local -Y; they are about 2.5 cm wide, so grips thicker than about 3 cm are hard to wrap.
- Editing the base hand meshes probably affects only your editor, not players [?].

### Scripting poses [E]
- With `set_bone_track_keys`, pass exactly one key per sampled key (`get_num_frames + 1`), or the tracks are resampled.
- Read poses with `AnimPoseExtensions` (`get_anim_pose_at_frame`, `get_bone_pose` in world space).
- A mesh's reference pose can differ from its skeleton's; check the mesh.
- Thousands of pose evaluations in one editor Python session can exhaust memory. Solve outside the editor and only write keys inside it.
