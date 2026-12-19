// Self-contained PCB grid search for this benchmark. Standard C++17 only.
#include <algorithm>
#include <vector>
#include <queue>
#include <map>
#include <cmath>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <chrono>
#include <numeric>
using namespace std;
using Clock=chrono::steady_clock;
auto start=Clock::now();
double elapsed(){return chrono::duration<double>(Clock::now()-start).count();}
struct Pt{double x,y;};
struct Poly{int mask,t,v;vector<Pt> p;};
struct Pad{int net,mask;double x,y,w,h,r,a,d,c;int group;int q;};
struct Edge{int a,b;double len;};
int L,W,H,S,G,all,allowed;double step,w,cl,vd,dr,edge,hole,hh,X,Y;
vector<Poly> bounds,keeps;vector<Pad> pads;
map<int,vector<int>> nets;
map<int,double> spacing;
map<int,int> critical;
vector<short> occ,vocc,wide,wideV;
double extraCl;
vector<int> cost,parent;
vector<unsigned char> goal;
vector<vector<int>> tree;
vector<int> par;
int root(int i){return par[i]==i?i:par[i]=root(par[i]);}
void join(int a,int b){a=root(a);b=root(b);if(a==b)return;
 if(tree[a].size()<tree[b].size())swap(a,b);
 par[b]=a;tree[a].insert(tree[a].end(),tree[b].begin(),tree[b].end());tree[b].clear();}
int ix(int m){return m%W;}int iy(int m){return m%S/W;}
double xat(int m){return ix(m)*step+X;}double yat(int m){return iy(m)*step+Y;}
void mark(short &p,int n){p=p==0||p==n?n:-1;}
bool freeat(short p,int n){return !p||p==n;}
void block(int q,int mask,int net){for(int l=0;l<L;l++)if(mask>>l&1)mark(occ[l*S+q],net);}
template<class F>void rect(double x,double y,double xa,double ya,F work){
 int x0=max(0,int(floor((x-X)/step))),y0=max(0,int(floor((y-Y)/step)));
 int x1=min(W-1,int(ceil((xa-X)/step))),y1=min(H-1,int(ceil((ya-Y)/step)));
 for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++)work(j*W+i,i*step+X,j*step+Y);
}
void outline(){
 vector<unsigned char> inside(S);
 auto fill=[&](Poly&g,bool boundary){
  for(int y=0;y<H;y++){
   double yc=Y+y*step; vector<double> cross;
   Pt a=g.p.back();for(auto b:g.p){
    if((a.y>yc)!=(b.y>yc))cross.push_back(a.x+(yc-a.y)*(b.x-a.x)/(b.y-a.y));a=b;}
   sort(cross.begin(),cross.end());
   for(int i=1;i<(int)cross.size();i+=2)
    for(int x=max(0,int(ceil((cross[i-1]-X)/step)));x<W&&X+x*step<cross[i];x++){
     int q=y*W+x;
     if(boundary)inside[q]^=1;else {if(g.t)block(q,g.mask,-1);if(g.v)vocc[q]=-1;}
    }
  }
  double rt=w*.5+(boundary?edge:0),rv=vd*.5+(boundary?edge:0);
  Pt a=g.p.back();for(auto b:g.p){
   double dx=b.x-a.x,dy=b.y-a.y,len=dx*dx+dy*dy;
   int count=max(1,int(ceil(sqrt(len)/(step*12))));
   for(int j=0;j<count;j++){
    double x=a.x+dx*j/count,y=a.y+dy*j/count,u=x+dx/count,v=y+dy/count;
    rect(min(x,u)-rv,min(y,v)-rv,max(x,u)+rv,max(y,v)+rv,[&](int q,double xp,double yp){
     double t=clamp(((xp-a.x)*dx+(yp-a.y)*dy)/max(1e-16,len),0.,1.);
     double dist=hypot(xp-a.x-t*dx,yp-a.y-t*dy);
     if(g.t&&dist<rt+.003)block(q,g.mask,-1);
     if(g.v&&dist<rv+.003)vocc[q]=-1;
    });
   }a=b;
  }
 };
 for(auto &g:bounds)fill(g,true);
 for(int q=0;q<S;q++)if(!inside[q]){block(q,all,-1);vocc[q]=-1;}
 for(auto &g:keeps)fill(g,false);
}
void stampPads(bool setup){
 map<int,int> group;
 for(int id=0;id<(int)pads.size();id++){
  auto &p=pads[id];int n=p.net?p.net:-1;
  double c=max(cl,p.c),a=p.a*3.14159265/180,ca=cos(a),sa=sin(a);
  double rad=hypot(p.w,p.h)*.5+c+vd+hole+hh;
  rect(p.x-rad,p.y-rad,p.x+rad,p.y+rad,[&](int q,double x,double y){
   x-=p.x;y-=p.y;
   double u=max(0.,abs(ca*x-sa*y)-p.w*.5+p.r),v=max(0.,abs(sa*x+ca*y)-p.h*.5+p.r);
   double r=sqrt(u*u+v*v)-p.r,h=hypot(x,y)-p.d*.5;
   if(r<c+w*.5+min(.021,step*.15)||(p.d&&h<hole+w*.5+.002))block(q,p.mask,n);
   if(r<max(vd*.5+c,dr*.5+hole)+.004||(p.d&&h<hole+vd*.5+.002))mark(vocc[q],n);
   if(r<dr*.5+.025||(p.d&&h<dr*.5+hh))vocc[q]=-1;
  });
  if(!setup)continue;
  int i=lround((p.x-X)/step),j=lround((p.y-Y)/step);
  if(i<=0||j<=0||i>=W-1||j>=H-1)continue;
  p.q=j*W+i;
  for(int l=0;l<L;l++)if((p.mask&allowed)>>l&1)tree[id].push_back(l*S+p.q);
  if(p.group){if(group.count(p.group))join(id,group[p.group]);else group[p.group]=id;}
 }
}
void anchors(){
 for(int id=0;id<(int)pads.size();id++){
  auto &p=pads[id];if(!p.net||!p.q)continue;
  for(int l=0;l<L;l++)if((p.mask&allowed)>>l&1){
   if(freeat(occ[p.q+l*S],p.net))continue;
   double r=.48*min(p.w,p.h);
   rect(p.x-r,p.y-r,p.x+r,p.y+r,[&](int q,double x,double y){
    if(hypot(p.x-x,p.y-y)<r&&freeat(occ[q+l*S],p.net))tree[root(id)].push_back(q+l*S);
   });
  }
 }
}
vector<int> delta;
vector<pair<int,int>> stamps,bigStamps;
void paint(int m,int n,bool via,const vector<pair<int,int>>&stamps){
 int q=m%S;
 for(auto [off,kind]:stamps){
  int t=q+off;if(t<0||t>=S)continue;
  if(via){
   if(kind&2)block(t,all,n);
   if(kind&4)mark(vocc[t],n);
   if(kind&8)vocc[t]=-1;
  }else{
   if(kind&1)mark(occ[m-q+t],n);
   if(kind&2)mark(vocc[t],n);
  }
 }
}
void swapGrids(){occ.swap(wide);vocc.swap(wideV);}
void stamp(int m,int n,bool via){
 paint(m,n,via,spacing[n]>cl?bigStamps:stamps);
 if(!wide.empty()){swapGrids();paint(m,n,via,bigStamps);swapGrids();}
}
void initialize(){
 cin>>L>>step>>w>>cl>>vd>>dr>>edge>>hole>>hh>>G;
 all=(1<<L)-1;allowed=G?all-2:all;char cmd;
 double xmax=-1e6,ymax=-1e6;X=Y=1e6;
 while(cin>>cmd){
  if(cmd=='N'){int n;cin>>n;cin>>spacing[n]>>critical[n];}
  if(cmd=='P'){Pad p{};cin>>p.net>>p.mask>>p.x>>p.y>>p.w>>p.h>>p.r>>p.a>>p.d>>p.c>>p.group;
   if(p.net)nets[p.net].push_back((int)pads.size());pads.push_back(p);}
  if(cmd=='B'||cmd=='K'){
   Poly g{all,1,1};if(cmd=='K')cin>>g.mask>>g.t>>g.v;
   int num;cin>>num;g.p.resize(num);for(auto &a:g.p){cin>>a.x>>a.y;if(cmd=='B'){
    X=min(X,a.x);Y=min(Y,a.y);xmax=max(xmax,a.x);ymax=max(ymax,a.y);}}
   if(num>=3)(cmd=='B'?bounds:keeps).push_back(g);}
 }
 X-=step*5;Y-=step*5;W=int((xmax-X)/step)+7;H=int((ymax-Y)/step)+7;S=W*H;
 if(S<=0||S*L>60000000)exit(3);
 occ.resize(S*L);vocc.resize(S);cost.resize(S*L,-1);parent.resize(S*L);goal.resize(S*L);
 par.resize(pads.size());iota(par.begin(),par.end(),0);tree.resize(pads.size());
 outline();extraCl=cl;
 for(auto [n,c]:spacing)extraCl=max(extraCl,min(.28,c));
 if(extraCl>cl){wide=occ;wideV=vocc;swapGrids();swap(cl,extraCl);stampPads(false);swap(cl,extraCl);swapGrids();}
 stampPads(true);anchors();
 delta={1,W,-1,-W,1+W,W-1,-1-W,1-W};
 for(int big=0;big<=1;big++){
 if(big)swap(cl,extraCl);
 int r=int((vd+cl+hh+hole)/step)+2;
 for(int i=-r;i<=r;i++)for(int j=-r;j<=r;j++){
  double d=hypot(i,j)*step;
  int flags=(d<sqrt((w+cl)*(w+cl)+step*step*.5)-1e-6)|((d<sqrt(pow(max((w+vd)/2+cl,(w+dr)/2+hole),2)+step*step*.5)-1e-6)<<1)|
    ((d<max(vd+cl,(vd+dr)/2+hole)-1e-6)<<2)|((d<dr+hh-1e-6)<<3);
  if(flags)(big?bigStamps:stamps).emplace_back(i+j*W,flags);
 }
 if(big)swap(cl,extraCl);
 }
}

struct Node{int f,g,m;bool operator<(const Node&a)const{return f==a.f?g<a.g:f>a.f;}};
int routeId=0;long long expanded=0;
vector<int> touched;
ofstream paths("paths.txt");
int oct(int a,int b){int x=abs(ix(a)-ix(b)),y=abs(iy(a)-iy(b));return max(x,y)*10+min(x,y)*4;}
bool route(int a,int b,int budget,int pass){
 int n=pads[a].net;bool ground=b<0;
 a=root(a);if(!ground){b=root(b);if(a==b)return true;if(tree[a].size()>tree[b].size())swap(a,b);}
 struct Switch{bool state;Switch(bool s):state(s){if(s)swapGrids();}void reset(){if(state)swapGrids();state=false;}~Switch(){reset();}} sw(spacing[n]>cl&&!wide.empty());
 vector<int> targets;int aim=-1,best=100000000,src=-1;
 if(!ground){
  for(int m:tree[b])if(freeat(occ[m],n)){
   targets.push_back(m);goal[m]=1;
   int d=oct(m,pads[a].q);if(d<best){aim=m;best=d;}}
  if(aim<0)return false;
 }
 priority_queue<Node> pq;
 auto push=[&](int m,int g,int prev){
  if(cost[m]!=-1&&cost[m]<=g)return;
  if(cost[m]==-1)touched.push_back(m);
  cost[m]=g;parent[m]=prev;
  int h=ground?0:oct(m,aim)*(pass?13:16)/10;
  if(goal[m])h=0;
  pq.push({g+h,g,m});
 };
 for(int m:tree[a])if(freeat(occ[m],n))push(m,0,-1);
 int viaCost=int((pass?1.8:3.8)*10/step),bend=int(.24*10/step);
 int last=-1;bool finishVia=false;
 while(!pq.empty()&&budget-->0){
  Node z=pq.top();pq.pop();int m=z.m;
  if(cost[m]!=z.g)continue;
  expanded++;
  int layer=m/S,q=m%S;
  if(goal[m]){last=m;break;}
  if(ground&&freeat(vocc[q],n)){last=m;finishVia=true;break;}
  int dir=parent[m]<0?0:m-parent[m];
  for(int j=0;j<8;j++){
   int off=delta[j],t=m+off;
   if(!freeat(occ[t],n))continue;
   int extra=(dir&&dir!=off&&abs(dir)<S?bend:0);
   if(L>=4&&j<4&&((layer+j)&1))extra+=1;
   push(t,z.g+(j<4?10:14)+extra,m);
  }
  if(!ground&&freeat(vocc[q],n)&&abs(dir)<S){
   for(int l=0;l<L;l++)if(l!=layer&&(allowed>>l&1)){
    int t=q+l*S;
    if(freeat(occ[t],n))push(t,z.g+viaCost+(l>0&&l<L-1?3*l:0),m);}
  }
 }
 vector<int> path;
 for(int m=last;m!=-1;m=parent[m])path.push_back(m);
 for(int m:touched)cost[m]=-1;touched.clear();
 for(int m:targets)goal[m]=0;
 if(last<0)return false;
 vector<int> viaList;
 if(finishVia)viaList.push_back(last);
 for(int i=1;i<(int)path.size();i++)if(path[i]/S!=path[i-1]/S)viaList.push_back(path[i]);
 for(int a:viaList)for(int b:viaList)if(a!=b&&hypot(xat(a)-xat(b),yat(a)-yat(b))<hh+dr-.000001)return false;
 sw.reset();++routeId;
 for(int m:viaList){
  stamp(m,n,true);
  paths<<routeId<<" "<<n<<" V "<<xat(m)<<" "<<yat(m)<<"\n";
  for(int l=0;l<L;l++)if(allowed>>l&1)tree[a].push_back(m%S+l*S);
 }
 for(int m:path){stamp(m,n,false);tree[a].push_back(m);}
 for(int i=1;i<(int)path.size();){
  int m=path[i-1],diff=path[i]-m;
  while(i+1<(int)path.size()&&path[i+1]-path[i]==diff)i++;
  int t=path[i++];if(m/S==t/S)
   paths<<routeId<<" "<<n<<" T "<<xat(m)<<" "<<yat(m)<<" "<<xat(t)<<" "<<yat(t)<<" "<<m/S<<"\n";
 }
 if(!ground)join(a,b);
 return true;
}
vector<Edge> jobs;
void plan(){
 for(auto &it:nets){
  int n=it.first;auto &v=it.second;int count=(int)v.size();if(count<2)continue;
  if(n==G){
   map<int,int> used;
   for(int a:v)if(!used[root(a)]++){
    if(!(pads[a].mask&2))jobs.push_back({a,-1,1.1});
   }
   continue;
  }
  vector<double> key(count,1e9);vector<int> from(count,-1);key[0]=0;
  for(int j=0;j<count;j++){
   int u=int(min_element(key.begin(),key.end())-key.begin());int a=v[u];
   if(from[u]>=0&&root(a)!=root(from[u]))jobs.push_back({a,from[u],key[u]*(critical[n]?.72:1.)});
   key[u]=1e10;
   for(int k=0;k<count;k++)if(key[k]<1e10){
    auto &p=pads[a],&q=pads[v[k]];
    double d=root(a)==root(v[k])?0:hypot(p.x-q.x,p.y-q.y)+((p.mask&q.mask)?0:1.);
    if(d<key[k]){key[k]=d;from[k]=a;}}
  }
 }
 stable_sort(jobs.begin(),jobs.end(),[](const Edge&a,const Edge&b){return a.len<b.len;});
}
int main(){
 ios::sync_with_stdio(false);cin.tie(nullptr);paths<<fixed<<setprecision(6);
 initialize();cerr<<"grid "<<W<<" "<<H<<" "<<L<<" "<<elapsed()<<endl;
 plan();cerr<<"plan "<<jobs.size()<<" "<<elapsed()<<endl;
 ofstream trace("attempts.tsv");trace<<"pass\tnet\tpadA\tpadB\tresult\troute\tseconds\n";
 for(int p=0;p<3;p++){
  vector<Edge> todo;
  int ok=0;
  for(auto e:jobs){
   const double ts=elapsed();int a=e.a,b=e.b;
   if(p==1&&b>=0)swap(a,b);
   int budget=b<0?3000:(p==0?24000:(p==1?95000:320000));
   if(p==2&&e.len<2)budget=50000;
   bool success=ts<2950&&route(a,b,budget,p);
   trace<<p<<"\t"<<pads[a].net<<"\t"<<a<<"\t"<<b<<"\t"<<success<<"\t"<<routeId<<"\t"<<elapsed()-ts<<"\n";
   if(!success)todo.push_back(e);else ok++;
  }
  cerr<<"pass "<<p<<" "<<ok<<" "<<todo.size()<<" "<<expanded<<" "<<elapsed()<<endl;
  jobs.swap(todo);paths.flush();trace.flush();
  if(jobs.empty()||elapsed()>2950)break;
  reverse(jobs.begin(),jobs.end());
 }
 return 0;
}
