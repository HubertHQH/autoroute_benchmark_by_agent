#include <iostream>
#include <fstream>
#include <cmath>
#include <vector>
#include <algorithm>
#include <queue>
using namespace std;
const int W=2420,H=1520,N=W*H;
double X(int u){return 59.5+(u%W)*.05;}
double Y(int u){return 99.5+(u/W)*.05;}
int id(double a,double b){return lround((a-59.5)*20)+lround((b-99.5)*20)*W;}
struct Wire {int n,z;double a,b,c,d,w;};
struct Task {int n,z;double w;vector<int>path;vector<Wire>old;};
struct Pad {int n;double a,b;int z;double w,h;int oval;double drill,clr,angle;string ref;};
vector<Pad>P;
vector<Task>T;
vector<Wire>R;
double room[N],g[N];int prevs[N],x0,x1,ylow,yhigh;
struct Item{int u;double cost,dist;bool operator<(const Item&o)const{return cost>o.cost;}};
void markwire(Wire s,int n,int z){
 if(s.n==n||(s.z!=z&&s.z!=3))return;
 double dx=s.c-s.a,dy=s.d-s.b,ll=dx*dx+dy*dy;
 double k=s.z==3?.381:s.w/2+.127;
 int a=id(s.a,s.b),b=id(s.c,s.d);
 int L=max(x0,min(a%W,b%W)-16),U=min(x1,max(a%W,b%W)+16);
 if(U<L)return;
 for(int j=max(ylow,min(a/W,b/W)-16);j<=min(yhigh,max(a/W,b/W)+16);j++){
 double y=Y(j*W)-s.b;
 int lo=L,hi=U;
 if(abs(dy)>.01&&abs(dx)<=abs(dy)+.0001){
 int c=id(s.a+dx*y/dy,99.5);lo=max(lo,c-23);hi=min(hi,c+23);
 }
 for(int i=lo;i<=hi;i++){
 int u=i+j*W;
 double x=X(u)-s.a,t=ll==0?0:clamp((x*dx+y*dy)/ll,0.,1.);
 double h=x-t*dx,v=y-t*dy;
 room[u]=min(room[u],sqrt(h*h+v*v)-k);
 }
 }
}
void markpad(Pad p,int n,int z){
 if(p.n==n||(p.z!=z&&p.z!=3))return;
 int q=id(p.a,p.b);
 double r=p.oval?min(p.w,p.h)/2:0;
 double si=sin(p.angle*acos(-1)/180),co=cos(p.angle*acos(-1)/180);
 int d=ceil(hypot(p.w,p.h)*10+17);
 int lo=max(x0,q%W-d),hi=min(x1,q%W+d);if(hi<lo)return;
 for(int j=max(ylow,q/W-d);j<=min(yhigh,q/W+d);j++)for(int i=lo;i<=hi;i++){
 int u=i+j*W;
 double a=X(u)-p.a,b=Y(u)-p.b;
 double dx=max(0.,abs(a*co-b*si)-p.w/2+r),dy=max(0.,abs(a*si+b*co)-p.h/2+r);
 room[u]=min(room[u],sqrt(dx*dx+dy*dy)-r-p.clr);
 if(p.drill)room[u]=min(room[u],sqrt(a*a+b*b)-p.drill/2-.254);
 }
}
vector<Wire> optimize(int idx){
 Task&t=T[idx];int n=t.n,z=t.z;
 int a=t.path[0],b=t.path.back();x0=x1=a%W;ylow=yhigh=a/W;
 double orig=0;int prev=a;
 for(int p:t.path){
 x0=min(x0,p%W);ylow=min(ylow,p/W);x1=max(x1,p%W);yhigh=max(yhigh,p/W);
 orig+=hypot(X(p)-X(prev),Y(p)-Y(prev));prev=p;
 }
 x0=max(20,x0-64);x1=min(W-21,x1+64);ylow=max(20,ylow-64);yhigh=min(H-21,yhigh+64);
 for(int j=ylow-1;j<=yhigh+1;j++)for(int i=x0-1;i<=x1+1;i++){
 int u=i+j*W;g[u]=1e12;
 room[u]=(i<x0||i>x1||j<ylow||j>yhigh||X(u)<(Y(u)>155?61.5:60.5)||X(u)>178.25)?-1:1;
 }
 for(auto p:P)markpad(p,n,z);
 for(auto s:R)markwire(s,n,z);
 for(int i=idx+1;i<T.size();i++)for(auto s:T[i].old)markwire(s,n,z);
 priority_queue<Item>Q;
 g[a]=0;prevs[a]=-1;Q.push({a,0,0});
 int delta[]={1,-1,W,-W,W+1,W-1,1-W,-1-W};
 while(!Q.empty()){
 auto [p,c,d]=Q.top();Q.pop();if(d>g[p])continue;if(p==b)break;
 for(int dir:delta){
 int u=p+dir;if(room[u]<.067||g[u]<=d+.05)continue;
 double allowed=2*(room[u]-.0035);
 double penalty=max(0.,1-allowed/t.w);
 double cost=(abs(dir)==1||abs(dir)==W?.05:.07071068)*(1+2.5*penalty+.13*max(0.,1-(allowed-t.w)/.17));
 if(prevs[p]>=0&&p-prevs[p]!=dir){
 cost+=.25;
 int v=prevs[p];
 if((X(p)-X(v))*(X(u)-X(p))+(Y(p)-Y(v))*(Y(u)-Y(p))<.00001)continue;
 }
 double score=d+cost;
 if(g[u]<=score)continue;
 double dx=abs(X(b)-X(u)),dy=abs(Y(b)-Y(u));
 g[u]=score;prevs[u]=p;Q.push({u,score+max(dx,dy)+.4142*min(dx,dy),score});
 }
 }
 if(g[b]>1e10)return t.old;
 vector<int>path;for(int v=b;v!=-1;v=prevs[v])path.push_back(v);
 double length=0;
 vector<Wire>out;
 for(int k=0;k+1<path.size();){
 int start=k;
 double w=t.w;
 do{w=min(w,2*min(room[path[k]],room[path[k+1]])-.007);k++;}while(k+1<path.size()&&path[k+1]-path[k]==path[k]-path[k-1]);
 int u=path[start],v=path[k];
 length+=hypot(X(u)-X(v),Y(u)-Y(v));
 double width=.127;
 for(double value:{.1524,.1778,.2032,.2286,.254,.2794,.3048,.3175,.3429,.381,.4064,.4572,.508})if(value<=w+.000001)width=value;
 out.push_back({n,z,X(u),Y(u),X(v),Y(v),width});
 }
 auto measure=[&](const vector<Wire>&r){
 double v=0;for(auto s:r)v+=.38+hypot(s.c-s.a,s.d-s.b)*(1+2*(1-s.w/t.w));return v;
 };
 if(length>orig*1.12+.3||measure(out)>=measure(t.old))return t.old;
 cout<<n<<" "<<orig<<" "<<length<<" cost "<<measure(t.old)<<" "<<measure(out)<<endl;
 return out;
}
int main(){
 ifstream pads("pads"),blocks("blocks.txt"),paths("paths.txt");Pad p;Wire s;
 while(pads>>p.n>>p.a>>p.b>>p.z>>p.w>>p.h>>p.oval>>p.drill>>p.clr>>p.angle>>p.ref)P.push_back(p);
 for(auto [a,b]:vector<pair<double,double>>{{146.36,112.77},{159.06,112.77},{84.13,126.74}})
 P.push_back({-1,a,b,0,1.524,.254,0,0,.127,(a<100?90.:0.),"NT"});
 while(blocks>>s.n>>s.z>>s.a>>s.b>>s.c>>s.d>>s.w)R.push_back(s);
 int n,z,k;double w,a,b;
 while(paths>>n>>z>>w>>k){
 Task t{n,z,w};
 for(int i=0;i<k;i++){paths>>a>>b;t.path.push_back(id(a,b));}
 for(int i=1;i<k;i++){paths>>w;int u=t.path[i-1],v=t.path[i];t.old.push_back({n,z,X(u),Y(u),X(v),Y(v),w});}
 T.push_back(t);
 }
 ofstream out("tuned");out<<ifstream("unchanged").rdbuf();ofstream plane("tuned.plane");
 for(int i=0;i<T.size();i++)for(auto s:optimize(i)){
 R.push_back(s);out<<s.n<<" "<<s.z<<" "<<s.a<<" "<<s.b<<" "<<s.c<<" "<<s.d<<" "<<s.w<<"\n";
 }
}
