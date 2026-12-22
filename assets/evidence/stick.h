#pragma once
#include "room.h"
// Cairo's public C API. The fallback allows a runtime-only Linux installation.
#if __has_include(<cairo/cairo.h>)
#include <cairo/cairo.h>
#define STICK_FORMAT CAIRO_FORMAT_RGB24
#else
extern "C" {
struct cairo_t;struct cairo_surface_t;struct cairo_pattern_t;
cairo_surface_t* cairo_image_surface_create_for_data(unsigned char*,int,int,int,int);
cairo_t* cairo_create(cairo_surface_t*);
void cairo_destroy(cairo_t*);void cairo_surface_destroy(cairo_surface_t*);void cairo_surface_flush(cairo_surface_t*);
void cairo_set_source_rgba(cairo_t*,double,double,double,double);
void cairo_set_line_width(cairo_t*,double);void cairo_set_line_cap(cairo_t*,int);void cairo_set_line_join(cairo_t*,int);
void cairo_move_to(cairo_t*,double,double);void cairo_line_to(cairo_t*,double,double);
void cairo_curve_to(cairo_t*,double,double,double,double,double,double);
void cairo_save(cairo_t*);void cairo_restore(cairo_t*);void cairo_fill(cairo_t*);void cairo_fill_preserve(cairo_t*);
void cairo_stroke(cairo_t*);void cairo_close_path(cairo_t*);void cairo_new_path(cairo_t*);
void cairo_arc(cairo_t*,double,double,double,double,double);
void cairo_translate(cairo_t*,double,double);void cairo_scale(cairo_t*,double,double);void cairo_rotate(cairo_t*,double);
void cairo_rectangle(cairo_t*,double,double,double,double);void cairo_clip(cairo_t*);
cairo_pattern_t* cairo_pattern_create_linear(double,double,double,double);
cairo_pattern_t* cairo_pattern_create_radial(double,double,double,double,double,double);
void cairo_pattern_add_color_stop_rgba(cairo_pattern_t*,double,double,double,double,double);
void cairo_set_source(cairo_t*,cairo_pattern_t*);void cairo_pattern_destroy(cairo_pattern_t*);
void cairo_select_font_face(cairo_t*,const char*,int,int);void cairo_set_font_size(cairo_t*,double);
void cairo_show_text(cairo_t*,const char*);void cairo_text_extents(cairo_t*,const char*,void*);
}
#define STICK_FORMAT 1
#endif
namespace cel {
const int line=0x391b24,brown=0x4b2125,light=0xfff3d2;
struct P{double x,y;P operator+(P b)const{return {x+b.x,y+b.y};}P operator*(double f)const{return {x*f,y*f};}};
struct Pen{
 vector<unsigned int> bg;
 cairo_surface_t*sf;cairo_t*c;
 Pen(bool transparent=false):bg(W*H){
  if(!transparent)for(int i=0;i<W*H;i++)bg[i]=(rgb[i*3]<<16)|(rgb[i*3+1]<<8)|rgb[i*3+2];
  sf=cairo_image_surface_create_for_data((unsigned char*)bg.data(),static_cast<decltype(STICK_FORMAT)>(transparent?0:STICK_FORMAT),W,H,W*4);c=cairo_create(sf);
#if __has_include(<cairo/cairo.h>)
  cairo_set_line_cap(c,CAIRO_LINE_CAP_ROUND);cairo_set_line_join(c,CAIRO_LINE_JOIN_ROUND);
#else
  cairo_set_line_cap(c,1);cairo_set_line_join(c,1);
#endif
 }
 ~Pen(){cairo_surface_flush(sf);for(int i=0;i<W*H;i++){rgb[3*i]=bg[i]>>16;rgb[3*i+1]=bg[i]>>8;rgb[3*i+2]=bg[i];}cairo_destroy(c);cairo_surface_destroy(sf);}
 void save(double x=0,double y=0,double a=0,double k=1,double v=1){cairo_save(c);cairo_translate(c,x,y);cairo_rotate(c,a);cairo_scale(c,k,v);}
 void end(){cairo_restore(c);}
 void col(int v,double a=1){cairo_set_source_rgba(c,(v>>16&255)/255.,(v>>8&255)/255.,(v&255)/255.,a);}
 void stop(cairo_pattern_t*p,double t,int v,double a=1){cairo_pattern_add_color_stop_rgba(p,t,(v>>16&255)/255.,(v>>8&255)/255.,(v&255)/255.,a);}
 void grad(int l,int m,int r,double w=50,double y=0){
  auto p=cairo_pattern_create_linear(-w,y-10,w,y+10);stop(p,0,l);stop(p,.26,m);stop(p,1,r);cairo_set_source(c,p);cairo_pattern_destroy(p);
 }
 void stroke(double w,int v=line,double a=1){col(v,a);cairo_set_line_width(c,w);cairo_stroke(c);}
 void paint(int v=-1,double w=0,int edge=line,double a=1){if(v>=0)col(v,a);if(w){cairo_fill_preserve(c);stroke(w,edge);}else cairo_fill(c);}
 void mv(double x,double y){cairo_move_to(c,x,y);}void ln(double x,double y){cairo_line_to(c,x,y);}
 void bez(double x,double y,double u,double v,double z,double k){cairo_curve_to(c,x,y,u,v,z,k);}
 void curve(P a,P u,P v,P b,double w,int color=line,double alpha=1){mv(a.x,a.y);bez(u.x,u.y,v.x,v.y,b.x,b.y);stroke(w,color,alpha);}
 void path(initializer_list<P> pts){bool first=true;for(auto v:pts){if(first)mv(v.x,v.y);else ln(v.x,v.y);first=false;}}
 void wire(initializer_list<P> pts,double w,int v=line,double a=1){path(pts);stroke(w,v,a);}
 void poly(initializer_list<P> pts,int v,double w=0,int edge=line){path(pts);cairo_close_path(c);paint(v,w,edge);}
 void oval(double x,double y,double r,double h,int v,double w=0,int edge=line,double a=1){
 save(x,y,0,r,h);cairo_arc(c,0,0,1,0,2*pi);end();paint(v,w,edge,a);}
 void halo(double x,double y,double w,double h,int v,double alpha){
 save(x,y,0,w,h);auto g=cairo_pattern_create_radial(0,0,0,0,0,1);stop(g,0,v,alpha);stop(g,.58,v,.56*alpha);stop(g,1,v,0);cairo_set_source(c,g);cairo_pattern_destroy(g);cairo_rectangle(c,-1,-1,2,2);paint();end();}
 void label(double x,double y,double sz,string t,int v){
#if __has_include(<cairo/cairo.h>)
 cairo_text_extents_t ext;cairo_select_font_face(c,"DejaVu Sans",CAIRO_FONT_SLANT_NORMAL,CAIRO_FONT_WEIGHT_BOLD);cairo_set_font_size(c,sz);cairo_text_extents(c,t.c_str(),&ext);double half=ext.x_advance*.5;
#else
 double ext[6];cairo_select_font_face(c,"DejaVu Sans",0,1);cairo_set_font_size(c,sz);cairo_text_extents(c,t.c_str(),ext);double half=ext[4]*.5;
#endif
 col(v);mv(x-half,y);cairo_show_text(c,t.c_str());cairo_new_path(c);}
};
struct Stick {
 int id=17;
 double turn=0,tilt=0,drop=0,lean=0,bob=0,look=0,blink=0,smile=.25,worry=0,brow=0,laugh=0,down=0;
 Lip lip{};
 P hands[2]={{-44,-110},{44,-110}}, elbows[2]={{-49,-133},{49,-133}};
 double knee=0;
 bool dad()const{return id==18;}
 void face(Pen& g){
  bool d=dad();double r=55;
  g.save(0,-232+drop*.32,tilt);
  int hair=id==21?0x5a301e:id==22?0x20171c:0x28191b;
  g.oval(0,0,56.8,55.6,line,1.4);
  g.grad(d?0xd38b49:0xe6a45b,d?0xb96e37:id==21?0xb9703b:0xcb8346,d?0x894525:0x9d542d,53);
  g.oval(0,-.6,53.4,52.3,-1,1.2,brown);
  g.curve({-48,-21},{-40,-46},{-15,-55},{3,-52},1.5,0xffcf79,.7);
  g.save(turn*29,-2+drop+down*3,0,1-.24*abs(turn),1);
  for(int j:{-1,1}){
   g.save(j*16.,0,0,j,1);
   double open=max(.035,1-max(blink,laugh*.99));
   g.halo(6,11,12,6,0xff9175,.34);
   if(id==17||id==13)for(int q=0;q<3;q++)g.oval(3+4*q,10+(q%2)*2,1,1,0x854022);
   if(open>.08){
    g.save(0,0,0,1,open);
    g.oval(0,.7,7.3,9.2,0xfff2d6,1.45);
    double dx=look*2.12*j,dy=down*1.8;
    g.oval(dx,dy,5.56,7.87,0x321918);
    g.curve({dx-3.2,dy+4},{dx-2,dy+6},{dx+1,dy+6},{dx+3,dy+4},1.5,0xa45223);
    g.oval(dx-1.64*j,dy-3.21,1.98,2.09,0xfffdf0);
    g.oval(dx+2.2*j,dy+1.39,.92,.92,0xffeba2);
    g.curve({-8,-2.9},{-3,-9},{3,-9},{8.5,-3},2.15);
    g.end();
   }else g.curve({-7,1},{-3,-3-4*laugh},{4,-3-4*laugh},{8,1},2.5);
   g.save(0,-15.4-3*brow*j-2*abs(brow),.27*worry-.11*smile);
   g.mv(-8,1);g.bez(-7,-4,-2,-4,2,-3);g.bez(6,-2,7,-1,9,1.6);g.bez(4,-.4,-1,-.4,-8,1);g.paint(line);
   g.end();g.end();
  }
  double a=max(laugh, double(lip.jaw)),w=(d?7:8)*(1+.33*abs(smile)+.49*laugh)*(.37+.79*lip.width)*(1-.24*lip.round);
  g.save(0,d?23:16);
  if(a<.055)g.curve({-w,-3*smile},{-.48*w,2.4*smile},{.48*w,2.4*smile},{w,-3*smile},1.92);
  else{
   double h=4+17*a;
   g.mv(-w,0);g.bez(-w*.52,-3.8,w*.52,-3.8,w,0);g.bez(w*.76,h,-w*.79,h,-w,0);cairo_close_path(g.c);g.paint(0x561626,2.1);
   if(a>.22)g.curve({-w*.39,h*.53},{-w*.2,h*.45},{w*.2,h*.45},{w*.39,h*.53},max(1.,3.7*a),0xcc5760);
   if(laugh>.3||lip.teeth>.25)g.curve({-w*.72,.6},{-w*.32,-.6},{w*.4,-.6},{w*.72,.6},2.15,light);
  }
  g.end();
  if(d){
   for(int j:{-1,1}){g.save(0,13,0,j,1);g.mv(0,0);g.bez(6,-3,12,5,17,6);g.bez(10,8,2,5,0,3);g.paint(0x30191a,1.4);g.end();}
   for(int j:{-1,1})g.wire({{22.*j,7},{18.*j,8}},1,0x793c2e,.7);
  }
  g.end();
  if(d){
   g.save(0,-12,-.05);
   g.mv(-54,-18);g.bez(-56,-77,47,-83,54,-21);g.ln(50,-16);g.bez(14,-32,-23,-33,-54,-18);
   g.grad(0x428982,0x21605d,0x153838);g.paint(-1,3.8);
   g.curve({-26,-27},{-26,-41},{-20,-59},{0,-61},1.4,0x80b3a1,.62);
   g.curve({35,-24},{33,-50},{20,-59},{0,-61},1.1,0x9dba97,.44);
   g.oval(0,-62,4.4,2.2,0x2d5959,1.6);
   g.save(turn*18,-43);g.oval(0,0,9,9,0xe4a345,1.5);g.poly({{0,-5},{1.5,-1.6},{5,-1.4},{2,1.4},{3.3,5},{0,3},{-3,5},{-2,1},{-5,-1.4},{-1.5,-1.6}},0xffedaf);g.end();
   g.mv(-53,-19);g.bez(-27,-35,31,-35,53,-19);g.bez(53+26*turn,-10,28+15*turn,-11,11+18*turn,-15);g.bez(-21+14*turn,-21,-35+14*turn,-10,-53,-19);g.paint(0x235855,3.1);
   g.curve({-48,-19},{-18,-29},{26,-29},{49,-20},1.3,0x6db2a1);
   g.end();
  }else if(id==13){
   g.mv(-52,-10);g.ln(-62,-34);g.ln(-49,-31);g.bez(-58,-45,-53,-61,-41,-71);g.ln(-34,-61);g.bez(-11,-90,23,-89,41,-83);g.ln(29,-70);g.bez(51,-66,62,-52,63,-39);g.ln(53,-42);g.ln(54,-9);g.ln(44,-12);g.ln(38,-37);g.ln(25,-44);g.bez(7,-34,-5,-27,-29,-23);g.ln(-21,-34);g.ln(-43,-25);g.ln(-45,-12);g.ln(-52,-10);
   g.grad(0xf25821,0xed3b22,0xb71e24,53,-36);g.paint(-1,3.2);
   g.curve({-39,-46},{-31,-55},{-6,-79},{23,-78},4.2,0xff9944);
   g.curve({-29,-44},{-20,-52},{-8,-58},{8,-64},2,0xffbd64);
   g.curve({39,-52},{47,-49},{48,-42},{49,-36},2,0x842127);
  }else if(id==21){
   g.oval(0,-39,44,18,hair,2.8);
   for(int i=-4;i<=4;i++)g.oval(11*i,-53+.99*i*i,11,12,hair,2.3);
   for(int i=-3;i<=3;i++)g.curve({11.*i-6,-56.+i*i},{11.*i-4,-61.+i*i},{11.*i,-62.+i*i},{11.*i+3,-60.+i*i},1.2,0xe19453,.52);
  }else{
   if(id==22)g.save(0,0,0,-1,1);else g.save();
   g.mv(-53,-10);g.bez(-56,-41,-41,-56,-21,-58);g.ln(-31,-70);g.ln(-8,-62);
   if(id==17){g.ln(7,-76);g.ln(10,-63);g.bez(32,-69,44,-58,52,-56);g.ln(42,-50);}
   else {g.ln(17,-67);g.ln(10,-58);}
   g.bez(52,-46,54,-22,54,-8);g.ln(43,-27);g.ln(39,-18);g.ln(32,-35);
   g.bez(16,-42,9,-32,-13,-26);g.ln(-7,-36);g.bez(-28,-31,-38,-34,-47,-14);g.ln(-48,-20);g.ln(-53,-10);
   g.paint(hair,3.3);
   g.curve({-43,-38},{-28,-51},{-3,-45},{19,-57},2.4,0x74443a,.58);
   g.curve({-35,-36},{-19,-43},{-11,-41},{-4,-45},1,0xd08955,.52);
   g.end();
  }
  g.end();
 }
 void draw(Pen&g){
  bool d=dad();
  for(int j:{-1,1}){
   double x=16*j;P a={x+lean*99,-97+bob},k={x*1.21+j*knee,-49+bob*.45},b={j*21.,-4.3};
   g.curve(a,{a.x,-80.+bob},{k.x,-66.+bob},k,5.8);
   g.curve(k,{k.x,-29},{b.x,-22},b,5.8);g.wire({b,{b.x+5*j,-3.6}},6.7);
  }
  g.save(0,bob,lean);
  int cuff=id==13?0x3664da:d?0x509086:0xffe9c0,accent=id==17?0xdf9325:id==21?0x8b2731:0x244457;
  if(!d&&id!=13){
   g.save(-turn*16,-125,-.05);g.oval(0,0,39,36,accent,3.6);
   g.oval(0,7,39,21,accent,3.2);g.end();}
  for(int j:{-1,1}){
   g.save(28*j,-160,-.58*j,j,1);
   g.mv(-11,-12);g.bez(4,-13,12,-10,12,13);g.ln(-11,13);g.paint(cuff,3);
   g.oval(.5,13,11.4,4.4,d?0x295556:0xd69c68,2.2);g.wire({{-10,6},{10,6}},1,d?0xf6c26f:0x783c32);
   g.end();
  }
  g.mv(-28,-170);g.bez(-23,-190,21,-190,28,-170);g.bez(32,-146,30,-121,33,-99);g.bez(25,-89,-22,-89,-33,-99);g.bez(-32,-122,-31,-162,-28,-170);
  if(id==13)g.grad(0x5995fe,0x305be0,0x1f3986,33,-133);else if(d)g.grad(0x90b6a2,0x4e9189,0x275755,32,-139);else g.grad(0xfff3d6,0xffebc6,0xcfa979,32,-139);
  g.paint(-1,3.3);
  g.curve({-32,-101},{-17,-94},{19,-94},{32,-101},1.5,d?0x113c39:0x8a5234);
  if(id==13){
   g.poly({{2,-162},{-16,-129},{-4,-129},{-11,-104},{18,-140},{5,-140},{13,-162}},0xffc529,1.9);
   g.curve({-22,-180},{-19,-159},{18,-159},{23,-180},3.9,line);
  }else{
  g.poly({{-16,-177},{0,-153},{16,-177}},0x824122,2.2);
  for(int j:{-1,1}){
   g.save(0,0,0,j,1);
   g.poly({{0,-155},{12,-181},{20,-174},{17,-151},{7,-157}},cuff,1.6);
   if(!d&&id!=13){g.curve({26,-169},{34,-156},{30,-135},{32,-115},7,line);
    g.curve({26,-169},{34,-156},{30,-135},{32,-115},4.2,accent);
    g.poly({{27,-128},{34,-128},{34,-122},{27,-122}},0xfdbd4c,1.4);}
   g.end();
  }
  if(d){
   for(int j:{-1,1}){
    g.save(j*16,-128);
    g.poly({{-10,-9},{10,-9},{9,6},{0,10},{-9,6}},0x407972,1.6);
    g.wire({{-9,-5},{0,-2},{9,-5}},1.3);
    g.oval(0,.3,1.3,1.3,0xffcf71);g.end();
   }
   g.poly({{-27,-151},{-5,-151},{-5,-141},{-27,-141}},light,1.4);g.label(-16,-144,6.4,"ISKO",line);
   g.wire({{0,-153},{0,-96}},1.05);for(int j=0;j<4;j++)g.oval(2.8,-148+j*14,1.6,1.6,0xffd585,.6);
   g.wire({{12,-139},{12,-147}},2,0xe09d34);g.wire({{16,-139},{16,-150}},2.1,0x5d2130);
  }else{
   g.poly({{-5,-157},{4,-157},{3,-149},{7,-122},{0,-117},{-6,-122},{-3,-149}},0x612032,1.5);
   g.oval(17,-140,6,7,0xb04336,1);g.oval(17,-140,3.2,4.4,0xf6bc47);
   double w=sin(T*6+id)*1.6+lean*58;
   g.wire({{-19,-174},{w,-128},{20,-172}},4.5,line);g.wire({{-19,-174},{w,-128},{20,-172}},1.1,0xf8bf61);
   g.save(w,-119,-.123-.027*w);
   g.poly({{-10,-10},{10,-10},{10,12},{-10,12}},0xffefc9,1.35);
   g.wire({{-8.6,-8},{8.6,-8}},2.9,0x932c33);g.oval(0,-1,4.3,4.3,0xc4824e,.8);
   g.oval(0,-3,4.3,2,0x3a2021);g.label(0,8,3.65,id==17?"MIGUEL":id==21?"NICO":"JAY",line);g.end();
  }
  }
  face(g);g.end();
  for(int j:{-1,1}){
   P a={35*j+lean*151,-148+bob+lean*j*36},h=hands[j>0],e=elbows[j>0];
   P u=a*.23+e*.77,v=h*.24+e*.76;
   g.wire({a,u},5.55);g.curve(u,e,e,v,5.55);g.wire({v,h},5.55);
   g.oval(h.x,h.y,8.25,8.4,0x37191f,1.1);
  }
 }
};
// The character remains a drawing. Follow the projected body axis and keep
// hand targets on their world-space handles throughout camera moves.
struct Pin{
 V foot;double angle,unit;
 Pin(V p,float size){
  foot=cam.proj(p);V up=cam.proj(p+Y*(2.32f*size))-foot;
  angle=atan2(up.x,-up.y);unit=hypot(up.x,up.y)/232.;
 }
 P local(V world)const{
  V q=cam.proj(world)-foot;return {(cos(angle)*q.x+sin(angle)*q.y)/unit,(cos(angle)*q.y-sin(angle)*q.x)/unit};
 }
 void draw(Pen&g,Stick& a)const{if(unit<.001||foot.z<=0)return;g.save(foot.x,foot.y,angle,unit,unit);a.draw(g);g.end();}
};
}
