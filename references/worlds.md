# Four settings for drawn figures

Use the approach that fits the story. A school can borrow the bridge's deep central perspective and the workshop's reaction timing while keeping its own architecture, names and clothes. Choose one coherent palette per location and time. Keep a record of the cast IDs, key direction, screen axis, prop positions, shot scale and which reference beats informed the cut.

## Cast selector

| Film key and source ending | Cast IDs | Resource | Character and setting cues |
|---|---|---|---|
| 3 • 7823 | 25–40 | resources/cast0.png | Topknots, patterned robes, court scholars, guards and lanterns |
| 4 • 7824 | 41–56 | resources/cast1.png | Sword pupils, smiths, spectators, aprons and headbands |
| 5 • 7825 | 57–72 | resources/cast2.png | Road crews, planners, council, motorists and reporters |
| 6 • 7826 | 73–88 | resources/cast3.png | Officers, railway workers, overalls, badges, signal flags and watches |

Choose by role in references/roles.json, then inspect the matching full-body PNG in resources/characters/ named ID-Name.png. These are 64 new designs based on the four films. Screen names are aliases. Keep one design consistent across shots. The 900 × 1350 transparent PNGs support look development and editing. Animate the rig or redraw silhouettes for action. Do not move a single still around to simulate a performance.

Use scripts/troupe.h with scripts/roles.inc. Set troupe::Player a(76) for Pia. Use only 25–88 in this rig. Use the older identity catalog for the recurring series. Copy the chosen profile into the episode and record any costume changes. For a new character, change the head silhouette, jacket cut and handheld prop before varying colors. Use the older warm faces for continuing school scenes. For a requested recast in this look, retain distinctive hair, age, clothing, name and badge. Never mix both face palettes for one person across a cut.

Draw a near-circle of radius 48 with a 5.7-unit charcoal rim #191621. Day faces graduate from cool #DCD5ED to #FFF9E9. Night faces go from #B6ABD7 to #FFEDDB. Use two dark pupils, brows and a short expressive mouth. Reserve circular open eyes for surprise. Keep black hair separate from the background with thin directional highlights. Let the face, cuffs, belt, buckle, sleeves, sandals and posture carry identity. Use roughly three head diameters in total height. Keep the limbs six drawing units thick and the shoes small. Avoid modeled noses, muscle anatomy, thick fingers and full 3D character shading.

Place with a.place(g,base,size) inside a cel::Pen pass after the 3D render. One unit is approximately one head diameter. Supply world-space positions for shadows and grips. Sort figures back to front. Draw railings or other crossing items in a masked foreground pass. Animate a.turn from −1 to 1 for a mild oblique, a.glance independently, a.tilt and a.lean in radians, a.blink from 0 to 1 and a.raise in drawing units. Set a.night for blue fill. Use a.rear for a back view and redraw a true profile for side dialogue. For a driver set a.seated and draw hands on the wheel. Set a.speaking=true and a.lip=track.at(globalFrame) for visible speech, after loading the five-channel file with readLip. Keep mouths still in narrated lines. Override the default reaction when a smile or gasp would conflict with speech. Follow speech.md for the timing and closure tests.

## Performance and materials

Use motion.md for the current performance, light, depth tests and clearance checks. The example uses bright daylight in the railway yard, following the opening of film 6. For its nighttime chase use the night recipe below.

## Camera, color and graphic effects

### 3 • Moon bridge

Start at eye level, follow a tossed object, then pull back and rise until the audience understands the gap. Use the bridge rails as two leading lines. Reverse over the listener's shoulder without losing the opponent. Track the projectile low along the rail. Match a round lens to the moon or lattice window for a change in scale. Keep the moon offset from the head at the end of a move.

Build real planks, deep red rails #BE2629, capped posts, torii, water, serrated ridges and overlapping pink blossom sprays. Dress the indoor version with dark posts, patterned gold walls, a desk and warm paper lanterns. Use a navy-to-mauve sky #16214E to #C2859D, ivory moon #FFF1D0 and amber practicals #FFDA78. Light the nearest wood and lower sleeve. Limit bloom to luminous objects. Put petals at several depths. Time a radial spark ring and a few separating fragments to an impact.

### 4 • Autumn forge

Keep the obstacle in the same screen column for every retry. Establish body, grip, stalk and spectators. Track laterally, cut on the hammer downstroke, then shorten the bench and courtyard repeats. In the source the alternating beats starting at frames 506, 526, 553 and 573 last 20, 27, 20 and 36 frames. Double those counts at 60 fps. Cut to a static extreme close-up to explain the edge against fibers. Use a single green directional arrow only when it clarifies the mechanism. Return to the side view for contact, follow-through and reaction.

Use curved roof edges, tiled ridges, inset windows, posts, a chimney, tools, anvil, orange coals, jointed bamboo and wet stone paving with broken reflections. Layer red #D43812 and saffron #FFB62E maple canopies against blue sky. Scatter dry leaves and put a small number in the air. Keep the body ink dark against the amber background. Trace a tapered white arc from the blade tip for the fastest part of the swing. Separate the stalk at contact and let the upper piece rotate and fall under gravity.

### 5 • Open road

Set a low vanishing point for the workers. Rise over the route to compare straight and winding paths. For a council scene use floor-to-ceiling drapes, red carpet, teal patterned walls, a gold edge on the table and a physical terrain model. Match the junction on the map to the same junction in landscape view. Carry the move through the miniature with a short accelerating push. For a driver reaction track from the hood, keep the wheel below the chin, show the road streaming behind and preserve the eye line. Use a brief lateral sweep to change vehicles.

Use cyan sky #13A5EC, warm white cloud banks, distant blue towers, yellow fields #FABB2D, gray violet granular pavement, bright dashed lines, curved yellow lamps and low mixed flowers. Use regular spacing along a road spline. Offset objects by integrated travel and wrap them beyond view. Keep wheel spin proportional to distance divided by radius. Let verge details pass fastest. Use edge streaks sparingly and keep faces sharp.

### 6 • Night train

Open low beside a wagon. Slide clear to reveal the engine, then push toward the worker's open case. Tilt through sky to change time. Descend diagonally to a lit tent, match a lamp to a headlight, follow the cab from the side and go almost vertical to compare the parallel tracks. Cut low along a rail for sparks, then pull out in pink dawn light to show consequences. Preserve direction of travel and the relative lead of each engine.

Build sleeper gaps, reflective rails, loose ballast, staggered pine rows, riveted boiler rings, brass trim #E6A13D, wheel spokes, painted red and blue cabs and freight cars. Use blue-black sky #090D35, violet horizon #635E95, amber windows #FFB353 and pale headlamp cores. Cast warm pools on the tent, wooden table and ground. Emit steam from the moving stack. Retain each puff's previous world position and let it expand and disperse. Stage sparks near contact and keep the eyes clear.

## Use the timing data

All four inputs were 720 × 1280 at 30 fps. Film keys 3, 4, 5 and 6 have 1,675, 1,433, 1,647 and 1,595 frames. references/shots.csv has 94 annotated action and camera intervals, including changes within a continuous take. Index from zero and exclude the ending frame. Use the one-based beat within each film to find the matching item in references/blocking.json. That file proposes yaw, elevation, framing width, easing window and duration. These are working reconstructions. The original camera transforms and focal lengths are unavailable.

Use scripts/camera_beats.py for portable camera paths. The default character presets give extra space around the performers. Use --reference-span to recover the earlier composition. Detail and macro views keep their original scale. Run this example from a fresh project after setting KIT to the extracted folder.

~~~sh
python3 "$KIT/scripts/camera_beats.py" 3 8 --origin 0 1.5 0 --frames 130 > bridge.jsonl
python3 "$KIT/scripts/camera_beats.py" 4 15 --origin 0 1.4 0 --travel 4 0 0 > pan.jsonl
python3 "$KIT/scripts/camera_beats.py" 5 11 --origin 0 2 0 --lens > push.jsonl
python3 "$KIT/scripts/camera_beats.py" 6 13 --travel 0 0 10 > rails.jsonl
python3 "$KIT/scripts/camera_beats.py" 5 17 --frames 137 --origin -1.84 1.25 0 --speed 8.7 --acceleration 0.75 --radius 0.369 --spokes 5 > road.jsonl
~~~

Each line gives one camera frame with Y up and front on +Z. Use aim, width, range, yaw, high and roll with coverage::take. In Blender swap axes with (x,−z,y) and point the camera from eye toward aim. Use a horizontal field of view of 2 × atan(width / (2 × range)). The default move changes distance with span for parallax. The lens option holds range fixed and changes field of view. For a track, use --speed for +Z world units per second and optionally --acceleration for a forward speed ramp at 60 fps. That mode returns forward_distance and optionally wheel_radians. Advance the vehicle by this distance and keep the set stationary. The camera output already includes the forward offset. For other directions supply --travel with a total displacement vector or add a custom path to both eye and aim. Select --frames from the audio edit. Set a world anchor before rendering and retarget when the subject moves. Check near geometry at both ends and in the middle of the move.

references/frames.csv stores all 6,350 source-frame observations. Luma and HSV saturation are means over the upper 165 rows of a 126 × 224 RGB proxy to reduce subtitle interference. Luma uses RGB weights 54, 183 and 19 divided by 256. Film medians in key order were 93, 102, 155 and 66 out of 255, with 44%, 41%, 42% and 50% saturation. Use the relative brightness and warmth to guide lighting. Do not normalize every shot to these medians.

Motion uses a robust fit of up to 77 textured patches from each frame pair. Positive dx is right and positive dy is down in proxy pixels per frame. Rotation is an approximate small angle in radians. Apparent size multiplies by 1 + optical_scale_rate. Empty entries indicate insufficient support. A shot's peak ratio is the strongest qualifying 12-frame window with at least ten well-supported estimates and moderate luma change. Weak or very small changes have no reported peak. Independent subject motion, cuts, wipes and parallax can influence the result. Never integrate these numbers as a ground-truth camera track.

For a 0.4-second accent use 24 output frames. The bridge retreat around frame 226 shows about 0.77× apparent size. The highway push at 691 reaches about 1.46× and its pull at 795 about 0.62×. The locomotive reveal at 13 approaches 1.47×. To approximate a selected accent divide the starting span by the ratio, ease once and check the surrounding action. Avoid applying a peak rate to an entire shot. Keep the target still enough to read after the move.

## Reproduce the eight-shot example

scripts/worlds.cpp contains four modular sets, character performances and a camera timeline for references/worlds-plan.json. It demonstrates a selection of the devices above. Adapt the geometry, grips and cues to each new story. The controls do not automatically convert prose to finished footage. The demo is instrumental. For an episode replace the score with the final voice mix and adjust the timeline to match it.

Use a C++17 compiler, Cairo, FFmpeg, FFprobe, Node and Python with NumPy. Use a new empty project for the outputs. The commands below use a POSIX shell. On Linux with only the Cairo runtime replace the pkg-config expression with -l:libcairo.so.2. On Windows use a binary-safe shell or WSL.

~~~sh
cp "$KIT/references/worlds-plan.json" plan.json
node "$KIT/scripts/episode.mjs" .
g++ -std=c++17 -O3 -Wno-narrowing "$KIT/scripts/worlds.cpp" $(pkg-config --cflags --libs cairo) -o worlds
./worlds --check
python3 "$KIT/scripts/cue.py"
./worlds 1350 -900 0 | ffmpeg -v error -f rawvideo -pix_fmt rgb24 -s 1350x2400 -framerate 60 -i - -i mix.wav -vf "scale=1080:1920:flags=lanczos:out_color_matrix=bt709,format=yuv420p,setsar=1" -c:v libx264 -crf 16 -colorspace bt709 -color_primaries bt709 -color_trc bt709 -c:a aac -b:a 192k -movflags +faststart preview.mp4
node "$KIT/scripts/episode.mjs" . --verify preview.mp4
~~~

For a still test use ./worlds 360 335 and read one RGB24 frame of 360 × 640. Build cutouts.cpp with the same flags and run ./cutouts 76 for a transparent role PNG. Build lineup.cpp and use ./lineup 0 through ./lineup 3 for a 2000 × 2500 RGB24 sheet. Keep role colors in roles.inc and roles.json synchronized. Check the hat edge, raised hand, hems and widest prop on each sheet. Keep camera whips crisp and omit the source subtitle overlays unless requested.
