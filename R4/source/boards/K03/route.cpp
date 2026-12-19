#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <tuple>
#include <string>
#include <iomanip>
using namespace std;
const double S=.127,X0=73.66,Y0=40.64;
const int W=1261,H=781,N=W*H;
int ix(int p){return p%W;}
int iy(int p){return p%N/W;}
double X(int p){return X0+ix(p)*S;}
double Y(int p){return Y0+iy(p)*S;}
int loc(double x,double y){return lround((x-X0)/S)+W*lround((y-Y0)/S);}
struct Pad{int n;double x,y,w,h,r;int sm;string name;int p;};
vector<Pad> pads;
int power(int n){return n==1||n==2;}
double clear(int n){return power(n)?.28:.25;}
double wid(int n){
 if(n==1||n==3||n==111||n==48)return .8;
 if(n==13)return .32; if(n==103)return .55;
 if(n==4)return .4;
 return .32;
}
// obstacle distances for the different trace widths
double widths[]={.26,.32,.4,.55,.8,.9};
struct Cell{short owner[6]={};void mark(int t,int n){
 short &o=owner[t];if(o==0)o=n;else if(o!=n)o=-1;
}bool ok(int t,int n){return owner[t]==0||owner[t]==n;}};
Cell block[2*N];
void paint(double x,double y,double w,double h,double r,int n,int l,int mode){
 int p=loc(x,y);
 for(int j=max(0,iy(p)-int((h*.5+1)/S+1));j<=min(H-1,iy(p)+int((h*.5+1)/S+1));j++)
 for(int i=max(0,ix(p)-int((w*.5+1)/S+1));i<=min(W-1,ix(p)+int((w*.5+1)/S+1));i++){
  int q=j*W+i;
  double dx=max(0.,abs(X(q)-x)-w*.5+r),dy=max(0.,abs(Y(q)-y)-h*.5+r);
  double d=sqrt(dx*dx+dy*dy)-r;
  for(int t=0;t<6;t++){
   double gap=max(clear(n),t==4?.28:.25);
   if(d<widths[t]*.5+gap+(mode==1?.019:.011)){
    if(t==5){block[q].mark(t,mode==1?n:-1);}
    else{
     if(l!=1)block[q].mark(t,n?n:-1);
     if(l!=0)block[q+N].mark(t,n?n:-1);
    }
   }
  }
 }
}
int crossnet[2*N];
int root[300];
vector<int> pts[300];
int findroot(int a){return a==root[a]?a:root[a]=findroot(root[a]);}
int dist(int a,int b){
 int dx=abs(ix(a)-ix(b)),dy=abs(iy(a)-iy(b));
 return 100*max(dx,dy)+41*min(dx,dy);
}
int cost[2*N],from[2*N],goal[2*N],seen[2*N],it;
int step[8]={1,W+1,W,W-1,-1,-W-1,-W,1-W};
struct Rec{
 int f,g,p;bool operator<(Rec const&b)const{return f!=b.f?f>b.f:g<b.g;}
};
vector<int> route(int a,int b,int n,int t,int via){
 it++;
 priority_queue<Rec> todo;
 int xmin=W,ymin=H,xmax=0,ymax=0;
 for(int p:pts[b]){
  goal[p]=it;
  xmin=min(xmin,ix(p));xmax=max(xmax,ix(p));
  ymin=min(ymin,iy(p));ymax=max(ymax,iy(p));
 }
 auto push=[&](int p,int g,int prev){
  if(seen[p]==it&&cost[p]<=g)return;
  if(!block[p].ok(t,n))return;
  int x=ix(p),y=iy(p);
  if(x<8||y<8||x>W-9||y>H-9)return;
  int dx=max({xmin-x,x-xmax,0}),dy=max({ymin-y,y-ymax,0});
  int h=max(dx,dy)*100+min(dx,dy)*41;
  seen[p]=it;cost[p]=g;from[p]=prev;todo.push({g+h,g,p});
 };
 for(int p:pts[a])push(p,0,-1);
 while(!todo.empty()){
  auto [f,g,p]=todo.top();todo.pop();
  if(cost[p]!=g)continue;
  if(goal[p]==it){
   vector<int> path;
   for(;p>=0;p=from[p])path.push_back(p);
   return path;
  }
  int last=p-from[p];
  for(int i=0;i<8;i++){
   int d=step[i];
   int turn=last==d||from[p]<0||abs(last)==N?0:((last==step[(i+7)%8]||last==step[(i+1)%8])?440:1800);
   int opp=(p+d>=N?p+d-N:p+d+N);
   int extra=0;
   if(n==38||n==39||n==4||n==13){
    for(int e:{0,3,-3,3*W,-3*W,6,-6,6*W,-6*W}){
     int z=crossnet[opp+e];if(z&&z!=n)extra=max(extra,e==0?55:20);
    }
   }
   push(p+d,g+extra+((i%2)?141:100)+turn+(p>=N?6:0),p);
  }
  if(via&&block[p%N].ok(5,n))push(p>=N?p-N:p+N,g+via,p);
 }
 return {};
}
ofstream out;
int nv=0,ns=0;
double length=0;
void save(vector<int>&p,int n,int t){
 for(int q:p)crossnet[q]=n;
 for(int q:p)paint(X(q),Y(q),widths[t],widths[t],widths[t]/2,n,q/N,1);
 for(int i=0,j;i+1<p.size();i=j){
  j=i+1;
  int a=p[i],d=p[j]-a;
  while(j+1<p.size()&&p[j+1]-p[j]==d)j++;
  int b=p[j],l=a/N;double w=widths[t];
  if(abs(d)==N){l=2;w=.9;paint(X(a),Y(a),w,w,w/2,n,2,2);nv++;}
  else{ns++;length+=hypot(X(a)-X(b),Y(a)-Y(b));}
  out<<n<<" "<<l<<" "<<X(a)<<" "<<Y(a)<<" "<<X(b)<<" "<<Y(b)<<" "<<w<<"\n";
 }
}
int main(int argc,char**argv){
 ifstream in("pads.txt");Pad k;
 out.open("out.txt");out<<fixed<<setprecision(5);
 while(in>>k.n>>k.x>>k.y>>k.w>>k.h>>k.r>>k.sm>>k.name){
  k.p=loc(k.x+(k.name=="JP1.2"?.19:0.),k.y);if(k.name=="JP1.1"){k.x+=.25;k.w=1.5;}int i=pads.size();pads.push_back(k);root[i]=i;
  paint(k.x,k.y,k.w,k.h,k.r,k.n,k.sm?1:2,0);
  if(!k.sm)pts[i].push_back(k.p);
  pts[i].push_back(k.p+N);
 }
 vector<tuple<double,int,int>> edges;
 for(int i=0;i<pads.size();i++){
  int n=pads[i].n;if(!n||n==2)continue;
  for(int j=0;j<i;j++)if(n==pads[j].n)
   edges.push_back({dist(pads[i].p,pads[j].p)*(n==1?.65:n==13?.75:n==39?.93:1.),i,j});
 }
 sort(edges.begin(),edges.end());
 int count=0;
 for(auto [len,i,j]:edges){
  int a=findroot(i),b=findroot(j),n=pads[i].n;
  if(a==b)continue;
  int t=4;while(t&&widths[t]>wid(n)+.001)t--;
  vector<int> p;
  for(;t>=0;t--){
   p=route(a,b,n,t,7200);
   if(!p.empty())break;
  }
  cerr<<n<<" "<<pads[i].name<<" "<<pads[j].name<<" "<<t<<" "<<p.size()<<"\n";
  if(p.empty())continue;
  save(p,n,t);
  root[b]=a;pts[a].insert(pts[a].end(),pts[b].begin(),pts[b].end());
  pts[a].insert(pts[a].end(),p.begin(),p.end());
  count++;
 }
 cout<<count<<" connections "<<nv<<" vias "<<ns<<" segments "<<length<<"mm\n";
}
