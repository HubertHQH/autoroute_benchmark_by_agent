#include <cstdio>
#include <cmath>
#include <vector>
#include <algorithm>
#include <queue>
#include <map>
#include <ctime>
using namespace std;
const int W=3700,H=1650,L=W*H;
#include <random>
#include <string>
#include <cassert>
#include <cstring>
const int V=3*L;
struct Node {int g,prev;short obs,cnt,hist,own;};
Node cell[4*L];
void mark(short &x,int n){if(!x)x=n;else if(x!=n)x=-1;}
struct P{int n,x,y,l;int pos(){return x+y*W;}};
vector<P> pads;
map<int,vector<int>> groups;
struct Edge{int i,j,d;
 vector<int> path;
 int bad=0,fail=0,conf=0;
 int net(){return pads[i].n;}};
vector<Edge> edges;
int oct(int x,int y){return 10*max(x,y)+4*min(x,y);}
vector<int> st4,st7,st10;
void init(){
 for(int i=-10;i<=10;i++)for(int j=-10;j<=10;j++){
 int r=i*i+j*j,d=i+j*W;
 if(r<16)st4.push_back(d);if(r<49)st7.push_back(d);if(r<100)st10.push_back(d);}
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
 int k=x+y*W;
 if(x<540||x>3652||y<570||y>1627||(x>2044&&y>1339)||(y>1450&&x+y>3395)||(y>1545&&((x>681&&x<948)||(x>1568&&x<1595)||x>1731)))cell[k].obs=cell[k+L].obs=cell[k+2*L].obs=cell[k+V].obs=-1;
 if(y>1535||x<545||x>3645||y<575||(x>2040&&y>1335)||(y>1445&&x+y>3390))cell[k+V].obs=-1;
 }
 FILE *f=fopen("pins","r");int n,l;double x,y,w,h,r,u;
 while(fscanf(f,"%d%lf%lf%lf%lf%d%lf%lf",&n,&x,&y,&w,&h,&l,&r,&u)==8){
 if(n>0)groups[n].push_back((int)pads.size());else n=-1;
 pads.push_back({n,int(round(x*10)),int(round(y*10)),l});
 for(int j=int((y-h/2-1)*10);j<(y+h/2+1)*10;j++)for(int i=int((x-w/2-1)*10);i<(x+w/2+1)*10;i++){
 int k=i+j*W;
 double dx=max(0.,abs(i*.1-x)-w/2+r),dy=max(0.,abs(j*.1-y)-h/2+r),d=sqrt(dx*dx+dy*dy)-r;
 if(d<.305){if(l==3)mark(cell[k+2*L].obs,n);if(l&1)mark(cell[k].obs,n);if(l&2)mark(cell[k+L].obs,n);}
 if(d<.601)mark(cell[k+V].obs,d<.51||u>0?-1:n);
 }
 }
 for(auto &g:groups){
 auto a=g.second;
 if(g.first==119||g.first==203){for(int i:a)if(pads[i].l!=3)edges.push_back({i,-1,0});continue;}
 for(int j=1;j<a.size();j++){
 int best=1e8,s=0,t=0;
 for(int i=0;i<j;i++)for(int k=j;k<a.size();k++){
 P p=pads[a[i]],q=pads[a[k]];int d=oct(abs(p.x-q.x),abs(p.y-q.y))+((p.l&q.l)?0:250);
 if(d<best)best=d,s=i,t=k;
 }
 swap(a[j],a[t]); edges.push_back({a[j],a[s],best});
 }
 }
 stable_sort(edges.begin(),edges.end(),[](auto a,auto b){return a.d<b.d;});
}
int dirs[]={1,1+W,W,W-1,-1,-1-W,-W,1-W};
