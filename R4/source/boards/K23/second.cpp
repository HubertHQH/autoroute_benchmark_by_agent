#include <algorithm>
#include <array>
#include <vector>
#include <map>
#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <queue>
#include <ctime>
using namespace std;
constexpr int W=1220,H=620,S=W*H,M=S*9;
constexpr double X=29,Y=68,D=.1;
int id(int x,int y,int z=0){return x+W*y+S*z;}
int x(int p){return p%W;}
int y(int p){return p%S/W;}
int z(int p){return p/S;}
double xx(int p){return X+x(p)*D;}
double yy(int p){return Y+y(p)*D;}
short occ[3][M];
int cat[2000];
struct Pad{
 int n,mask,shape; double l,t,r,b,u,v;string c,ref,num,name;
 int p;
};
vector<Pad> pads;
map<int,vector<int>> nets;
bool plane(int n){return n==1||n==87||n==99;}
void mark(short &a,int n){if(a==0)a=n?n:-1;else if(a!=n)a=-1;}
void block(int n,int mask,double l,double t,double r,double b,double rad,bool track=false,bool via=false){
 double d=rad+0.8;
 for(int i=max(0,int((l-X-d)/D));i<=min(W-1,int((r-X+d)/D));i++)
 for(int j=max(0,int((t-Y-d)/D));j<=min(H-1,int((b-Y+d)/D));j++){
  int p=id(i,j);
  double a=max({l-xx(p),xx(p)-r,0.}),h=max({t-yy(p),yy(p)-b,0.});
  double g=sqrt(a*a+h*h)-rad;
  for(int k=0;k<3;k++){
   double gap=n==-1?.01:((k==1)!=(cat[n]==1))?.5:track&&(k==2||cat[n]==2)?.2:.125;
   if(g<gap+.225+(track?.005:0)-1e-7)mark(occ[k][p+8*S],via||(!track&&g<.18)?-1:n);
   if(g<gap+.0625+.009-1e-7)for(int m=mask,e=0;m;m>>=1,e++)if(m&1)mark(occ[k][p+e*S],n);
  }
 }
}
void init(){
 ifstream in("pads.txt");
 Pad a;
 while(in>>a.n>>a.mask>>a.shape>>a.l>>a.t>>a.r>>a.b>>a.u>>a.v>>a.c>>a.ref>>a.num>>a.name){
  a.p=id(round((a.u-X)/D),round((a.v-Y)/D),a.mask==128?7:0);
  if(a.n>0){cat[a.n]=a.c=="Default"?0:a.c=="PoE"?1:2;nets[a.n].push_back(pads.size());}
  pads.push_back(a);
  double rad=(a.shape==0||a.shape==2)?min(a.r-a.l,a.b-a.t)/2:0.;
  block(a.n,a.mask,a.l+rad,a.t+rad,a.r-rad,a.b-rad,rad);
 }
 for(int p=0;p<S;p++){
  double edge=min({xx(p)-29.75,149.75-xx(p),yy(p)-68.75,128.75-yy(p)});
  for(int k=0;k<3;k++){
   if(edge<.626)occ[k][p+S*8]=-1;
   if(edge<.463)for(int e=0;e<8;e++)occ[k][p+e*S]=-1;
  }
 }
}
int score[M],prevp[M];
int dirs[8]={1,W+1,W,W-1,-1,-1-W,-W,1-W};
struct Item{int f,g,p;bool operator<(const Item&a)const{return f>a.f||(f==a.f&&g<a.g);}};
int dist(int p,int q){int a=abs(x(p)-x(q)),b=abs(y(p)-y(q));return 10*max(a,b)+4*min(a,b);}
int vias,done,failed;int pv[S];
ofstream out("second.txt");
void save(int n,vector<int> path){
 int a=path[0],dir=0;
 for(int j=0;j<path.size();j++){
  int p=path[j],d=j+1<path.size()?path[j+1]-p:0;
  bool via=abs(d)>=S||p>=8*S;
  if(d!=dir||via){
   if(a!=p)out<<n<<" "<<z(p)<<" "<<xx(a)<<" "<<yy(a)<<" "<<xx(p)<<" "<<yy(p)<<" 0.125\n";
   a=p;dir=d;
  }
  if(via){pv[p%S]=n;
   out<<n<<" 8 "<<xx(p)<<" "<<yy(p)<<" 0 0 0.45\n";vias++;
   if(d)a=p+d;
  }
  block(n,via?255:1<<z(p),xx(p),yy(p),xx(p),yy(p),via?.225:.0625,!via,via);
 }
 done++;
}
bool run(int n,int i,int j,int cap){
 int a=pads[i].p,b=j<0?-1:pads[j].p;
 short *obs=occ[cat[n]];
 auto free=[&](int p){return !obs[p]||obs[p]==n;};
 if(!free(a)||(b>=0&&!free(b)))return false;
 priority_queue<Item> q;
 vector<int> seen;
 auto push=[&](int p,int g,int parent){
   if(score[p]&&score[p]<=g)return;
   if(!score[p])seen.push_back(p);
   score[p]=g;prevp[p]=parent;
   int h=b<0?0:dist(p,b)*14/10+((z(p)!=z(b)&&pads[j].mask!=255)?450:0);
   q.push({h+g,g,p});
 };
 push(a,1,-1);
 if(pads[i].mask==255)for(int layer:{2,5,7})if(free(a+layer*S))push(a+layer*S,1,-1);
 int finish=-1;
 while(!q.empty()&&cap-->0){
  auto [f,g,p]=q.top();q.pop();
  if(score[p]!=g)continue;
  if(b<0?(free(p%S+8*S)||pv[p%S]==n):(p==b||(pads[j].mask==255&&p%S==b%S))){finish=p;break;}
  int last=prevp[p]<0?0:p-prevp[p];
  for(int k=0;k<8;k++){
   int d=dirs[k],u=p+d;
   if(free(u))push(u,g+10+4*(k%2)+(last&&d!=last?22:0),p);
  }
  if(b>=0&&free(p%S+8*S)&&abs(last)<S)
  for(int layer:{0,2,5,7,4}){
   int u=p%S+S*layer;
   if(free(u))push(u,g+460+(layer==4?80:0),p);
  }
 }
 for(int p:seen)score[p]=0;
 if(finish<0)return false;
 vector<int> path;
 if(b<0&&pv[finish%S]!=n)path.push_back(finish%S+8*S);
 for(int p=finish;p!=-1;p=prevp[p])path.push_back(p);
 if(b<0){}
 save(n,path);return true;
}
struct Edge{int d,n,i,j;bool operator<(const Edge&a)const{return d<a.d;}};
int par[5000];
int root(int p){return p==par[p]?p:par[p]=root(par[p]);}
int main(int argc,char**argv){
 init();cerr<<"loaded "<<pads.size()<<endl;
 vector<Edge> ed;
 for(auto &[n,v]:nets){
  for(int i:v){
   par[i]=i;
   if(plane(n)){
    if(pads[i].mask!=255)ed.push_back({120,n,i,-1});
    continue;
   }
   for(int j:v)if(i<j)ed.push_back({dist(pads[i].p,pads[j].p)+((pads[i].mask&pads[j].mask)?0:300),n,i,j});
  }
 }
 sort(ed.begin(),ed.end());int cnt=0;
 for(auto [d,n,i,j]:ed){
  if(j>=0&&root(i)==root(j))continue;
  if(j>=0)par[root(i)]=root(j);
  if(!run(n,i,j,j<0?2800:argc>1?atoi(argv[1]):30000))failed++;
  if(++cnt%200==0)cerr<<cnt<<" routed "<<done<<" failed "<<failed<<" vias "<<vias<<" time "<<clock()<<endl;
 }
 cerr<<cnt<<" routed "<<done<<" failed "<<failed<<" vias "<<vias<<" time "<<clock()<<endl;
}

