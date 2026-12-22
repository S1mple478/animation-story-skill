#include "troupe.h"
int main(int argc,char**argv){
 int page=atoi(argv[1]);W=2000;H=2500;rgb.resize(W*H*3);
 int col[]={0x5b2140,0x903f24,0x165888,0x25384c};
 string title[]={"The moon bridge","The autumn forge","The open road","The night train"};
 {cel::Pen g;
 g.poly({{0,0},{W,0},{W,H},{0,H}},0xf8f3e9);
 g.poly({{0,0},{W,0},{W,213},{0,213}},col[page]);
 g.label(1000,107,77,title[page],0xffefda);g.label(1000,170,29,"CAST    /    0"+to_string(page+1)+"      +      16 CHARACTER DESIGNS",0xf7cb8a);
 for(int j=0;j<16;j++){
  int id=25+page*16+j;troupe::Player p(id);int x=250+(j%4)*500,y=668+(j/4)*563;
  if(j%4!=0)g.wire({{x-250.,y-383.},{x-250.,y+92.}},2,0xded3c5);
  g.halo(x,y,94,19,0x8a6c53,.39);
  g.save(x-8,y,0,1.31,1.31);p.draw(g);g.end();
  g.label(x,y+53,34,to_string(id)+"    "+p.p.name,col[page]);g.label(x,y+94,28,p.p.role,0x655946);
 }
 }fwrite(rgb.data(),1,rgb.size(),stdout);
}
