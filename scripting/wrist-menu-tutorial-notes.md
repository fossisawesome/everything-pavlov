# Wrist menu

A basic wrist menu, from the video [Modkit Tutorials Pt. 5](https://youtu.be/vuOMaY9G9KQ). Values were read from video frames (01:38–02:49, 04:05–04:32) and are untested [D]. Another approach (a pointer-driven world menu) is in [GameLogic and proxies](gamelogic-proxies-and-modinitializer.md#in-world-menus).

## Widget (UMG)
Set the canvas to **Custom**, 400×250. The author stresses this.

## Actor (`BP_WristActor`)
One `WidgetComponent` named `Widget` using that widget.

| Setting | Value |
|---|---|
| Relative location | X -17.554755, Y 4.751627, Z 8.636362 |
| Relative rotation | Pitch 11.650526, Yaw 76.850348, Roll -59.159908 (the Details panel lists Roll, Pitch, Yaw) |
| Relative scale | X 0.062230, Y 0.025811, Z 0.025811 |
| Space | World |
| Draw Size | 500×500 |
| Pivot | 0.5, 0.5 |
| Geometry Mode | Plane |
| Timing Policy / Tick Mode | Real Time / Enabled |
| Window Focusable | On |
| Window Visibility | Self Hit Test Invisible |
| Material | `Widget3DPassThrough_Masked` |

## Spawn and attach (`GiveMenu`)
1. Spawn the wrist actor at the left hand component's world transform and store it as `WristMenu`.
2. **Attach Actor To Component**: parent = left hand, socket `hand_l` (partly cut off on screen; check in the editor).
3. Location and rotation: Snap to Target. Scale: Keep World. Weld Simulated Bodies on.

## Health and armour text
On widget construct, set a looping 2 s timer that calls **Get Pavlov Player Status by Pawn** on the owning pawn and writes the values to text blocks.
