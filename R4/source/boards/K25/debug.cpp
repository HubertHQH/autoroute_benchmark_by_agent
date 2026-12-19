#define SUB
#include "legal.cpp"
int main(){
 start();restore("tmp");
 hscale=0;penalty=5000000;layerCount=5;weight=173;
 int z=1196464;
 auto dbg=[&](){cerr<<"VC "<<vc(z,132)<<" "<<spaceMap[V+z].count<<" "<<spaceMap[V+z].sum<<endl;};dbg();
 auto &t=R[1643];paint(t,-1);dbg();paint(t,1);dbg();
 for(int j=0;j<t.line.size();j++){int p=t.line[j]; if(p/S==0&&hypot(X(p)-X(z),Y(p)-Y(z))<6.2){
 int k=step(p-(j?t.line[j-1]:-1));cerr<<p<<" k "<<k<<" "<<(find(TV[k].begin(),TV[k].end(),z-p)!=TV[k].end())<<endl;}}
 for(auto&r:R)if(r.line.empty()){
 if(search(r,80000,0)||search(r,80000,1)){
 paint(r,1);
 for(auto&u:R)if(conflict(u,0)){
 cerr<<r.id<<" corrupts "<<u.id<<endl;
 for(auto p:u.line)if(collision(p,u.n))cerr<<p<<" "<<spaceMap[p].sum<<" "<<spaceMap[p].count<<endl;
 for(auto&p:u.holes)if(drills[p]>1||spaceMap[V+p].occupied(u.n))cerr<<"via "<<p<<" "<<spaceMap[V+p].sum<<" "<<spaceMap[V+p].count<<endl;
 return 0;}
 }}
}
