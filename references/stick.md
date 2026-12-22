# 2D stick characters in a 3D scene

Use this style for the original school cast and warm-face requests. For new roles see worlds.md. Match resources/stick-cast.png for the linework, expression scale and warm complexion. Other cast sheets supply identities, hairstyle, props and wardrobe. Use porcelain shading or solid character meshes only for an explicit alternate look.

## Draw the cast

- Keep the head round across angles. For a head width of 114 drawing units, start with a dark plum border 4–5 units thick, thin curved limbs 5.55 units wide, hands 16 units across and a rounded shirt about 66 units across. Legs start at the hem and run about 95 units to the floor. Omit bulky shoes and separate modeled fingers. Change proportions deliberately for children and adults.
- Use #391B24 for ink and #4B2125 for the inner contour. Paint broad amber tones across the face. Start with #E6A45B on the light edge, #CB8346 across the center and #9D542D toward the far edge. Give each role a consistent complexion. Reserve texture for the room. Use cream #FFEBC6 on lit cotton and muted teal #275755 in the uniform shadows.
- Keep the expression small within the face. Separate eyes by about 32 units. Draw a cream sclera, dark iris, two tiny glints, tapered brow, light blush and a controlled mouth. Use separate controls for blinks, eye direction, jaw, lips, head tilt and shoulder movement. Leave clear space below the hat. Preserve an unbroken silhouette when blinking or looking down.
- Animate from joint positions, curves and facial paths every frame. Draw the torso, badge, sleeves, hair and hands as separate parts. Let a hanging ID follow the torso by a few frames. Keep the body flat on the high diagonal and reverse shots. Draw new three-quarter, profile and rear views when the character turns away. The supplied face controls support frontal and mild three-quarter views. Do not slide facial marks onto a back view.
- For direct dialogue assign the current frame of readLip to the speaking Stick.lip. Use the method in speech.md. Close the lips for MBP. For narration, keep the lips still except for intentional acting such as laughter. Preserve any supplied audio. Leave subtitles to the editor.

## Place and light the figures

Model the school, street, buildings, furniture, tools and floor in perspective. Use coverage.md for camera moves and the warm palette. Cast window shadows from a fixed point in the room. Keep visible floor grain, warm light on cream plaster, slightly darker edges and crisp, legible signs. Paint the figure's warm edge on the light side and reverse it when the camera crosses the key. Maintain local contrast on dark clothing. Make one grade decision per lighting setup. Match the source after decoding and check faces separately from the frame averages.

Pin each drawing to a world-space floor position. Project its vertical axis to determine screen scale and rotation. Place a soft contact shadow below both feet and use a hidden proxy for cast shadows on the set. Constrain each hand to the projected grip. Sort drawings from far to near. Where furniture or a prop crosses the figure, use separate foreground layers, a depth mask or split the hand and body passes. Test the path for silhouettes cutting across the eyes or mouth.

## Source examples

scripts/stick.h provides a Cairo drawing layer over the portable 3D renderer. It implements 13 Kerwin, 17 Miguel, 18 Mang Isko, 21 Nico and 22 Jay. Add distinct face, hair and outfit paths before assigning other IDs. Keep their existing wardrobe and traits. scripts/school.cpp is a complete 900-frame visual example with eight shots. references/school-plan.json describes its blocking. It has no audio dependency. For a new story, author new camera cues, prop positions, acting, dialogue and timing. Never reuse the example timing blindly.

Build in a fresh project with a C++17 compiler, Cairo, FFmpeg and FFprobe. In a POSIX shell set KIT to the absolute path of the extracted cartoon-shorts folder. With Cairo development headers installed, use the following commands.

```sh
g++ -std=c++17 -O3 -Wno-narrowing "$KIT/scripts/school.cpp" $(pkg-config --cflags --libs cairo) -o school
./school 540 240 | ffmpeg -v error -f rawvideo -pix_fmt rgb24 -s 540x960 -i - -frames:v 1 pose.png
./school 1080 -900 0 | ffmpeg -v error -f rawvideo -pix_fmt rgb24 -s 1080x1920 -framerate 60 -i - -vf "scale=out_color_matrix=bt709,format=yuv420p,setsar=1" -c:v libx264 -crf 17 -colorspace bt709 -color_primaries bt709 -color_trc bt709 -movflags +faststart silent.mp4
```

The arguments are frame width, negative frame count and first frame. Positive frame numbers select individual frames. On Linux with just the Cairo runtime use -l:libcairo.so.2 instead of the pkg-config substitution. For the brighter hallway finish, apply the following FFmpeg filter to the encoded Rec.709 picture once, before muxing. Check other locations separately.

```
lutyuv=y='val+13*sin(PI*(val-16)/219)':u='128+1.054*(val-128)':v='128+1.054*(val-128)'
```

Use a binary-safe pipe on Windows. A host without Cairo can draw these same paths on native 2D layers and anchor them to a Blender camera using the projection method above. Add a synchronized 48 kHz soundtrack before running the episode validator. The example uses one shadow-only geometry pass. render(limit) keeps the geometry submitted after the supplied face count only for shadows. A material with the high bit set skips shadow casting, useful for a removable ceiling. Keep default render() for ordinary full geometry shots.
