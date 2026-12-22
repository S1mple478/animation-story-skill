# Camera and light for a warm, detailed 3D setting

Use this look by default for school stories and warm interiors. Adapt the same sequence of viewpoints to other sets. Preserve the named cast, established wardrobe and geographic details. Choose angles for story information. Do not force all the angles into a quiet exchange.

## What the reference shows

The 30 fps classroom example opens on a desk and dives toward a clue, then rises above several rows around 2.6–3.5 s. It moves down among the pupils, shows the room from the rear at about 6 s, drops behind the teacher near the floor around 10 s, and turns to a frontal performance around 11.6 s. Compare the framing before and after 14.5 s. The background grows with the subject. A high diagonal view often feels isometric, but the receding lines still converge. A near-vertical insert serves a different purpose. Use perspective for both by default. Camera settings below are proposed staging values.

## Choose the next view

| Story information | View | Starting camera offset from the target |
|---|---|---|
| What moved | Steep detail with hands or feet entering | 60–80° above, 10–40° across, frame width 1.5–2.5 times the action path |
| Who is where | High three-quarter, isometric feel | 30–38° above, 35–45° across, distance about twice group width. Show three depths and the floor between actors |
| Who noticed | Over a shoulder along the gaze | 5–14° above, 28–48° across. Reserve an outer third for the near silhouette |
| Who has power | Low reverse or low two-shot | 5–15° below aim, include overhead structure, straighten any opening roll as the gesture lands |
| What changed | Frontal reaction | Within 8° of face direction. Start around 2.5–3.2 head diameters across. Aim near chest height for a full-body reaction and keep the hat, hands and soles visible |

For a short reveal, try 0.8–1.4 s for a detail, 1.8–3.0 s to show geography, 1.4–2.5 s for a look or response. Place the camera change on a sound, glance, or transfer of attention. Let a change of expression finish in a held shot. Keep at least one stable visual anchor across the edit. Compare each new shot against its predecessor. Change height, direction, or subject size visibly when the beat changes. Avoid a series of eye-level pushes. Preserve screen direction across reverses.

For a character shot start 15–20% wider than a tight composition. Keep the setting readable on both sides of the actor. Inspect the entire gesture before choosing the end of a push. For a spatial move, give separate start and end aims, distance and span. Use a stationary camera if the object carries the beat. Never animate a crop in place of a change in viewpoint. Keep the background in focus even on a fast move. Inspect 0%, 25%, 50%, 75% and 100% of the path, both sides of every cut and the fastest crossing at delivery resolution. Render an overhead set with a removable roof while preserving its light blockers independently. Watch for intersecting heads, the top of a foreground prop touching the mouth, and floor edges exposed by the high camera.

## Light and surface color

The classroom uses a broad warm side source with diagonal window shadows on wood. Its walls are lighter and less saturated than the floor. The strongest contrast sits around eyes, hair, shoes and lettering. Use a stable world-space key about 40° up, diffuse fill from open sky, amber floor bounce and local contact shadows. Build muntin shadows with actual geometry or a projected mask attached to the window. Preserve the same pattern across camera cuts. Vary the width and value of individual planks, align grain with each plank, and give metal, enamel, paper and paint different responses. Add small secondary movement to hanging objects and foliage. Keep the clues readable.

Measured color anchors for the first minute include deep brown #352013, umber #66371D, orange oak #C36F2E, ochre #AE854F, shaded cream #D1B68B and sunlit plaster #E4CEA9. Treat these as appearance targets after lighting. Contrast walnut with modest teal, forest green, red and yellow details. For new roles use warm medium-brown complexions with amber edge light, dark brows and small eye glints. For established porcelain roles follow their own swatches. Avoid tinting white fabric and skin with the same saturation boost.

A check on the 3,420 source frames downscaled to 144 × 256, measuring the top 216 rows, gave a median frame mean luma of 119/255 and median frame mean HSV saturation of 57%. Typical dark and light anchors were 36 and 201 (median of frame percentiles 5 and 95). Use Rec.709 coefficients on encoded RGB. Compare several matching views and exclude story effects when grading. Do not normalize each frame independently. Match shots with stable exposure and a highlight shoulder. Keep colored accents and readable shadow differences.

## Portable implementation

Include scripts/studio.h, which loads scripts/coverage.h automatically. A Pose contains Y-up aim, horizontal world span, eye distance, yaw, elevation and roll in degrees. Positive yaw puts the camera toward +X. Elevation is clamped away from the pole. Interpolate within a shot only. For continuous travel use the rail helper. For Blender use the same vectors with (x,y,z) mapped to (x,-z,y) and frame width at aim equal to span.

```cpp
coverage::Pose startView{{0,1.2f,0},5.2f,10,-42,35.264f,0};
coverage::Pose endView{{0,1.3f,0},4.6f,9,-32,31,0};
float u = float(frameIndex-firstFrame)/max(1,shotFrames-1);
coverage::take(frameIndex,coverage::between(startView,endView,u));
coverage::daylight({0,1,0},10);
coverage::interior(.66f,true,2.95f,1.22f,-3.15f);
```

Call take before submitting geometry. It clears geometry and sets the 60 fps clock. Restore any mapped story time immediately afterwards. Call interior after daylight for every warm shot. Its arguments are amber strength, enable window bars, window Z, bar pitch and back wall Z. The renderer projects bars on the floor and beyond the back wall threshold, then applies warmth before highlight rolloff. Put the virtual window toward +Z with positive pitch and sun.z. Disable the mask for sets without those windows. Keep the same light anchor and shadow extent in all related shots. Each new shot initialization resets the optional color and shadow settings.
