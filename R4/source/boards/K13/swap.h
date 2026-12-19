
// refine.cpp has its own main, changed to named function by this build.
#include "polish.h"
#undef main
int countv(const Edge&e){return vias(e.r);}
struct Change{
 int id;Edge before;
};
struct Transaction{
 vector<Change> changes;
 bool any(int j){for(auto&m:changes)if(m.id==j)return true;return false;}
 void remove(int j){
  Edge&e=edges[j];
  changes.push_back({j,e});stamp<0>(e,-1);priorities(e,-1);e.r.clear();
 }
 void place(int j,const vector<int>&r,int k){
  Edge&e=edges[j];e.r=r;e.k=k;stamp<0>(e,1);priorities(e,1);
 }
 void revert(){
  for(auto&m:changes){
   auto&e=edges[m.id];
   if(!e.r.empty()){stamp<0>(e,-1);priorities(e,-1);}
   e=m.before;stamp<0>(e,1);priorities(e,1);
  }
 }
 pair<int,int>score(){
  int score=0,nv=0;
  for(auto&m:changes){
   auto&e=edges[m.id];
   nv+=countv(e)-countv(m.before);
   score+=quality(e.r,e.k,e)-quality(m.before.r,m.before.k,m.before);
  }
  return {nv,score};
 }
};
bool repair(Transaction&tr,int j,int limit){
 Edge&e=edges[j],&orig=tr.changes.back().before;
 for(auto&m:tr.changes)if(m.id==j)e=m.before;
 int k=e.k;
 if(localfix(j))return true;
 mynet(e.n,-1,j);
 hfactor=122;int v=2280;
 bool ok=bidir(e,k,limit,-1,v,65);
 if(!ok&&k>0){k=0;hfactor=132;ok=bidir(e,k,limit,-1,v,65);}
 if(ok){auto tmp=smooth(path,e.n,k,false);tr.place(j,tmp,k);}
 mynet(e.n,1,j);
 return ok;
}
bool protect(const Edge&e){
 return power(e.n)||isdiff(e.n)||e.n==213||e.n==214;
}
int attempt(int j,int pass,int limit){
 auto&e=edges[j];
 if(e.b<0||protect(e))return 0;
 int minvia=(P[e.a].l&P[e.b].l)?0:1;
 int nv=countv(e);
 if(nv<=minvia&&len(e.r)<e.d*1.35+1)return 0;
 Transaction tr;tr.remove(j);
 int k=pass%3?0:e.k;
 mynet(e.n,-1,j);
 int vc=pass%3==0?3750:pass%3==1?5200:2200;
 int pen=pass%3==0?55:pass%3==1?100:28;
 hfactor=pass%3==0?117:pass%3==1?138:115;
 bool found=bidir(e,k,limit,pen,vc,63);
 mynet(e.n,1,j);
 if(!found){tr.revert();return 0;}
 if(vias(path)>nv||quality(path,k,e)>quality(tr.changes[0].before.r,tr.changes[0].before.k,e)-125){tr.revert();return 0;}
 tr.place(j,path,k);
 auto vic=conflicts(e,false);
 if(vic.size()>6){tr.revert();return 0;}
 for(int m:vic){
  if(protect(edges[m])){tr.revert();return 0;}
  tr.remove(m);
 }
 for(int m:vic)if(!repair(tr,m,limit)){tr.revert();return 0;}
 auto [vd,sd]=tr.score();
 if(vd>0||sd>=0){tr.revert();return 0;}
 cerr<<"switch "<<j<<"/"<<e.n<<" victims "<<vic.size()<<" vias "<<vd<<" score "<<sd<<" time "<<clock()/1000.<<endl;
 return -sd;
}
void fix166(){
 for(int i=0;i<edges.size();i++){
  auto&e=edges[i];
  if(e.n==166&&countv(e)&&e.k==7){stamp<0>(e,-1);e.k=6;stamp<0>(e,1);}
 }
}
int swapMain(int argc,char**argv){
 start();load(argv[1]);fix166();
 for(auto&e:edges)priorities(e,1);
 int passes=atoi(argv[2]);int lim=atoi(argv[3]);
 mt19937 rng(419);
 for(int it=0;it<passes;it++){
  vector<int>order;for(int j=0;j<edges.size();j++)if(edges[j].b>=0)order.push_back(j);
  shuffle(order.begin(),order.end(),rng);
  for(int j:order)attempt(j,it,lim);
  for(int j:order)if(!protect(edges[j])){
   viaLocal(j,it);improve(j,it,lim/2);
  }
  dump("routes.txt");
 }
 return 0;
}
