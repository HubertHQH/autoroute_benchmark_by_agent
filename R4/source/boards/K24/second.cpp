#include "geom.h"
int par[4000];
int root(int i){return i==par[i]?i:par[i]=root(par[i]);}
set<int> plane={1,3,8,13,16};
vector<P> cand(int i){
 auto &g=obs[i];P p=g.a;vector<P> res;
 double a=refs[i]=="J5"?.635:refs[i]=="U1"?.5:refs[i]=="U2"||refs[i]=="U3"?.4:0;
 if(a)for(int s:{-1,1})for(int t:{-1,1})res.push_back(p+P{s*a,t*a});
 for(double d=.4;d<=2.01;d+=.05){
 for(int x:{1,0,-1})for(int y:{1,0,-1})if(x||y){
 P q={(double)x,(double)y};res.push_back(p+q*(d/q.len()));
 }}
 return res;
}
#include "inner.h"
int main(){
 readpads();iota(par,par+np,0);vector<tuple<double,int,int>> pairs;
 for(int i=0;i<np;i++){
 auto &g=obs[i];if(!g.n)continue;
 for(int j:nets[g.n])if(j<i&&(obs[j].l&g.l)){
 double d=(g.a-obs[j].a).len();
 if(d<(plane.count(g.n)?1.32:8))pairs.push_back({d,i,j});
 }}
 sort(pairs.begin(),pairs.end());int good=0;
 for(auto [d,i,j]:pairs){
 if(root(i)==root(j))continue;
 auto a=obs[i],b=obs[j];int n=a.n;
 if(a.d&&b.d&&plane.count(n))continue;
 int l=a.l&b.l;if(l==ALL)l=1;
 if((n<60&&link2(n,l,a.a,b.a,.085))||link2(n,l,a.a,b.a,R)){
 par[root(j)]=root(i);good++;
 }}
 cerr<<"direct "<<good<<endl;
 set<int> done;
 for(int i=0;i<np;i++)if(obs[i].d)done.insert(root(i));
 int count=0,fail=0;
 vector<P> vias[1000];
 for(int pass=0;pass<2;pass++)
 for(int i=0;i<np;i++){
 auto g=obs[i];int n=g.n;
 if(!plane.count(n)||done.count(root(i)))continue;
 if(!pass&&refs[i]!="U1"&&refs[i]!="J5")continue;
 bool found=false;
 for(auto q:vias[n])if((q-g.a).norm()<1.35&&link2(n,g.l,g.a,q,.065)){found=true;break;}
 if(!found)for(P q:cand(i)){
 if(!ok(n,ALL,q,q,V,D))continue;
 if(link2(n,g.l,g.a,q,.0762)||link2(n,g.l,g.a,q,R)){
 via(n,q);vias[n].push_back(q);count++;found=true;break;
 }}
 if(found)done.insert(root(i));
 }
 for(int i=0;i<np;i++)if(plane.count(obs[i].n)&&!done.count(root(i)))fail++;
 cerr<<"power vias "<<count<<" missing pads "<<fail<<endl;
 inner();save("second.txt");
}
