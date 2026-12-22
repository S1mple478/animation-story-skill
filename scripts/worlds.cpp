#include "troupe.h"
using coverage::Pose;using cel::Pen;using troupe::Player;
namespace atlas{
struct Lamp{V p;float r;int col;};vector<Lamp> lamps;
const int gold=0xe6a13d|metal,red=0xbe2629|wood,black=0x292234;
void pole(V p,float r,float h,int c){tube(p,p+Y*h,r,r,c,12);}
void lanternPost(V p){
 Push l{M(p)};pole({},.048,2.38,black);pole({},.105,.25,gold);
 for(float h:{1.95f,2.31f,2.83f})box({0,h,0},{.44,.074,.44},h<2?gold:black);
 for(int i:{-1,1})for(int j:{-1,1})box({.171*i,2.59,.171*j},{.031,.53,.031},black);
 box({0,2.58,0},{.33,.53,.33},0xffdf85|glow);
 for(float y:{2.39f,2.74f})for(int j:{-1,1}){
  box({0,y,.17*j},{.34,.017,.012},0x8b4524);
  box({.17*j,y,0},{.012,.017,.34},0x8b4524);
 }
 for(int k=0;k<4;k++)box({0,2.889+.028*k,0},{.526-.093*k,.032,.526-.093*k},0x39222a|wood);
 pole({0,2.978,0},.048,.093,gold);
 ball({0,3.057,0},.061,gold,10);
 lamps.push_back({p+Y*2.58f,1.01,0xff9026});
}
void gate(){
 for(int j:{-1,1}){
  pole({j*1.718,0,0},.24,5.7,red);pole({j*1.718,0,0},.29,1.2,black);
  pole({j*1.718,1.2,0},.29,.1,gold);
 }
 box({0,4.46,0},{6.2,.27,.33},red);box({0,5,0},{.65,.94,.26},gold);box({0,5,.153},{.54,.82,.1},black);
 for(int i=-8;i<=8;i++){
  float dy=.007*i*i;Push t(M(V{.43*i,5.65+dy,0})*rz(.032*i));
  box({},{.46,.42,.41},red);box({0,.235,0},{.47,.19,.65},black);
 }
}
void roof(V,float);
#include "scenery.h"
void bridge(){
 lake();
 for(int k=-40;k<24;k++){
  beam({0,-.07,.44*k},{4.9,.14,.435},troupe::dye(0xac6348,.93+.137*randomUnit(k*741))|wood,.009);
  for(int j:{-1,1})for(float h:{-.113f,.113f})
   pole({1.78*j,.0002,.44*k+h},.023,.003,0x563b30|metal);
 }
 for(int i=0;i<105;i++){
  float x=4.36*randomUnit(i*357)-2.18,z=16.43*randomUnit(i*343)-12.1;
  if(abs(x)<.91&&z>-.24)continue;
  float a=6.28*randomUnit(i*721);
  leaf({x,.0021,z},V(.052*cos(a),0,.052*sin(a)),V(-.022*sin(a),0,.022*cos(a)),i%2?0xff9eaf:0xffbfd2);
 }
 for(int j:{-1,1}){
  for(int i=-8;i<5;i++){
   V p(j*2.32,0,i*1.78-.44);
   box(p+Y*.123,{.212,.246,.212},0x512b29|wood);box(p+Y*.244,{.22,.04,.22},gold);box(p+Y*.52,{.17,1.04,.17},red);
   pole(p+Y*1.03,.12,.13,black);ball(p+Y*1.17,.095,gold,10);
   if(!(i%2))lanternPost(p-X*(j*.29));
  }
  for(int k=-17;k<11;k++)for(float y:{.42f,.92f}) box({j*2.32,y,k},{.154,.12,1.01},red);

 }
 {Push q{M(V{0,0,-13})};gate();}
}
void roof(V p,float w){
 Push a{M(p)};
 for(int i=-12;i<=12;i++){
  float x=i*w/12,lip=.0029*i*i;
  Push b(M(V{x,lip,0})*rz(.069*i/w));
  box({0,0,0},{.088*w,.16,w*1.69},0x362735);
  box({0,-.106,.0},{.088*w,.08,w*1.645},0xd48244);
  for(int j:{-1,1}){
   tube({0,.06,.84*w*j},{0,.92,0},.08,.078,0x655063,6);
   Push c(M(V{0,.466,.41*w*j})*rx(1.02*j/w));
   box({},{w*.088,.12,w*.845},0x544050);
  }
 }
}
void autumn(float t){cortile();bamboo(t);}
#include "travel.h"
#include "road.h"
#include "railway.h"
#if !__has_include(<cairo/cairo.h>)
extern "C" void cairo_surface_mark_dirty(cairo_surface_t*);
#endif
#include "light.h"
void air(Pen&g,int scene){
 for(auto l:lamps){
  V q=cam.proj(l.p);if(q.z<1)continue;float r=cam.foc*l.r/q.z;
  if(q.x>=0&&q.x<W&&q.y>=0&&q.y<H&&depth[int(q.y)*W+int(q.x)]<q.z-.25)continue;
  g.halo(q.x,q.y,r,r,l.col,.36+.021*sin(T*9+q.z));
 }
 if(scene>1)return;
 for(int k=0;k<144;k++){
  V q=cam.proj({4.8*sin(k*8.34+.35*T)+.25*cos(T*3+k),8.7-fmod(k*1.71+T*(.57+.18*sin(k)),8.7),-5+6.43*sin(k*2.62)});
  if(q.z<.81)continue;
  double r=cam.foc*.054/q.z;
  g.save(q.x,q.y,T*2+k,r,r);
  if(!scene)g.oval(0,0,1.1,.46+.24*cos(k+T*3),k%2?0xf8889f:0xffcddd);
  else g.poly({{-1,0},{-.6,-.3},{-.83,-.81},{-.18,-.65},{0,-1.37},{.38,-.54},{1,-.83},{.72,-.157},{1.23,.18},{.09,.58},{-.19,1.1},{-.17,.55}},k%3?0xff8721:0xc73023);
  g.end();
 }
}
void shadowbody(V p,float a=1){
 ell(p+Y*(2.4*a),V(.49,.49,.39)*a,0,10);box(p+Y*(1.32*a),V(.68,1.32,.46)*a,0);
 for(int j:{-1,1}){
  float x=p.x==-.5?.312:.19;
  V foot=p+V(j*x,.072,0)*a;
  ell(foot,{.122*a,.077*a,.138*a},0,8);
  tube(foot,p+V(j*.16,.89,0)*a,.044*a,.056*a,0,7);
  tube(p+V(j*.28,1.82,0)*a,p+V(j*.465,1.06,0)*a,.066*a,.042*a,0,7);
 }
 if(T<3.75||p.x==-.5){ell(p+Y*(2.96*a),{.16*a,.155*a,.12*a},0,8);}
}
float ease(float a,float b,float t){
 float u=sat((t-a)/(b-a));return u*u*u*(10+u*(-15+6*u));
}
float glanceAt(float t,float start,float finish){
 return ease(start,start+.156,t)-ease(finish,finish+.22,t);
}
float blinkAt(float t,float start){
 return s(start-.063,start,t)-s(start+.018,start+.119,t);
}
void acting(Player &p,float t){
 float phase=.28*p.id;
 p.live=true;
 p.bob=1.62*sin(T*3.39+phase)+.39*sin(T*5.93+phase);
 p.tilt=.019*sin(T*3.54+phase);p.glance=.38*sin(T*1.8+phase);
 p.blink=blinkAt(t,.58+.17*sin(phase))+blinkAt(t,2.41+.38*cos(phase));
 p.nod=1.22*cos(T*3.71+phase);
 p.leftAdjust={3.52*sin(3.82*T+phase),2.3*sin(4.9*T+phase)};
 p.follow=.14*sin(4.7*T+phase);
}
#include "motor.h"
void frame(int f){
 lamps.clear();int n=f/225;float t=(f%225)/60.f; Pose p;
 auto move=[](Pose a,Pose b,float u){return coverage::between(a,b,.045f+sat(u)*.91f);};
 if(n==0){
  if(t<2.58)p=move({{0,1.79,0},2.50,5.56,-9,1},{{0,1.68,0},5.04,8.06,0,1.1},(t+.11)/2.68);
  else p=move({{0,1.38,-1.7},7.19,8.72,16,13},{{0,1.35,-2.2},8.17,10.24,19,19},(t-2.33)/1.79);
 }else if(n==1){
  if(t<1.2)p=move({{-.36,1.8,0},2.77,6.23,9,2},{{-.32,1.795,0},2.46,5.9,-3,0},(t+.31)/1.82);
  else p=move({{.04,1.45,0},5.96,8.19,-5,6},{{-.04,1.53,0},4.87,6.36,2,3},(t-1.18)/2.79);
 }else if(n==2){
  if(t<1.46)p=move({{0,.15,-2},11.9,11.4,12,31},{{.37,1.52,0},4.64,6.78,3,2},(t+.05)/1.55);
  else {
   float u=sat((t-travel::carStart)/(136.f/60));
   float k=.43*u+.57*s(0,1,u);
   float range=11.8-3.97*k;
   p={{-1.91f-.127f*k,1.21f+.09f*k,distanceRoad(t)+.13f},range*.568f,range,23.f-14*k,7.74f-4.9f*k};
  }
 }else{
  if(t<1.62)p=move({{.46,1.85,-.43},7.18,8.28,-7,4},{{1.51,1.94,0},4.42,6.31,-7,1},(t+.4)/2.05);
  else {
   float u=sat((t-travel::railCut)/2.1f),k=.28*u+.72*s(0,1,u);
   float range=15.2f-6.14f*k;
   p={{.4f-1.89f*k,1.86f+.33f*k,lead(t)-1.17f+.94f*k},range*.696f,range,-12.f-6*k,34.f-28*k};
  }
 }
 coverage::take(f,p);coverage::daylight({0,0,0},16);
 if(n==2||n==3){
  sun=(n==3?V(-.69,.61,.73):V(-.92,1.02,.64)).unit();
  V mid(0,0,n==2?10:3); light.set(mid+sun*40,mid,L,L,36,true);
  if(site::testing){
   float last=t-1.f/60;
   if(n==2&&f>538)travel::test(distanceRoad(t),distanceRoad(last),.369,5);
   if(n==3&&f>675){
    travel::test(lead(t),lead(last),.55,7);
    travel::test(lead(t),lead(last),.37,6);
    if(f>773){
     travel::test(other(t),other(last),.55,7);
     travel::test(other(t),other(last),.37,6);
    }
   }
  }
 }
 if(!n)bridge();else if(n==1)autumn(t);else if(n==2){road(t);if(t>=1.46)convertible(t);}else rail(t);
 if(site::testing){
  if(n<2 || (n==2&&t<1.46) || (n==3&&t<1.62)){
   V base=n==0?V():n==1?V(-.5,0,0):n==2?V(-.36,0,0):V(1.54,.298,0);
   cel::Pin u(base,1.);
   if(u.foot.y>H*.952||u.foot.y-320*u.unit<.072*H||96*u.unit>W*.422){
    cerr<<"Frame "<<f<<" lacks room around a standing character"<<endl;exit(9);
   }
  }
  return;
 }
 int lim=faces.size();V hero=!n?V():n==1?V(-.5,0,0):n==2?V(-.36,0,0):V(1.54,.298,0);
 if(n==1){shadowbody({-2.36,0,-2.57},.91);shadowbody({2.38,0,-2.6},.91);}
 if(n==2&&t<1.46)shadowbody({1.5,0,-1.52},.91);
 if(n<2||(n==2&&t<1.46)||(n==3&&t<1.62))shadowbody(hero);
 if(!n&&t>=2.58)shadowbody({.47,0,3.08});
 finishWorld(n,lim,t);
 Pen g;air(g,n);
 if(n==0){
  Player a(25),b(26);acting(a,t);a.night=b.night=true;
  float detect=ease(.14,.69,t),dip=ease(.53,.98,t),lift=ease(.97,1.85,t),settle=ease(1.73,2.32,t),release=ease(2.66,3.54,t);
  a.turn=-.44+.88*detect-.23*settle-.42*release;
  a.tilt+=.092*detect-.159*lift+.082*settle-.053*release;
  a.glance=-.62+1.45*glanceAt(t,.06,2.22);a.brow=2.61*detect-1.75*lift;
  a.nod+=6*dip-10*lift+4*settle+4*sin(pi*release);
  a.crouch=5.5*(dip-lift);a.shift=5*lift-3*release;
  a.p.pose="lantern";a.raise=-9*dip+97*lift-12*settle-36*release;
  a.reach=-9+38*lift-7*settle-10*release;
  a.lean=-.031*detect+.061*dip-.079*lift+.045*settle;
  a.wrist=-.14*sin(pi*lift)+.27*exp(-2.86*max(0.f,t-1.63f))*sin(8.18*(t-1.63))*s(1.63,1.72,t)-.13*sin(pi*release);
  a.follow=.62*sin(5.43*t)*lift;a.leftAdjust={6*sin(4*t)-7*lift,-19*lift+12*release};
  castPlayer(g,a,hero,1);
  cel::Pin pin(hero,1);g.save(pin.foot.x,pin.foot.y,pin.angle,pin.unit,pin.unit);
  g.save(a.shift,a.bob+a.crouch,a.lean);g.halo(51,-142-a.raise*.56,64,79,0xff9c2d,.16+.09*lift);g.end();g.end();
  if(t>=2.58){
   b.rear=true;b.live=true;double bow=sin(pi*ease(2.67,3.62,t));
   b.tilt=-.24*bow;b.nod=6*bow;b.crouch=4*bow;b.lean=.055*bow;
   castPlayer(g,b,{.47,0,3.08},1);
  }
 }else if(n==1){
  for(int j:{-1,1}){
   Player a(j<0?42:45);acting(a,t+.33*j);a.turn=-j*.48;
   float start=1.87+.077*j,k=s(start,start+.25,t)-s(start+.39,start+.92,t);
   a.raise=12+8*sin(4*t+j)+34*k;a.lean=-j*.072*k;a.nod-=5*k;
   a.tilt-=j*.123*k;a.motion=-.47*k;
   castPlayer(g,a,{j<0?-2.36:2.38,0,j<0?-2.57:-2.6},.91);
  }
  float prep=ease(.86,1.64,t),strike=s(1.653,2.04,t),release=ease(2.27,3.39,t);
  float recoil=ease(2.01,2.27,t), brace=ease(1.23,1.84,t);
  Player a(41);acting(a,t);a.p.mood="stern";a.blink=1-s(.56,.81,t)+blinkAt(t,2.95);
  a.turn=.09+.46*s(.51,1.13,t);a.glance=.72;a.brow=2.6*(1-prep);
  a.nod+=6*(1-prep)+3.5*strike-2*release;
  a.stance=13;a.shift=-9*prep+22*strike-12*release;
  a.crouch=5*prep+9*strike-5*recoil-8*release;
  a.tilt+=-.105*prep+.178*strike-.076*release;
  a.lean=-.05*prep+.147*strike-.021*recoil-.07*release;
  a.raise=62*prep-69*strike+12*recoil+4*release;
  a.reach=5+7*prep+11*strike-8*release;
  a.motion=-.85*prep+2.28*strike-.16*recoil-.95*release;
  a.follow=.98*brace-2*strike+1.36*recoil-.34*release;
  castPlayer(g,a,hero,1);
  if(t>=1.84999&&t<2.14){
   V q=cam.proj({.815,1.45,-.38});double k=cam.foc/q.z;double u=(t-1.84999)/.33;
   g.save(q.x,q.y,1.52*(u-.5),k,k);
   g.mv(-.55,-1.49);g.bez(.92,-.51,.42,.18,.22,.76);g.bez(.33,.04,.68,-.57,-.55,-1.49);g.paint(0xfffce3,0,0,1-u);
   for(int i=0;i<14;i++)g.wire({{u*cos(4*i),u*sin(4*i)},{1.18*u*cos(4*i),1.18*u*sin(4*i)}},.022,0xffe479,1-u);
   g.end();
  }
 }else if(n==2){
  if(t<1.46){
   Player a(57),b(66);acting(a,t);acting(b,t+.17);
   float pre=ease(.14,.56,t),point=ease(.48,1.137,t),settle=ease(1,1.41,t);
   a.p.pose="point";a.turn=-.3+.91*ease(.19,.81,t);a.glance=.74;
   a.raise=-72-6*pre+93*point-10*settle;a.reach=-61-2*pre+63*point-1*settle;
   a.lean=-.03*pre+.084*point-.028*settle;a.tilt=-.14*point+.069*settle;
   a.shift=6*point;a.crouch=4*(pre-point);a.leftAdjust={-11*point,-7*point};
   b.turn=-.47+.96*ease(.74,1.44,t);b.tilt+=.14*sin(pi*ease(.81,1.46,t));
   b.nod+=7*sin(pi*ease(.73,1.34,t));b.wrist=.106*sin(t*5);b.raise=16*s(.39,1.41,t);
   castPlayer(g,b,{1.5,0,-1.52},.91);castPlayer(g,a,hero,1);
  }else car(g,t);
 }else{
  if(t<1.62){
   Player a(76);acting(a,t);
   double pre=ease(.05,.45,t),wave=ease(.347,1.02,t),settle=ease(.93,1.35,t),back=ease(1.26,1.82,t);
   a.turn=-.53+.87*ease(.29,.87,t)-.39*back;
   a.glance=-.74+1.39*glanceAt(t,.27,1.13);
   a.raise=-12*pre+138*wave-19*settle+8*back;
   a.reach=-7*pre+35*sin(pi*wave)+19*wave+6*settle-14*back;
   a.wrist=.47+.17*pre-.76*wave+.29*settle-.165*back;
   a.lean=.024*pre-.094*wave+.052*settle;a.shift=6*wave;
   a.crouch=5*pre-5*wave;a.nod-=4*wave-4*settle;
   a.tilt+=.17*wave-.163*settle;a.leftAdjust={-16*wave,-15*wave};
   castPlayer(g,a,hero,1);
  }
  for(int j=(t<1.62?0:1);j>=0;j--)for(int i=31;i>=0;i--){
   float age=fmod(.072*i+t+.026*j,2.304);
   float zEmit=j?other(t-age):lead(t-age);
   V c(j?2.93:-1.67,4.824f,zEmit-1.23f);
   V q=cam.proj(c+V(.36*age*sin(i*4.64)+age*.33,age*(1.97+.29*cos(i*3.25)),age*.52));
   if(q.z<.9)continue;
   float r=cam.foc*(.168+.64*age)/q.z;
   float alpha=.55*sq(1-age/2.304)*s(0,.081,age);
   for(int k=0;k<4;k++){
    float a=i*1.23+k*1.57+age;
    g.halo(q.x+.48*r*cos(a),q.y+.51*r*sin(a),.86*r,.79*r,k?0xfff9ea:0xc4c5ca,alpha*.68);
   }
  }
 }
}
}
int main(int argc,char**argv){
#ifdef _WIN32
 _setmode(_fileno(stdout),_O_BINARY);
#endif
 if(argc==2&&string(argv[1])=="--check"){
  start(144);atlas::site::testing=true;
  for(int f=0;f<900;f++)atlas::frame(f);
  cout<<atlas::travel::checks<<" forward and rolling-contact tests. 900 scene frames checked. Minimum horizontal gaps, in scene units: pines to reserved train path "<<atlas::site::treeGap<<", station to reserved train path "<<atlas::site::deckGap<<", between train paths "<<atlas::site::gap(atlas::site::train(0),atlas::site::train(1))<<".\n";
  return 0;
 }
 if(argc<3)return 1;
 start(atoi(argv[1]));int a=atoi(argv[2]);
 for(int j=0;j<(a<0?-a:argc-2);j++){
  int index=a<0?atoi(argv[3])+j:atoi(argv[j+2]);
  atlas::frame(index);fwrite(rgb.data(),1,rgb.size(),stdout);
 }
}
