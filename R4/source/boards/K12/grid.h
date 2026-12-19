#include <bits1.h>
using namespace std;
#include <random>
#include <iomanip>
#include <numeric>
#include <map>
#ifndef DIV
#define DIV 6
#endif
const double G=.8/DIV;
const int W=122*DIV,H=69*DIV,S=W*H,N=4*S;
const double X0=138.48-57*DIV*G,Y0=87.8-35*DIV*G;
int xy(double x,double y){return int(round((x-X0)/G))+W*int(round((y-Y0)/G));}

int blk[N],vb[S],vused[S],g[N],pre[N],seen[N],tick,done,fail;
int dx[]={1,1,0,-1,-1,-1,0,1},dy[]={0,1,1,1,0,-1,-1,-1};
struct Pad{int n,l,i;double x,y,w,h,r,c;string name;};
vector<Pad>a;
vector<int> ns[500];
void mark(int&k,int n){if(!k||k==n) k=n;else k=-1;}
int x(int i){return i%W;}
int y(int i){return i%S/W;}
double X(int i){return X0+x(i)*G;}
double Y(int i){return Y0+y(i)*G;}
void init(){
 ifstream f("pads");Pad b;
 while(f>>b.n>>b.x>>b.y>>b.w>>b.h>>b.r>>b.l>>b.c>>b.name){
  int n=b.n?b.n:-1;
  b.i=xy(b.x,b.y);
  if(n>0)ns[n].push_back(a.size());
  if(b.name.substr(0,2)=="RP"){
   int best=-9999;
   for(int u=-12;u<=12;u++)for(int v=-12;v<=12;v++){
    int p=xy(b.x,b.y)+u+W*v;
    double xx=abs(X(p)-b.x),yy=(Y(p)-b.y)*(b.name.back()=='1'?-1:1);
    double m=hypot(xx,yy-.0325);
    double gap=hypot(max(0.,xx-b.w/2+b.r),max(0.,yy-b.h/2+b.r))-b.r;
    int q=int(1000*(min(.81,m)-gap*1.5));
    if(m>.7355&&gap<.015&&yy>0&&q>best){best=q;b.i=p;}
   }
   if(best<0)cerr<<"rp bad "<<b.name<<endl;
  }
  if(b.name.substr(0,3)=="D9.")b.i=xy(b.x+(b.x<165?-.97:.97),b.y);
  if(b.name.substr(0,4)=="D51."||b.name.substr(0,4)=="D52.")b.i=xy(b.x,b.y+(b.y<67?-.97:.97));
  if(b.name=="AE1.1")b.i=xy(b.x,111.55);
  a.push_back(b);
  for(int j=-(b.h/2+1.3)/G;j<=(b.h/2+1.3)/G;j++)for(int k=-(b.w/2+1.3)/G;k<=(b.w/2+1.3)/G;k++){
   int i=xy(b.x,b.y)+j*W+k;if(i<0||i>=S)continue;
   double u=max(0.,abs(X(i)-b.x)-b.w/2+b.r),v=max(0.,abs(Y(i)-b.y)-b.h/2+b.r);
   double d=sqrt(u*u+v*v)-b.r;
   if(d<max(.350001,b.c+.209501))mark(vb[i],d<.29||b.l==15?-1:n);
   double safe=hypot(b.r+b.c+.063501,G*.70711)-b.r;
   if(b.r==.2 && b.w==.4 && b.h==.4 && b.name.substr(0,3)=="U1.")safe=.199999;
   if(d<safe)for(int l=0;l<4;l++)if(b.l>>l&1)mark(blk[i+l*S],n);
  }
 }
 cerr<<"pads "<<a.size()<<endl;
 for(int i=0;i<S;i++){
  auto mask=[&](double a,double b,double w,double h){
   double u=max(0.,abs(X(i)-a)-w),v=max(0.,abs(Y(i)-b)-h);
   if(u*u+v*v<.735*.735)blk[i+3*S]=-1;
   if(u*u+v*v<.93*.93)vb[i]=-1;
  };
  mask(152.281,97.361,0,1);mask(149.472,78.311,0,1);mask(109.809,80.532,0,1);
  mask(164.854,73.9,2,0);mask(160.155,67.1,0,2);mask(155.68,67.1,0,2);
  if(abs(X(i)-138.48)<.36&&abs(Y(i)-87.8)<.36){blk[i]=-1;vb[i]=-1;} if(X(i)<94.67||X(i)>187.51||Y(i)<61.99||Y(i)>111.65)for(int l=0;l<4;l++)blk[i+l*S]=-1;
  if(X(i)<94.82||X(i)>187.36||Y(i)<62.14||Y(i)>111.50)vb[i]=-1;
 }
}
struct Edge{int u,v;double d;vector<int> path,footprint; bool bad=true;int n=0;};
vector<Edge> edges;
int dist(int i,int j){int u=abs(x(i)-x(j)),v=abs(y(i)-y(j));return max(u,v)*10+min(u,v)*4;}
void mst(){
 for(int n=1;n<500;n++){
  auto q=ns[n];if(q.size()<2)continue;
  if(n==1||n==5){
   for(int u:q)if(a[u].l!=15)edges.push_back({u,-1,9});
   continue;
  }
  vector<int> tree{q.back()};q.pop_back();
  while(q.size()){
   Edge best{0,0,1e9};
   for(int u:tree)for(int v:q){
    double d=dist(a[u].i,a[v].i)+(!(a[u].l&a[v].l))*150;
    if(d<best.d)best={u,v,d};
   }
   tree.push_back(best.v);q.erase(find(q.begin(),q.end(),best.v));edges.push_back(best);
  }
 }
 for(auto &e:edges)e.n=a[e.u].n;
 for(auto &e:edges)if(e.v>=0){
  auto depth=[](int i){return a[i].name.substr(0,3)=="U1."?8-max(abs(a[i].x-138.48),abs(a[i].y-87.8)):-1.;};
  if(depth(e.u)<depth(e.v))swap(e.u,e.v);
  if(depth(e.u)>0&&depth(e.v)<0&&e.d>500)e.d=600+(e.d-500)*.36+depth(e.u)*110;
 }
 stable_sort(edges.begin(),edges.end(),[](Edge a,Edge b){return a.d<b.d;});
}

