# Sharp, semi-realistic 3D sets

## Build a physically connected scene

Use the same finish standard for the entire camera path. Use stick.md for the flat drawn cast. Keep the volume and material guidance below for scenery and props. Render props and surroundings as solid objects with recognizable materials. Use a consistent unit scale, gravity, floor height, shadow direction and object identity.

1. Walk the intended camera route. List foreground obstructions, story props, supports, moving parts, floor, walls, windows and distant landmarks. For each family record real size, materials, edge profile, attachment, useful angle, visible wear and clearance. Include surfaces revealed by a reverse angle or reflections. Remove placeholder blocks before final frames.
2. Model silhouettes, thickness, undersides, hinges, joints and gaps that change parallax. Add real bevels that catch the key. In a meter-scale shop start around 0.5–2 mm on metal hardware and 2–5 mm on furniture. Apply scale first. Match surface detail to viewing distance. Keep seams and grain physically scaled, with stable object-space coordinates. Use normal or roughness variation for surface relief. Give painted metal a dielectric paint layer and reserve metallic shading for exposed metal. Avoid universal plastic gloss, noisy dirt overlays and textures that swim.
3. Finish obstacles as working objects. Give rails brackets, posts footplates, curbs a bevel and drainage joint, cases a frame and base. Ground everything with weight-bearing contact and local shadows. Sweep the camera's near plane and character limbs through the path, including between keyed poses. Reposition obstructions or alter the arc if they clip, block the expression or hide a label. Keep props in place across cuts.
4. At close range, show a construction detail and how the object operates. For the sneaker, model a recessed collar, crossed laces through eyelets, stitched canvas panels, a separate rubber welt and a tread edge. Carry the same design onto the shelf stock, including contrasting soles. Place folded box lids, label recesses, shelf lips and fasteners behind it. Show a pivot and clearance for the price sign. Time the flip so the new number can be read at rest.

## Keep all distances sharp

Use pinhole projection. Disable depth of field on every camera, motion blur, focal transitions, artificial bokeh, soft-focus filters, Gaussian and depth-based post blur, smeared transitions and haze that hides distant detail. Carry that constraint through compositing and the final encode. Remove any inherited depth-mask blend including postprocessing outside the renderer. Avoid sharpening halos. Preserve antialiasing, texture filtering and soft light shadows. Use higher spatial samples or oversample and downsample once at the final dimensions to resolve fine seams. Keep the background legible in inserts and during moves.

Use perspective, occlusion, shape, spacing, local brightness, edge highlights and natural parallax for depth. Preserve detail at every distance. Reduce contrast or chroma on competing surfaces first. Align the sharp edges of distant shelves away from eyes, text and hand silhouettes.

## Light and color

Use a large motivated source, colored bounce and a restrained rim. Set exposure against a neutral midtone, established complexion, near-black ink and saturated prop together. Match the same references across reverses. Lock white balance, exposure and view transform per environment. Start with AgX in Blender when available. Keep diffuse whites short of clipping and maintain readable dark seams. Let metal reflect the environment and let cloth scatter light broadly. Keep contact shadows narrow at touching points and soften them with distance. Fix floating props through geometry.

Choose one dominant prop hue. Start with surrounding set saturation 10–20% below that accent while preserving hue separation. Exclude the characters from that adjustment and follow the palette in acting.md. Compare graded and neutral frames. If a red channel flattens, adjust the key, material or highlight roll-off locally before increasing saturation. Check whites for color contamination, skin or ink tones for drift and dark areas for crushed texture. Check a grayscale thumbnail to confirm the story still reads. Use a consistent RGB to Rec.709 conversion and matching metadata for SDR. Avoid stacking display transforms.

## Stage the motion

Choose angles to answer a visual question. A three-quarter establishing view locates the object, an oblique or low view shows thickness, a near-normal view preserves numerals, and a high insert shows mechanisms or hand placement. Use only useful angles. Record the target, lens, starting and ending pose, point of contact, obstruction clearance and readable hold for each shot. Match action and screen direction. Avoid clipping the subject at the pivot of a move.

Use seconds as the animation clock. Evaluate rigs, cloth, camera and shadows at every output frame. Ease only the start and end of a complete move. Carry velocity through intermediate controls. Use arc-length travel with quintic easing for stop-to-stop moves, a stable horizon, quaternion rotations and a smoothly moving target. Avoid roll, aim flips, repeated near-identical zooms and automatic orbiting. Scale travel to give a readable pause after the move. At a moving cut match direction and speed.

Offset gaze before reach, shift the center of mass over a planted foot, lock contact in world space, then release with a toe roll. Match grip and prop transforms until release. Use gravity for falls and a damped response for fabric, straps and handles. Allow sharp changes of velocity at intentional impacts. Keep acceleration continuous elsewhere. Render new poses at 60 fps instead of interpolating or duplicating finished frames.

## Apply the helpers

In a Blender build script on a new scene or working copy, add the absolute scripts directory to sys.path. Use the following after creating a fresh camera and clearing default lights. Build the light rig once per set. Use meter units and Z up. Keep existing authored light rigs if they already match. Apply materials in scene-linear RGB.

```python
import scene
from camera_path import rail, aim_camera
scene.prepare(s, fps=60)  # s is the current scene with its camera assigned
scene.studio(s, center=(0,0,1.2), scale=1.0)
prop.data.materials.append(scene.material("Welt", "rubber", (.72,.65,.54)))
scene.finish_edges(prop, .001)  # applied mesh scale, adequate thickness
positions = rail([(-1,-4,2),(-.6,-4,1.8),(.1,-3.7,1.6),(.6,-3.5,1.5)],120)
aim_camera(s.camera, positions, [(0,0,1.2)]*120, first=1)
s.frame_start,s.frame_end = 1,120
scene.check(s, fps=60)
```

Use a fresh unparented camera for baking. Use a separate fixed rig for exact overhead views. For other renderers, import camera_path.rail with standard Python or implement the same arc-length sampling and deep-focus settings. For a cut in motion, pass stops=False and match velocity at both ends. The helper bypasses Blender's sequencer and compositor on the clean render pass. Grade once. Keep all text overlays disabled. Preserve the original project. Check animated switches after changing frames.

## Release check

Inspect the actual encoded first, middle, last and fastest frames of each setup at full size and at phone size. Pick one textured near, middle and distant feature. Compare the same features before and after postprocessing. Reject fogged edges, smeared backgrounds, shimmer, changing detail levels, moving textures, inconsistent saturation or clipped glints. Watch a normal-speed pass and step through contact, occlusion and direction changes. Check legibility around mobile controls, clearance, flicker, hand slips, foot drift, broken shadows and duplicate moving frames. Fix the relevant source setting, geometry or timing and render the affected shots again. File checks alone cannot establish visual quality.
