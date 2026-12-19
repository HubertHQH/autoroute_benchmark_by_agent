#define INCLUDE_CLEAN
#include "clean.cpp"
#include <unordered_map>
struct Vert{int point,parent;bool pad;vector<int> adj;};
vector<Vert> vv;
unordered_map<int,int> table;
int node(int p,bool pad=false){
 auto [it,b]=table.emplace(p,(int)vv.size());
 if(b)vv.push_back({p,(int)vv.size(),pad});
 int k=it->second;vv[k].pad|=pad;return k;
}
int root(int i){
 while(i!=vv[i].parent)i=vv[i].parent=vv[vv[i].parent].parent;
 return i;
}
bool unite(int a,int b){
 int x=root(a),y=root(b);if(x==y)return false;
 vv[x].parent=y;return true;
}
void branch(int a,int b){
 if(unite(a,b)){vv[a].adj.push_back(b);vv[b].adj.push_back(a);}
}
void detach(int a,int b){
 auto&v=vv[a].adj;v.erase(find(v.begin(),v.end(),b));
}
void prune(int n,vector<Edge>&outedges){
 vv.clear();table.clear();
 for(int idx:nets[n]){
 auto&p=P[idx];
 int i=-1;
 for(int l=0;l<4;l++)if(p.m>>l&1){
 int j=node(p.p+l*B,true);if(i!=-1)unite(i,j);
 i=j;
 }
 }
 vector<pair<int,int>> vias;
 for(int i:edges[n]){
 auto&e=E[i];auto&r=e.r;
 if(r.empty())continue;
 int a=node(r.front());
 for(int k=1;k<r.size();k++){
 int b=node(r[k]);
 if(z(r[k])!=z(r[k-1]))vias.push_back({a,b});
 else branch(a,b);
 a=b;
 }
 }
 for(auto[a,b]:vias)branch(a,b);
 for(int i=0;i<vv.size();i++){
 int k=i;
 while(!vv[k].pad&&vv[k].adj.size()==1){
 int a=vv[k].adj.back();detach(a,k);vv[k].adj.clear();k=a;
 }
 }
 for(int i=0;i<vv.size();i++)vv[i].parent=(vv[i].adj.size()!=2||vv[i].pad);
 for(int i=0;i<vv.size();i++)if(vv[i].parent){
 while(vv[i].adj.size()){
 Path r={vv[i].point};
 int a=i;
 do{
 int b=vv[a].adj.back();
 vv[a].adj.pop_back();detach(b,a);
 r.push_back(vv[b].point);a=b;
 }while(!vv[a].parent);
 outedges.push_back({0,0,0,n,move(r),200});
 }
 }
}
void pruneall(){
 vector<Edge> ee(E.begin(),E.begin()+first);
 for(int n=3;n<1000;n++)if(!supply(n)&&edges[n].size())prune(n,ee);
 E.swap(ee);fprintf(stderr,"pruned to %d branches\n",(int)E.size());
}
#ifndef INCLUDE_TRIM
int main(int argc,char**argv){
 init();load(argv[1]);pruneall();solve();
 for(auto&e:bridges)E.push_back(e);
 save(argv[2]);
}
#endif
