#pragma once
#include "stick.h"
namespace troupe {
using cel::Pen;using cel::P;
const int I=0x191621,C=0xfff9ec,G=0xeebc57;
struct Profile{string name,role,hat,coat;int hue,trim;string mark,mood,pose;};
const Profile book[64]={
#include "roles.inc"
};
int dye(int c,double m){V v=color(c)*m;return int(min(v.x,255.f))*65536+int(min(v.y,255.f))*256+int(min(v.z,255.f));}
struct Player{
 int id;Profile p;int A,B,Hue;
 double glance=0,turn=0,tilt=0,brow=0,blink=0,nod=0,bob=0,lean=0,stride=0,mouth=0,motion=0,raise=0;
 // Performance controls are opt-in so the static turnaround art stays unchanged.
 bool live=false; double reach=0,wrist=0,shift=0,crouch=0,stance=0,lift=0,weight=0,follow=0;
 P leftAdjust={},rightAdjust={};
 bool rear=false,night=false,seated=false,speaking=false;Lip lip{};
 Player(int n):id(n),p(book[clamp(n,25,88)-25]),A(p.hue),B(p.trim),Hue(n%9==0?0x552e23:0x201b25){}
 void hair(Pen&g){
  auto h=p.hat;int k=Hue;
  if(h=="hard"||h=="whitehard"||h=="pith"||h=="brim"||h=="goggle"||h=="flat"||h=="peak"||h=="cap"||h=="cross"){
   bool rail=h=="peak",worker=h=="hard"||h=="whitehard",explore=h=="pith",brim=h=="brim",glass=h=="goggle",med=h=="cross";
   int v=explore?0x968357:brim?0x68462e:rail?A:glass?0x636274:h=="hard"?0xe8a323:h=="whitehard"||med?0xf3e9d9:h=="cap"?B:A;
   g.save(0,-25,explore?.177:rail?-.074:brim?-.15:0);
   if(rail){g.poly({{-46,0},{-63,-26},{63,-26},{45,0}},A,4,I);g.oval(0,-27,63,15,dye(A,1.2),4,I);g.poly({{-51,-12},{51,-12},{46,2},{-45,2}},B,3,I);}
   else{
    g.mv(-48,0);g.bez(-48,-55,47,-55,48,0);g.ln(-48,0);g.grad(dye(v,1.37),v,dye(v,.66),46,-18);g.paint(-1,3.6,I);
    if(worker||glass||explore){
     int n=glass?6:1;for(int j=-n;j<=n;j++){double x=j*(glass?5:12);g.curve({x,-36},{x*1.2,-25},{x*1.6,-16},{x*1.57,-3},glass?1:2,dye(v,.65));}
     g.wire({{-21,-24},{-24,-13}},3.9,C,.7);
    }
    if(brim||explore||glass)g.poly({{-47,-10},{47,-10},{48,0},{-48,0}},I,1,I);
   }
   g.oval(turn*12,0,brim?68:explore?61:53,worker?6:8,rail||glass?I:dye(v,.9),3.7,I);
   if(glass)for(int j:{-1,1}){g.oval(j*11,-11,10,12,0xb89353,3,I);g.oval(j*11,-11,6,8,0x383645);g.wire({{j*11.-3,-7},{j*11.+2,-15}},1.7,C);}
   if(rail)g.oval(0,-8,4,4,G,1.2,I);
   if(med){g.wire({{-10,-19},{10,-19}},6,0xc43139);g.wire({{0,-29},{0,-9}},6,0xc43139);}
   g.end();return;
  }
  if(h=="cone"){g.poly({{-72,-21},{0,-57},{72,-21}},0xd5ad60,3.5,I);for(int i=-6;i<=6;i++)g.wire({{0,-54},{10.*i,-23}},1,0x96643a);g.oval(0,-21,72,5,0xb07a43,3,I);return;}
  if(h=="helmet"){
   g.oval(0,-24,49,33,A,3,I);
   for(int j:{-1,1}){g.poly({{41.*j,-26},{59.*j,10},{43.*j,8}},A,3,I);g.poly({{0,-29},{35.*j,-64},{16.*j,-28}},G,2,I);}
   g.oval(0,-27,50,6,I);g.oval(0,-33,7,7,B,2,I);return;
  }
  if(h=="bald"||h=="wings"){
   if(h=="wings")for(int j:{-1,1})for(int l=0;l<5;l++)g.oval(j*(46+3*cos(l*2.)),l*6-11,6,8,0xa89fa5,2,I);
   return;
  }
  if(h=="hood"){g.oval(0,-2,52,55,A,4,I);g.oval(0,-2,43,20,C,3,I);g.wire({{-42,22},{16,15},{40,17}},3,B);return;}
  if(h=="bob"||h=="braid"||h=="flower"||h=="tail")for(int j:{-1,1}){
   g.save(0,0,0,j,1);g.mv(18,-45);g.bez(55,-45,55,3,56,26);g.ln(41,18);g.ln(37,-20);g.paint(k,2.8,I);g.end();}
  g.mv(-49,2);g.bez(-59,-74,52,-69,49,2);g.ln(40,1);g.ln(36,-29);
  if(h=="swept"||h=="tail"||h=="bob"||h=="flower"){g.bez(20,-42,8,-12,-38,-16);g.ln(-41,6);}
  else if(h=="crop"||h=="part"){g.ln(11,-34);g.ln(-6,-29);g.ln(-33,-34);g.ln(-44,7);}
  else {g.ln(17,-33);g.ln(-1,-29);g.ln(-22,-33);g.ln(-38,-29);g.ln(-41,2);}
  g.paint(k,3,I);
  g.curve({-25,-40},{-13,-47},{5,-49},{17,-44},1.6,0x685a61);
  if(h=="knot"||h=="bun"||h=="oldbun"||h=="double"||h=="flower"){
   for(int j=0;j<(h=="double"?2:1);j++){
    g.save(h=="double"?(j?33:-33):turn*9,h=="double"?-43:-60);
    g.oval(0,0,14,15,k,2.5,I);g.curve({0,-12},{-6,-6},{-4,2},{-1,10},1.6,0x756265);
    g.wire({{-9,12},{9,12}},4,B);
    if(h=="oldbun"||h=="flower"||h=="knot"){g.wire({{-21,4},{22,4}},3,G);g.oval(22,4,4,4,G,1,I);}
    g.end();
   }
  }
  if(h=="flower")for(int j=0;j<5;j++)g.oval(-37+6*cos(j*1.257),-30+6*sin(j*1.257),4,5,0xfc8994,1,I);
  if(h=="crown"||h=="tiara"){g.poly({{-25,-41},{-29,-63},{-13,-54},{0,-73},{13,-54},{29,-63},{25,-41}},G,3,I);g.oval(0,-53,4,5,A,1,I);}
  if(h=="towel"||h=="wrap"||h=="band"){
   int v=h=="band"?B:h=="towel"?0xffedc6:A;
   g.save(0,-31,-.06);g.oval(0,0,53,13,v,3.8,I);g.wire({{-45,-2},{39,-6}},1.3,dye(v,.68));
   g.oval(49,0,7,7,v,2,I);g.poly({{53,1},{61,-10},{69,0},{64,10}},v,2,I);g.end();}
 }
 void face(Pen&g){
  string m=p.mark,t=p.mood;
  g.save(0,-242+nod,tilt);
  if(rear){g.oval(0,0,49,49,Hue,3.7,I);hair(g);g.end();return;}
  g.save(0,0,-.54);
  g.grad(night?0xb6abd7:0xdcd5ed,night?0xd8d2ed:0xf6f0f3,night?0xffeddb:0xfff9e9,54,0);
  g.oval(0,0,48,48,-1,5.7,I);g.end();
  hair(g);
  g.save(23*turn,0,0,1-.23*abs(turn),1);
  if(m=="blush")for(int j:{-1,1})g.halo(24*j,8,10,6,0xfa8c80,.67);
  bool happy=t=="laugh",angry=t=="stern"||t=="frown",shock=t=="shock";
  double eyes=(t=="closed"||happy)?0:1-blink;
  for(int j:{-1,1}){
   g.save(14*j,-2+weight,0,j,1);
   double b=(angry?-7:t=="shock"?4:t=="smile"?1:0)+brow*j;
   if(!happy)g.wire({{-10,-11-b*.47},{8,-11+b*.56}},3.75,I);
   if(eyes<.13){g.curve({-7,0},{-4,happy?-7.:6.},{4,happy?-7.:6.},{7,0},2.9,I);}
   else if(shock||m=="round"){
    g.oval(0,0,shock?8:5.1,(shock?10:6)*eyes,C,1.9,I);
    g.oval(glance*j*3,0,2.4,2.9*eyes,I);
   }else{g.oval(glance*j*3,1,angry?3.6:3.2,eyes*(angry?3.9:4.6),I);g.wire({{-9,-2},{8,-2.5}},2.7,I);}
   if(m=="round"||m=="oval"){g.oval(0,0,12,m=="oval"?9.5:12,0xc3d4e4,2.1,I,.19);g.wire({{12,0},{29,0}},1.7,I);}
   g.end();
  }
  if(m=="round"||m=="oval")g.wire({{-2,-2},{2,-2}},2,I);
  if(m=="mole")g.oval(22,11,2,2,I);
  if(m=="scar"||m=="mark")g.wire({{22,-25},{16,10}},2.2,0xaa4432);
  if(m=="beard"||m=="white"){g.mv(-32,10);g.bez(-15,23,-12,6,0,12);g.bez(15,6,16,23,32,10);g.bez(40,64,-40,64,-32,10);g.paint(m=="beard"?0x32242b:0xece9d9,3,I);}
  if(m=="grey"||m=="bar"){g.mv(-16,17);g.bez(-4,4,5,4,16,17);g.ln(0,14);g.ln(-16,17);g.paint(m=="grey"?0xb9b2b1:I,1.8,I);}
  double op=max(mouth,double(lip.jaw));if(speaking)op=lip.jaw;else if(shock||happy)op=max(op,shock?.61:.88);
  double y=m=="grey"||m=="bar"?22:18,w=(happy?16:shock?6:8)*(lip.width+.2)*(1-.25*lip.round);
  if(p.hat!="hood"){
   if(op>.075){
    g.mv(-w,y-4);g.bez(-w*.38,y-6,w*.54,y-6,w,y-4);g.bez(w*.9,y+19*op,-w*.9,y+19*op,-w,y-4);
    g.paint(0x5a1426,2.6,I);
    if(happy||lip.teeth>.2)g.wire({{-w*.79,y-2},{w*.79,y-2}},3,C);
    if(op>.57)g.oval(0,y+7*op,w*.53,1.9,0xd97c84);
   }else{
    double b=(angry?-6:t=="level"?0:6);
    g.curve({-w,y},{-w*.55,y+b},{w*.55,y+b},{w,y},3.2,m=="beard"?C:I);
   }
  }
  g.end();g.end();
 }
 void prop(Pen&g){
  string k=p.pose;
  if(k=="watch"){g.oval(0,-10,13.4,14,G,2,I);g.oval(0,-10,10,10,C,1.5,I);g.wire({{0,-17},{0,-10},{6,-10}},1.4,I);}
  if(k=="flag"&&live){
   double v=5.2*sin(T*8+wrist),u=4.2*cos(T*7.2+wrist);
   g.wire({{0,-68},{0,14}},4,I);g.wire({{-1,-65},{-1,12}},1.4,G);
   g.oval(0,-68,3,3,G,1.4,I);
   g.mv(1,-63);g.bez(20,-71+u,32,-55+v,52,-62+v);g.ln(49,-33+v);
   g.bez(32,-23+v,18,-42+u,1,-34);g.ln(1,-63);
   g.grad(0x9a1727,0xff4434,0xd71627,42,-43);g.paint(-1,2.25,I);
   g.curve({3,-60},{18,-67+u},{33,-52+v},{48,-59+v},1.5,0xffb883,.69);
  }else if(k=="flag"){g.wire({{0,-60},{0,14}},4,I);g.poly({{0,-59},{49,-53},{44,-31},{0,-35}},0xdb4238,2,I);}
  if(k=="mic"){g.wire({{0,1},{0,-24}},6,I);g.oval(0,-26,10,11,0x353442,2,I);g.wire({{-7,-16},{7,-16}},4,B);}
  if(k=="can"||k=="lantern"){
   int h=k=="can"?0x426cb6:0xefa733;
   g.curve({-11,20},{-12,-5},{12,-5},{12,20},2,I);
   g.poly({{-14,16},{14,16},{12,46},{-13,46}},h,3,I);
   if(k=="lantern"){g.poly({{-10,21},{10,21},{8,40},{-9,40}},0xffec97);g.wire({{-13,13},{0,6},{13,13}},4,I);g.halo(0,31,42,42,0xffab18,.45);
    if(live){g.halo(0,31,67,78,0xff9321,.34);g.oval(0,32,3,6,0xfffbd6);g.wire({{-14,44},{14,44}},2.5,I);g.wire({{0,46},{-follow*6,57}},2.5,G);}}
   else g.wire({{-12,25},{12,25}},7,C);
  }
  if(k=="hammer"||k=="sword"){
   g.save(0,0,k=="hammer"?.46+motion:.56+motion);
   g.wire({{0,-49},{0,14}},7,I);g.wire({{0,-49},{0,14}},4,0x754935);
   if(k=="hammer")g.poly({{-18,-55},{21,-55},{21,-38},{-18,-38}},0x676a70,2.5,I);
   else {g.mv(-6,-21);g.ln(-5,-119);g.ln(4,-133);g.ln(5,-21);g.paint(0xedebde,2.6,I);g.wire({{1,-22},{1,-117}},4,0x85899d);g.oval(0,-19,14,4,G,1.6,I);}
   g.end();
  }
 }
 void draw(Pen&g){
  string k=p.coat,t=p.pose,h=p.hat;
  bool longcoat=k=="imperial"||k=="cloak"||k=="robe"||k=="coat"||k=="royal",east=id<=56;
  bool sleeves=east||longcoat,uniform=k=="service"||k=="field"||k=="coat";
  int trousers=k=="hakama"?0x88796b:dye(A,.61);
  double hem=longcoat?-32:k=="hakama"?-102:-88;
  if(h=="knot"||h=="tail"||h=="braid"||h=="flower"||h=="crown"){
   g.save(live?shift+lean*235:0,-236+nod+crouch,tilt*.55);double lag=7*sin(3.7*T+id)+15*follow;
   g.mv(-43,-7);g.ln(40,-12);g.ln(47+lag,98);g.ln(-48+lag,108);g.ln(-43,-7);g.paint(Hue,3,I);
   for(int j=-2;j<3;j++)g.wire({{17.*j,5},{18.*j+lag,87}},1.7,0x493f4a);g.end();
  }
  for(int j:{-1,1}){
   if(seated)continue;
   double x=j*19+stride*j*19,y=-10-18*max(0.,stride*j);
   if(live){x+=j*stance; y-=j>0?lift:0;}
   double hip=j*13.+shift+lean*96,knee=j*17.+stride*11+shift*.62+lean*47+j*(.67*crouch+stance*.47);
   g.wire({{hip,-101+crouch},{knee,-56+crouch*.44},{x,y}},6,I);
   if(east&&!longcoat){
    if(live)g.poly({{hip-12,-105+crouch},{hip+12,-105+crouch},{knee+13,-56+crouch*.44},{x+12,y-19},{x-13,y-19},{knee-13,-56+crouch*.44}},trousers,3,I);
    else g.poly({{j*13.-12,-105},{j*13.+12,-105},{x+12,y-19},{x-13,y-19}},trousers,3,I);
    if(live)g.wire({{hip,-81+crouch},{knee,-56+crouch*.44},{x,y-22}},1.15,dye(trousers,.68));else g.wire({{j*13.,-81},{x,y-22}},1.15,dye(trousers,.68));
   }
   g.save(x,y);
   g.mv(-7,-9);g.ln(7,-9);g.ln(8,0);g.bez(18,-1,19,8,12,8);g.ln(-8,8);g.ln(-7,-9);g.paint(east?C:0x4d3531,2.6,I);
   g.wire({{-6,5},{14,5}},1.9,east?0x997042:I);
   if(east)g.wire({{-4,1},{3,-4},{10,2}},2.2,0x825833);g.end();
  }
  g.save(shift,bob+crouch,lean);
  double w=longcoat?44:37;
  g.mv(-24,-201);g.bez(-36,-186,-32,-147,-w,hem);g.bez(-21,hem+10,19,hem+10,w,hem);g.bez(33,-153,36,-182,24,-201);g.ln(-24,-201);
  g.grad(dye(A,1.34),A,dye(A,.72),w,-130);g.paint(-1,3.2,I);
  if(rear){g.wire({{-32,-126},{32,-126}},7,B);g.oval(0,-160,12,12,B,2,I);face(g);g.end();return;}
  if(east){
   g.wire({{-21,-194},{11,-152},{-4,-132},{-3,hem+3}},8,I);
   g.wire({{-21,-194},{11,-152},{-4,-132},{-3,hem+3}},4,B);
   g.wire({{21,-195},{-15,-142}},7,I);g.wire({{21,-195},{-15,-142}},3.6,B);
   if(k=="imperial"||k=="armor"){
    for(int j:{-1,1}){g.wire({{25.*j,-186},{(w-6)*j,hem}},5,B);
     for(int u=0;u<6;u++)g.oval((27+u*1.55)*j,-170+u*21,1.8,1.8,G);}
    g.oval(16,-165,6,6,G,1.4,I);
   }
   if(k=="armor")for(int i=0;i<4;i++)g.poly({{-33,-158.+13*i},{33,-158.+13*i},{37,-145.+13*i},{-37,-145.+13*i}},A,2,I);
  }else{
   g.wire({{0,-183},{0,hem+3}},1.4,dye(A,.48));
   g.poly({{-16,-199},{0,-161},{16,-199}},C,2,I);
   if(k=="royal"){
    g.wire({{-30,-193},{19,-97}},11,B);
    g.curve({-30,-186},{-30,-124},{31,-119},{29,-186},3,G);
    g.oval(0,-143,8,10,G,2,I);
    g.curve({-27,-190},{-21,-164},{21,-164},{27,-190},14,C);
    for(int z=-2;z<3;z++)g.oval(z*10,-172-z*z*2,1.3,2,I);
   }else if(k=="suit"||k=="blazer"){
    g.poly({{-5,-183},{5,-183},{3,-174},{9,-134},{0,-123},{-9,-134},{-3,-174}},B,2,I);
    for(int j:{-1,1})g.wire({{26.*j,-185},{17.*j,-165},{24.*j,-159},{0,-115}},1.6,I);
    g.wire({{13,-147},{26,-149}},3,B);
   }else if(k=="vest"){
    g.poly({{-11,-189},{11,-189},{14,-86},{-14,-86}},B,1,I);
    for(int j:{-1,1})g.wire({{18.*j,-186},{21.*j,-89}},4,C);
    for(int u:{-158,-123})for(int j:{-1,1})g.wire({{12.*j,double(u)},{31.*j,double(u+3)}},8,C);
    for(int u=-170;u<-88;u+=18)g.oval(0,u,2.4,2.4,C);
   }else {
    for(int u=-174;u<-95;u+=16)g.oval(3,u,2.25,2.25,G,1,I);
    for(int j:{-1,1}){g.poly({{9.*j,-151},{26.*j,-151},{26.*j,-134},{17.*j,-129},{9.*j,-134}},dye(A,1.15),1.4,I);
    g.wire({{9.*j,-146},{26.*j,-146}},1.5,I);g.wire({{14.*j,-187},{28.*j,-182}},5,B);}
   }
  }
  if(k=="apron"||k=="bib"){
   for(int j:{-1,1})g.wire({{21.*j,-189},{14.*j,-148}},6,B);
   int col=k=="bib"?A:0x53372c;
   g.poly({{-22,-164},{22,-164},{35,-66},{-35,-66}},col,2.6,I);
   g.poly({{-13,-150},{13,-150},{13,-126},{-13,-126}},dye(col,1.13),1.4,I);
   for(int j:{-1,1})g.oval(j*15,-158,2.6,2.6,G,1,I);
  }
  if(east||uniform){
   double y=uniform?-118:-130;
   if(k!="apron"){g.poly({{-34,y-5},{34,y-5},{34,y+5},{-34,y+5}},east?dye(B,.56):0x54372e,2,I);
    g.poly({{-6,y-6},{6,y-6},{6,y+6},{-6,y+6}},G,1,I);g.oval(0,y,3,3,I);}
  }
  P l={-48,-92},r={47,-91};
  if(t=="hip"||t=="sword")l={-29,-125};
  if(t=="hip")r={29,-125};
  if(t=="wave")r={76,-217+motion*15};
  if(t=="point")r={111,-167};
  if(t=="halt")r={85,-191};
  if(t=="fold"){l={22,-148};r={-21,-144};}
  if(t=="book"){l={-36,-143};r={36,-142};}
  if(t=="mic")r={47,-148};
  if(t=="watch")r={14,-146};
  if(t=="lantern"||t=="can"||t=="flag")r={68,-118};
  if(t=="sword"||t=="hammer")r={62,-123};
  r.y-=raise;r.x+=reach;
  r=r+rightAdjust;l=l+leftAdjust;
  if(t=="book"){g.poly({{-34,-166},{0,-162},{34,-166},{34,-125},{0,-120},{-34,-125}},0x243f37,3,I);g.wire({{0,-162},{0,-121}},1.5,G);g.wire({{10,-154},{25,-155}},2,G);}
  for(int j:{-1,1}){
   P a={j*27.,-181},hand=j<0?l:r,e={j*49.,-130};
   if(t=="point"||t=="wave"||t=="halt")if(j>0)e={64,-160};
   if(t=="flag"&&j>0)e={56,-126-raise*.47};
   if(t=="fold"||t=="watch"||t=="book")e={j*43.,-130};
   if(live){
    // Two-link arm. Bend toward the outside elbow and limit each reach.
    double dx=hand.x-a.x,dy=hand.y-a.y,d=hypot(dx,dy),side=j;
    double len=(t=="point"?44.5:46.);
    double safe=clamp(d,2.,2*len-.15);
    dx/=max(.00001,d);dy/=max(.00001,d);
    hand={a.x+dx*safe,a.y+dy*safe};
    double off=sqrt(max(.001,len*len-.25*safe*safe));
    if((t=="lantern"||t=="flag"||t=="point"||t=="sword"||t=="hammer")&&j>0){
     double k=clamp((dy+.35)/1.31,0.,1.);
     double a0=atan2(dy,dx);
     double angle=a0+acos(safe/(2.*len))*(1.-.78*k*k*k);
     e={a.x+cos(angle)*len,a.y+sin(angle)*len};
    }else e={(a.x+hand.x)*.5+side*dy*off,(a.y+hand.y)*.5-side*dx*off};
   }
   g.wire({a,e,hand},6,I);
   if(sleeves){
    P u=a*.22+e*.78,dx={(u.y-a.y)*.39,(a.x-u.x)*.39};
    g.poly({a+dx*.56,a+dx*(-.56),u+dx*(-1),u+dx},A,3,I);
    g.wire({u+dx*.8,u+dx*(-.8)},3,B);
   }
   if(seated)continue;
   if(j>0){g.save(hand.x,hand.y,wrist);prop(g);g.end();}
   g.oval(hand.x,hand.y,7.1,8.1,night?0xddd7e7:C,2.7,I);
   if(j>0&&t=="point")g.wire({{hand.x+3,hand.y-2},{hand.x+13,hand.y-3}},4,I);
   if(j>0&&(t=="sword"||t=="hammer"||t=="flag"))for(int b=-1;b<=1;b++)g.wire({{hand.x-5,hand.y+b*3.},{hand.x-1,hand.y+b*3.-1}},1.2,I);
  }
  face(g);g.end();
 }
 void place(Pen&g,V base,float size){
  cel::Pin u(base,size);if(u.foot.z<.12||u.unit<.01)return;
  g.halo(u.foot.x,u.foot.y,51*u.unit,8.7*u.unit,0x180c20,.69);
  g.save(u.foot.x,u.foot.y,u.angle,u.unit,u.unit);draw(g);g.end();
 }
};
}
