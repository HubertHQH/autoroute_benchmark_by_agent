#include <vector>
#include <cmath>
#include <algorithm>
#include <iostream>
#include <fstream>
#include <string>
#include <queue>
#include <tuple>
using namespace std;
const int W=1200,H=650,N=W*H;
int id(int x,int y,int z=0){return x+W*y+N*z;}
int X(int p){return p%W;}
int Y(int p){return p%N/W;}
double xx(int p){return X(p)*.1+96;}
double yy(int p){return Y(p)*.1+75;}
int Z(int p){return p/N;}
struct Pad{int net;double x,y,w,h,r; int z; double c;string name;
 int pos(){return id(round((x-96)*10),round((y-75)*10));}
};
Pad a[800];int np;
int grid[3][2*N],vg[N],g[2*N],par[2*N],goal[2*N],stamp;
double widths[]={.29,.4,1.2};
void mark(int &m,int n){if(!m)m=n;else if(m!=n)m=-1;}
bool block(int m,int n){return m&&m!=n;}
void paint(Pad b,int type=0){
 int n=b.net?b.net:-1;
 int p=b.pos(),dx=b.w*5+17,dy=b.h*5+17;
 for(int y=max(0,Y(p)-dy);y<=min(H-1,Y(p)+dy);y++)
 for(int x=max(0,X(p)-dx);x<=min(W-1,X(p)+dx);x++){
  int q=id(x,y);
  double u=max(0.,abs(xx(q)-b.x)-b.w*.5+b.r),v=max(0.,abs(yy(q)-b.y)-b.h*.5+b.r);
  double d=sqrt(u*u+v*v)-b.r;
  if(d<b.c+.3-1e-6)mark(vg[q],(type==2||(type==0&&d<.33))?-1:n);
  for(int t=0;t<3;t++)if(d<b.c+widths[t]/2-1e-6+((u*v>0&&type!=2)?.008:0)){
   if(b.z!=1)mark(grid[t][q],n);
   if(b.z!=0)mark(grid[t][q+N],n);
  }
 }
}
int root[800];
vector<int> blobs[800];
int findr(int i){return root[i]==i?i:root[i]=findr(root[i]);}
void mergep(int i,int j){
 i=findr(i);j=findr(j);if(i==j)return;
 root[j]=i;blobs[i].insert(blobs[i].end(),blobs[j].begin(),blobs[j].end());
}
struct Item{int f,c,p;bool operator<(const Item&b)const{return f==b.f?c<b.c:f>b.f;}};
int off[]={1,W+1,W,W-1,-1,-W-1,-W,1-W};
vector<int> search(int i,int j,int t,int limit){
 int n=a[i].net; auto m=grid[t];
 int x0=W,y0=H,x1=0,y1=0;
 stamp++;
 for(int q:blobs[j]){
  goal[q]=stamp;x0=min(x0,X(q));x1=max(x1,X(q));y0=min(y0,Y(q));y1=max(y1,Y(q));
 }
 priority_queue<Item> pq;vector<int> dirty;
 auto push=[&](int p,int cost,int prev){
   if(g[p]==0)dirty.push_back(p);
   par[p]=prev;g[p]=cost;
   int u=max({0,x0-X(p),X(p)-x1}),v=max({0,y0-Y(p),Y(p)-y1});
   pq.push({cost+11*max(u,v)+4*min(u,v),cost,p});
 };
 for(int p:blobs[i])if(!block(m[p],n)&&!g[p])push(p,1,-1);
 vector<int> path;
 while(!pq.empty()&&limit-->0){
  Item it=pq.top();pq.pop();int p=it.p;
  if(g[p]!=it.c)continue;
  if(goal[p]==stamp){while(p>=0){path.push_back(p);p=par[p];}break;}
  for(int k=0;k<8;k++){
   int q=p+off[k];if(block(m[q],n))continue;
   int c=it.c+(k%2?14:10);
   if(par[p]!=-1&&abs(p-par[p])!=N&&p-par[p]!=off[k])c+=32;
   if(!g[q]||g[q]>c)push(q,c,p);
  }
  int q=p<N?p+N:p-N;
  if(!block(vg[p%N],n)&&!block(m[q],n)&&(!g[q]||g[q]>it.c+600))
    push(q,it.c+600,p);
 }
 for(int p:dirty)g[p]=0;
 return path;
}
ofstream out("routes");
void emit(vector<int>&path,int n,int t){
 double w=widths[t];
 int s=path.front();
 for(int k=0;k<path.size();k++){
  int p=path[k];paint({n,xx(p),yy(p),w,w,w*.5,Z(p),.2},1);
  if(!k)continue;
  if(k+1<path.size()&&path[k+1]-p==p-path[k-1])continue;
  if(Z(s)!=Z(p)){
   paint({n,xx(p),yy(p),.6,.6,.3,2,.2},2);
   out<<n<<" "<<xx(p)<<" "<<yy(p)<<" "<<xx(p)<<" "<<yy(p)<<" 2 0.6\n";
  }else out<<n<<" "<<xx(s)<<" "<<yy(s)<<" "<<xx(p)<<" "<<yy(p)<<" "<<Z(p)<<" "<<w<<"\n";
  s=p;
 }
}

int pa[2*N],has[2*N],nearby[N];
int f(int i){while(pa[i]!=i)i=pa[i]=pa[pa[i]];return i;}
void join(int i,int j){
 i=f(i);j=f(j);if(i==j)return;
 if(i<j)swap(i,j);
 pa[i]=j;has[j]+=has[i];
}
int main(int argc,char**argv){

 ifstream in("pads");
 for(int p=0;p<N;p++){
  double x=xx(p),y=yy(p);
  double d=min({x-98.5,213-x,y-78,138-y,max(min(x-106.5,205-x),min(y-85.5,130-y))});
  if(d<.81)vg[p]=-1;
  for(int t=0;t<3;t++)if(d<.51+widths[t]/2)grid[t][p]=grid[t][p+N]=-1;
 }
 vector<tuple<double,int,int>> edges;
 while(1){
  int i=np;Pad &b=a[i];
  if(!(in>>b.net>>b.x>>b.y>>b.w>>b.h>>b.r>>b.z>>b.c>>b.name))break;
  if(!b.net)b.c=max(b.c,.26);np++;paint(b);root[i]=i;
  int p=b.pos();
  for(int z=0;z<2;z++)if(b.z==2||b.z==z)blobs[i].push_back(p+N*z);

 }
 ifstream r(argv[1]);int n,z;double x,y,u,v,w;
 while(r>>n>>x>>y>>u>>v>>z>>w){
  int steps=max(1,int(round(10*max(abs(x-u),abs(y-v)))));
  for(int j=0;j<=steps;j++){
   double k=double(j)/steps;
   paint({n,x+k*(u-x),y+k*(v-y),w,w,w/2,z,.2},z==2?2:1);
  }
 }
 for(int i=0;i<2*N;i++){
  pa[i]=i;
  if(block(grid[0][i],1))continue;
  for(int d:{1,W,W-1,W+1})if(!block(grid[0][i-d],1))join(i,i-d);
 }
 for(int i=0;i<np;i++)if(a[i].net==1){
  int p=a[i].pos();
  if(a[i].z==2)join(p,p+N);
  has[f(p)]++;
  for(int dx=-80;dx<=80;dx++)for(int dy=-80;dy<=80;dy++){
   int q=p+dx+W*dy;
   if(q>=0&&q<N)nearby[q]=max(nearby[q],12800-dx*dx-dy*dy);
  }
 }
 vector<pair<int,int>> order;
 for(int i=0;i<N;i++)if(!block(vg[i],1)&&f(i)!=f(i+N))order.push_back({-nearby[i],i});
 sort(order.begin(),order.end());
 for(auto [cost,p]:order){
  int i=f(p),j=f(p+N);if(i==j||!has[i]||!has[j]||block(vg[p],1))continue;
  join(i,j);
  paint({1,xx(p),yy(p),.6,.6,.3,2,.2},2);
  cout<<"1 "<<xx(p)<<" "<<yy(p)<<" "<<xx(p)<<" "<<yy(p)<<" 2 0.6\n";
 }
}
