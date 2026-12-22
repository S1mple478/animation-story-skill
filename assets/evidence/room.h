#pragma once
#include "world.h"
void shelves(V p,int count){
 Push cabinet{M(p)};
 box({0,1.76,-.261},{count*.744f,3.52,.476},0x482218|wood);
 for(int j=0;j<count;j++)for(int k=0;k<9;k++){
  float x=.741f*(j-(count-1)*.5f),y=.236f+.379f*k;
  beam({x,y,.024},{.718,.355,.134},((j*7+k)%4?0x9f5931:0x8e4428)|wood,.022);
  beam({x,y+.049f,.104},{.268,.122,.026},brass);
  box({x,y+.05f,.121},{.223,.081,.013},ivory);
  for(int i=0;i<2;i++)box({x,y+.031f+i*.032f,.129},{.123f+.044f*sinf(j+i*k),.008,.003},0x674d41);
  for(float u:{-.103f,.103f})tube({x+u,y-.078f,.072},{x+u,y-.078f,.157},.022,.018,brass,8);
  rod({x-.114f,y-.078f,.163},{x+.114f,y-.078f,.163},.018,brass);
 }
 beam({0,3.54,0},{count*.744f+.091f,.127,.446},dark);
}
void wallclock(V pos){
 Push p(M(pos)*rx(pi*.5));
 tube({},{0,.113,0},.492,.49,walnut,56);torus({0,.115,0},.443,.034,brass,54);
 tube({0,.115,0},{0,.131,0},.42,.42,ivory,56);
 for(int i=0;i<60;i++){
  Push c(ry(i*pi/30));box({0,.137,.366},{i%5?.009f:.027f,.009,i%5?.038f:.069f},dark);
 }
 for(float a:{.471f,-1.1f,2.31f-T*.10472f}){
  Push r(ry(a));box({0,.159f+.009f*a,.119},{a>1?.012f:.027f,.009,a<0?.272f:.381f},a>1?0xc02921:ink);
 }ball({0,.172,0},.036,brass);
}
void lamp(V pos){
 Push p{M(pos)};
 lathe({},{1,1,1},0xb78536|metal,{{0,.274,0,1},{.048,.273,0,1},{.072,.254,1,1},{.087,.136,1,0},{.129,.067,.4,1},{.782,.034,0,1}},36);
 torus({0,.043,0},.271,.012,dark);
 for(int j:{-1,1}){
  arc({0,.584,0},{j*.447f,.646,0},{j*.439f,.915,0},.025,brass,12);
  ball({j*.439f,.923,0},.052,brass,16);
 }
 ell({0,.865,0},{.362,.093,.204},0xffeda8|glow,32);
 lathe({0,.893,0},{1.806,1,1},0x067254,{{-.05,.257,0,1},{.032,.246,.21,1},{.139,.217,.58,.88},{.218,.128,.8,.43},{.238,0,1,0}},48);
 lathe({0,.838,0},{1.806,1,1},brass,{{-.012,.259,0,1},{.014,.26,0,1}},42);
 rod({.214,.814,.004},{.214,.45,.004},.006,brass);ball({.214,.45,.004},.032,brass);
}
void pages(V p,int n){
 Push pp{M(p)};
 for(int j=0;j<n;j++){
  Push q(ry(sinf(j*5)*.161f));
  int c=j%3==0?0x234154:j%3==1?0x882d20:0xaa6427;
  float y=j*.078f;
  box({0,y+.038f,0},{.652,.061,.439},ivory|crust);
  for(int u=0;u<=1;u++)box({0,y+.004f+.07f*u,0},{.673,.01,.467},c|cloth);
  beam({0,y+.038f,.221},{.671,.075,.026},c);
  for(float u:{-.257f,.257f})box({u,y+.04f,.236},{.016,.068,.004},brass);
 }
}
void bell(V pos){
 Push p{M(pos)};
 tube({},{0,.061,0},.222,.201,iron,38);torus({0,.053,0},.2,.013,brass,40);
 lathe({0,.087,0},{1,1,1},brass,{{0,.19,0,1},{.032,.184,.127,1},{.108,.154,.586,.794},{.144,.113,.76,.47},{.169,.063,.98,.21},{.178,0,1,0}},48);
 torus({0,.099,0},.181,.01,brass);
 tube({0,.247,0},{0,.318,0},.017,.017,iron);ell({0,.318,0},{.055,.019,.055},brass,24);
}
void room(bool home=false){
 box({0,4.2,-2.805},{24,9.18,.251},(home?0xe6ae79:0x78998e)|crust);
 box({0,-.114,0},{14,.187,7},dark);for(int i=-16;i<=16;i++){
  box({i*.335f,.741,-2.629},{.332,1.48,.136},(i%3?0x7d4226:0x6f3622)|wood);
  for(int k=-4;k<10;k++)box({i*.335f,-.07f,1.752f*k+.528f*(i%3)},{.331,.138,1.743},((k+i)%2?0xac6338:0x995732)|wood);
 }
 for(float h:{.12f,1.474f,1.567f,4.015f})beam({0,h,-2.553},{12,.103,.204},dark);
 for(int i=-4;i<5;i++){box({i*1.37f,2.83,-2.6},{.091,2.496,.193},walnut);}
 if(!home){shelves({-1.951,0,-1.875},3);shelves({2.304,0,-1.875},3);wallclock({-1.302,4.239,-2.332});}
 else{
  window({1.339,2.598,-2.211},2.855,2.63,dark,5);
  for(int i=-5;i<=5;i++)box({1.34f,2.68f+.213f*i,-1.959},{2.84,.038,.223},trim);
  shelves({-2.34,0,-1.737},2);
 }
 if(!home){
  beam({0,.694,.883},{6,1.39,.912},walnut,.039);
  for(int j=-4;j<5;j++){
   beam({j*.665f,.646,1.346},{.591,1.168,.052},dark);
   beam({j*.665f,.657,1.389},{.512,1.093,.067},walnut,.032);
  }
  beam({0,1.349,.858},{6.17,.124,1.153},dark,.022);
  beam({0,1.403,.861},{6.22,.034,1.194},brass);
  beam({0,1.486,.861},{6.264,.139,1.274},0x96522c|wood,.037);
  for(int j=-3;j<=3;j++)box({0,1.557f,.869f+.163f*j},{6.172,.002,.160},(j%3?0xa65e30:0x9e5227)|wood);
  beam({.026,1.569,.748},{1.223,.019,.72},0x114542|cloth);
  lamp({-1.316,1.562,.691});pages({1.386,1.561,.654},4);
  bell({.742,1.56,1.136});fern({-2.217,1.561,.83},.246);
  box({.081,1.587,.767},{.634,.012,.41},ivory);
  for(int j=0;j<6;j++)box({.034f,1.594f,.667f+j*.039f},{.466f-.041f*(j%3),.002,.007},0x6f8590);
  rod({-.418,1.601,.692},{-.309,1.601,1.005},.023,ink);tube({-.309,1.601,1.005},{-.284,1.601,1.08},.022,.003,brass);
 }
}
M photoMatrix;bool hasPhoto=false;
void photo(V p,float size,float angle,float yaw){
 Push q(M(p)*ry(yaw)*rz(angle)*M({},X*size,Y*size,Z*size));photoMatrix=B;hasPhoto=true;
 beam({},{.911,1.194,.117},dark,.021);
 for(int j:{-1,1}){
  for(int i=0;i<3;i++){
   float a=.436f-i*.027f,b=.577f-i*.027f;
   beam({a*j,0,.054f+.013f*i},{.031,b*2,.06},i==1?walnut:brass,.008);
   beam({0,b*j,.054f+.013f*i},{2*a,.033,.06},i==1?walnut:brass,.008);
  }
 }
 box({0,0,.065},{.762,1.062,.021},ivory|crust);
}
vector<unsigned char>pic(540*960*3);
void printPhoto(){
 if(!hasPhoto)return;
 M q=photoMatrix;
 V p=q*V(0,0,.081),n=q.z.unit();float off=(p-cam.o).dot(n);
 for(int y=0,i=0;y<H;y++)for(int x=0;x<W;x++,i++){
  V v=cam.f+(cam.r*(x-W*.5f)+cam.u*(H*.5f-y))/cam.foc;
  float z=off/v.dot(n);if(z>depth[i]||z<0)continue;V r=cam.o+v*z-p;
  float u=r.dot(q.x)/q.x.dot(q.x),w=r.dot(q.y)/q.y.dot(q.y);
  if(fabs(u)>.315||fabs(w)>.447)continue;
  int a=int((u/.63f+.5f)*539),b=int((.5f-w/.895f)*766)+85;
  float glint=16*sq(sat(1-abs(u+.48f*w-.112f)*7));
  for(int k=0;k<3;k++)rgb[3*i+k]=min(255.f,glint+pic[(b*540+a)*3+k]*(.923f-.029f*k)+11);
 }
}
