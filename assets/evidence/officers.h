const int I=0x1d1728,F=0xfff7e6,G=0xffc34a;
vector<Lip> voice[2]={readLip("tracks/57.mouth"),readLip("tracks/82.mouth")};
P tween(P a,P b,double f){return a*(1-f)+b*f;}
struct Officer{
 int id;bool stat,gen,pilot;
 V base;double size,sc,lean,tilt,turn,bob,blink,brow,smile,glance,lift;
 P head,root,hips;
 int coat,hi,shade;
 Officer(int i):id(i),stat(i==0),gen(i==1),pilot(i>2){
  base=V(stat?-1.17:gen?1.01:i==2?2.64:i==3?-.74:1.1,-2.064,i==2?-.92:i==4?-.53:0);
  size=stat?.976:gen?1.04:i==2?.91:1;
  coat=stat?0xbc5425:gen?0x2a4850:i==2?0x546748:i==3?0x763423:0x255877;
  hi=stat?0xf88d35:gen?0x446d68:i==2?0x8a934e:i==3?0xbd6b34:0x4689ae;
  shade=stat?0x832b20:gen?0x14213a:i==2?0x344332:0x432331;
  V q=cam.proj(base);root={q.x,q.y};sc=cam.foc*size/(cam.proj(base+Y*1.4).z*100.);
  double z=T+i*.15;
  double shake=pulse(18.26,18.53,19.28,19.73)*sin(12.91*T),why=pulse(4.63,5.37,6.7,7.22),ex=pulse(23.26,23.75,25.61,26.27),sad=s(30.02,31.73)-s(50.9,51.73)+s(52.44,53.84),thought=pulse(26.03,26.55,27.07,27.94);
  double nod=tap(5.65,.49)+tap(14.52,.56)+tap(16.52,.58)+tap(23.39,.55)+tap(24.87,.47)+tap(51.75,.47);
  lift=stat?pulse(.02,.53,2.73,3.87)+pulse(19.91,20.52,22.39,24.44)+thought+pulse(58.36,59.53,60,60.64):pilot?1:(gen?ex+pulse(13.9,14.36,15.1,15.75)+why:0);
  lean=stat?.042+.075*lift+.094*s(27.72,29.94)-.16*s(30.62,31.65)-.043*s(57.4,58.92):pilot?(i==3?.12:-.11):-.053-.068*lift+.046*why+.04*sad;
  lean+=.013*sin(T*4.42+i*3);tilt=lean+(stat?shake*.16-thought*.23-.19*tap(59.96,.92):why*.256-nod*.13-.13*ex+.042*nod+.21*sat(sad));
  turn=stat?.62+.32*shake-.42*thought-.21*s(28,29.2)-.37*s(57.58,58.43):pilot?.11*sin(T*5):- .63+.63*pulse(3.63,4.09,4.27,4.8)+.37*why+.34*ex+.37*sad;
  if(i==2)turn=-.61+.93*pulse(3.52,3.93,4.4,4.83)+.6*pulse(31.39,32.78,33.35,34.13);
  glance=turn+(stat?-.55*pulse(26.65,27.18,27.48,28.43):-.39*sad);
  bob=1.71*sin(3.64*z)+1.04*sin(6.15*z)+(!stat?nod*9-6*ex:5*tap(20,.59)+3*tap(28.14,.55));
  blink=0;for(float u:{.91f,3.6f,4.75f,6.37f,14.98f,16.41f,18.35f,19.79f,23.52f,25.22f,26.85f,28.03f,30.19f,31.41f,33.05f,50.58f,52.57f,57.86f,59.69f})blink+=tap(u+i*.127,.208);
  brow=stat?.29+.62*thought-.63*lift+.37*s(28,29):-.81+.36*nod+1.41*why+1.6*sad+.45*ex+1.54*pulse(3.17,3.57,4.41,4.98);
  smile=pilot?1:stat?-.13-.75*pulse(27.29,28.85,33,34)+.31*s(58,60):-.31-.35*why+.99*pulse(15.98,16.55,17.13,17.56)+.73*ex-.62*sad;
  hips={-3*lean,-89+bob};head=hips+P{lean*139,-139+3*sin(z*3.2)+(stat?8*s(28,29.45):11*sad)};
 }
 void feet(Pen &g){
  for(int j:{-1,1}){
   V v=cam.proj(base+V(.218*j,0,.06*j));P p={(v.x-root.x)/sc,(v.y-root.y)/sc};
   g.halo(p.x,p.y,23,5,I,.63);
   g.wire({hips+P{14.*j,0},{20.*j,-41},{p.x,p.y-8}},6.5,I);
   g.save(p.x,p.y,0,j,1);
   g.path({{-9,-2},{-8,-19},{6,-19},{8,-13}});g.bez(11,-10,21,-11,20,-2);g.ln(-9,-2);g.grad(0x322534,0x69382a,0x352037,24);g.paint(-1,3,I);
   g.wire({{-8,-4},{19,-4}},1.6,G);g.wire({{-5,-15},{6,-15}},1.8,0xca7952);g.end();
  }
 }
 void jacket(Pen& g){
  g.save(hips.x,hips.y,lean);
  g.mv(-22,-96);g.bez(-41,-92,-29,-54,-38,14);g.bez(-14,21,19,21,38,14);g.bez(28,-58,40,-90,22,-96);g.ln(-22,-96);g.grad(hi,coat,shade,35,-43);g.paint(-1,3.7,I);
  g.poly({{-24,-91},{0,-33},{24,-91}},F,2,I);
  g.poly({{-6,-80},{6,-80},{3,-71},{6,-46},{0,-35},{-6,-46},{-3,-71}},stat?0x952233:navy,1.45,I);
  for(int j:{-1,1}){
   g.save(0,0,0,j,1);
   g.poly({{17,-89},{29,-75},{20,-70},{25,-65},{1,-31}},hi,1.94,I);
   g.wire({{5,-38},{22,-65}},1.1,G);
   if(!stat){
    g.wire({{21,-87},{34,-81}},6.5,G);g.oval(24,-86,2,2,F);
    g.poly({{11,-46},{29,-46},{28,-30},{20,-27},{11,-30}},shade,1.4,I);
    g.wire({{13,-41},{27,-41}},2.5,G);g.oval(20,-36,1.8,1.8,G);
   }
   g.end();
  }
  g.wire({{0,-33},{0,14}},1.9,I);
  for(int k=0;k<3;k++)g.oval(0,-31+12*k,2.15,2.15,G,1,I);
  if(!stat){
   for(int i=0;i<4;i++)g.wire({{13.+4*i,-54},{13.+4*i,-49}},3.9,i==0?red:i==1?G:i==2?F:0x35baff);
   g.wire({{-32,0},{0,2},{32,0}},9,0x3a2030);
   g.poly({{-7,-2},{7,-2},{7,6},{-7,6}},G,1.58,I);
  }else{
   g.wire({{13,-52},{27,-52}},2.3,F);g.wire({{18,-52},{18,-64}},3.2,navy);g.oval(18,-63,1.6,1.6,G);
  }
  g.curve({-31,-76},{-33,-41},{-32,-14},{-35,10},1.6,0xffc27b,.84);g.end();
 }
 void headgear(Pen&g){
  if(stat){
   g.mv(-47,8);g.bez(-58,-2,-51,-29,-44,-34);g.bez(-60,-43,-37,-58,-26,-54);g.bez(-19,-70,19,-62,27,-51);g.bez(52,-53,55,-23,46,3);
   g.ln(40,-2);g.ln(35,-21);g.bez(25,-21,19,-27,17,-35);g.bez(2,-23,-22,-22,-31,-27);g.ln(-39,2);g.ln(-47,8);
   g.grad(0x7d3c2a,0x503030,0x271b2c,46,-32);g.paint(-1,4,I);
   for(int i=0;i<3;i++)g.curve({-43.,-39.+4*i},{-31.,-33.+3*i},{-1.,-39.+3*i},{8.,-50.+3*i},1.69,0xae6c42,.87);
   g.curve({27,-40},{31,-33},{41,-34},{43,-20},1.56,0x9c533c);
  }else if(!pilot){
   g.poly({{-47,-23},{-35,-20},{-43,6},{-49,-3}},0xb7b9bd,2,I);g.poly({{47,-23},{34,-20},{42,6},{49,-3}},0xb7b9bd,2,I);
   g.mv(-46,-20);g.ln(-61,-44);g.bez(-54,-64,28,-78,61,-49);g.ln(45,-19);g.ln(-46,-20);
   g.grad(hi,coat,shade,54,-47);g.paint(-1,4.23,I);
   g.curve({-55,-44},{-37,-57},{22,-61},{55,-47},1.4,0xffdf9e);
   g.poly({{-49,-31},{49,-33},{45,-19},{-45,-18}},navy,2.74,I);
   g.oval(turn*12,-24,47,6,I);
   g.curve({-45,-29},{-19,-25},{22,-28},{45,-31},3,G);
   g.save(turn*12,-39);for(int j:{-1,1})for(int k=0;k<3;k++)g.wire({{j*6.,3.+k*2},{j*(22.-k*4),-4.+k*4}},2.4,G);
   g.oval(0,0,8,9,G,1.8,I);g.oval(0,0,4,4,red);g.end();
  }else{
   g.mv(-51,7);g.bez(-64,-77,62,-77,51,7);g.ln(40,-10);g.bez(20,-27,-23,-26,-40,-10);g.ln(-51,7);g.paint(0x70352e,4,I);
   for(int j:{-1,1}){g.oval(44*j,0,9,19,0x683627,3,I);g.oval(19*j,-30,16,12,0x225a7f,4,I);g.oval(19*j,-30,14,10,0x225a7f,2,G);g.wire({{19.*j,-37},{19.*j-6,-27}},3,0xa2e7fb);}
  }
 }
 void face(Pen&g){
  g.save(head.x,head.y,tilt);
  g.save(0,0,-.46);g.grad(0xffc292,0xfffdf0,0xe6dcef,52);g.oval(0,0,48,48,-1,5,I);g.end();
  headgear(g);
  g.save(20*turn,0,0,1-.168*abs(turn),1);
  if(stat)g.wire({{-6,1},{6,1}},3.25,I);
  for(int j:{-1,1}){
   g.save(16*j,0,0,j,1);
   g.halo(5,10,10,6,0xff8168,.39);
   if(stat){g.oval(0,1,13,12.6,0xc5edff,2.82,I,.53);g.curve({3,-8},{7,-7},{9,-5},{9,-3},2.1,0xffffff);}
   double k=1-blink,dy=stat?-.5:0;
   if(k>.14){g.oval(j*glance*4,dy+1,3.63,(stat?5:4.33)*k,I);if(k>.45)g.oval(j*(glance*4-1),dy,1.14,1.15,F);}
   if(blink>.001)g.curve({-6,1},{-3,1+4*blink},{3,1+4*blink},{6,1},2.8,I,blink);
   double y=stat?-15:-10;
   g.curve({-9,y-4*brow},{-3,y-1-3*brow},{5,y-1},{10,y+4*brow},stat?3.59:4.71,I);
   if(gen)g.curve({-7,7},{0,9},{4,10},{9,6},1.32,0x935b56);
   g.end();
  }
  if(gen){g.mv(-21,15);g.bez(-13,18,-10,6,0,11);g.bez(12,6,13,17,21,15);g.bez(18,22,9,19,0,15);g.bez(-10,19,-17,22,-21,15);g.paint(0xa79e93,2.13,I);}
  Lip v=id<2?voice[id][int(round(T*60))]:Lip{};
  double a=v.jaw,w=11.27*(v.width+.12)*(1-.33*v.round),y=gen?24:20;
  if(a>.06){
   g.mv(-w,y);g.bez(-w*.57,y-4-a,w*.61,y-4-a,w,y);g.bez(w*.82,y+a*14,-w*.86,y+a*14,-w,y);g.paint(0x601b2e,2.55,I);
   if(v.teeth>.25)g.wire({{-w*.58,y-.61},{w*.58,y-.61}},2.22,F);
   if(a>.43)g.oval(0,y+5.96*a,w*.43,a*2.2+v.tongue,0xe77e86);
  }else{double h=smile*6;g.curve({-8,y},{-4,y+h},{4,y+h},{8,y},3,I);}
  g.end();g.end();
 }
 void arm(Pen&g,int j){
  P q=hips+P{26.*j+lean*77,-77+j*22*lean};
  double why=pulse(4.75,5.43,6.81,7.52);
  double push=gen?j<0?lift:why*.88:stat&&j>0?lift:0;
  P tar=q+P{j*(17.+2*sin(T*5+id)),81.};
  if(stat&&j<0)tar=q+P{-9,54+sin(T*4)*3};
  if(gen&&j>0)tar=q+P{-2,61};
  tar=tween(tar,q+P{j*84.,-23.+8*sin(T*6.5)},push);
  if(!stat&&!pilot){
   double m=gen?pulse(3.4,4.24,4.67,5.34)+s(31.01,32.41)-s(34.4,35.44)+s(52.41,53.22):pulse(3.61,4.49,5.87,7.17);
   if(j==-1)tar=tween(tar,q+P{20,-13},m);
  }
  if(stat&&j>0){
   tar=tween(tar,q+P{29,-45},pulse(17.59,18.52,19.28,19.94));
   tar=tween(tar,q+P{-9,17},pulse(27.72,28.76,29.21,30.69));
   tar=tween(tar,q+P{-11,-12},pulse(59.73,60.37,61,61.66));
  }
  if(pilot&&j==(id==3?-1:1))tar=tween(tar,q+P{j*(61+15*sin(T*11)),-59+7*sin(T*10)},s(49.88,50.47));
  P d=tar+q*(-1);double r=sqrt(d.x*d.x+d.y*d.y),a=min(1.,91./r);d=d*a;r*=a;tar=q+d;
  double z=sqrt(max(0.,46*46-.25*r*r));
  P el=q+d*.5+P{d.y,-d.x}*(z*j/r);
  if((stat&&j>0)||(!stat&&j<0)||pilot||why>0){
   double high=s(14,-15,d.y)*s(j*d.x<0?72:85,62,r);
   el=tween(el,q+P{j*44.,6.},high);
  }
  if(d.y<0&&d.x*j>0)el=tween(el,q+P{j*45.,0},s(0,-27,d.y));
  P sleeve=tween(q,el,.72);
  g.wire({q,el,tar},8.01,0xdab891,.84);g.wire({q,el,tar},6.36,I);
  g.wire({q,sleeve},21.2,I);g.wire({q,sleeve},15.,stat?F:coat);g.wire({tween(q,sleeve,.86),sleeve},14.,stat?0xeecc95:G);
  if(stat&&j<0){
   g.save(tar.x,tar.y,-.18+.066*sin(T*3.4));g.poly({{-22,-33},{22,-33},{22,24},{-22,24}},0x673621,3,I);
   g.poly({{-18,-30},{18,-30},{18,20},{-18,20}},0x25608e,1.2,F);
   g.poly({{-8,-35},{8,-35},{8,-29},{-8,-29}},G,1.42,I);
   g.wire({{0,-22},{0,12}},3.9,F);g.wire({{-13,-10},{0,-13},{13,-10}},4.3,F);g.wire({{-6,8},{6,8}},3.21,F);
   for(int k=0;k<4;k++)g.oval(6-4*k,-11,1.2,1.2,red);g.end();
  }
  if(push>.02){
   P tip=tar+P{j*push*17.,-7*push};g.wire({tar,tip},9,I);g.wire({tar,tip},4,F);
  }
  P hand=tar;if(stat&&j<0)hand=tar+P{-17,3};
  g.oval(hand.x,hand.y,7.87,8.13,F,2.84,I);g.curve(hand+P{-4,4},hand+P{-2,6},hand+P{3,5},hand+P{4,2},1.55,0xe3ac79);
 }
 void draw(Pen&g){
  g.save(root.x,root.y,0,sc,sc);feet(g);jacket(g);face(g);arm(g,-1);arm(g,1);g.end();
 }
 void shadow(){
  V v=base+V(head.x*.01,-head.y*.01,0)*size;
  ell(v,{.51,.53,.39},I,14);ell(base+Y*1.39*size,{.35,.64,.26},I,12);
  for(int j:{-1,1})pipe(base+V(j*.218,.01,j*.06),base+V(j*.156,.975*size,0),.06,I);
 }
};
