#include <vector>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <queue>
#include <cmath>
#include <string>
#include <ctime>
using namespace std;
const int W=1024,A=W*W,N=A*4;
int layers[]={0,2,5,7};
inline int X(int p){return p%W;}
inline int Y(int p){return p%A/W;}
inline int Z(int p){return p/A;}
inline int xy(int x,int y){return y*W+x;}
inline double sq(double x){return x*x;}
struct Pad{
 int n,l;
 double x,y,w,h,r,d,c;
 string ref;
 int p;
 vector<int> seeds;
};
vector<Pad> ps;
vector<int> nets[700];
int mask[N],vm[A],via[A],track[N];
void mark(int &v,int n){if(!v)v=n;else if(v!=n)v=-1;}
int vip[A];
void init(){
 ifstream f("pads.txt");Pad a;
 for(int y=0;y<W;y++)for(int x=0;x<W;x++){
  double d=hypot(max(0,abs(x-500)-460),max(0,abs(y-500)-460));
  if(d>32.6)vm[xy(x,y)]=-1;
  if(d>34.2)for(int z=0;z<4;z++)mask[xy(x,y)+A*z]=-1;
 }
 while(f>>a.n>>a.x>>a.y>>a.l>>a.w>>a.h>>a.r>>a.d>>a.c>>a.ref){
  a.seeds.clear();
  a.x=(a.x-80)*10;a.y=(a.y-44)*10;
  int n=a.n?a.n:-1;
  a.p=xy(round(a.x),round(a.y))+(a.l==7?3*A:0);
  int rad=ceil((max(a.w,a.h)+a.r+1)*10);
  for(int x=max(0,X(a.p)-rad);x<=min(W-1,X(a.p)+rad);x++)
  for(int y=max(0,Y(a.p)-rad);y<=min(W-1,Y(a.p)+rad);y++){
   int k=xy(x,y);
   double dx=abs(x-a.x)*.1,dy=abs(y-a.y)*.1;
   double dd=hypot(max(0.,dx-a.w),max(0.,dy-a.h))-a.r,dh=hypot(dx,dy)-a.d;
   if((a.ref.substr(0,3)=="U1."&&dx<.005&&dy<.005)||(a.l==7&&a.w>=.28&&a.h>=.28&&dx<.06&&dy<.06))vip[k]=n;
   if(dd<.2249+a.c || (a.d&&dh<.476))mark(vm[k],dd<.232 && vip[k]!=n && !((a.ref=="C61.2"||a.ref=="C145.2"||a.ref=="C150.1"||a.ref=="C183.1")&&dx<.06&&dy<.06)||a.d&&dh<.476?-1:n);
   for(int z=0;z<4;z++)if(a.l==8 || layers[z]==a.l){
    int p=k+A*z;
    if(dd<sqrt(sq(a.r+a.c+.0636)+.005)-a.r || (a.d&&dh<.325))mark(mask[p],n);
    if(dd<=-.075 || a.r==0&&dx<=a.w-.045&&dy<=a.h-.045)a.seeds.push_back(p);
   }
  }
  nets[a.n].push_back(ps.size());
  ps.push_back(a);
 }
}
int dist(int a,int b){
 int u=abs(X(a)-X(b)),v=abs(Y(a)-Y(b));
 return max(u,v)*10+min(u,v)*4;
}
int dir[]={1,1+W,W,W-1,-1,-1-W,-W,1-W};
struct State{
 int p,g,f;
 bool operator<(const State&s)const{return f>s.f || f==s.f&&g<s.g;}
};
