# Three-dimensional production kit

Use the host renderer with the same staging and finish rules. For Blender, prefer mesh deformation, weighted normals, contact shadows and physically based materials in references/finish.md. For a CPU-only project, use the supplied C++17 rasterizer. It provides a perspective camera, spatial grain, sun shadow map, ambient occlusion and approximated metal and glass highlights. These are stylized material approximations. Use one translation unit, one frame clock and real meshes for each shot. Supply an absolute include directory to the compiler. Keep project files outside this folder.

## Default characters

Use stick.md for the drawn cast, camera anchoring and complete school example. Use the environment tools below for the set. The following clerk sample uses the optional solid style.

## CPU starting point

Save this as shot.cpp in the project. Build with g++ -std=c++17 -O3 -Wno-narrowing -I"<skill>/scripts" shot.cpp -o shot. This minimal shot assumes a visible speaking clerk with a baked track and a desk hiding the legs. Replace staging per story.

```cpp
#include "room.h"
int main(){
#ifdef _WIN32
 _setmode(_fileno(stdout),_O_BINARY);
#endif
 start(1080);
 auto speech=readLip("tracks/04.mouth");
 if(speech.empty())return 2;
 for(int f=0;f<int(speech.size());++f){
  initshot(f,{0,2.09,.12},{-.45f+.004f*min(f,112),2.16,4.51},1.85);
  room();
  Actor a{4};
  a.lip=speech.at(f);
  a.turn=-.17f;
  a.blink=tap(.48,.16);
  a.upper();
  for(int i:{-1,1})a.arm(i,{.51f*i,1.63,.12},{.43f*i,1.656,.503});
  render();
  fwrite(rgb.data(),1,rgb.size(),stdout);
 }
}
```

Pipe the executable directly to FFmpeg with a binary-safe pipe. Use -f rawvideo -s 1080x1920 -pix_fmt rgb24 -framerate 60 -i - then -vf scale=out_color_matrix=bt709,format=yuv420p,setsar=1 and -c:v libx264 -crf 15 -colorspace bt709 -color_primaries bt709 -color_trc bt709. Mux the master sound once. Use an external driver for parallel frame ranges. Keep the frame index global. Validate it against the episode timeline.

## Coordinates and construction

Use Y up, camera on +Z by default and one head diameter as the unit. Pass target, eye, horizontal span and outdoor flag to initshot after the frame index. This resets geometry. Evaluate transforms after setting T. Scope transforms with Push and an M translation times ry, rx or rz in radians. Keep the shadow anchor inside the blocking area. Subdivide near-camera planes to prevent near-plane holes. Keep the set behind the tallest camera ray.

Build new architecture from world.h and room.h. Use window, post, fern, facade, shelves, lamp, pages, wallclock and bell separately. Use avenue for an exterior block and room for an office. Change geometry to match each new location. Use beam for beveled hard surfaces, lathe for turned handles and profiles, rod for rails, torus for rim details, and curved ribbons for hair and trim. Combine a single material bit such as wood, cloth, metal, crust, glass or skin with an RGB hex color using bitwise OR. Reserve glow for luminous surfaces. For moving textured hero assets attach local texture coordinates or use a UV-mapped host shader. For photos load pic with the RGB bytes of a 540 by 960 portrait, clear hasPhoto before each frame, place one photo, and call printPhoto after render.

Actor.upper builds head and torso. Call arm and leg for both sides with the elbow and hand or knee and foot positions in actor space. Set turn, pitch and tilt in radians, blink from zero to one, gaze with look and down, smile from angry negative to positive, and brow independently. Set lip only on the speaker. Attach separate root transforms for the body and head turns. Check toe planting, stair height, contact points and the last frame of the reach. Use a fixed seed for asset variation across shots.
