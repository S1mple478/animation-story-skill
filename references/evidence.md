# The Missing Evidence • production guide

## Open the project

Extract the ZIP once. Open the folder named `cartoon-shorts` in your coding agent or editor. Point the agent to `SKILL.md` and keep the adjacent folders together. In a workspace that supports folder-based skills, place the whole folder under its skills directory. Keep previous versions separately so two copies of the same name do not compete. A chat-only host can read the directions. Rendering requires a shell and local media tools.

For Antigravity or another coding agent, give it the following request with a recording and script.

> Read SKILL.md and references/evidence.md. Create one vertical film with my complete voiceover. Match the character proportions, lighting, smooth movement and shot variety in the contact sheet. Design new environments and actions for my story. Make an original score, add sound effects, keep the dialogue clear and leave the subtitles to me. Render and check the MP4.

## Run the example

Use a Linux shell or Ubuntu in WSL on Windows. Install Python 3.10+, Node.js 18+, FFmpeg with libx264 and AAC, FFprobe, G++ with C++17, Cairo and DejaVu Sans. Only generating a new soundtrack from the synthesis source needs NumPy and SciPy. Run these commands from the folder containing SKILL.md. An Ubuntu installation can use the following packages.

```bash
sudo apt-get update
sudo apt-get install g++ pkg-config libcairo2-dev fonts-dejavu-core ffmpeg nodejs python3 python3-numpy python3-scipy
node --version
python3 scripts/evidence.py ../test.mp4 --start 3.15 --length 5 --width 360 --jobs 2
python3 scripts/evidence.py ../evidence.mp4 --jobs 4
```

Use a fresh output filename each time. Default output is 1080 × 1920, 60 fps, square pixels, H.264 with stereo AAC at 48 kHz. Allow a few hundred MB for temporary segments. Use one worker on low-memory systems. Smaller widths reduce render time. The script reads the animation source for every frame, even if a finished film is present.

The Complete edition includes the approved MP4, the supplied script and recording, voice.wav and mix.wav. It plays the master mix by default. Use `--bed` to omit narration. The Share edition includes the same animation, time keys and two instrument/effects files, and automatically uses those tracks alone. The voice remains absent even though lip movement follows the original timing.

## Direct the next film

1. Supply a UTF-8 script and recorded narration. Use `python3 scripts/prepare_story.py ../story take.mp3 script.txt --language tl`. Choose en, tl or mixed. The tool copies the script and creates a mono 48 kHz working track, blank plan and empty dialogue list. It rounds the duration up to the next second with a short silent tail. Use the hold for an animated reaction. Use a separate selected excerpt for a short test. Keep the source file intact.
2. Read the script with the recording. Mark cuts on the audio clock, allocating one or more shots per idea. Fill plan.json using the episode example. At 60 fps each frame covers 800 audio samples. Assign the visible roles and put only on-camera speakers in speaking. For each shot, add its frame count, ids, action, camera and matching in/out state names. Read speech.md and edit dialogue.json. Run `python3 scripts/visemes.py ../story/voice.wav ../story/dialogue.json ../story/tracks 60`. Check closures at the spoken consonants and pauses. Use `node scripts/episode.mjs ../story` to check the completed timeline.
3. Copy the C++ files from assets/evidence to the working project. Keep its studio.h, sunset.h, coverage.h, stick.h, room.h, world.h and porcelain.h together. Replace props, sets, character roles, actions, dialogue file paths and camera spans for the new story. Adapt the frame dispatcher in film.cpp and the speaking track lookup in officers.h. Ensure every frame has exactly one camera. The plan describes the cut. Scene code supplies geometry and movement. Remove the aircraft labels from unrelated stories.
4. Build a 48 kHz stereo mix.wav in the project. Adapt mix.py for the new duration, recording, music and cue times. Run it from the new project folder after editing. The example uses one second as 48000 samples, a fixed random seed, chord changes timed to actions, and lower music under speech. All voices come from the supplied recording. Check that the narration remains intelligible on phone speakers.
5. Render a short range first with `python3 scripts/evidence.py ../draft.mp4 --project ../story --width 360 --length 10`. Check joints, foot contact, spacing, frame edges and sound. Finish with `python3 scripts/evidence.py ../story-final.mp4 --project ../story`. The full-size run checks the final file against the plan. Inspect the decoded movie for movement and audio quality.

## How the approved film works

| Files in assets/evidence | What to reuse |
| --- | --- |
| film.cpp and plane.h | Shared aircraft geometry in moving, grounded, diagram and underwater shots. The matching viewpoint above and below the ocean connects the visible and missing evidence. |
| brief.h and officers.h | Hangar detail, three speaking and reaction positions, two returning pilots, gaze, brow timing, clothing, hand poses and arm reach. Roles 57 and 82 use speech tracks. Roles 84, 85 and 86 act silently. |
| studio.h, sunset.h and coverage.h | Triangle renderer, materials, directional shadows, sky, depth, specular light and camera projection. The historical filename sunset.h also contains daylight and underwater shading. |
| plan.json, timeline.json, plan.py | 33 contiguous shots over 3780 frames. The Python file recovers the benchmark plan from its specific source. Use a fresh plan for a new script. |
| clock.py, dialogue.json and tracks | Nine dialogue cue groups and two baked mouth tracks. Run clock.py only to restore the original cue list. Each row gives jaw, width, rounding, teeth and tongue. |
| music.flac, effects.flac and mix.py | Individual stereo stems for editing, plus the source for the score, propellers, impacts, ambience, bubbles and dialogue mix. The stems are taken before the final master limiter. |

Use evidence-cameras.csv in this directory to inspect exact world targets, widths, distances, angles and cut frames. Frames start at zero. The end of each range is exclusive. The last camera move extends slightly beyond the film. The engine cut at 20.60 seconds enters a move already in progress. Read the 33 thumbnails across each row in order.

- **Opening through 7.22 s** — Show the analyst's gesture, the engine detail and then the officers' puzzled expressions. Use enough lateral space for both hands.
- **7.22–17.43 s** — Follow the bomber, cut on the named parts, then pull out. Match each metal tap to a visual cue.
- **17.43–34.19 s** — Alternate reactions and inserts. Move in as the statistician lowers his voice. Let the score nearly disappear when the room goes silent.
- **34.19–48.33 s** — Use an overhead survey, flight, underwater reveal and a close view of the fitted panel. Keep airframe proportions and markings consistent.
- **48.33–63 s** — Let the crews wave, revisit the earlier assumption, match the two overhead views and let the closing idea settle. Keep brief diagram labels separate from subtitles.

For new episodes, match the visual treatment with ivory faces, dark plum outlines, amber highlights, crisp blue daylight and cool shadows. Animate the arms, eyes and head separately. Use a small number of meaningful highlight rings on evidence. Keep distant details sharp. Recheck cloud movement against the aircraft at playback speed.

Keep music around 16 dB below the processed narration by overall RMS for a similar explanatory piece. Adjust for the actual recording. The benchmark uses a quieter pulse under the whisper, a pause after the reveal and a brighter phrase for the crews' return. Use different instrumentation and environments when the topic changes.
