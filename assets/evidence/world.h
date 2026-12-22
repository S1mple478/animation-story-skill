#pragma once
#include "porcelain.h"
int jade=0x156060|wood,dark=0x3b231c|wood,trim=0xf5ddac|crust,iron=0x34303a|metal,pane=0x264358|glass;
void post(V p,float h,float r=.14){
 tube(p,p+Y*h,r,r*.8,trim,24);
 for(float b:{0.f,h-.23f}){
  beam(p+Y*(b+.098),{r*2.54f,.192,r*2.54f},trim,.023);
  tube(p+Y*(b+.02),p+Y*(b+.07),r*1.63,r*1.46,trim,18);
  torus(p+Y*(b+.235),r*1.11,.025,trim,24);
 }
}
void window(V p,float w,float h,int paint,int bars=3){
 Push m{M(p)};
 box({0,0,.037},{w,h,.119},dark);
 box({0,0,.105},{w-.09f,h-.082f,.018},pane);
 for(int j=0;j<=bars;j++)box({w*(j/float(bars)-.5f),0,.15},{j==0||j==bars?.087f:.034f,h,.098},paint);
 for(int i:{-1,0,1})box({0,i*h*.488f,.167},{w+.092f,i==0?.048f:.088f,.101},paint);
 beam({0,-h*.5f-.053f,.122},{w+.223f,.118,.381},trim);
 beam({0,h*.5f+.093f,.095},{w+.23f,.132,.282},trim);
}
void fern(V p,float r){
 Push pot{M(p)};
 lathe({},{r,r,r},0xb55735|crust,{{0,.6,-1,0},{.081,.675,0,1},{1.26,.972,-.2,1},{1.304,1.06,0,1},{1.55,1.06,0,1},{1.55,.91,1,0},{1.21,.87,0,-1}},22);
 tube({0,r*1.24f,0},{0,r*1.27f,0},.899*r,.899*r,0x381f11,20);
 for(int j=0;j<26;j++){
  float a=j*2.397f;V u(cos(a),0,sin(a)),d=u.cross(Y),b=Y*r*1.33;
  float l=r*(1.25f+.812f*cosf(a*3.88));
  V mid=b+Y*(3.225f*r)+u*l*.5f,end=b+u*l+Y*(r*(1.58f+1.21f*sin(j*7)));
  for(int k=0;k<=6;k++){
   float t=k/6.f;V v=bez(b,mid,end,t),n=d.cross(mix(mid-b,end-mid,t)).unit();
   int q=point(v-d*(.216*r*sin(t*pi)),n+d*.39);
   point(v+n*(r*.068f*sin(t*pi)),n);point(v+d*(.216*r*sin(t*pi)),n-d*.39);
   if(k){quad(q-3,q,q+1,q-2,j%2?0x45772c:0x7aa435);quad(q-2,q+1,q+2,q-1,j%2?0x53842a:0x648b32);}
  }
 }
}
void facade(float x,float z,int mat,int style){
 Push site{M(V(x,0,z))};
 box({0,3.546,-1.947},{6.07,7.088,4},mat);
 for(int j:{-1,1}){
  window({j*1.977f,1.806,.055},1.428,2.219,jade,3);
  post({j*2.807f,0,.376},3.555,.17);
  post({j*1.087f,0,.376},3.555,.157);
  for(int k=0;k<4;k++)box({1.972f*j,.48f+.087f*k,.397},{1.431,.018,.024},iron);
 }
 box({0,1.575,.099},{1.88,3.15,.12},dark);
 for(int j:{-1,1}){
  box({.431f*j,1.52,.156},{.81,2.91,.129},jade);
  window({.439f*j,1.963,.182},.649,1.647,dark,2);
  beam({.433f*j,.641,.24},{.643,.622,.084},jade);
  rod({.121f*j,1.231,.332},{.121f*j,1.731,.332},.029,brass);
  for(int y:{0,1})tube({.121f*j,1.231f+.5f*y,.193},{.121f*j,1.231f+.5f*y,.337},.048,.037,brass);
 }
 for(int i=-1;i<=1;i++){
  window({1.868f*i,5.38,.051},1.368,2.005,jade,4);
  for(int j:{-1,1}){float x=1.868f*i+.815f*j;
   box({x,5.36,.17},{.245,2.116,.134},jade);
   for(int k=0;k<18;k++)box({x,4.416f+.11f*k,.239},{.231,.036,.067},jade);}
 }
 for(float h:{3.54f,6.85f}){
  for(int k=0;k<3;k++)beam({0,h+.115f*k,.11},{6.082f+.102f*k,.115f,.671f+.193f*k},k==1?jade:trim);
  for(int i=-10;i<=10;i++)box({.276f*i,h-.078f,.194},{.129,.168,.282},trim);
 }
 box({0,3.95,.549},{6.14,.186,1.372},trim);
 for(int j=0;j<34;j++){
  float x=j*.177f-2.94f;
  tube({x,4.04,1.181},{x,4.798,1.181},.022,.022,iron,7);
  if(j%2){Push w(M(V(x-.09f,4.43,1.181))*rx(pi/2));torus({},.087,.012,iron,14);}
 }
 beam({0,4.814,1.181},{6.09,.071,.101},dark);
 for(int j:{-1,1}){beam({j*2.961f,4.45,1.175},{.115,.878,.119},iron);ball({j*2.961f,4.963,1.175},.098,brass);}
 {Push roof(M(V(0,7.2,-.663))*rx(.345));
 box({},{6.27,.089,3.14},0xa7462c|crust);
 for(int i=-21;i<22;i++)tube({i*.144f,.018,-1.54},{i*.144f,.018,1.59},.061,.066,i%3?0xb35634|crust:0xc0663a|crust,8);}
 for(int j=-11;j<12;j++){
  Push awn(M(V(.231f*j,3.326,.804))*rx(.327));
  int color=j%2?0xffefcb|cloth:(style?0x1e8982:0xc63b2f)|cloth;
  box({},{.232,.052,1.405},color);
  ell({0,-.089,.694},{.117,.183,.018},color,12);
 }
 for(int j:{-1,1})fern({j*1.53f,0,.891},.309);
 for(int j=0;j<3;j++)beam({0,.045f+j*.084f,.749f-.217f*j},{2.53f-.178f*j,.093,1.506f-.434f*j},0xbaa78d|crust);
}
void avenue(){
 facade(0,0,0xf2b85d|crust,0);facade(6.208,-.317,0xbd6450|crust,1);facade(-6.223,-.47,0x63aabc|crust,1);
 for(int row=-3;row<14;row++)for(int j=-13;j<=13;j++)box({float(j),-.377,float(row)},{1.003,.364,1.003},0x4c4b51|crust);
 for(int j=-17;j<=17;j++){
  for(int i=0;i<3;i++)box({j*.894f,-.094f,i*1.006f+.51f},{.89,.185,.999},(j+i)%3?0xc6b8a3|crust:0xcebfa8|crust);
  beam({j*.894f,-.11,3.166},{.885,.194,.281},j%2?0xe4bc54|crust:0x48414a|crust);
 }
 for(int j:{-1,1}){
  float x=j*3.434f;
  tube({x,0,2.36},{x,4.827,2.36},.073,.044,iron);
  tube({x,.005,2.36},{x,.57,2.36},.177,.11,iron);
  for(float y:{.12f,.55f,4.151f,4.48f})torus({x,y,2.36},y<1?.155f:.064f,.026,brass,16);
  ell({x,4.647,2.36},{.197,.291,.197},0xfff5d7|glow,18);
  tube({x,4.842,2.36},{x,5.066,2.36},.291,.025,iron);
  if(j==1)for(int i=0;i<3;i++)arc({x-7,7.515f+.228f*i,2.72},{x,3.56f+.227f*i,2.82},{x+7,7.609f+.239f*i,2.91},.012,iron,18);
 }
}
