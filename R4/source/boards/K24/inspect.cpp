
#include "pushlib.h"
#undef main
int main(int argc,char**argv){
 init();restore(argv[1]);hard=true;
 for(int n:ids)tag(routes[n],1);
 for(int n:ids)if(routes[n].miss){
 paint(n,-1);locknet[n]=true;
 int p=closepad(n);
 auto list=victims(n,p,1);
 auto vol=[&](){
 int count=flood(n,p);
 cerr<<count<<" ";
 int via=0;
 for(int x=-40;x<=40;x++)for(int y=-40;y<=40;y++){
 int a=pad[p].p+x+y*W;
 if(viavis[a]==gen&&!grid[a+VL].occ)via++;
 }
 cerr<<"v"<<via<<" ";
 };
 cerr<<n<<" "<<pos(pad[p].p)<<": ";vol();cerr<<endl;
 for(int m:list){
 cerr<<m<<": ";paint(m,-1);vol();
 auto old=routes[n];
 bool ok=solveHard(n);
 if(ok){paint(n,1);int pp=closepad(m);if(pp>=0)cerr<<"blocked by "<<refs[pp]<<" "<<pos(pad[pp].p)<<" vol "<<flood(m,pp);else cerr<<"can solve";paint(n,-1);}
 cerr<<endl;routes[n]=move(old);paint(m,1);
 }
 locknet[n]=false;paint(n,1);
 }
}
