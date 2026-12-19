#include <algorithm>
#include <fstream>
#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
#include <ctime>
#include <array>
#include <iomanip>
#include <string>
using namespace std;
const int W=1450,H=1080,S=W*H,K=6,N=S*K;
int layers[]={0,11,2,4,6,9};
int xx(double x){return round((x-64.975)*10);}
int yy(double y){return round((y-108)*10);}
double X(int i){return i%W*.1+64.975;}
double Y(int i){return i%S/W*.1+108;}
int loc(double x,double y,int l){
 for(int z=0;z<K;z++)if(layers[z]==l)return xx(x)+yy(y)*W+z*S;
 return -1;
}
constexpr int B=8;
const double margin[B]={.05,.065,.074,.09,.11,.15,.15,.25};
short bl[B][N],vb[2][S];
void mark(short &a,int n){if(a&&a!=n)a=-1;else a=n;}
struct Shape{
 int n,l;double x,y,u,v,r,g;int pad;
 void put(){
 double a=pad==1?u:0,b=pad==1?v:0;
 if(pad)u=x,v=y;
 double R=r+g+.37,dx=u-x,dy=v-y,h=dx*dx+dy*dy;
 int zlo=l<0?0:loc(x,y,l)/S,zhi=l<0?K-1:zlo;
 int xmin=max(0,xx(min(x,u)-a-R)),xmax=min(W-1,xx(max(x,u)+a+R));
 int ymin=max(0,yy(min(y,v)-b-R)),ymax=min(H-1,yy(max(y,v)+b+R));
 double jitter=pad==1?.015:.00001;
 bool aligned=!pad&&abs(X(loc(x,y,l))-x)<1e-5&&abs(Y(loc(x,y,l))-y)<1e-5;
 if(!pad&&!aligned)jitter=.014;
 if(pad==2)jitter=.007;
 for(int j=ymin;j<=ymax;j++){
 int lo=xmin,hi=xmax;
 if(abs(dy)>.01&&abs(dx)>.01){
 double x0=x+(Y(j*W)-y)*dx/dy,ex=R*(1+abs(dx/dy));
 lo=max(lo,xx(x0-ex));hi=min(hi,xx(x0+ex));
 }
 for(int i=lo;i<=hi;i++){
 int q=j*W+i;double rx=X(q)-x,ry=Y(q)-y;
 if(h>1e-12){
 double t=clamp((rx*dx+ry*dy)/h,0.,1.);
 rx-=t*dx;ry-=t*dy;
 }else{rx=max(0.,abs(rx)-a);ry=max(0.,abs(ry)-b);}
 double d=sqrt(rx*rx+ry*ry)-r;
 if(d<max(g,.2)+.225-1e-7){
 int nv=(pad&&d<.24)?-1:n;
 if(d<g+.225-1e-7)mark(vb[0][q],nv);
 mark(vb[1][q],nv);
 }
 for(int k=B-1;k>=0;k--){
 double cut=margin[k]+(k>=6?max(g,.2):g);
 if(d>=cut+jitter-1.1e-5)break;
 for(int z=zlo;z<=zhi;z++)mark(bl[k][q+z*S],n);
 }
 }
 }
 }
};
int del[]={1,1+W,W,W-1,-1,-1-W,-W,1-W};
struct State{int g,p,t;};
State states[2][N];int tick;
struct Cell{int f,g,i;bool operator<(const Cell&b)const{return f>b.f||(f==b.f&&g<b.g);}};
struct Job{int id,n;double x,y;int l;double u,v;int o;double w,g;};
ofstream out("result"),lg("bi.log");
inline bool ok(short a,int n){return !a||a==n;}
int metric(int a,int b){
 int dx=abs(a%W-b%W),dy=abs(a%S/W-b%S/W);
 return 10*max(dx,dy)+4*min(dx,dy);
}
void init(){
 for(int q=0;q<S;q++){
 double x=X(q),y=Y(q);
 bool base=x<69.4||x>206.35||y<112.1||(x<82.65&&y<125)|| (x<114.4&&y>200.3);
 bool edge=y>201.02&&(x<114.42||x>147.63||(y>205.3&&x>124.72&&x<127.32));
 if(base||edge||y>209.2)for(int k=0;k<B;k++)for(int z=0;z<K;z++)bl[k][q+z*S]=-1;
 if(base||edge||x<74.3||y>=208.38)vb[0][q]=vb[1][q]=-1;
 }
 ifstream geo("geom");
 Shape a;while(geo>>a.n>>a.l>>a.x>>a.y>>a.u>>a.v>>a.r>>a.g>>a.pad)a.put();
}
