#include "route.h"
#include <map>
const int Z=3,ZW=Z*W,ZH=Z*H,ZS=ZW*ZH;
const double zg=g/Z;
int reg[ZS],label[N];
int zgid(int p){return (p%S/W)*Z*ZW+(p%W)*Z;}
struct Planes{
 int n,L;
 vector<int> dsu;
 vector<vector<int>>pts;
 int cpcount=0;
 int root(int x){return dsu[x]==x?x:dsu[x]=root(dsu[x]);}
 int fresh(){int k=dsu.size();dsu.push_back(k);pts.emplace_back();return k;}
 void join(int a,int b){
 a=root(a);b=root(b);if(a==b)return;
 if(pts[b].size()>pts[a].size())swap(a,b);
 dsu[b]=a;pts[a].insert(pts[a].end(),pts[b].begin(),pts[b].end());pts[b].clear();
 }
 int color(int p,int a){
 if(label[p])join(a,label[p]);
 else{label[p]=a;pts[root(a)].push_back(p);}
 return root(a);
 }
 vector<int> todo;
 int flood(int x,int k){
 if(reg[x]<0)return k;
 if(reg[x]>0){join(k,reg[x]);return root(k);}
 todo.clear();todo.push_back(x);reg[x]=k;
 for(int i=0;i<todo.size();i++){
 int p=todo[i];int dd[]={1,-1,ZW,-ZW};
 for(int d:dd)if(!reg[p+d]){reg[p+d]=k;todo.push_back(p+d);}
 }
 return root(k);
 }
 int contact(int p,int k){
 p=p%S;for(int l=0;l<4;l++)k=color(p+l*S,k);
 return flood(zgid(p),k);
 }
 void plane(int net){
 n=net;L=1+n;
 fill(reg,reg+ZS,0);fill(label,label+N,0);
 dsu.clear();pts.clear();fresh();
 int mx=(int)(120.82/zg),my=(int)(172.15/zg);
 for(int y=0;y<ZH;y++)for(int x=0;x<ZW;x++)if(abs(x-ZW/2)>mx||abs(y-ZH/2)>my)reg[y*ZW+x]=-1;
 for(auto&a:A)if(a.n!=n&&(a.d||a.s&&a.w>0&&a.b>0&&a.t!=a.s)){
 int x=round(a.x/zg)+ZW/2,y=round(a.y/zg)+ZH/2;
 int rx=int((a.w/2+.5)/zg),ry=int((a.h/2+.5)/zg);
 for(int i=-rx;i<=rx;i++)for(int j=-ry;j<=ry;j++){
 double dx=abs((x+i-ZW/2)*zg-a.x),dy=abs((y+j-ZH/2)*zg-a.y);
 double r=hypot(dx,dy);
 double d=a.s?hypot(max(0.,dx-a.w/2),max(0.,dy-a.h/2)):r-a.w/2;
 if(d<.278||(a.d&&r<a.d/2+.328))reg[(y+j)*ZW+x+i]=-1;
 }
 }
 vector<int>tm,vm;
 for(int i=-10;i<=10;i++)for(int j=-10;j<=10;j++){
 double d=hypot(i,j)*zg;if(d<.38)tm.push_back(j*ZW+i);
 if(d<.528)vm.push_back(j*ZW+i);
 }
 for(auto&e:E)if(e.n!=n){
 int prev=-1;
 visit(e,[&](int p){
 if(p/S==L){
 int q=zgid(p);
 for(int d:tm)reg[q+d]=-1;
 if(prev>=0&&prev/S==L){int k=(zgid(prev)-q)/Z;
 for(int i=1;i<Z;i++)for(int d:tm)reg[q+i*k+d]=-1;
 }
 }
 prev=p;
 },[&](int p){int q=zgid(p);for(int d:vm)reg[q+d]=-1;});
 }
 for(int a:grp[n])if(A[a].d){int k=fresh();contact(A[a].p,k);}
 for(int j:bynet[n]){
 auto&e=E[j];if(e.P.empty())continue;
 int k=fresh();
 visit(e,[&](int p){
 k=color(p,k);if(p/S==L)k=flood(zgid(p),k);
 },[&](int p){k=contact(p,k);});
 }
 }
 int count(){
 int c=0;for(auto&v:pts)if(!v.empty())c++;return c;
 }
};

