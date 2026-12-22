// Narrated hallway blocking, 900 frames. No personal footage, audio or external textures required.
#include "stick.h"
using coverage::Pose;
using cel::Pen;using cel::Pin;using cel::Stick;using cel::P;
int frameNo;
V spots[]={{-1.62,0,-1.28},{-.395,0,.405},{.584,0,.145},{1.492,0,.307}};
float sizes[]={1,.776,.733,.754};
V mopTip,mopGrip;
void shot(int a,int b,Pose f,Pose l){
 coverage::take(frameNo,coverage::between(f,l,float(frameNo-a)/(b-a-1)));
 coverage::daylight({0,1,-.64},11);
 coverage::interior(.85f,true,2.65f,1.413f,-3.18f);
}
void direct(int i){
 frameNo=i;
 if(i<64)shot(0,64,{{-1.04,.24,-.53},1.96,3.17,-43,60,-4},{{-1.27,.18,-.45},1.37,2.83,-19,68});
 else if(i<209)shot(64,209,{{-1.47,1.35,-1.06},2.568,4.49,-9,1},{{-1.605,1.89,-1.1},1.93,3.65,-4,-6});
 else if(i<340)shot(209,340,{{-.086,1.17,-.59},5.31,10.9,-43,35.264},{{-.123,1.17,-.55},4.71,9.32,-31,29});
 else if(i<465)shot(340,465,{{-.965,1.658,-.521},3.03,4.881,48,12},{{-1.322,2.016,-.842},2.38,4.49,27,10});
 else if(i<593)shot(465,593,{{.995,1.422,.26},2.347,3.73,-5,-6,4},{{1.031,1.56,.227},2.06,3.138,-7,-4});
 else if(i<669)shot(593,669,{{-.4,1.265,.44},1.93,3.65,-26,26,-5},{{-.394,1.526,.375},1.61,3.16,-14,18});
 else if(i<786)shot(669,786,{{-.483,1.474,.386},1.528,3.11,-13,1},{{-.403,1.697,.388},1.13,2.983,-9,0});
 else shot(786,900,{{-1.55,2.028,-1.24},1.943,3.24,4,-4},{{-1.592,2.253,-1.257},1.492,2.765,12,-3});
}
void setting(){
 if(frameNo<209||frameNo>=340){
 for(int i=-3;i<=3;i++){
  float u=2.913f*i;
  beam({u,3.96,.1},{.124,.118,6.697},0x84c7986b);
  for(int j=0;j<2;j++){
   beam({u+1.455f,3.922,-.91f+1.89f*j},{1.694,.087,.265},0x80191516);beam({u+1.455f,3.857,-.91f+1.89f*j},{1.595,.061,.19},0xfff3cb|glow);
  }
 }
 for(int h:{-1,1}){
  Push fan(M(V(h*1.46f,3.632,-.026))*ry(T*1.67));
  rod({},{0,.39,0},.023,0x80453023);
  tube({0,-.06,0},{0,.101,0},.134,.101,0x80734432,24);
  for(int i=0;i<4;i++){
   Push m(ry(i*pi/2)*rz(.045));
   beam({.49,0,0},{.806,.035,.142},0x84bd895e,.015);
   beam({.187,-.02,0},{.22,.027,.064},0x806a4530);
  }
 }
 }
 for(int j=-16;j<=14;j++)for(int i=-5;i<=5;i++){
  int h[]={0xbd6738,0xa75427,0xc27a3e,0xb66631,0xa65a2d};
  float u=i*1.92f+.48f*((j+16)%4);
  box({u,-.064,j*.309f},{1.916,.126,.306},h[(i+2*j+80)%5]|wood);
 }
 box({0,-.163,0},{21,.09,11},0x421f15);
 for(int i=-2;i<=2;i++){
  float x=i*4.52f;
  box({x,2.6,-3.75},{4.53,6,.36},0xffe2af|crust);
  beam({x,.13,-3.53},{4.52,.26,.135},walnut);
  beam({x,3.822,-3.448},{4.52,.147,.275},0xbd8653|wood);
  beam({x+2.196f,2,-3.425},{.205,4.21,.32},0xe8c186|crust);
  for(int j=0;j<6;j++)box({x-1.569f+.549f*j,4.418,-3.554},{.443,.64,.065},pane);
  float door=x+1.283;
  beam({door,1.519,-3.521},{1.489,3.077,.232},dark);
  beam({door,1.495,-3.395},{1.337,2.99,.112},0xa35427|wood);
  for(int u:{-1,1})for(int j=0;j<2;j++){
   V p(door+u*.299f,.453f+.76f*j,-3.321);
   beam(p,{.534,.668,.054},0x6f3218|wood);
   beam(p+Z*.027,{.463,.597,.051},0xbb6634|wood);
  }
  window({door,2.286,-3.351},.917,.872,walnut,3);
  beam({door-.52f,1.425,-3.239},{.13,.283,.058},brass);ball({door-.52f,1.431,-3.162},.078,brass,20);
  for(int u=0;u<3;u++)beam({door+.68f,.41f+1.055f*u,-3.304},{.046,.168,.059},brass);
  beam({door,3.322,-3.48},{1.638,.399,.149},walnut);
  beam({door,3.322,-3.392},{1.572,.331,.04},0x215033);
  float m=x-.807;
  if(i!=0){
   window({m,2.036,-3.532},2.301,2.067,0x7a4128|wood,5);
   for(int j=0;j<8;j++)box({m,1.155f+j*.249f,-3.301},{2.251,.027,.183},0xb69269|wood);
   fern({m+.3f,0,-2.791},.274);
  }else{
   beam({m,2.032,-3.50},{2.324,1.904,.164},walnut);
   beam({m,2.032,-3.413},{2.212,1.791,.04},0xb47e45|crust);
   beam({m,2.734,-3.367},{2.131,.292,.063},0x365334);
   for(int k=-2;k<=2;k++)for(int j=0;j<2;j++){
    Push rot(M(V(m+k*.411f,1.607f+j*.647f,-3.359))*rz(.07*sin(4*k+j)));
    box({},{.36,.533,.014},ivory);
    int col[]={0x859e47,0xc94d30,0xda9140,0x418889,0x985357};
    box({0,.196,.012},{.299,.065,.018},col[k+2]);
    for(int n=0;n<4;n++)box({0,-.024f-.048f*n,.014},{.24f+.05f*cosf(k+j+n),.009,.009},0x795748);
    ball({0,.237,.019},.019,0xb33932);
    if((k+j)%2)box({-.016,-.114,.023},{.117,.154,.013},col[2-k]);
   }
   wallclock({-5.245,3.362,-3.226});
  }
  if(frameNo<209||frameNo>=340)for(int j=0;j<5;j++){
   float a=x-1.808f+j*.904f;
   box({a,4.093,-.837},{.905,.092,5.32},0x84f9e1af);
  }
  if(frameNo<209||frameNo>=340){
   beam({x,3.942,-1.841},{4.52,.173,.189},0x84ba8459);
   beam({x,3.924,-2.079},{1.698,.099,.348},iron|glow);beam({x,3.853,-2.079},{1.536,.056,.193},0xffefbd|glow);
  }
 }
 for(int j=-30;j<30;j++){
  auto at=[](float u){return V(u,3.85-.316*cos(u*1.38),-1.78);};
  V a=at(.329*j),b=at(.329*(j+1));
  rod(a,b,.006,dark,4);
  int c[]={0xeba71a,0xb92c41,0x2d8176,0xe95532,0x7e9e45,0xdd4e75};
  V p=mix(a,b,.5)-Y*.302+Z*(.078*sin(2.43*T+j*.732));
  int k=point(mix(a,b,.065),Z);point(mix(a,b,.935),Z);point(p,Z);tri(k,k+1,k+2,c[(j+30)%6]|cloth);
 }
 for(int i:{-1,1}){
  float x=i*3.339;
  Push desk(M(V(x,0,.62))*ry(.251*i));
  for(int j:{-1,1})for(int q:{-1,1}){
   V p(.514*j,.034,.307*q);rod(p,p+Y*.911,.026,iron);
   tube(p-Y*.023,p+Y*.073,.04,.036,dark);
  }
  beam({0,.893,0},{1.224,.193,.753},walnut);beam({0,1.01,0},{1.301,.067,.819},0xaf6234|wood);
  pages({.204,1.044,-.023},3);
  fern({-.384,1.045,.016},.116);
  fern({.291,0,1.5},.293);
 }
 for(int i=-4;i<=4;i++){
  Push paper(M(V(.73f*i,.004,1.8+.56*cos(i*9)))*ry(.511*i));
  box({},{.213,.004,.295},ivory);for(int k=0;k<7;k++)box({0,.003,.03f*k-.1f},{.173,.002,.003},0x8e9f99);
 }
}
void tools(){
 float a=sin(T*3.951+2.308)*(1-s(13.19,13.68));
 V p=spots[0];mopTip=p+V(.669+.536*a,.092,.742);mopGrip=p+V(.641-.068*a,2.131,.494);
 rod(mopTip,mopGrip,.034,0xb66a2b|wood);rod(mix(mopTip,mopGrip,.829),mopGrip,.037,0x275653);
 tube(mopTip,mopTip+Y*.189,.089,.06,0x336a68);
 for(int j=0;j<27;j++){
  V u(cos(2.39*j)*.247,-.063,sin(2.39*j)*.22);
  ribbon3(mopTip+Y*.073,mopTip+u*.53+Y*.02,mopTip+u-X*(.075*cos(T*3.951+2.308)*(1-s(13.19,13.68))),.035,j%2?0xffead2:0xd5c5a8,.38,6);
 }
 V q=p+V(-.614,0,.425);
 lathe(q,{1,1,1},0x237579,{{0,.22,-1,0},{.014,.223,0,1},{.517,.285,0,1},{.53,.316,0,1},{.53,.267,1,0},{.024,.192,0,-1}},36);
 tube(q+Y*.344,q+Y*.355,.25,.25,0x5d8691|glass);
 arc(q+V(-.283,.476,0),q+V(0,.329,.766),q+V(.283,.476,0),.012,iron);
 for(int j=0;j<22;j++){float r=.004+.008*sq(cos(9*j));ell({-1.04+.684*sin(j*7.),.003,-.511+.32*cos(j*4.3)},{r*1.43,.57*r,r},0x7a9ea2|glass,9);}
 Push pen(M(V(-1.03-.207*s(.14,.39),.023,-.37+.195*s(.14,.448)))*ry(-.131+.57*s(.14,.416)));
 tube({-.248,0,0},{.194,0,0},.021,.021,0xffbd22,6);rod({.194,0,0},{.222,0,0},.021,brass);rod({.222,0,0},{.254,0,0},.021,0xf35a56);
 tube({-.248,0,0},{-.301,0,0},.021,.006,0xffd8aa,6);tube({-.298,0,0},{-.318,0,0},.008,.002,ink,6);
}
void castShadow(int i){
 Push a(M(spots[i])*M({},X*sizes[i],Y*sizes[i],Z*sizes[i]));
 ell({0,2.32,0},{.548,.539,.33},ink,22);
 ell({0,1.412,0},{.339,.594,.21},ink);
 for(int j:{-1,1}){rod({.202f*j,.046,0},{.153f*j,1.05,0},.036,ink,6);rod({.321f*j,1.636,0},{.455f*j,1.079,.042},.049,ink,6);}
}
P blend(P a,P b,float f){return a*(1-f)+b*f;}
void animate(Pen&g,int i){
 V p=spots[i];Pin pin(p,sizes[i]); Stick a;a.id=i==0?18:i==1?17:i+19;
 float glance=pulse(3.67,4.484,6.443,7.8);
 float laugh=pulse(7.68,8.288,9.701,10.918);
 a.blink=tap(.435+i*.69)+tap(4.35+i*.315)+tap(9.31+i*.727)+tap(12.81+i*.439);
 a.bob=1.296*sin(3.52*T+i);a.tilt=.037*sin(2.813*T+i);
 if(i==0){
  float v=s(13.17,13.718),sad=s(13.509,14.69);
  float h=sin(T*3.951+2.308)*(1-v);
  a.lean=.063*h;a.look=.46*h+.78*v;a.down=.93-.992*v;
  a.turn=.104+.144*h+.476*v;a.drop=5.524-8.918*v+3.92*sad;
  a.brow=.615*v;a.smile=.313-.986*sad;a.blink=tap(1.898)+tap(4.831)+tap(7.716)+tap(13.22,.169);
  a.tilt=-.056*h+.087*sad;a.worry=sad;a.lip.jaw=.222*pulse(13.324,13.739,14.021,14.507);
  a.hands[0]=pin.local(mix(mopTip,mopGrip,.762));a.hands[1]=pin.local(mix(mopTip,mopGrip,.455));
  a.elbows[0]={-39+5*h,-112-8*h};a.elbows[1]={47+7*h,-124};
 }else if(i==1){
  float denial=pulse(11.051,11.397,12.43,12.925),shame=s(6.115,8.712),hang=s(9.49,10.583)-.81*s(10.945,11.58);
  a.turn=.32-.995*pulse(4.732,5.812,7.472,8.332)-.44*s(9.559,10.284)+.524*denial*sin(13.3*T);
  a.look=.66-1.45*pulse(4.637,5.377,7.216,8.247)-1.17*s(11.992,12.88);
  a.brow=-.66*shame;a.smile=.37-1.202*shame;a.worry=shame;
  a.tilt=-.157*hang+.072*denial*sin(T*13.3);
  a.bob+=7.3*hang;a.drop=10*hang-2*glance;a.down=.941*hang;
  a.blink=tap(5.29)+tap(8.577)+tap(10.26,.341)+tap(11.431,.14)+tap(12.762,.191);
  a.hands[1]=blend(a.hands[1],{25,-144},s(6.21,7.117));
  a.hands[0]=blend(a.hands[0],{-75+6*sin(16*T),-187-6*cos(15*T)},denial);
  a.elbows[0]=blend(a.elbows[0],{-54,-132},denial);
 }else{
  float m=sin(15.845*T+i*2.572),wave=pulse(4.09,4.827,6.621,7.592);
  a.turn=-.37-.523*glance+.212*laugh;a.look=-.815;a.brow=(i==2?.775:-.733)*glance;
  a.lean=(i==2?.06:-.04)*glance+.061*laugh*m;
  a.tilt+=.115*glance+.071*m*laugh;
  a.laugh=(.87+.116*m)*laugh;a.blink=max(a.blink,double(laugh));a.drop=-5.61*glance-3.2*laugh;
  a.bob+=6.46*m*laugh;a.smile=.174+.796*laugh;a.knee=laugh*(5+3*m);
  if(i==2){
   a.hands[0]=blend(a.hands[0],{-112,-187},wave);a.elbows[0]=blend(a.elbows[0],{-68,-168},wave);
   a.hands[0]=blend(a.hands[0],{-88,-178+5*m},laugh);
  }else a.hands[0]=blend(a.hands[0],{-8,-202+5*m},laugh);
  a.hands[1]=blend(a.hands[1],{7,-131+3*m},laugh);
 }
 pin.draw(g,a);
}
void title(Pen&g,V p,float size,string text){
 V l=cam.proj(p-X*.5),r=cam.proj(p+X*.5),q=cam.proj(p),u=cam.proj(p+Y);
 if(q.z<.1||q.x<-W||q.x>2*W)return;
 g.save(q.x,q.y,atan2(r.y-l.y,r.x-l.x),hypot(r.y-l.y,r.x-l.x),hypot(q.x-u.x,q.y-u.y));
 g.label(0,size*.36,size,text,0xffeaba);g.end();
}
void scene(int f){
 direct(f);setting();tools();
 if(f<64)for(int j:{-1,1}){V sole=spots[0]+V(.21*j,.031,.018);rod(sole,sole+V(0,.003,.11),.038,0x391b24|glow);rod(sole,sole+V(-.041*j,1.12,.027),.03,0x391b24|glow);}
 int limit=faces.size();for(int i=0;i<4;i++)castShadow(i);
 render(limit);
 {Pen g;
 title(g,{-.807,2.734,-3.322},.137,"MGA LIKHA NAMIN");
 for(int j=-2;j<=2;j++){
  string names[]={"IV  •  MABINI","V  •  RIZAL","VI  •  LUNA","VI  •  SILANG","V  •  BURGOS"};
  title(g,{1.283f+4.52f*j,3.322,-3.368},.151,names[j+2]);
 }
 vector<int> order;
 for(int i=0;i<4;i++){
  if(f<64)continue;
  V q=cam.proj(spots[i]);Pin a(spots[i],sizes[i]);
  if(q.z<.24)continue;
  g.halo(q.x,q.y,54*a.unit,10*a.unit,0x3e180a,.59);
  order.push_back(i);
 }
 sort(order.begin(),order.end(),[](int i,int j){return cam.proj(spots[i]).z>cam.proj(spots[j]).z;});
 for(int i:order)animate(g,i);
 g.halo(.052*W,.234*H,W*.76,H*.583,0xffcf74,.112);
 for(int k=0;k<65;k++){
  V q=cam.proj({3.81*sin(k*7.163+T*.039),fmod(k*1.913+T*.126,4.3),2.124*cos(k*3.652+T*.053)});
  if(q.z>.87){double r=W*(.00061+.00092*sq(sin(k*1.99)));g.oval(q.x,q.y,r,r,0xffefb4,0,cel::line,.46*sq(sin(T*2.26+k)));}
 }
 }
}
int main(int argc,char**argv){
#ifdef _WIN32
 _setmode(_fileno(stdout),_O_BINARY);
#endif
 if(argc<3)return 1;
 start(atoi(argv[1]));int a=atoi(argv[2]);
 for(int j=0;j<(a<0?-a:argc-2);j++){
  int index=a<0?atoi(argv[3])+j:atoi(argv[j+2]);
  scene(index);fwrite(rgb.data(),1,rgb.size(),stdout);
 }
}
