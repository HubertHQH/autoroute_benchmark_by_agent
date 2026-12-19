#include "align.h"
int viaSum(){
 set<int>s;
 for(auto&t:T){
 each(t.p,[&](int u){if(u>=N)s.insert(u);});}
 return s.size();
}
int viaon(const Path&p){
 int ct=0;
 each(p,[&](int u){if(u>=N&&vip[u-N])ct++;});
 return ct;
}
int main(int argc,char**argv){
 setup();masks();couples();readall(argv[3],true);
 string tag=argv[1];
 for(int j=0;j<S;j++)if(vip[j])vip[j]=55;
 int saved=0,v0=viaSum();
 for(iter=0;iter<atoi(argv[2]);iter++){
 hard=true;hfactor=12;layerfee[1]=4;turnCost=28;viaCost=530;
 int accepted=0;shuffle(order.begin(),order.end(),rng);
 for(int n:order){
 if(partner[n])continue;
 unnet(n);
 for(int i:jobs[n]){
 auto&t=T[i];if(fixid(i)||!viaon(t.p))continue;
 Path orig=t.p;
 mine(t,-1);
 mode=iter%3;cap=65000;
 auto q=search(t);
 int change=viaon(t.p)-viaon(q);
 if(change>0&&q.size()&&safe(q)&&nv(q)<=nv(orig)&&metric(q)<=metric(orig)+(t.j<0?.67:1.05)*change){
 bool shared=false;each(orig,[&](int u){if(u>=N&&ownVia[u-N])shared=true;});
 if(!shared){
 t.p=move(q);accepted++;saved+=change;
 }}
 mine(t,1);
 }
 renet(n);
 }
 cerr<<iter<<" improved "<<accepted<<" saved "<<saved<<" vias "<<viaSum()<<"/"<<v0;
 score(tag,false);for(auto&t:T)t.drop=false;dump(tag);cerr<<" time "<<clock()/1000.<<endl;
 }
}
