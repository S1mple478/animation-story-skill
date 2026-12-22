#include "troupe.h"
#if !__has_include(<cairo/cairo.h>)
extern "C" int cairo_surface_write_to_png(cairo_surface_t*,const char*);
#endif
// Render the actual vector rig with an empty alpha channel and no background.
int main(int n,char**args){
 if(n!=2||atoi(args[1])<25||atoi(args[1])>88)return 2;
 int id=atoi(args[1]);troupe::Player p(id);W=900;H=1350;rgb.resize(W*H*3);
 cel::Pen g(true);
 double dx=(p.p.pose=="sword"?-40:p.p.pose=="flag"||p.p.pose=="point"?-30:p.p.pose=="hammer"?-23:0);
 g.save(450+dx*3.78,1247,0,3.78,3.78);p.draw(g);g.end();
 string path=to_string(id)+"-"+p.p.name+".png";
 return cairo_surface_write_to_png(g.sf,path.c_str());
}
