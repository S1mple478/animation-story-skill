#include "stick.h"
namespace av{
#include "plane.h"
void basefield(){
 
 for(int j=-6;j<=6;j++){
  box({4.f*j,-2.059,0},{.024,.009,45},seam);
  box({0,-2.059,4.f*j},{54,.009,.024},seam);
  for(int k:{1,-1})box({k*5.7,-2.055,j*4.f},{.16,.012,3.5},gold);
 }
 for(int j=-7;j<=7;j++){
  float x=j*6;
  float z=-23-hash0(j)*4;
  box({x,-.61,z},{5.72,3,5.87},(j%2?0x687589:0x955447)|crust);
  for(int k:{-1,1}){
   Push roof(M(V{x+k*1.49,1.27,z})*rz(-.269*k));box({},{3.29,.143,6.14},0x536281|metal);
  }
  box({x,-.7,z+2.95},{4.78,2.71,.1},navy);
  for(int k=-3;k<=3;k++)box({x+k*.705,.42,z+3.03},{.62,.367,.1},0xffdfa1|glow);
  for(int k=0;k<6;k++){
   V p{x-3+k,-2,-31-hash0(k)*4};
   tube(p,p+Y*(5+hash0(k+j)*4),1.86,.06,(k%2?0x437334:0x2c6653),8);
  }
 }
}
void bluegrid(){
 box({0,-1.1,0},{70,.2,70},0x0b3456|crust);
 for(int k=-30;k<=30;k++){
  float w=k%5?.012:.032;
  int c=k%5?0x235476:0x357999;
  box({k,-.99,0},{w,.012,62},c);box({0,-.99,k},{62,.012,w},c);
 }
 for(int i:{-1,1})for(int j:{-1,1}){
  box({i*6.85,-.964,j*6.1},{1,.012,.056},0xffc141|glow);
  box({i*7.323,-.964,j*5.65},{.056,.012,.96},0xffc141|glow);
 }
}
void wreckage(){
 
 for(int i=0;i<260;i++){
  float x=hash0(3*i)*33-16,z=hash0(3*i+1)*23-16,r=.05+hash0(3*i+2)*.49;
  if(abs(x)<3.4&&z>3)r*=.38;
  ell({x,-.81,z},{1.5*r,r*.67,r},(i%2?0x3f6359:0x725657)|crust,8);
  if(i%3==0)for(int j=-1;j<=1;j++){
   float v=r*(1.2+hash0(1+i+j)*1.8);
   ribbon3({x,-.81,z},{x+j*r,-.81+v*.58,z+.2},{x+j*r+sin(T*1.77+i)*v*.21,-.81+v,z+.42},r*.134,0x286551,.92,6);
  }
 }
}
bool bet(float a,float b){return T>=a&&T<b;}
void signal(Pen& g,V p,float r,int color,float amp=1){
 V q=cam.proj(p);float sc=cam.foc/q.z*r;
 g.halo(q.x,q.y,sc*1.32,sc*1.32,color,.22*amp);
 g.oval(q.x,q.y,sc,sc,-2,0);
}
void mark(Pen&g,V p,float size,float amt,int c){
 if(amt<.02)return;
 V q=cam.proj(p);float r=size*cam.foc/q.z;
 g.halo(q.x,q.y,r*1.41,r*1.41,c,.21*amt);
 for(int i=0;i<4;i++){
  g.save(q.x,q.y,i*pi*.5);cairo_new_path(g.c);cairo_arc(g.c,0,0,r*(1.28-.28*amt),.19,1.39);g.stroke(W*.009,0x0a223a,amt*.55);
  cairo_new_path(g.c);cairo_arc(g.c,0,0,r*(1.28-.28*amt),.19,1.39);g.stroke(W*.005,c,amt);g.end();
 }
}
void flight(int f){
 bool crash=bet(41.46,46.09)||bet(55.48,57.4);
 bool grid=bet(34.19,38.10)||T>=60.64;
 bool flying=bet(7.22,10.25)||bet(38.1,41.46)||bet(48.33,49.94)||bet(53.86,55.48);
 int shots=bet(46.09,51.54)?0:grid?2:1;
 mode=crash?2:flying?1:grid?3:0;
 span(1.35,3.15,{{2.26,.21,1.54},4.48,7,32,31},{{2.26,.21,1.54},2.66,5.31,8,13});
 span(7.22,10.25,{{0,.2,0},19.3,25,-44,12,-6},{{0,.2,0},10.81,17,-25,46,8});
 span(10.25,11.14,{{4.94,.24,.09},5.45,9,19,62},{{5.28,.29,-.25},3.95,7,13,69});
 span(11.14,11.9,{{0,.55,-4.45},6.31,10,149,39},{{0,.55,-4.45},4.99,8,141,51});
 span(11.9,12.65,{{0,.59,-.03},4.95,9,46,39},{{0,.59,-.34},3.92,8,58,46});
 span(12.65,13.95,{{0,.14,0},10.1,18,-9,76},{{0,.14,0},16.79,22,0,87});
 span(20,23.35,{{.65,.44,1},7,12,41,46},{{2.26,.28,1.32},3.13,5.61,13,21});
 span(34.19,38.10,{{0,0,0},17.74,27,1,88},{{.46,0,.19},15.55,22,-6,72});
 span(38.10,41.46,{{-.62,.24,-1.2},8,13,142,51,-13},{{0,.09,0},18.91,26,197,15,4});
 span(41.46,43.02,{{-2.26,.16,1.04},3.46,5.8,-22,35},{{-2.26,.18,.78},4.62,7.9,-39,20});
 span(43.02,46.09,{{0,.32,.09},10.42,15,-34,17},{{0,.87,.1},16.88,21,-23,10});
 span(46.09,48.33,{{2.26,.58,.88},4.08,7,52,33},{{2.26,.33,1.27},3.56,6,27,20});
 span(48.33,49.94,{{0,.29,-1.3},19.2,28,5,39,7},{{0,1,-2},27.65,36,-9,27,0});
 span(53.86,55.48,{{0,.11,0},17,23,-19,54},{{0,.25,0},14.23,18,0,82});
 span(55.48,57.40,{{0,.25,0},14.23,18,0,82},{{0,.1,0},17.2,21,16,47});
 span(60.64,64,{{0,.29,.42},15.71,24,-4,76},{{0,.29,.05},17.95,28,0,89});
 sun=V(-.55,1,.58).unit();light.set(sun*38,{},L,L,16.5,true);
 if(!crash&&!grid&&!flying)basefield();
 if(crash)wreckage();
 if(grid)bluegrid();
 if(flying){
  for(int j=-3;j<=3;j++)for(int k=-3;k<=2;k++){
   float x=22*j+14*hash0(53*j+k)-8,z=fmod(22.*k+T*8.7+hash0(j)*19+132,132.)-81.;
   if(hash0(k+4*j)<.39)continue;float y=-11-hash0(j+k)*6;
   for(int i=0;i<13;i++)ell({x+hash0(47*i+j*3)*8,y+hash0(i+j)*1.22,z+hash0(19*i+k)*4},{1.91+hash0(i+j),1.21+hash0(i+k)*1.6,2.1},0xf4f7ff,16);
  }
  if(bet(48.33,49.94))for(int j:{-1,1}){
   Push other(M(V{j*10.8,2.5+j*.4,-14.f+j*1.67})*rz(.05*j));bomber(0,-T*31);
  }
 }
 float bank=flying?.098*sin(2*T):0;
 {Push rock(M(Y*(flying?.185*sin(T*3):0))*rz(bank));bomber(shots,flying?-T*32:.96,bet(46.09,48.33),crash,!grid&&!crash&&!flying);}
 render();
 Pen g;
 if(crash){
  for(int j=0;j<12;j++){
   g.save((j*.138-.45)*W+W*.051*sin(T*.47+j),0,.28);
   g.path({{0,0},{W*.049,0},{W*.135,H*1.38},{0,H*1.38}});g.paint(0x6ff5ff,0,0,.041);g.end();
  }
  for(int i=0;i<170;i++){
   float x=hash0(i)*W+.012*W*sin(T+i),y=H*(1-fmod(hash0(i*2+5)+T*(.031+.046*hash0(i+6)),1.));
   float r=.0011*W*(1+2*hash0(i+4));
   g.oval(x,y,r,r,0xcdffff,0,0,.17+.26*hash0(i));
  }
 }
 if(bet(1.35,3.15)||bet(20,23.35)||bet(46.09,48.33))mark(g,{2.26,.16,1.8},.83,pulse(1.77,2.05,2.86,3.15)+pulse(21.21,21.67,23,23.35)+pulse(47.68,47.9,48.16,48.33),0x80ffb1);
 if(bet(10.25,12.65)){
  if(T<11.14)mark(g,{5.15,.47,.12},.65,pulse(10.27,10.45,10.94,11.14),0xffc423);
  else if(T<11.9)mark(g,{-.7,.42,-4.11},.72,pulse(11.15,11.33,11.68,11.9),0xffc423);
  else mark(g,{.27,.8,-.31},.61,pulse(11.92,12.1,12.4,12.65),0xffc423);
 }
 if(grid){
  for(int j:{-1,1})mark(g,V(j*2.26,.4,.94),1.19,pulse(36.46,36.97,37.92,38.1)+s(60.86,61.6),0x80ffb1);
  g.save(0,0,0,W/1080.,W/1080.);
  g.label(540,352,38,T<40?"DAMAGE SURVEY":"SURVIVORSHIP BIAS",0xf9e9bf);
  g.wire({{428,387},{652,387}},4,0xffb833);g.end();
 }
}
#include "brief.h"
void frame(int f){
 T=f/60.f;
 if(bet(1.35,3.15)||bet(7.22,13.95)||bet(20.6,23.35)||bet(34.19,49.94)||bet(53.86,57.4)||T>=60.64)flight(f);
 else brief(f);
}
}
int main(int argc,char**argv){start(atoi(argv[1]));int a=atoi(argv[2]);for(int j=0;j<(a<0?-a:argc-2);j++){int index=a<0?atoi(argv[3])+j:atoi(argv[j+2]);av::frame(index);fwrite(rgb.data(),1,rgb.size(),stdout);}}
