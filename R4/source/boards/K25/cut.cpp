#include "riplib.h"
bool protect[2500];
void protectjob(Route&r){
 protect[r.id]=true;
 for(int p:r.line){
 for(int j:TT[8])hard[p+j]=1;
 for(int j:TV[8])hard[V+p%S+j]=1;
 }
 for(int p:r.holes){
 for(int j:VV)hard[V+p+j]=1;
 for(int k=0;k<L;k++)for(int j:TV[8])hard[p+k*S+j]=1;
 }}
void guide(Route&mate,int bias){
 memset(paired,bias,sizeof paired);
 for(int p:mate.line)for(int x=-24;x<=24;x++)for(int y=-24;y<=24;y++){
 int d=x*x+y*y;
 int q=p+x+y*W;
 paired[q]=min<int>(paired[q],d<65?0:d<125?bias/4:d<325?bias/2:bias);
 }}
int main(int argc,char**argv){
 start();restore(argv[1]);for(auto&r:R)netcount[r.n]++;
 int idx=atoi(argv[3]),mate=atoi(argv[4]),trials=atoi(argv[5]);
 for(auto&r:R)if(r.id!=idx&&(locked(r)||r.id==mate||r.n>=105&&r.n<=136))protectjob(r);
 pairnet=R[idx].n;
 auto orig=R;
 int best=999999;layerCount=5;
 for(int t=0;t<trials;t++){
 for(int j=0;j<M;j++)spaceMap[j].hist=0;
 for(auto&r:R)if(r.line!=orig[r.id].line)setRoute(r,orig[r.id]);
 guide(R[mate],0);
 Route&r=R[idx];
 paint(r,-1);
 penalty=8+(rng()%25);bend=18;weight=108+rng()%65;viaCost=1100+rng()%800;
 bool rev=rng()%2;
 bool ok=search(r,210000,rev)||search(r,210000,!rev);
 paint(r,1);
 if(!ok||r.holes.size()>=orig[idx].holes.size()||r.line.size()>=orig[idx].line.size()*1.10)continue;
 int len=int(r.line.size());
 bool success=false;
 for(int it=0;it<14;it++){
 vector<int> order;
 for(auto&u:R)if(!protect[u.id]&&conflict(u,0))order.push_back(u.id);
 if(order.empty()){success=true;break;}
 shuffle(order.begin(),order.end(),rng);
 penalty=75+it*9;weight=108+rng()%27;viaCost=830;bend=25;
 for(int j:order){
 auto&u=R[j];
 if(!conflict(u,0)||j==idx&&it<3)continue;
 paint(u,-1);Route v=u;
 int step=rng()%3;
 bool good=local(v,(step==0?120:step==1?60:28),false);
 if(!good&&rng()%5==0){
 good=search(v,50000,rng()%2)&&score(v.n,v.line,v.holes)<score(u.n,u.line,u.holes);
 }
 if(good&&v.holes.size()<=orig[j].holes.size()&&v.line.size()<=(j==idx?len*1.11+8:orig[j].line.size()*1.3+15))u=move(v);
 paint(u,1);
 }
 for(auto&u:R)if(!protect[u.id])conflict(u,26);
 }
 int q=0;
 for(auto&u:R)if(u.line!=orig[u.id].line){
 q+=(int(u.holes.size())-int(orig[u.id].holes.size()))*850+(quality(u)-quality(orig[u.id]))*(u.id==idx?3:1);
 }
 cerr<<t<<" t="<<clock()/1000.<<" done "<<success<<" len "<<r.line.size()<<" vias "<<r.holes.size()<<" q "<<q<<endl;
 if(success&&q<best){best=q;writefile(argv[2]);}
 if(success&&r.holes.size()<orig[idx].holes.size()&&r.line.size()<len*1.1+10&&q<0)break;
 }}
