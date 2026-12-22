# Visual direction and handoffs

## The look

Start with worlds.md for the four new settings and coverage.md for shot changes and warm school or interior lighting. Use the following outdoor palette for bright exteriors. Adapt the visual techniques observed in the horse-race reference to an original setting. Use character silhouettes that read against blue skies, golden wood and a darker interior. Use worlds.md for new figures and stick.md for the school cast. Use simple graphic faces against textured 3D sets with receding rails, floorboards, shop windows, painted signs and suspended practical lights. Make the clue legible before adding clutter. Give one prop the strongest saturation.

Set a working palette of warm porcelain #FFF9EE, ink #211C30, sky #78BEFF, cloud #FFF2D6, turquoise #60D2C8, mustard #E2A53A, red #DF4640, oak #A45B33 and evening violet #534876. These are production starting points. Keep character colors from acting.md independent of this set palette. Match exposure across adjacent shots and protect white faces from clipping.

Daylight preset. Place a large warm key about 45 degrees to camera left and 35–50 degrees above eye level. Begin near 5000 K. Add cool sky fill near 7000 K at 35–50% of key strength and a thin back rim. Use soft contact shadows at shoes, elbows, hats and prop contact points. Check that pupils and eyebrows remain distinct at phone size.

Interior preset. Treat the window as a motivated key. Let the brightest background detail frame the face without crossing the eyes. Add amber bounce from the counter and a soft pool from a shaded pendant. Maintain the same world-space sun direction across reverses. Dusk preset. Reuse the staging with a peach horizon #FFAD76, violet shadows and warm lamps. Reserve a brief local glint for the clue. Avoid repetitive full-screen flashes.

## Camera and blocking

Apply references/finish.md throughout. Treat the frame counts for staging below and in the cast notes as 30 fps timing references. Multiply by fps / 30 for actual frames, including holds, anticipation, reactions and moves.

Use equivalent focal lengths as estimates for a 36 mm-wide sensor. Compose the vertical crop before positioning faces. Keep mouths and props clear of app controls. Leave the lower fifth available for the editor where possible. Rehearse the following moves in an animatic and choose those that serve this story.

- Establish geography with a 24–30 mm wide shot, slightly elevated. Put a landmark behind the clue. Track forward through foreground objects for 16–28 frames and settle for at least 8.
- Frame dialogue at eye level in a 35–50 mm two-shot. Leave an opening between faces for the prop. Keep the same left/right relation. Use a neutral front view when crossing the axis.
- Show a decision at 65–85 mm in a mild low angle. Raise the brow 3–5 frames before the hand moves. Cut to a high three-quarter insert when ownership of a prop changes. Keep fingers, pocket and destination in view.
- Connect two places with a motivated push through a circular or reflective object. Align the centers, match the horizon, accelerate for 8–14 frames, then let the next set fill the frame. Use a continuous camera path or a masked cut with matched velocity.
- Track a runner side-on at 30–40 mm. Move near rails faster across frame than far houses. Swing to a vanishing-point view to reveal distance. Avoid unsupported camera wobble, spinning or random zooms.
- Compress a repeated visual comparison after the first read. The reference used 23 frames then 17 for two circular finish views. Borrow the rhythm only where it fits.
- Return to the opening layout at the reveal. Stagger reactions by 3–6 frames. Freeze one character's expression while the others change. Hold the resolved joke for 18–36 frames with subtle breathing or settling motion.

Use anticipation, contact, recoil and settling on physical actions. Keep a released prop on a continuous ballistic arc. Constrain it to the hand before release and after contact. Let loose objects lag the body by a few frames. Animate lips from actual audio and keep the listener's mouth closed unless visibly reacting.

## Timeline format

Keep story state separate from camera state. Use a named state for each handoff and define its contents in continuity.json, including time, set, character coordinates, screen direction, prop ownership and free hands. A cutaway may change viewpoints while preserving the story state. The following abbreviated shot is a field example only. Write every shot for the actual runtime.

{"mode":"sample","fps":60,"seconds":12,"language":"mixed","cast":{"04":"Ted / clerk","14":"Rovelyn / listening"},"shots":[{"frames":240,"ids":["04","14"],"action":"She hands over a form","camera":"counter two-shot","in":"S00","out":"S01"},{"frames":300,"ids":["04"],"action":"He replies","camera":"eye-level close","in":"S01","out":"S02"},{"frames":180,"ids":["14"],"action":"She raises an eyebrow","camera":"reverse","in":"S02","out":"S03"}]}

For 90 seconds use 5,400 frames at 60 fps or 2,700 at 30 fps. Always include fps in new plans. Count from global frame zero. In is inclusive and out exclusive. Use [] for a prop-only insert. Label Tagalog tl, English en and Taglish mixed. Use the exact ending state of shot N as the starting state of shot N+1. Choose a fresh version for each export.

Preserve meaningful on-set lettering and brief context cues. Keep the master free of dialogue subtitles by default. Omit captions from the plan. If a separate subtitle file is explicitly requested, set exportSrt to true and provide captions as arrays of [startFrame, endFrame, text]. No subtitle track is muxed.
