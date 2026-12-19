#include "swap.h"
#include <unordered_map>
struct Groups {
 unordered_map<int,int>p;
 int rep(int x){
  auto it=p.find(x);if(it==p.end()){p[x]=x;return x;}
  if(it->second==x)return x;
  int u=rep(it->second);p[x]=u;return u;
 }
 void join(int a,int b){int u=rep(a),v=rep(b);p[u]=v;}
 void thru(int i){for(int j=i%S;j<T;j+=S)join(i,j);}
};
int split(int id){
 auto &e=edges[id];int n=e.n;
 Groups g;
 for(int a:nets[n]){
  int i=P[a].i;g.rep(i);if(P[a].l==3)g.thru(i);
 }
 for(int q:family[n])if(q!=id){
  auto&r=edges[q].r;
  if(r.size()<2)continue;
  for(int l=1;l<r.size();l++){
   g.join(r[l],r.front());
   if(Z(r[l-1])!=Z(r[l]))g.thru(r[l]);
  }
 }
 int h=-1;set<int>comps;
 seeds[0].clear();seeds[1].clear();
 for(auto&a:g.p){
  int x=g.rep(a.first);if(h<0)h=x;comps.insert(x);seeds[x!=h].push_back(a.first);
 }
 return comps.size();
}
int tree(int j,int pass){
 auto&e=edges[j];int n=e.n;
 if(e.b<0||isdiff(n)||family[n].size()<2||e.r.size()<2)return 0;
 int k=e.k,iwk=wk(e.a),cnt=split(j);
 if(cnt>2){seeds[0].clear();seeds[1].clear();return 0;}
 stamp<0>(e,-1);mynet(n,-1,j);
 vector<int>r=e.r;
 auto merit=[&](const vector<int>&v,int wk){
  int z=scorePath(v,2700,75);
  if(v.size()>1)z+=(iwk-wk)*int(150+v.size()*1.15);
  return z;
 };
 int best=merit(r,k),old=best;
 if(cnt==1){r.resize(1);best=0;}
 else if(cnt==2){
  hfactor=pass==0?109:141;
  for(int kw=iwk;kw>=k;kw--){
   if(kw!=iwk&&kw!=k)continue;
   if(bidir(e,kw,85000,-1,pass==0?1970:3500,65)){
    auto cand=smooth(path,n,kw,false);
    int s=merit(cand,kw);
    if(s<best&&vias(cand)<=vias(r)){r=cand;k=kw;best=s;}
   }
  }
 }
 seeds[0].clear();seeds[1].clear();
 mynet(n,1,j);e.k=k;e.r=r;stamp<0>(e,1);
 return old-best;
}
int main(int argc,char**argv){
 start();load(argv[1]);mt19937 gen(321);
 for(int rep=0;rep<3;rep++){
  vector<int>ids;for(int j=0;j<edges.size();j++)if(edges[j].b>=0)ids.push_back(j);
  shuffle(ids.begin(),ids.end(),gen);
  stable_sort(ids.begin(),ids.end(),[&](int a,int b){return countv(edges[a])>countv(edges[b]);});
  int score=0;
  for(int j:ids)score+=tree(j,rep);
  cerr<<"tree score change "<<score<<endl;dump("routes.txt");
 }
 return 0;
}
