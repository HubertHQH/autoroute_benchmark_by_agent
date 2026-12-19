#define INCLUDE_TRIM
#include "trim.cpp"
#include <map>
void info(int n){
 raster(n);map<int,int> cnt;
 for(int p:terminals)if(zone[p]!=mainid)cnt[zone[p]]++;
 fprintf(stderr,"n %d islands %d/%d at %.3f\n",n,(int)cnt.size(),(int)terminals.size(),grow);
 for(auto&pad:P)if(pad.n==n&&pad.ref=="CN400"){
 int id=zone[pad.p];fprintf(stderr,"CN400 %d %d %d\n",id,sz[id],id==mainid);}
 for(auto [id,count]:cnt)if(count>=3||sz[id]>30000)fprintf(stderr,"island %d cells %d loads %d\n",id,sz[id],count);
}
int main(int argc,char**argv){
 init();load(argv[1]);pruneall();
 for(double d:{.302,.390,.475}){
 grow=d;info(1);info(2);
 }
}
