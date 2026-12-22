# Character color and acting

For 2D stick figures use stick.md for color, shape and facial detail. Apply the motion guidance below. The porcelain swatches apply only to the optional solid style.

Use resources/milo-ted.png for the current face drawing, silhouette and wardrobe of roles 01 and 04. Read the rows as Milo then Ted. Columns show frontal, three-quarter, profile-style head turn, pleased gesture, puzzled and startled. Roles 02, 03 and 05–12 keep their own clothing and props from the lineup. Transfer line weight, lighting and acting principles to each. Make a new character test for each new costume before an episode.

For Kerwin (13), use resources/kerwin.png. Read left to right as front, three-quarter, profile-style glance, greeting, puzzled and startled. Keep the red silhouette distinct in all views. Move the free hair tips with a small delay on quick stops while the roots stay on the skull. Let a head tilt follow his eye movement. Relax the shoulders before the wrist completes a wave.

## Color calibration

Treat the following as approximate encoded sRGB appearance targets measured from the supplied horse-race clip around 8.93, 9.77 and 39.80 seconds. Sample the middle of a lit area away from outlines. Preserve the local variation of the material. These are display values, so convert to linear before feeding a linear shader. Verify after grading, compression and display transform.

| Surface | Center | Edge or accent |
|---|---|---|
| Milo's face | #E7EDF5 | #D8D6F2 at the lower right |
| Milo's shirt | #60D2C8 | #4FC4B9 turning toward deeper teal |
| Bow and hat | #B5173B and #5B3D3D | #EFDEC2 hatband and ivory dots |
| Ted's face | #FCF6FF | #DED5F4 in shade |
| Ted's shirt | #C7B1F9 | #8376BC on far edge |
| Visor and tie | #64DB95 and #62305B | Deep cool green rim |
| Kerwin's hair | #E62A33 | #AC1531 roots, #FF503C highlights |
| Kerwin's shirt | #4168DE | #222B74 edge, #FFCF39 bolt |
| Eyes and limb ink | #1F1620 and #211934 | Keep separation from the set |

Check shirt HSV saturation near 54% for Milo and 29% for Ted in neutral lighting. Allow shot-specific bounce and highlights. Use a masked adjustment on the affected material. Protect the face and keep saturation modest there. No universal saturation boost. Reserve a narrow bright accent for the bow or visor. If an arm vanishes against a shelf, change the backing value or blocking and keep the shelf in focus.

## Pose grammar

Use the measured proportions in cast.md. Rotate the entire face with the skull. Use the curved surface to create natural foreshortening. Keep the eye on the far side narrower as it approaches the contour. Keep the hat attached to the skull, with a small delayed tip after a strong stop. Keep the lower-right edge slightly heavier. Give the torso and face separate pivots. Hold planted feet fixed, move the hips first and let the wrist describe an arc. Keep the hand, wrist and prop connected. Show a pickup or conceal it behind a real foreground edge. Keep prop size constant while visible.

For a narrated reveal assign each character one thought. Start the eye movement 60–110 ms before the head turn. Shift the brow independently, then move the shoulder and elbow. On a deliberate prop lift, allow about 0.30–0.45 s of travel. Close the lids over roughly 50 ms and reopen over 80–100 ms during travel if the beat benefits. Land the wrist, let the prop or hat settle over 0.10–0.18 s, then hold the silhouette for the spoken word. Let the listener respond 0.10–0.20 s later. These are starting ranges. Retain the actual voice timing.

In the uploaded clip around 9.9–10.5 s the face stays calm while a hand comes up, the eyes blink during transit and the object turns at the end. In the shop let Milo bring up the peso with that economy. On the question, drop the smile, raise one brow and return the prop and move the hand to the chin. Have Ted present the tag, then give a brief eyes-closed grin and shrug. Avoid perpetual bobbing, oscillating brows, simultaneous reactions or blinking every character together. Keep closed-eye curves clean by hiding the open pupil drawing. Preserve a visible gap between the visor and brows. For narration use silent acting. Sync lips only on visible dialogue.

## Reusable controls

Use scripts/acting.py directly in Python or import track(role, frames, keys, blinks, fps) to drive the host rig. Each channel has its own list of (seconds, value) pairs. Endpoints hold. Supply a time-zero value for any gesture that begins later. Use the short example in the module as a starting point for one reveal. Evaluate each output frame from the scene clock. Use native 60 fps. Apply gestures over the character's own locomotion or hand constraints.

Use scripts/porcelain.h for dimensional pose checks and references/speech.md for speaker controls. Reserve ink.cpp and kerwin.py for deliberate legacy pose comparisons only.
