// Self-contained PCB grid search for this benchmark. Standard C++17 only.
#include <algorithm>
#include <vector>
#include <queue>
#include <map>
#include <random>
#include <set>
#include <sstream>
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
  double rt=w*.5+(boundary?edge:0),rv=max(vd,w)*.5+(boundary?edge:0);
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
  double rad=hypot(p.w,p.h)*.5+c+max(vd,w)+hole+hh;
  rect(p.x-rad,p.y-rad,p.x+rad,p.y+rad,[&](int q,double x,double y){
   x-=p.x;y-=p.y;
   double u=max(0.,abs(ca*x-sa*y)-p.w*.5+p.r),v=max(0.,abs(sa*x+ca*y)-p.h*.5+p.r);
   double r=sqrt(u*u+v*v)-p.r,h=hypot(x,y)-p.d*.5;
   if(r<c+w*.5+min(.022,step*step*.25/max(.1,c+w*.5+p.r))||(p.d&&h<hole+w*.5+.002))block(q,p.mask,n);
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
   if(freeat(occ[p.q+l*S],p.net)&&p.d>0)continue;
   double r=.42*min(p.w,p.h);
   rect(p.x-r,p.y-r,p.x+r,p.y+r,[&](int q,double x,double y){
    if(hypot(p.x-x,p.y-y)<r&&freeat(occ[q+l*S],p.net))tree[root(id)].push_back(q+l*S);
   });
  }
 }
}
vector<int> delta;
struct Profile{double width,c,diam,drl;vector<short> copper,via;};
vector<Profile> profiles;
vector<int> prof(65536);
struct Mask{vector<int> tt,tv,vt,vv,hh;};
vector<vector<Mask>> masks;
int active=-1;
void activate(int i){
 if(active==i)return;
 auto flip=[](int j){occ.swap(profiles[j].copper);vocc.swap(profiles[j].via);};
 if(active>=0)flip(active);
 if(i>=0){flip(i);auto &p=profiles[i];w=p.width;vd=p.diam;dr=p.drl;cl=p.c;}
 active=i;
}

struct Path{vector<int> line,holes;int a,b;};
struct Bundle{vector<Path> paths;int fail=0;};
map<int,Bundle> routes;
vector<vector<unsigned short>> used;
vector<unsigned short> history,own;
int present=18;bool hard=false;
vector<int> ownTouched;
void markHole(int m,int n){
 int q=m%S;
 for(int off:masks[prof[n]][prof[n]].hh)if(unsigned(q+off)<S){own[q+off]=1;ownTouched.push_back(q+off);}
}
void clearHoles(){
 for(int q:ownTouched)own[q]=0;ownTouched.clear();
}
void update(int n,int mul){
 for(int i=0;i<profiles.size();i++){
  auto &mask=masks[prof[n]][i];auto &u=used[i];
  for(auto &path:routes[n].paths){
   for(int m:path.holes){int q=m%S;
    for(int d:mask.vt)if(unsigned(q+d)<S)for(int k=q+d;k<S*L;k+=S)u[k]+=mul;
    for(int d:mask.vv)if(unsigned(q+d)<S)u[S*L+q+d]+=mul;
    for(int d:mask.hh)if(unsigned(q+d)<S)u[S*L+q+d]+=mul;
   }
   for(int m:path.line){int q=m%S;
    for(int d:mask.tt)if(unsigned(q+d)<S)u[m+d]+=mul;
    for(int d:mask.tv)if(unsigned(q+d)<S)u[S*L+q+d]+=mul;
   }
  }
 }
}
bool intersects(int n,const Path &path,bool charge){
 auto &u=used[prof[n]];bool hit=false;
 for(int m:path.line)if(u[m]){hit=true;if(charge)history[m]=min(2000,history[m]+42);}
 for(int q:path.holes){int m=S*L+q%S;if(u[m]){hit=true;if(charge)history[m]=min(3000,history[m]+140);}}
 return hit;
}
void initialize(){
 cin>>L>>step>>w>>cl>>vd>>dr>>edge>>hole>>hh>>G;
 all=(1<<L)-1;allowed=G?all-2:all;char cmd;
 int num; double ax,ay; cin>>num>>ax>>ay;profiles.resize(num);for(auto &p:profiles)cin>>p.width>>p.c>>p.diam>>p.drl;
 double xmax=-1e6,ymax=-1e6;X=Y=1e6;
 while(cin>>cmd){
  if(cmd=='N'){int n;cin>>n;cin>>spacing[n]>>critical[n]>>prof[n];}
  if(cmd=='P'){Pad p{};cin>>p.net>>p.mask>>p.x>>p.y>>p.w>>p.h>>p.r>>p.a>>p.d>>p.c>>p.group;
   if(p.net)nets[p.net].push_back((int)pads.size());pads.push_back(p);}
  if(cmd=='B'||cmd=='K'){
   Poly g{all,1,1};if(cmd=='K')cin>>g.mask>>g.t>>g.v;
   int num;cin>>num;g.p.resize(num);for(auto &a:g.p){cin>>a.x>>a.y;if(cmd=='B'){
    X=min(X,a.x);Y=min(Y,a.y);xmax=max(xmax,a.x);ymax=max(ymax,a.y);}}
   if(num>=3)(cmd=='B'?bounds:keeps).push_back(g);}
 }
 X-=step*5;Y-=step*5;if(ax!=0||ay!=0){X=ax-floor((ax-X)/step)*step;Y=ay-floor((ay-Y)/step)*step;}W=int((xmax-X)/step)+7;H=int((ymax-Y)/step)+7;S=W*H;
 if(S<=0||S*L>60000000)exit(3);
 occ.resize(S*L);vocc.resize(S);cost.resize(S*L,-1);parent.resize(S*L);goal.resize(S*L);
 par.resize(pads.size());iota(par.begin(),par.end(),0);tree.resize(pads.size());
 masks.resize(num,vector<Mask>(num));
 for(int a=0;a<num;a++){
  auto &pa=profiles[a];pa.copper.resize(S*L);pa.via.resize(S);
  activate(a);outline();stampPads(!a);if(!a)anchors();
  for(int b=0;b<num;b++){
   auto &pb=profiles[b];auto &mask=masks[a][b];double g=max(cl,pb.c);
   double tt=(w+pb.width)*.5+g,tv=max((w+pb.diam)*.5+g,(w+pb.drl)*.5+hole);
   double vt=max((pb.width+vd)*.5+g,(pb.width+dr)*.5+hole);
   double vv=max({(vd+pb.diam)*.5+g,(vd+pb.drl)*.5+hole,(dr+pb.diam)*.5+hole});
   double h=(dr+pb.drl)*.5+hh;
   int r=int(max({tt,tv,vt,vv,h})/step)+2;
   for(int i=-r;i<=r;i++)for(int j=-r;j<=r;j++){
    int f=i+j*W;double e=(i*i+j*j)*step*step+1e-8;
    if(e<tt*tt+step*step*.5)mask.tt.push_back(f);
    if(e<tv*tv+step*step*.5)mask.tv.push_back(f);
    if(e<vt*vt+step*step*.5)mask.vt.push_back(f);
    if(e<vv*vv)mask.vv.push_back(f);
    if(e<h*h)mask.hh.push_back(f);
   }
  }
 }
 activate(-1);
 delta={1,W,-1,-W,1+W,W-1,-1-W,1-W};
}
struct Node{int f,g,m;bool operator<(const Node&a)const{return f==a.f?g<a.g:f>a.f;}};
int routeId=0;long long expanded=0;
vector<int> touched;
ofstream paths("paths.txt");
int oct(int a,int b){int x=abs(ix(a)-ix(b)),y=abs(iy(a)-iy(b));return max(x,y)*10+min(x,y)*4;}
bool route(int a,int b,int budget,int pass){
 int n=pads[a].net;bool ground=b<0;int sa=a,sb=b;
 auto &u=used[prof[n]];
 a=root(a);if(!ground){b=root(b);if(a==b)return true;if(tree[a].size()>tree[b].size())swap(a,b);}
 struct Switch{Switch(int i){activate(i);}void reset(){activate(-1);}~Switch(){reset();}} sw(prof[n]);
 vector<int> targets;int aim=-1,best=100000000,src=-1;
 if(!ground){
  for(int m:tree[b])if(freeat(occ[m],n)&&(!hard||!u[m])){
   targets.push_back(m);goal[m]=1;
   int d=oct(m,pads[a].q);if(d<best){aim=m;best=d;}}
  if(aim<0)return false;
 }
 priority_queue<Node> pq;
 auto push=[&](int m,int g,int prev){
  if(cost[m]!=-1&&cost[m]<=g)return;
  if(cost[m]==-1)touched.push_back(m);
  cost[m]=g;parent[m]=prev;
  int h=ground?0:oct(m,aim)*(pass?16:16)/10;
  if(goal[m])h=0;
  pq.push({g+h,g,m});
 };
 for(int m:tree[a])if(freeat(occ[m],n)&&(!hard||!u[m]))push(m,0,-1);
 int viaCost=int((pass?1.6:2.6)*10/step),bend=int(.24*10/step);
 int last=-1;bool finishVia=false;
 while(!pq.empty()&&budget-->0){
  Node z=pq.top();pq.pop();int m=z.m;
  if(cost[m]!=z.g)continue;
  expanded++;
  int layer=m/S,q=m%S;
  if(goal[m]){last=m;break;}
  int vh=S*L+q;
  if(ground&&!own[q]&&freeat(vocc[q],n)&&!u[vh]&&!u[m]){last=m;finishVia=true;break;}
  int dir=parent[m]<0?0:m-parent[m];
  for(int j=0;j<8;j++){
   int off=delta[j],t=m+off;
   if(!freeat(occ[t],n)||(hard&&u[t]))continue;
   int extra=(dir&&dir!=off&&abs(dir)<S?bend:0);
   if(L>=4&&j<4&&((layer+j)&1))extra+=1;
   push(t,z.g+(j<4?10:14)+extra+(u[t]?present:0)+history[t],m);
  }
  if(!ground&&!own[q]&&freeat(vocc[q],n)&&abs(dir)<S&&(!hard||!u[vh])){
   for(int l=0;l<L;l++)if(l!=layer&&(allowed>>l&1)){
    int t=q+l*S;
    if(freeat(occ[t],n)&&(!hard||!u[t]))push(t,z.g+viaCost+(u[vh]?3*present:0)+history[vh]+(l>0&&l<L-1?3*l:0),m);}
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
  markHole(m,n);
  for(int l=0;l<L;l++)if(allowed>>l&1)tree[a].push_back(m%S+l*S);
 }
 for(int m:path)tree[a].push_back(m);
 routes[n].paths.push_back({move(path),move(viaList),sa,sb});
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

void exportPaths(){
 int id=0;
 for(auto &[n,bundle]:routes)for(auto &p:bundle.paths){
  ++id;auto &path=p.line;
  for(int m:p.holes)paths<<id<<" "<<n<<" V "<<xat(m)<<" "<<yat(m)<<"\n";
  for(int i=1;i<(int)path.size();){
   int m=path[i-1],diff=path[i]-m;
   while(i+1<(int)path.size()&&path[i+1]-path[i]==diff)i++;
   int t=path[i++];if(m/S==t/S)paths<<id<<" "<<n<<" T "<<xat(m)<<" "<<yat(m)<<" "<<xat(t)<<" "<<yat(t)<<" "<<m/S<<"\n";
  }
 }
}
int main(int argc,char**argv){
 ios::sync_with_stdio(false);cin.tie(nullptr);paths<<fixed<<setprecision(6);
 initialize();int total=S*(L+1);history.resize(total);own.resize(S);
 used.resize(profiles.size());for(auto &u:used)u.resize(total);
 cerr<<"grid "<<W<<" "<<H<<" "<<L<<" "<<elapsed()<<endl;
 plan();cerr<<"plan "<<jobs.size()<<" "<<elapsed()<<endl;
 ofstream trace("attempts.tsv");trace<<"iteration\tnet\tpadA\tpadB\tresult\tseconds\n";
 auto original=tree;auto roots=par;
 map<int,vector<Edge>> ordered;vector<int> order;
 for(auto e:jobs){int n=pads[e.a].net;if(!ordered.count(n))order.push_back(n);ordered[n].push_back(e);}
 auto resetNet=[&](int n){for(int i:nets[n]){par[i]=roots[i];tree[i]=original[i];}clearHoles();};
 auto runNet=[&](int n,int iter){
  resetNet(n);auto &b=routes[n];b.paths.clear();b.fail=0;
  vector<Edge> retry;
  auto go=[&](Edge e,int pass){
   auto t=elapsed();int a=e.a,c=e.b;
   if(c>=0&&(iter+pass)%2)swap(a,c);
   int budget=c<0?12000:(hard?(pass?210000:47000):(pass?140000:34000));
   if(c>=0 && pass && (hard||iter>=10)) budget=5000000; bool ok=route(a,c,budget,pass);
   trace<<iter<<"\t"<<n<<"\t"<<a<<"\t"<<c<<"\t"<<ok<<"\t"<<elapsed()-t<<"\n";
   return ok;
  };
  for(auto e:ordered[n])if(!go(e,0))retry.push_back(e);
  for(auto e:retry)if(!go(e,1))b.fail++;
 };
 mt19937 rng(argc>2?atoi(argv[2]):42);
 int best=1000000,stall=0;
 map<int,Bundle> saved;
 double deadline=argc>1?atof(argv[1]):65;
 for(int iter=0;iter<80;iter++){
  if(iter)shuffle(order.begin(),order.end(),rng);
  int num=0;
  for(int n:order){
   update(n,-1);auto &r=routes[n];bool dirty=!iter||r.fail;
   if(!dirty)for(auto &p:r.paths)if(intersects(n,p,false)){dirty=true;break;}
   if(dirty){runNet(n,iter);num++;}
   update(n,1);
  }
  int missed=0,blocked=0;
  for(int n:order){
   update(n,-1);
   for(auto &p:routes[n].paths)if(intersects(n,p,true))blocked++;
   missed+=routes[n].fail;update(n,1);
  }
  cerr<<"round "<<iter<<" "<<num<<" "<<missed<<" "<<blocked<<" "<<elapsed()<<endl;
  if(missed+blocked<best){best=missed+blocked;saved=routes;stall=0;}else stall++;
  if(!best||stall>=16||elapsed()>deadline)break;
  present+=16;
 }
 hard=true;routes=saved;
 for(auto &u:used)fill(u.begin(),u.end(),0);
 fill(history.begin(),history.end(),0);
 stable_sort(order.begin(),order.end(),[&](int a,int b){return routes[a].paths.size()>routes[b].paths.size();});
 int failed=0;
 for(int n:order){
  auto &b=routes[n];bool dirty=false;
  for(auto &p:b.paths)if(intersects(n,p,false))dirty=true;
  if(dirty&&n==G){
   vector<Path> keep;
   for(auto &p:b.paths)if(!intersects(n,p,false))keep.push_back(p);else b.fail++;
   b.paths=move(keep);
  }else if(dirty)runNet(n,80);
  update(n,1);failed+=b.fail;
 }
 for (int n:order) if(routes[n].fail){auto old=routes[n]; update(n,-1); runNet(n,90); if(routes[n].fail>=old.fail) routes[n]=old; failed+=routes[n].fail-old.fail; update(n,1);} exportPaths();
 cerr<<"pass 80 "<<jobs.size()-failed<<" "<<failed<<" "<<expanded<<" "<<elapsed()<<endl;
}



