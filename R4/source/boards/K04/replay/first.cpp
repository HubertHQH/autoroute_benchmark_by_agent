#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <queue>
#include <map>
#include <chrono>
#include <iomanip>
using namespace std;
const double pitch=.254, ox=76.327, oy=30.48;
const int W=480,H=420,L=W*H,N=2*L;
int X(int i){return i%W;}
int Y(int i){return i%L/W;}
double x(int i){return ox+pitch*X(i);}
double y(int i){return oy+pitch*Y(i);}
int pos(double a,double b){return lround((a-ox)/pitch)+W*lround((b-oy)/pitch);}
struct Pad{int net;double x,y,w,h,r;int z;string ref;int i;};
vector<Pad> pads;
map<int,vector<int>> nets;
int d[]={1,W+1,W,W-1,-1,-1-W,-W,1-W,L,-L};
struct Cell{short block[3]; int gen,cost,back;};
Cell g[N];
void mark(int i,int k,int n){
 short &b=g[i].block[k]; if(b==0)b=n;else if(b!=n)b=-1;
}
double rad[]={.10,.175,.45};
int kind(int n){return (n==100||n==101)?1:0;}
void init(){
 for(int i=0;i<N;i++)for(int k=0;k<3;k++){
  if(x(i)<79.7+rad[k]||x(i)>194.62-rad[k]||y(i)<34.63+rad[k]||y(i)>133.02-rad[k])mark(i,k,-1);
 }
 ifstream in("pads");Pad p;
 while(in>>p.net>>p.x>>p.y>>p.w>>p.h>>p.r>>p.z>>p.ref){
  p.i=pos(p.x,min(p.y,132.8));
  if(p.net)nets[p.net].push_back(pads.size());
  pads.push_back(p);
  for(int a=-16;a<=16;a++)for(int b=-24;b<=24;b++){
   int i=p.i+a+b*W;if(i<0||i>=L)continue;
   double dist=hypot(max(0.,abs(x(i)-p.x)-p.w/2+p.r),max(0.,abs(y(i)-p.y)-p.h/2+p.r))-p.r;
   for(int k=0;k<3;k++)if(dist<rad[k]+.27){
    if(k==2)mark(i,k,-1);
    else for(int z=0;z<=1;z++)if(p.z==2||p.z==z)mark(i+z*L,k,p.net?p.net:-1);
   }
  }
 }
}
void trace(int i,int net,bool via=false){
 for(int a=-5;a<=5;a++)for(int b=-5;b<=5;b++){
  double dist=pitch*sqrt(a*a+b*b)-(via?.45:rad[kind(net)]);
  int j=i+a+b*W;
  for(int k=0;k<3;k++)if(dist<rad[k]+.274){
   if(k==2)mark(j%L,k,via?-1:net);
   else {mark(j,k,net);if(via)mark((j+L)%N,k,net);}
  }
 }
}
struct Edge{double len;int n,a,b;};
vector<Edge> edges;
void mst(){
 for(auto &[n,v]:nets){
  int m=v.size();
  for(int j=1;j<m;j++){
   double best=1e6;int u,w;
   for(int a=0;a<j;a++)for(int b=j;b<m;b++){
    Pad &p=pads[v[a]],&q=pads[v[b]];
    double t=hypot(p.x-q.x,p.y-q.y);
    if(t<best)best=t,u=a,w=b;
   }
   edges.push_back({best,n,v[u],v[w]});swap(v[j],v[w]);
  }
 }
 sort(edges.begin(),edges.end(),[](Edge a,Edge b){return a.len<b.len;});
}
struct Node{int f,i,c;bool operator<(const Node&o)const{return f>o.f;}};
int gen;
bool freeat(int i,int k,int n){int b=g[i].block[k];return b==0||b==n;}
vector<int> route(Edge e){
 int n=e.n,k=kind(n);
 Pad p=pads[e.a],q=pads[e.b];
 if(p.z!=2)swap(p,q);
 int tx=X(q.i),ty=Y(q.i);
 priority_queue<Node> heap;
 gen++;
 auto insert=[&](int i,int c,int back){
  Cell &a=g[i];
  if(a.gen==gen&&a.cost<=c)return;
  a.gen=gen;a.cost=c;a.back=back;
  int u=abs(tx-X(i)),v=abs(ty-Y(i));
  heap.push({c+11*max(u,v)+5*min(u,v),i,c});
 };
 for(int z=0;z<2;z++)if((p.z==2||p.z==z)&&freeat(p.i+z*L,k,n))insert(p.i+z*L,0,-1);
 while(!heap.empty()){
  auto [f,i,c]=heap.top();heap.pop();
  if(g[i].cost!=c)continue;
  if(i%L==q.i&&(q.z==2||q.z==i/L)){
   vector<int> path;
   for(;;){path.push_back(i);if(g[i].back<0)break;i-=d[g[i].back];}
   return path;
  }
  int last=g[i].back;
  for(int t=0;t<8;t++){
   int j=i+d[t]; if(!freeat(j,k,n))continue;
   int cost=c+(t%2?14:10)+(last<0||last==t||last>=8?0:19);
   insert(j,cost,t);
  }
  if(last<8&&freeat(i%L,2,n))insert((i+L)%N,c+285,8+i/L);
 }
 return {};
}
ofstream out;
void line(int n,int z,double ax,double ay,double bx,double by){
 out<<n<<" "<<z<<" "<<ax<<" "<<ay<<" "<<bx<<" "<<by<<" "<<2*rad[kind(n)]<<"\n";
}
int main(){
 init();mst();out.open("raw");out<<fixed<<setprecision(5);
 int success=0,via=0;
 for(auto e:edges){
  auto path=route(e);
  if(path.empty()){cerr<<"failed "<<e.n<<" "<<pads[e.a].ref<<" "<<pads[e.b].ref<<endl;continue;}
  success++;
  int n=e.n;
  for(int id:{e.a,e.b}){
   Pad p=pads[id];
   if(p.y>134)line(n,p.z,x(p.i),y(p.i),x(p.i),135.4);
  }
  int a=0;
  for(int b=1;b<path.size();b++){
   if(b+1<path.size()&&path[b]-path[b-1]==path[b+1]-path[b])continue;
   int i=path[a],j=path[b];
   if(i/L!=j/L){via++;trace(i,n,true);line(n,2,x(i),y(i),x(i),y(i));}
   else line(n,i/L,x(i),y(i),x(j),y(j));
   a=b;
  }
  for(int i:path)trace(i,n);
 }
 cerr<<"success "<<success<<" vias "<<via<<endl;
}
