#define main coupledmain
#include "coupled.cpp"
#undef main
int main(int argc,char**argv){
 start();load(argv[1]);
 mode=atoi(argv[3]);for(auto &e:edges)if((e.n==133||e.n==134)&&e.d>10){stamp<0>(e,-1);e.r.clear();}for(double x=117.4;x<119;x+=.05)for(double y=53.5;y<54.1;y+=.05)vobs[pt(x,y)]=-1;
 for(int j=0;j<edges.size();j++){
  auto &e=edges[j];if(e.b<0)continue;
  if(e.n==1||e.n==164||e.n==228||e.n==175||e.n==176)freeze(j);
  priorities(e,1);
 }
 retry(atoi(argv[2]));
}
