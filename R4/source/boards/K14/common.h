#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include <algorithm>
#include <cmath>
#include <queue>
#include <ctime>
using namespace std;
const int W=1420,H=900,N=W*H;
const double S=.1;
int X(int i){return i%W;}
int Y(int i){return i%N/W;}
double xx(int i){return 13.996+S*X(i);}
double yy(int i){return 12.007+S*Y(i);}
int idx(double x,double y){return round((x-13.996)/S)+W*round((y-12.007)/S);}
int L(int i){return i/N;}
struct Pad{int n,l;double x,y,w,h,r,d,a;string ref; int i()const{return idx(x,y);}};
vector<Pad>P;
vector<int>nets[400];
bool rs(int n){return n==212||n==214||n==158||n==159;}
short owned[N*4]; short blk[N*4],vb[N],special[4*N],vs[N];
bool plane(int n){return n==191||n==2;}
void mark(short &v,int n){if(!v||v==n)v=n;else v=-1;}
void put(Pad p,bool fixed=false,bool via=false){
 int k=p.i(),n=p.n?p.n:-1;
 int rx=ceil((p.w/2+.64)/S),ry=ceil((p.h/2+.64)/S);
 for(int y=-ry;y<=ry;y++)for(int x=-rx;x<=rx;x++){
  int j=k+x+y*W;if(j<0||j>=N)continue;
  double dx=max(0.,abs(xx(j)-p.x)-p.w/2+p.r),dy=max(0.,abs(yy(j)-p.y)-p.h/2+p.r);
  double dist=sqrt(dx*dx+dy*dy)-p.r;
  if(dist<.579){
   bool hard=(fixed&&dist<.33&&p.ref!="U1.GND")||(via&&dist<.64);
   mark(vs[j],hard?-1:n);
   if(dist<(rs(n)?.579:.529))mark(vb[j],hard?-1:n);
  }
  if(dist<.39)for(int l=0;l<4;l++)if(p.l>>l&1){
   int t=j+l*N;
   mark(special[t],n);
   if(dist<(rs(n)?.39:.3382))mark(blk[t],n);
  }
 }
}
