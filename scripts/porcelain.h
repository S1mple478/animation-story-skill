#pragma once
#include "studio.h"
struct Lip{float jaw=0,width=.8,round=0,teeth=0,tongue=0;};
vector<Lip> readLip(string path){
 vector<Lip> track;ifstream f(path);Lip k;while(f>>k.jaw>>k.width>>k.round>>k.teeth>>k.tongue)track.push_back(k);
 return track;
}
struct Actor{
 int id;
 float turn=0,pitch=0,tilt=0,brow=0,squint=0,look=0,down=0,blink=0,smile=0,lean=0,dip=0;
 Lip lip;
 float surface(float x,float y){return .457*sqrtf(max(.002f,1-4*x*x-sq(y/.475f)));}
 void lips(){
  float a=lip.jaw,w=lip.width*.115,h=.003+.057*a,y=(id==4?-.197f:-.148f)-h*.51f,z=surface(0,y)+.009+.013*lip.round;
  Push l(M(V(0,y,z))*rx(.35));
  for(int j=0;j<4;j++){
   if((j==2&&lip.teeth<.03)||(j==3&&lip.tongue<.03))continue;
   int m=vertices.size();
   for(int k=0;k<=32;k++){
    float u=k/16.f-1,v=sqrtf(max(0.f,1-u*u)),curve=smile*.039*u*u;
    float top=h*v,bot=-h*v;
    if(j==0){top+=.005*v;bot-=.005*v;}
    if(j==2)bot=top-1.85f*h*v*lip.teeth;
    if(j==3)top=bot+1.51*h*v*lip.tongue;
    for(float b:{bot,top})point({u*w*(j==0?1.09f:1),b+curve,-.011f*u*u+.002f*j},Z);
    if(k){int i=m+2*k;quad(i-2,i-1,i+1,i,j==0?ink:j==1?0x3a1322:j==2?0xfff7ea:0xec7376);}
   }
  }
 }
 void head(){
  Push h(M(V(0,2.39f+dip,0))*ry(turn)*rz(tilt)*rx(pitch));
  ell({},{.5,.475,.457},0xf7f6ff|skin,72);
  for(int i:{-1,1}){
   float x=i*.143,y=.028f;
   Push q(M(V(x,y,surface(x,y)+.001))*ry(.284*i));
   float top=.039f-.019f*squint,op=1-blink;
   if(op>.085){
    ell({look*.034f,-down*.027f+.003f,.006},{.037,op*(.052f-.014f*squint),.016},0x241b2d,26);
    ell({look*.034f-.011f,.015f*op-down*.027f,.021},{.008,.009f*op,.004},0xfffbf0|glow,12);
   }
   float l=top*op-.011f*blink;
   ribbon3({-.084f,l-.005f,-.002},{0,l+.03f-.07f*blink,.023},{.084,l-.005f,-.002},.011,ink,.76);
   float b=.125f+.02f*i*brow-.018f*squint;
   float m=.038f*squint;
   ribbon3({-.082f*i,b-m,-.022},{-.013f*i,b+.042f,-.002},{.091f*i,b+m*.4f-.014f,-.022},.022,ink,.78);
   if(id==14){
    Push spec(M(V(0,0,.052))*rx(pi/2));
    lathe({},{1.15,1,.96},0x552537,{{-.009,.115,0,1},{.007,.115,0,1},{.008,.1,1,0},{-.01,.1,0,-1},{-.009,.115,-1,0}},48);
    rod({.119f*i,0,-.041},{.162f*i,0,-.08},.014,0x692239);
   }
  }
  if(id==14){
   arc({-.04,.032,.494},{0,.079,.536},{.04,.032,.494},.01,brass);
   ell({0,.122,-.118},{.527,.462,.453},0x38202b,48);
   ell({-.194,.442,-.165},{.229,.21,.246},0x3c2330,40);
   for(int i=0;i<13;i++){
    float k=i/12.f;
    ribbon3({-.206f,.414f-.016f*k,.221},{-.052f,.592f-.231f*k,.308f+.152f*k},{.486f,.104f-.096f*k,.114f+.049f*k},.083, i%3?0x452535:0x532a39,.8);
   }
   ribbon3({-.431,.001,.154},{-.513,.343,.267},{-.11,.448,.277},.091,0x42202e,.81);
   for(int j:{-1,1}){rod({j*.472f,-.079,0},{j*.476f,-.222,.017},.012,brass);ball({j*.476f,-.217,.036},.045,brass,20);ball({j*.476f,-.25,.044},.029,ivory,18);}
  }
  if(id==4){
   for(int j:{-1,1}){
    ribbon3({0,-.083,.462},{.066f*j,-.056,.5},{.171f*j,-.142,.404},.045,0x64514a,.82);
    for(int k=0;k<7;k++)ribbon3({0,-.067f-.004f*k,.473},{.054f*j,-.028f-.014f*k,.561},{(.155f+.003f*k)*j,-.123f-.003f*k,.417},.016,k%2?0xede0be:0xfff3d7,.83);
   }
   Push hat(M(V(0,.304,0))*rz(-.036)*rx(.05));
   lathe({},{1,1,1},0x117258|cloth,{{-.045,.427,-1,0},{-.036,.459,0,1},{.08,.38,0,1},{.086,.366,1,0}},64);
   for(float y:{-.036f,.067f})torus({0,y,0},y<0?.457:.392,.009,0x7ddcac,54);
   ell({0,-.051,.354},{.401,.029,.315},0x10634c,56);
   ell({0,-.039,.354},{.394,.028,.309},0x52c388|cloth,56);
   beam({0,.006,.434},{.132,.077,.021},brass,.009);
   for(int i=-1;i<=1;i++)beam({.033f*i,.013,.423},{.016,.049f-.017f*abs(i),.004},0x145144,.002);
  }
  if(id==13||id==15){
   bool red=id==13;
   int c=red?0xc61624:0x211e32;
   ell({0,.252,-.058},{.489,.321,.431},c,48);
   for(int i=-5;i<=5;i++){
    float x=i*.082f;float w=1-.45f*abs(x);
    V p(x,.307f-.11f*abs(i/5.f),.319f-.145f*sq(i/5.f));
    V a=p+V(.117,.21f*w,.055f),b=p+V(-.254f,.217f+.157f*sinf(i+1),-.136);
    ribbon3(p,a,b,.132,red?(i%2?0xe51c27:0xce0e1f):c,.99);
    ribbon3(p+Z*.053,a+Z*.14,b,.006,red?0xff4934:0x503548,.96);
   }
   for(int j:{-1,1})for(int k=0;k<3;k++){
    float u=(.2f+.041f*k)*j,y=-.071f-.024f*(k%2);
    ball({u,y,surface(u,y)},.012,0xb26238,12);
   }
  }
  lips();
 }
 void upper(){
  Push q(rz(lean));
  int clothcolor=(id==14?0xbc3656:id==13?0x2953ca:id==15?0x168f98:0xb398df)|cloth;
  float w=id==4?.431:.365;
  lathe({0,1.495f+dip,0},{w,.596,.287},clothcolor,{{-1,0,-1,0},{-.965,.61,-.9,.38},{-.889,.86,-.4,.76},{-.72,.977,-.13,.96},{-.322,1,0,1},{.491,.953,.089,1},{.711,.81,.411,.78},{.8,.6,.77,.44},{.89,0,1,0}},52);
  if(id==4){
   for(int j:{-1,1}){
    Push cl(M(V(j*.117f,1.878f+dip,.239))*rz(.41f*j));
    beam({},{.159,.207,.043},ivory,.015);
   }
   ell({0,1.794f+dip,.293},{.078,.085,.046},0x5c285a|cloth);
   tube({0,1.197f+dip,.29},{0,1.769f+dip,.29},.082,.042,0x582652|cloth,6);
   Push pocket(M(V(.232f,1.483f+dip,.254f))*ry(.374));
   for(int j:{-1,0,1}){rod({j*.044f,0,.023},{j*.043f,.212f+.022f*j,.025},.017,j==0?brass:j<0?0x29446a:0xaf2625);}
   beam({0,0,.037},{.196,.191,.031},0xab83cc|cloth);beam({0,.066,.056},{.19,.01,.007},0xebd4fd);
  }else if(id==14){
   for(int i=-7;i<=7;i++){float k=i*.18;ball({.322f*sinf(k),1.914f+dip-.19f*cosf(k),.29f*cosf(k)},.035,ivory,16);}
   for(int k=0;k<5;k++)ball({0,1.105f+dip+k*.131f,.288},.022,brass,14);
  }else{
   torus({0,1.927f+dip,0},.267,.048,ivory);
   if(id==13){
    V a[]={V(.052,1.762,.289),V(-.148,1.444,.296),V(-.012,1.444,.296),V(-.071,1.203,.281),V(.147,1.531,.289),V(.016,1.531,.294)};
    for(auto v:a)point(v+Y*dip,Z);int k=vertices.size()-6;tri(k,k+1,k+2,0xffc42e);tri(k+2,k+3,k+4,0xffc42e);tri(k+2,k+4,k+5,0xffc42e);tri(k,k+2,k+5,0xffc42e);
   }
  }
  head();
 }
 void arm(int i,V elbow,V hand){
  V a=rz(lean)*V(i*(id==4?.35f:.307f),1.767f+dip,0);
  V u=mix(a,elbow,.25),v=mix(hand,elbow,.24);
  rod(a,u,.034,ink);arc(u,elbow,v,.034,ink,8);rod(v,hand,.034,ink);ball(hand,.073,ink,22);
 }
 void leg(int i,V knee,V foot){
  V a=V(.182f*i,1.051f+dip,0);
  rod(a,knee,.037,ink);rod(knee,foot,.036,ink);ell(foot+V(.021*i,0,.062),{.066,.054,.126},ink,16);
 }
};
