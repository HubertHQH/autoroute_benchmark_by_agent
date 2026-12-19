#include <sstream>
#include <cstdio>
#include <cmath>
#include <cstdlib>
#include <cstdint>
#include <array>
#include <vector>
#include <map>
#include <unordered_map>
#include <set>
#include <queue>
#include <algorithm>
#include <string>
#include <iostream>
#include <fstream>
#include <chrono>
#include <random>
#include <numeric>
using namespace std;
using Clock=chrono::steady_clock;
auto start=Clock::now();
double sec(){return chrono::duration<double>(Clock::now()-start).count();}
constexpr int S=20,W=3350,H=2100,M=W*H,Z=8,T=M*Z,ALL=T+M;
constexpr int D[]={1,1+W,W,W-1,-1,-1-W,-W,1-W};
int gx(double x){return lround((x-99)*S);}
int xy(double x,double y){return gx(x)+W*gx(y);}
int X(int p){return p%W;}
int Y(int p){return p%M/W;}
double mm(int i){return 99+i*1./S;}
int dist(int p,int q){
 int x=abs(X(p)-X(q)),y=abs(Y(p)-Y(q));return max(x,y)*10+min(x,y)*4;
}
int net12(int n){return n==35||n==323||n==324||n==325;}
struct Pad{
 int n,z,pos,id; string ref;
 double x,y,u,v,w,h,c;
 int circle,plane,hv,crit;
 int node(){return pos+M*max(0,z);}
};
Pad pads[4000];
map<int,vector<int>> nets;
struct Job{
 int a,b,n; int len,crit;
 vector<int> path,stamps;
 int trials=0;
 bool fixed=false;
 bool plane(){return b<0;}
};
vector<Job> jobs(1);
vector<short> block,owner;
vector<uint8_t> nearpad,history;
unordered_map<int,vector<short>> overlap;
vector<int> used;
vector<unsigned> score;
vector<signed char> back;
void merge(short &x,int n){if(!x)x=n;else if(x!=n)x=-1;}
void rect(int n,int z,double x,double y,double w,double h,double r,double c,bool pad=false){
 if(!n)n=-1;
 for(int j=max(0,gx(y-h-r-c-.3));j<=min(H-1,gx(y+h+r+c+.3));j++)
 for(int i=max(0,gx(x-w-r-c-.3));i<=min(W-1,gx(x+w+r+c+.3));i++){
  double a=max(0.,abs(mm(i)-x)-w),b=max(0.,abs(mm(j)-y)-h),d=sqrt(a*a+b*b)-r;
  int p=i+j*W;
  if(d<c+.05+.004){
   if(z==-1)for(int k=0;k<Z;k++)merge(block[k*M+p],n);
   else if(z!=-2)merge(block[z*M+p],n);
  }
  if(d<c+.225-1e-7)merge(block[T+p],n);
  if(pad){
   if(z<0&&d<.24)block[T+p]=-1;
   if(d<.255)nearpad[p]=max<int>(nearpad[p],d<.145?2:1);
  }
 }
}
void initial(bool high){
 fill(block.begin(),block.end(),0);
 for(auto &q:pads)if(q.w>0){
  double r=q.circle?q.w*.5:0.;
  rect(q.n,q.z,q.u,q.v,q.w*.5-r,q.h*.5-r,r,max(q.c,high?.2:0.),true);
 }
 ifstream copper("copper.dat");int zl;double cx,cy,cw,ch;
 while(copper>>zl>>cx>>cy>>cw>>ch){
   if(cw>1)rect(-1,zl,cx,cy,cw,ch,0.,high?.2:.105);
   else rect(-1,-2,cx,cy,cw,ch,0.,.041);
 }
 for(double x:{166.5,210.52})for(double y:{130.5,174.48})rect(-1,-1,x,y,0,0,2.03,.02);
 for(auto [x,y]:vector<pair<double,double>>{{123.82,127.98},{123.83,102.64},{169.968,102.656},{123.83,120.654},{136.83,102.66}})
  rect(-1,1,x,y,1.03,.94,0,.015);
 rect(-1,-2,102.54,151.025,2.54,37.975,0,.02);
 for(int i=0;i<W;i++)for(int j=0;j<H;j++){
  double x=mm(i),y=mm(j);int p=i+W*j;
  if(x>235.5||y>175.75&&x>144)block[6*M+p]=-1;
  if(x>171.7&&x<235.3&&y>142.7&&y<181.3||x>109.7&&x<155.3&&y>134.7&&y<184.3)block[7*M+p]=-1;
  if(x<100.45||y<100.45||x>264.55||y>193.8||y>189.48&&(x<145.45||x>195.85)||y>188.74&&x<145.25)block[T+p]=-1;
  if(x<100.3||x>264.7||y<100.3||y>197.4||y>189.64&&(x<145.3||x>196.0)||y>188.9&&x<145.1||y>193.9&&x>155.9&&x<158.4)
   for(int k=0;k<Z;k++)block[k*M+p]=-1;
  // PCIe contacts must be entered from above
  if(y>196.9) for(int k=0;k<2;k++)if(!block[k*M+p])block[k*M+p]=-1;
 }
}
void load(){
 ifstream f("pads.dat");int i;
 while(f>>i){
  Pad &p=pads[i];p.id=i;
  f>>p.n>>p.ref>>p.z>>p.x>>p.y>>p.u>>p.v>>p.w>>p.h>>p.circle>>p.plane>>p.hv>>p.crit>>p.c;
  p.pos=xy(p.x,p.y); if(p.n)nets[p.n].push_back(i);
 }
 for(auto &[n,v]:nets){
  if(v.size()<2)continue;
  if(pads[v[0]].plane){
   for(auto i:v)if(pads[i].z>=0)jobs.push_back({i,-1,n,0,0});
   continue;
  }
  vector<array<int,3>> edges;
  for(int i:v)for(int j:v)if(j<i){
   Pad &a=pads[i],&b=pads[j];
   int d=dist(a.pos,b.pos);
   if(a.z>=0&&b.z>=0&&a.z!=b.z)d+=340;
   edges.push_back({d,i,j});
  }
  sort(edges.begin(),edges.end());
  map<int,int> group;for(int i:v)group[i]=i;
  for(auto [d,i,j]:edges)if(group[i]!=group[j]){
   int from=group[i];for(int k:v)if(group[k]==from)group[k]=group[j];
   jobs.push_back({i,j,n,d,pads[i].crit});
  }
 }
}
vector<int> trOff[2],tvOff[2],vvOff[2];
void setup(){
 block.resize(ALL);owner.resize(ALL);nearpad.resize(M);history.resize(ALL);score.resize(T);back.resize(T);
 for(int hv=0;hv<=1;hv++){
  for(int i=-15;i<=15;i++)for(int j=-15;j<=15;j++){
   int k=i+j*W;double d=hypot(i,j)/S;
   if(d<.2+.1*hv-1e-7)trOff[hv].push_back(k);
   if(d<.375+.1*hv-1e-7)tvOff[hv].push_back(k);
   if(d<.55+.1*hv-1e-7)vvOff[hv].push_back(k);
  }
 }
}
vector<short> viaNet;
vector<int> vias(const vector<int>&path){
 vector<int> result;
 for(int i=1;i<(int)path.size();i++)if(path[i]/M!=path[i-1]/M)result.push_back(path[i]%M);
 return result;
}
vector<int> viamult;
void stamp(int id){
 Job &r=jobs[id];int n=r.n,h=net12(n);auto &st=r.stamps;
 auto mark=[&](int p){
  short &a=owner[p];
  if(a==id)return;
  if(a==0)a=id;
  else{
   if(a>0){overlap[p].push_back(a);a=-1;}
   auto &o=overlap[p];if(o.back()==id)return;o.push_back(id);
  }
  st.push_back(p);
 };
 for(int p:r.path)if(p<T){
  for(int u:trOff[h])mark(p+u);
  for(int u:tvOff[h])mark(T+p%M+u);
 }
 for(int p:vias(r.path)){
  for(int u:vvOff[h])mark(T+p+u);
  for(int z=0;z<Z;z++)for(int u:tvOff[h])mark(z*M+p+u);
  if(viamult[p]++==0)viaNet[p]=n;
 }
}
void unstamp(int id){
 Job &r=jobs[id];
 for(int p:r.stamps){
  if(owner[p]==id)owner[p]=0;
  else{
   auto &v=overlap[p];v.erase(find(v.begin(),v.end(),id));
   if(v.size()==1){owner[p]=v[0];overlap.erase(p);}
  }
 }
 for(int p:vias(r.path))if(--viamult[p]==0)viaNet[p]=0;
 r.stamps.clear();
}
int hit(int p,int n){
 int i=owner[p];
 if(!i)return 0;
 bool via=p>=T;
 auto bad=[&](int id){
  if(jobs[id].n!=n)return jobs[id].fixed?1000000:1;
  if(!via)return 0;
  int v=p-T;
  if(viaNet[v]==n)return 0;
  auto &path=jobs[id].path;
  for(int j=1;j<path.size();j++)if(path[j]/M!=path[j-1]/M){
   int u=path[j]%M;
   if((X(u)-X(v))*(X(u)-X(v))+(Y(u)-Y(v))*(Y(u)-Y(v))<100)return 1000000;
  }
  return 0;
 };
 if(i>0)return bad(i);
 int a=0;for(int j:overlap[p])a=max(a,bad(j));
 return a;
}
struct Node{
 int f,p,g;
 bool operator<(const Node&n)const{return f>n.f||(f==n.f&&g<n.g);}
};
bool candidatePair=false;
int sharecost=100;
int maxsteps=80000,bias=125,penalty=0,viacost=650,corner=38,vipcost=680;
long long expanded=0;
int preferred=0;
const unsigned side=1u<<31;
int viaExtra(int p,Pad&a,Pad&b){
 if(!nearpad[p])return 0;
 if(nearpad[p]==1)return 85;
 if(p==a.pos||p==b.pos)return vipcost;
 return vipcost+530;
}
bool inzone(int n,int p){
 double x=mm(X(p)),y=mm(Y(p));
 if(n==553)return x>172.5&&x<234.5&&y>143.5&&y<180.5;
 if(n==6)return x>110.5&&x<154.5&&y>135.5&&y<183.5;
 if(n==797)return x>110.5&&x<259.5&&y>108.5&&y<187.5;
 if(n==35)return x>146.5&&y>114.5;
 return true;
}
vector<int> trace(int n){vector<int> path;while(n>=0){
 path.push_back(n);int k=back[n]; if(k<0)break;
 n=k<8?n-D[k]:n%M+(k-8)*M;
}return path;}
vector<int> solve(int id){
 Job &r=jobs[id];int n=r.n;
 bool plane=r.plane();
 Pad &a=pads[r.a],&b=pads[plane?r.a:r.b];
 int targets[2]={b.pos,a.pos};
 priority_queue<Node> que[2];
 int best=100000000,l=-1,h=-1,steps=0,limit=maxsteps;
 int pref=preferred?preferred:2+((abs(X(a.pos)-X(b.pos))>abs(Y(a.pos)-Y(b.pos)))?0:1)+2*(n%2);
 if(plane)limit=min(limit,30000);
 auto setnode=[&](int p,int s,int g,int k){
  if(!score[p])used.push_back(p);
  score[p]=g|(s?side:0);back[p]=k;
  int f=g;
  if(!plane){
   int d=dist(p,targets[s]);f+=d*bias/100;
   if(p/M>=2&&d>350&&r.len>1200)f-=100;
  }
  que[s].push({f,p,g});
 };
 auto meets=[&](int p,int q,int s,int g){
  int total=g+int(score[q]&~side);
  if(total<best){
   best=total;l=s?q:p;h=s?p:q;
   limit=min(limit,steps+100);
  }
 };
 auto put=[&](Pad &pad,int s){
  for(int z=0;z<Z;z++)if(pad.z==z||pad.z==-1){
   int p=pad.pos+z*M;
   if(block[p]&&block[p]!=n)continue;
   int t=hit(p,n);
   if(t&&(!penalty||t>10))continue;
   if(score[p]){meets(p,p,s,1);continue;}
   setnode(p,s,1,-1);
  }
 };
 put(a,0);if(!plane)put(b,1);
 int s=1;
 while(steps++<limit){
  s=plane?0:1-s;
  auto &q=que[s];
  while(!q.empty()&&((score[q.top().p]&~side)!=q.top().g))q.pop();
  if(q.empty())break;
  Node node=q.top();q.pop();
  int p=node.p,g=node.g,z=p/M,base=p%M,prev=back[p];
  if(g>=best)continue;
  bool inner=z>=2;
  for(int k=0;k<8;k++){
   int v=p+D[k],bl=block[v];
   if(bl&&bl!=n)continue;
   int cost=(k&1)?14:10;
   if(prev>=0&&prev<8&&prev!=k){
    int turn=abs(k-prev);turn=min(turn,8-turn);
    if(turn>=3)continue;
    cost+=turn==1?corner:corner*2+40;
   }
   if(!plane&&r.len>1800){
    if(!inner)cost+=r.crit?5:2;
    else if(z!=pref)cost+=(z%2!=pref%2?2:1);
   }
   if(candidatePair){
    cost=(k&1?21:15)+(cost-(k&1?14:10))-history[v]*(k&1?14:10)/10;
   }
   int ng=g+cost+(candidatePair?0:history[v]); unsigned old=score[v];
   bool same=(old>>31)==s;
   if(ng>=best||(old&&same&&ng>=int(old&~side)))continue;
   int t=hit(v,n);
   if(t){
    if(!penalty||t>10)continue;
    ng+=penalty;
    if(old&&same&&ng>=int(old&~side))continue;
   }
   if(old&&!same)meets(p,v,s,ng);else setnode(v,s,ng,k);
  }
  int v=base+T;
  if((block[v]&&block[v]!=n)||prev>=8)continue;
  int t=hit(v,n);
  if(t&&(!penalty||t>10))continue;
  bool shared=viaNet[base]==n;
  int extra=shared?0:viaExtra(base,a,b);
  int ng=g+(t?penalty*12:0)+history[v]*5+extra;
  if(plane){
   if(!inzone(n,base))continue;
   ng+=shared?0:sharecost;
   if(ng<best){best=ng;l=p;h=v;}
   if(ng==best&&extra==0&&!t)limit=min(limit,steps+120);
   continue;
  }
  ng+=shared?30:viacost;
  if(ng>best)continue;
  for(int j=0;j<Z;j++)if(j!=z){
   int u=base+j*M;
   if(block[u]&&block[u]!=n)continue;
   unsigned old=score[u];
   if(old&&(old>>31)!=s)meets(p,u,s,ng);
   else if(!old||ng<int(old&~side))setnode(u,s,ng,8+z);
  }
 }
 expanded+=steps;
 vector<int> path;
 if(l>=0){
  path=trace(l);reverse(path.begin(),path.end());
  if(plane)path.push_back(h);
  else if(l!=h){
   auto other=trace(h);
   path.insert(path.end(),other.begin(),other.end());
  }
  auto vs=vias(path);
  for(int i=0;i<vs.size();i++)for(int j=0;j<i;j++){
   int x=X(vs[i])-X(vs[j]),y=Y(vs[i])-Y(vs[j]);
   if(x*x+y*y<81)path.clear();
  }
 }
 for(int i:used)score[i]=0;
 used.clear();
 return path;
}
void save(string fn){
 ofstream o(fn);int missed=0;double len=0;set<int> allvias;
 for(int i=1;i<jobs.size();i++){
  auto &r=jobs[i];
  if(r.path.empty())missed++;
  o<<i<<" "<<r.n<<" "<<r.a<<" "<<r.b;
  auto &p=r.path;
  for(int j=0;j<p.size();j++){
   if(j>0&&p[j]/M==p[j-1]/M)len+=double(dist(p[j],p[j-1]))/10/S;
   if(j>0&&j+1<p.size()&&p[j]-p[j-1]==p[j+1]-p[j]&&p[j]/M==p[j-1]/M)continue;
   o<<" "<<X(p[j])<<" "<<Y(p[j])<<" "<<p[j]/M;
  }
  for(int v:vias(p))allvias.insert(v);
  o<<"\n";
 }
 printf("%.2fs: missed %d, vias %d, length %.1f, steps %lld\n",sec(),missed,(int)allvias.size(),len,expanded);fflush(stdout);
}
void greedy(){
 setup();viaNet.resize(M);viamult.resize(M);load();
 initial(true);
 vector<int> order;for(int i=1;i<jobs.size();i++)order.push_back(i);
 auto priority=[](int id){
  auto &r=jobs[id];
  if(net12(r.n))return -100;
  if(r.plane())return 200;
  if(r.len<2000)return 300+r.len;
  if(r.crit)return 3000+r.len/3;
  return 30000+r.len;
 };
 stable_sort(order.begin(),order.end(),[&](int a,int b){return priority(a)<priority(b);});
 bool hv=true;int cnt=0,miss=0;
 for(int id:order){
  auto &r=jobs[id];
  if(hv&&!net12(r.n)){initial(false);hv=false;}
  r.fixed=hv;
  auto path=solve(id);
  if(path.empty())miss++;
  else{r.path=move(path);stamp(id);}
  if(++cnt%200==0){printf("routed %d of %d, %d misses %.2fs, %lld\n",cnt,(int)order.size(),miss,sec(),expanded);fflush(stdout);}
 }
 save("first.txt");
}
void resume(string fn){
 setup();viaNet.resize(M);viamult.resize(M);load();initial(false);
 ifstream f(fn);string line;
 while(getline(f,line)){
  istringstream inp(line);int id,n,a,b;
  inp>>id>>n>>a>>b;
  Job &r=jobs[id];r.fixed=net12(n);
  if(r.a!=a||r.b!=b||r.n!=n)abort();
  int x,y,z;auto &p=r.path;
  while(inp>>x>>y>>z){
   if(b<0&&z>=6)z=Z;
   int u=x+y*W+z*M;
   if(!p.empty()&&z==p.back()/M){
    int dx=x-X(p.back()),dy=y-Y(p.back());
    int cnt=max(abs(dx),abs(dy));
    for(int k=1;k<cnt;k++)p.push_back(p.back()+(dx+W*dy)/cnt);
   }
   p.push_back(u);
  }
  bool ok=true;
  for(int v:p)if(block[v]&&block[v]!=r.n)ok=false;
  for(int v:vias(p))if(block[v+T]&&block[v+T]!=r.n)ok=false;
  if(!ok){printf("unstamp illegal %d %d\n",id,n);r.path.clear();}
  else stamp(id);
 }
}
void second(){
 resume("first.txt");
 maxsteps=220000;bias=162;corner=22;viacost=340;vipcost=310;
 int ct=0,miss=0;
 for(int i=1;i<jobs.size();i++){
  auto &r=jobs[i];if(!r.path.empty()||r.fixed)continue;
  r.path=solve(i);
  if(r.path.empty()){miss++;printf("fail %d net %d %s %s steps %lld\n",i,r.n,pads[r.a].ref.c_str(),r.b>=0?pads[r.b].ref.c_str():"",expanded);}
  else stamp(i);
  if(++ct%30==0){printf("retry %d miss %d time %.2f\n",ct,miss,sec());fflush(stdout);}
 }
 save("second.txt");
}
mt19937 rng(32154);
set<int> conflicts(const vector<int>&path,int net,bool learn=false){
 set<int> blame;
 auto check=[&](int p){
  if(!owner[p])return;
  bool bad=false;
  auto observe=[&](int i){
   if(jobs[i].n!=net){blame.insert(i);bad=true;}
  };
  if(owner[p]>0)observe(owner[p]);else for(int i:overlap[p])observe(i);
  if(bad&&learn){
   int radius=p>=T?6:3;
   for(int u=-radius;u<=radius;u++)for(int v=-radius;v<=radius;v++)if(u*u+v*v<=radius*radius){
    int b=p+u+W*v;
    history[b]=min(140,history[b]+(p>=T?16:3));
   }
  }
 };
 for(int p:path)if(p<T)check(p);
 for(int v:vias(path))check(T+v);
 return blame;
}
int missing(){
 int m=0;for(int i=1;i<jobs.size();i++)m+=jobs[i].path.empty();return m;
}
void rip(string fn,string dest,int rounds){
 resume(fn);
 int record=missing();
 printf("start rip %.2fs %d missing\n",sec(),record);
 for(int iter=1;iter<=rounds;iter++){
  vector<int> todo;
  for(int i=1;i<jobs.size();i++)if(jobs[i].path.empty()&&!jobs[i].fixed)todo.push_back(i);
  shuffle(todo.begin(),todo.end(),rng);
  int fail=0,off=0,hard=0;
  for(int i:todo){
   auto &r=jobs[i];
   bias=150+rng()%38;corner=16+rng()%20;viacost=300+rng()%141;vipcost=190+rng()%141;
   maxsteps=100000;
   penalty=0;
   auto path=solve(i);
   if(path.empty()){
    penalty=55+rng()%65;maxsteps=180000;
    path=solve(i);
   }else hard++;
   if(path.empty()){fail++;continue;}
   auto blame=conflicts(path,r.n,true);
   bool skip=false;for(int j:blame)if(jobs[j].fixed)skip=true;
   if(skip||blame.size()>10){fail++;continue;}
   map<int,vector<int>> old;
   for(int j:blame){unstamp(j);old[j]=move(jobs[j].path);off++;}
   r.path=move(path);stamp(i);
   penalty=0;maxsteps=70000;
   vector<int> ev(blame.begin(),blame.end());shuffle(ev.begin(),ev.end(),rng);
   for(int j:ev){
    auto &q=jobs[j];
    q.path=solve(j);
    if(!q.path.empty())stamp(j);
   }
   int count=0;for(int j:ev)count+=jobs[j].path.empty();
   if(count>1||(count==1&&iter>10&&rng()%3==0)){
    unstamp(i);r.path.clear();
    for(int j:ev){unstamp(j);jobs[j].path=move(old[j]);stamp(j);}
   }
  }
  int cur=missing();
  printf("round %d missing %d hard %d fail %d displaced %d time %.2fs steps %lld\n",iter,cur,hard,fail,off,sec(),expanded);fflush(stdout);
  if(cur<record||iter==1){
   save(dest+".txt");record=cur;
  }
  if(!cur)break;
 }
}
bool clearpt(int p,int n){
 return (!block[p]||block[p]==n)&&!hit(p,n);
}
int dir(int d){for(int k=0;k<8;k++)if(d==D[k])return k;return -1;}
double merit(const vector<int>&p,int from=0,int end=-1){
 if(end<0)end=p.size()-1;
 double cost=0;
 int last=from?dir(p[from]-p[from-1]):-1;
 for(int j=from+1;j<=end+(end+1<p.size());j++){
  int d=p[j]-p[j-1];int k=dir(d);
  if(k>=0){
   if(j<=end)cost+=(k&1)?14.142:10.;
   if(last>=0&&k!=last){
    int turn=min(abs(k-last),8-abs(k-last));cost+=turn==1?62:turn==2?176:500;
   }
  }else if(j<=end){
   int v=p[j]%M;
   cost+=viamult[v]?85:1180;
   if(nearpad[v]==2)cost+=600;
  }
  last=k;
 }
 return cost;
}
bool shortcut(int id,vector<int>&p,bool rev){
 if(rev)reverse(p.begin(),p.end());
 int n=jobs[id].n;bool changed=false;
 vector<int> a,sub;
 for(int i=0;i<p.size();i++)if(!i||i+1==p.size()||p[i]-p[i-1]!=p[i+1]-p[i])a.push_back(i);
 for(int ix=int(a.size())-3;ix>=0;ix--){
  for(int jx=int(a.size())-1;jx>ix+1;jx--){
   int i=a[ix],j=a[jx],u=p[i],v=p[j];
   if(u>=T||u/M!=v/M)continue;
   int x=X(v)-X(u),y=Y(v)-Y(u),dx=(x>0)-(x<0),dy=(y>0)-(y<0);
   int straight=abs(abs(x)-abs(y)),diag=min(abs(x),abs(y));
   if(jx==ix+2&&straight&&diag)continue;
   bool take=false;
   double before=merit(p,i,j);
   for(int ord=0;ord<2&&!take;ord++){
    if(ord&&(!straight||!diag))break;
    sub.clear();if(i)sub.push_back(p[i-1]);sub.push_back(u);bool ok=true;
    for(int t=0;t<2&&ok;t++){
     bool ar=(ord+t)%2;
     int d=ar?dx+dy*W:(abs(x)>abs(y)?dx:dy*W);
     for(int k=0;k<(ar?diag:straight);k++){
      int q=sub.back()+d;
      if(!clearpt(q,n)){ok=false;break;}
      sub.push_back(q);
     }
    }
    if(!ok)continue;
    if(j+1<p.size())sub.push_back(p[j+1]);
    if(merit(sub,i?1:0,(int)sub.size()-1-(j+1<p.size()))+.01>=before)continue;
    vector<int> np(p.begin(),p.begin()+i);
    np.insert(np.end(),sub.begin()+(i>0),sub.end()-(j+1<p.size()));
    np.insert(np.end(),p.begin()+j+1,p.end());
    p.swap(np);changed=take=true;
   }
   if(take){
    a.resize(ix+1);for(int k=i+1;k<p.size();k++)if(k+1==p.size()||p[k]-p[k-1]!=p[k+1]-p[k])a.push_back(k);break;
   }
  }
 }
 if(rev)reverse(p.begin(),p.end());return changed;
}
void optimise(string fn,string dest,int runs){
 resume(fn);vector<int> work;
 for(int i=1;i<jobs.size();i++)if(!jobs[i].fixed&&!jobs[i].path.empty())work.push_back(i);
 for(int pass=0;pass<runs;pass++){
  shuffle(work.begin(),work.end(),rng);int cnt=0,nc=0;
  for(int i:work){
   Job &r=jobs[i];int n=r.n;
   unstamp(i);auto &p=r.path;
   if(r.plane()&&n!=553&&n!=35){
    int via=p.back()%M;
    bool vip=nearpad[via]==2;
    if(!viamult[via]||vip){
     int share=240;
     if(pads[r.a].ref[0]=='C'||pads[r.a].ref=="U34")share=145;
     if(pads[r.a].ref=="J10")share=140;
     if(pads[r.a].ref=="J2")share=132;
     if(pads[r.a].ref[0]=='R')share=305;
     if(viamult[via])share=0;
     sharecost=share;vipcost=510;corner=51;maxsteps=4000;
     auto alt=solve(i);sharecost=100;
     if(!alt.empty()){
      int nv=alt.back()%M;
      auto cost=[&](vector<int>&q){
       int v=q.back()%M;
       return merit(q,0,(int)q.size()-2)+(viamult[v]?0:share)+(nearpad[v]==2?510:nearpad[v]?65:0)+90*max(0,viamult[v]-2);
      };
      if((viamult[nv]||!viamult[via])&&cost(alt)<cost(p)-.1){p.swap(alt);cnt++;}
     }
    }
   }else if(!r.plane()){
    bool big=pass%2==1;
    bool redo=(p.size()<220&&(vias(p).size()||p.size()>30))||(big&&(vias(p).size()>2||p.size()>400));
    if(redo){
     penalty=0;bias=big?144:118;maxsteps=p.size()>220?36000:6800;
     corner=56;viacost=big?765:900;vipcost=770;
     auto alt=solve(i);
     if(!alt.empty()&&merit(alt)+.1<merit(p)){
      auto newvias=[&](vector<int>&q){int total=0;for(int v:vias(q))if(!viamult[v])total++;return total;};
      if(newvias(alt)<=newvias(p)){p.swap(alt);cnt++;}
     }
    }
   }
   if(shortcut(i,p,pass%2))nc++;
   stamp(i);
  }
  printf("pass %d changes %d shortcuts %d\n",pass,cnt,nc);
  save(dest+to_string(pass)+".txt");
 }
}
vector<int> touched;
void band(int id,int other){
 for(int i:touched)history[i]=0;
 touched.clear();
 int n=jobs[id].n;
 for(int u:jobs[other].path){
  if(u>=T)continue;
  int ideal=u/M>=2?5:7;
  for(int a=-13;a<=13;a++)for(int b=-13;b<=13;b++){
   int d=a*a+b*b,v=u+a+b*W;
   if(d<15||d>169)continue;
   int h=d>100?4:d>64?6:abs(d-ideal*ideal)<10?10:8;
   if(!history[v])touched.push_back(v);
   history[v]=max<int>(h,history[v]);
  }
 }
}
double plen(const vector<int>&p){
 double d=0;
 for(int i=1;i<p.size();i++){
  int k=dir(p[i]-p[i-1]);
  d+=k<0?0:k%2?1.41421356:1;
 }
 return d;
}
double pairscore(const vector<int>&p,int ref){
 auto &q=jobs[ref].path;
 double len=plen(p),refLen=plen(q),skew=abs(len-refLen);
 int paired=0;int v=0;int count=0;
 for(int i=0;i<p.size();i++){
  paired+=history[p[i]];
  if(i&&p[i]/M!=p[i-1]/M){if(!viamult[p[i]%M])v++;count++;}
 }
 return merit(p)*.28+skew*14-paired*.82+v*510+abs(count-int(vias(q).size()))*760;
}
void pairup(string fn,string dest,int rounds){
 resume(fn);ifstream f("pairs.dat");
 int i,j;
 vector<pair<int,int>> pairs;
 while(f>>i>>j){if(max(jobs[i].len,jobs[j].len)>680){pairs.emplace_back(i,j);pairs.emplace_back(j,i);}}
 for(int pass=0;pass<rounds;pass++){
  int nchange=0;shuffle(pairs.begin(),pairs.end(),rng);
  for(auto [id,ref]:pairs){
   auto &r=jobs[id];
   unstamp(id);
   band(id,ref);
   auto &p=r.path;
   double initial=pairscore(p,ref);
   double top=initial;
   bias=pass%2==0?143:119;
   corner=pass%2==0?41:28;viacost=pass%2==0?595:465;vipcost=490;
   maxsteps=pass%2==0?76000:131000;
   candidatePair=true;
   auto alt=solve(id);
   candidatePair=false;
   auto countnew=[&](vector<int>&path){int k=0;for(int v:vias(path))if(!viamult[v])k++;return k;};
   int lim=countnew(p);
   if(!alt.empty()&&countnew(alt)<=lim&&plen(alt)<plen(p)*1.16+35){
    for(int step=0;step<3;step++){
     if(step>0&&!shortcut(id,alt,step==2))continue;
     double val=pairscore(alt,ref);
     if(val<top-10){p=alt;top=val;}
    }
   }
   if(initial>top)nchange++;
   stamp(id);
  }
  printf("diff pass %d accepted %d\n",pass,nchange);
  save(dest+to_string(pass)+".txt");
 }
}
double viaheight(const vector<int>&p){
 double h[]={0,1.555,.2845,.5605,.8365,1.2705,1.1125,.7185}; double total=0;
 for(int i=1;i<p.size();i++)if(p[i]/M!=p[i-1]/M)total+=abs(h[p[i]/M]-h[p[i-1]/M]);
 return total*S;
}
double length(const vector<int>&p){return plen(p)+viaheight(p);}
struct Shape{int axis,a,b,flat,span;double inc;};
vector<Shape> tuning[2];
void makeTuning(){
 for(int axis=0;axis<2;axis++)
 for(int a=3;a<=29;a++)
 for(int b=0;b<24;b++){
  if(b>0&&(b<3||a<7||a>13))continue;
  if((a*.7071+b)*(axis?1.41421:1)>33)continue;
  int flat=axis?7:10;
  double inc=axis?(2-sqrt(2.))*a+2*sqrt(2.)*b:2*(sqrt(2.)-1)*a+2*b;
  tuning[axis].push_back({axis,a,b,flat,flat+(axis?1:2)*a,inc});
 }
}
bool jog(int id,int ref,double target){
 auto &r=jobs[id];auto &p=r.path;
 int n=r.n,at=-1,finish=-1;
 vector<int> ins,bestj;
 double best=0;
 vector<int> az;
 for(int i=0;i<p.size();i++)if(i==0||i+1==p.size()||p[i]-p[i-1]!=p[i+1]-p[i])az.push_back(i);
 for(int l=1;l<az.size();l++){
  int lo=az[l-1],hi=az[l];
  if(hi-lo<20)continue;
  int k=dir(p[hi]-p[hi-1]);if(k<0)continue;
  bool diag=k&1;
  vector<Shape> list;
  for(auto sh:tuning[diag])if(sh.inc<target+1.2&&sh.span+8<=hi-lo)list.push_back(sh);
  sort(list.begin(),list.end(),[&](auto a,auto b){
   return abs(a.inc-target)+.07*a.b<abs(b.inc-target)+.07*b.b;
  });
  int lim=0;
  for(auto sh:list){
   int a=sh.a,b=sh.b,h=a/2;
   double gain=target-abs(sh.inc-target)-(b?1.2:0);
   if(gain<=best)continue; if(lim++>10 && b>0 && b%3)continue;
   for(int start=lo+5;start+sh.span+5<=hi;start+=3){
    int stop=start+sh.span;
    double loss=0;for(int j=start;j<=stop;j++)loss+=history[p[j]]*.0035;
    if(gain-loss<=best)continue;
    for(int sign:{-1,1}){
     ins.clear();ins.push_back(p[start]);bool ok=true;
     auto walk=[&](int delta,int count){
      int step=D[(k+delta*sign+8)%8];
      for(int j=0;j<count&&ok;j++){
       int u=ins.back()+step;
       if(!clearpt(u,n)){ok=false;break;}
       if(step==0){ok=false;break;}
       ins.push_back(u);
      }
     };
     walk(1,h);walk(2,b);walk(1,a-h);walk(0,sh.flat);walk(-1,a-h);walk(-2,b);walk(-1,h);
     if(!ok||ins.back()!=p[stop])continue;
     int mini=10000;
     for(int j=0;j<p.size();j++)if(j<lo||j>hi){
      if(abs(X(p[j])-X(p[start]))>135||abs(Y(p[j])-Y(p[start]))>135)continue;
      if(p[j]/M!=p[start]/M&&!(j>0&&p[j]/M!=p[j-1]/M)&&!(j+1<p.size()&&p[j]/M!=p[j+1]/M))continue;
      for(int v:ins){int x=X(v)-X(p[j]),y=Y(v)-Y(p[j]);mini=min(mini,x*x+y*y);}
      if(mini<100)break;
     }
     if(mini<81)continue;
     double val=gain-loss-min(start,int(p.size()-stop))*.0003;
     if(val>best){at=start;finish=stop;bestj=ins;best=val;}
    }
   }
  }
 }
 if(at<0)return false;
 vector<int> q(p.begin(),p.begin()+at);
 q.insert(q.end(),bestj.begin(),bestj.end());q.insert(q.end(),p.begin()+finish+1,p.end());
 p.swap(q);
 return true;
}
void tune(string fn,string dest){
 resume(fn);makeTuning();ifstream f("pairs.dat");
 int i,j;double orig=0,after=0;int count=0,ct=0;
 while(f>>i>>j){
  if(max(jobs[i].len,jobs[j].len)<900)continue;
  if(length(jobs[i].path)>length(jobs[j].path))swap(i,j);
  auto &p=jobs[i].path;auto &ref=jobs[j].path;
  double target=length(ref)-length(p);
  orig+=target;count++;
  if(target>3.8){
   unstamp(i);band(i,j);
   for(int x=0;x<4;x++){
    double diff=length(ref)-length(p);if(diff<=2.5||!jog(i,j,diff))break;ct++;
   }
   stamp(i);
  }
  double delta=abs(length(ref)-length(p));after+=delta;
  if(delta>4)printf("remaining %d %d length mm %.3f -> %.3f\n",i,j,target/S,delta/S);
 }
 printf("Tuned %d groups with %d detours, mean abs delta %.4f to %.4f\n",count,ct,orig/S/count,after/S/count);
 save(dest+".txt");
}
void finish(string fn,string dest){
 resume(fn);
 set<int> protectedId;
 ifstream f("pairs.dat");
 int a,b;while(f>>a>>b)protectedId.insert(a),protectedId.insert(b);
 // HDMI recovered clock. Look for a one-layer route between both escape holes.
 for(int id:{1887}){
  auto &r=jobs[id];auto &p=r.path;
  unstamp(id);
  auto v=vias(p);
  int l=0,h=int(p.size())-1;
  while(p[l]/M==p[l+1]/M)l++;
  while(p[h]/M==p[h-1]/M)h--;
  int aid=r.a,bid=r.b;r.a=3800;r.b=3801;
  pads[r.a].pos=v.front();pads[r.b].pos=v.back();
  int best=100000;
  auto chosen=p;
  for(int k:{2,5,3,4,6,7}){
   pads[r.a].z=pads[r.b].z=k;
   maxsteps=45000;bias=112;viacost=6000;vipcost=3000;corner=32;
   auto q=solve(id);
   if(q.empty()||!vias(q).empty())continue;
   vector<int> alt(p.begin(),p.begin()+l+1);
   alt.insert(alt.end(),q.begin(),q.end());
   alt.insert(alt.end(),p.begin()+h,p.end());
   double gap=length(alt)-length(jobs[1849].path);
   printf("clock layer %d skew %.4f\n",k,gap/20);
   int val=round(abs(gap+3)*50)+(k!=2?100:0);
   if(val<best&&abs(gap)<19){best=val;chosen=alt;}
  }
  p.swap(chosen);r.a=aid;r.b=bid;stamp(id);
 }
 makeTuning();
 int i=1849,j=1887;
 if(length(jobs[i].path)>length(jobs[j].path))swap(i,j);
 auto &p=jobs[i].path;auto &q=jobs[j].path;
 unstamp(i);band(i,j);
 if(length(q)-length(p)>3)jog(i,j,length(q)-length(p));
 stamp(i);for(int t:touched)history[t]=0;
 // Eliminate exposed via holes on SMD lands where possible, without adding layer transitions.
 for(int phase=0;phase<2;phase++){
  int fixed=0;
  for(int id=1;id<jobs.size();id++){
   auto &r=jobs[id];if(r.fixed||protectedId.count(id))continue;
   auto &p=r.path;auto v=vias(p);
   auto cost=[](vector<int>&q){
    int bad=0,fresh=0;
    for(int u:vias(q))if(!viamult[u]){fresh++;if(nearpad[u]==2)bad++;}
    return make_pair(fresh,bad);
   };
   bool problem=false;for(int u:v)if(nearpad[u]==2&&viamult[u]==1)problem=true;
   if(!problem)continue;
   unstamp(id);
   bias=phase?151:125;maxsteps=r.plane()?15000:84000;
   vipcost=6500;viacost=980;corner=35;sharecost=180;
   auto alt=solve(id);
   if(!alt.empty()){
    shortcut(id,alt,false);shortcut(id,alt,true);
    auto c=cost(p),d=cost(alt);
    if(d.first<=c.first&&d.second<c.second&&plen(alt)<=plen(p)+(r.plane()?24:50)&&(!r.plane()||plen(alt)<48)){
     p.swap(alt);fixed++;
    }
   }
   stamp(id);
  }
  printf("moved %d\n",fixed);
 }
 save(dest+".txt");
}
int main(int argc,char**argv){finish(argv[1],argv[2]);}

