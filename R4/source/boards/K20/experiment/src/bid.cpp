#include "geo.h"
#include <random>
#include <ctime>
#include <set>
#include <map>
#include <numeric>
#include <sstream>
using Path=vector<int>;
struct Job{int n,i,j;Path p;int bad=0;bool drop=false;};
vector<Job>T;
vector<int>jobs[600],order;
mt19937 rng(21);
bool valid(int u,int n){return !block[u]||block[u]==n;}
void setup(){
#include "pads.h"
 for(Pad &a:A)if(a.m!=3&&!valid(a.p+(a.m==1?0:5*S),a.n)){
   int best=9999,pos=a.p;
   for(int y=-15;y<=15;y++)for(int x=-15;x<=15;x++){
    int b=a.p+y*W+x;
    if(x*x+y*y<best&&valid(b+(a.m==1?0:5*S),a.n))pos=b,best=x*x+y*y;}
   a.p=pos;cerr<<"adjust "<<a.n<<" "<<best<<endl;
 }
 vector<tuple<double,int,int>>tasks;
 for(auto v:nets)if(v.size()>1){
 if(A[v[0]].n==2){
   vector<int>gr;
   for(int i:v){
    auto a=A[i];
    if(a.m==3&&a.x!=194.21)continue;
    if(a.x==187.071&&a.y==81.661)continue;
    gr.push_back(i);}
   for(int i:gr){
    double best=.87;int near=-1;
    for(int j:gr)if(j<i&&(A[i].m&A[j].m)){
      double d=hypot(A[i].x-A[j].x,A[i].y-A[j].y);
      if(d<best&&int(A[i].x/1.95)==int(A[j].x/1.95)&&int(A[i].y/1.95)==int(A[j].y/1.95))best=d,near=j;
    }
    tasks.emplace_back(near<0?2:best,i,near);
   }
   continue;}
 vector<int>tree{v.back()};v.pop_back();
 while(v.size()){
 double best=1e5;int a,b;
 for(int i:tree)for(int j:v){
 double dist=hypot(A[i].x-A[j].x,A[i].y-A[j].y)+((A[i].m&A[j].m)?0:1.3);
 if(dist<best)best=dist,a=i,b=j;}
 tree.push_back(b);v.erase(find(v.begin(),v.end(),b));
 if(best>.08)tasks.emplace_back(best,a,b);
 }}
 sort(tasks.begin(),tasks.end());
 for(auto [len,i,j]:tasks){
 int n=A[i].n;if(jobs[n].empty())order.push_back(n);
 jobs[n].push_back(T.size());T.push_back({n,i,j});}
 cerr<<A.size()<<" pads "<<T.size()<<" jobs"<<endl;
}
struct Cell{short cnt,hist;};
Cell occ[N+S];
short ownVia[S],nearVia[S],own[N];
vector<int>oT,oV,oH,oOwn;
void masks(){
 for(int y=-8;y<=8;y++)for(int x=-8;x<=8;x++){
 int r=x*x+y*y,t=x+W*y;
 if(r<8)oT.push_back(t);
 if(r<25)oV.push_back(t);
 if(r<47)oH.push_back(t);
 if(r<31)oOwn.push_back(t);
 }}
template<class F>void each(const Path&p,F f){
 int prev=-1;
 for(int u:p){if(prev>=0&&abs(u-prev)>=S)f(N+u%S);f(u);prev=u;}
}
void stamp(Job &t,int inc){
 each(t.p,[inc](int u){
 if(u<N){
 for(int a:oT)occ[u+a].cnt+=inc;
 int v=N+u%S;
 for(int a:oV)occ[v+a].cnt+=inc;
 }else{
 for(int a:oH)occ[u+a].cnt+=inc;
 for(int v=u-N;v<N;v+=S)for(int a:oV)occ[v+a].cnt+=inc;
 }});
}
void mine(Job &t,int inc){
 each(t.p,[inc](int u){
 if(u<N)own[u]+=inc;
 else{int v=u-N;ownVia[v]+=inc;
 for(int a:oOwn)nearVia[v+a]+=inc;}
 });
}
void unnet(int n){for(int i:jobs[n]){stamp(T[i],-1);mine(T[i],1);}}
void renet(int n){for(int i:jobs[n]){stamp(T[i],1);mine(T[i],-1);}}
int conflicts(Job &t){
 int r=0;each(t.p,[&](int u){if(occ[u].cnt)r+=u<N?1:7;});
 return r;
}
struct Node{int f,u,c;bool operator<(Node a)const{return f>a.f;}};
struct State{int c,prev;};
State dista[N];
int penalty=14,hfactor=14,viaCost=350,turnCost=19,iter,cap=110000,histfactor=10;
long long expd;
int layerfee[6]={0,999,0,0,0,0};
bool hard=false;
inline int charge(int u){return (occ[u].cnt?penalty:0)+occ[u].hist*histfactor/10;}
bool gvia(int p){return !(X(p)>192.28&&X(p)<197.12&&Y(p)>37.5&&Y(p)<57.2);}
Path search(Job &t){
 int n=t.n;
 bool ground=t.j<0;
 Pad a=A[t.i],b=ground?Pad{}:A[t.j];
 priority_queue<Node>q[2];vector<int>seen;
 Path path;
 int farX[2]={b.p%W,a.p%W},farY[2]={b.p/W,a.p/W},fm[2]={b.m,a.m};
 int nearX[2]={farX[0],farX[1]},nearY[2]={farY[0],farY[1]},nearL[2]={-1,-1};
 int prog[2]={},mdist[2]={999999,999999};
 auto approx=[](int x,int y){return 10*max(x,y)+4*min(x,y);};
 int orig=approx(abs(farX[0]-farX[1]),abs(farY[0]-farY[1]));
 auto add=[&](int k,int u,int c,int v){
  auto &d=dista[u];
  if(d.c){
   if((d.c<0)!=bool(k)){
    for(int z=v;z>=0;z=dista[z].prev)path.push_back(z);
    reverse(path.begin(),path.end());
    for(int z=u;z>=0;z=dista[z].prev)path.push_back(z);
    if(k)reverse(path.begin(),path.end());
    return true;
   }
   if(abs(d.c)<=c)return false;
  }else seen.push_back(u);
  d={k?-c:c,v};
  int dx=abs(nearX[k]-u%W),dy=abs(nearY[k]-u%S/W);
  int h=ground?0:((approx(dx,dy)+prog[k]*7/10)*hfactor/10+(nearL[k]<0?((fm[k]&(u/S==0?1:u/S==5?2:0))||fm[k]==3?0:viaCost/2):(nearL[k]==u/S?0:viaCost*3/4)));
  q[k].push({h+c,u,c});return false;
 };
 int limit=ground?30000:cap;
 for(int k=0;k<=(ground?0:1);k++){
 Pad p=k?b:a;
 for(int l=0;l<L;l++)if(l!=1&&(p.m==3||(!l&&p.m==1)||(l==5&&p.m==2))){
 int u=p.p+l*S;
 if(valid(u,n)&&add(k,u,1,-1))goto end;
 }}
 {
 int best=1000000000,finish=-1;
 int turn=0;
 while(limit-->0){
 int k=ground?0:turn++%2;
 if(q[k].empty())break;
 auto [f,u,c]=q[k].top();q[k].pop();
 if(abs(dista[u].c)!=c){--turn;continue;}
 int p=u%S,l=u/S,pr=dista[u].prev;
 if(ground&&c>=best)break;
 if(!ground){
 int dd=approx(abs(farX[k]-u%W),abs(farY[k]-p/W));
 if(dd<mdist[k]){
 mdist[k]=dd;int z=k^1;
 nearX[z]=u%W;nearY[z]=p/W;nearL[z]=l;prog[z]=orig-dd;}}
 int dir=pr>=0&&abs(pr-u)<S?u-pr:0;
 for(int i=0;i<8;i++){
  int v=u+mv[i];
  if(!valid(v,n)||(hard&&occ[v].cnt))continue;
  int cost=(own[v]?4:10)+4*(i%2)+(dir&&dir!=mv[i]?turnCost:0)+layerfee[l]+charge(v);
  if(add(k,v,c+cost,u))goto end;
 }
 if((!via[p]||via[p]==n)&&(!nearVia[p]||ownVia[p])&&(!hard||!occ[N+p].cnt)){
 int vc=ownVia[p]?8:(ground?110:viaCost)+vip[p]*55;
 int cost=c+vc+charge(N+p)*6;
 if(ground){
 if(cost<best&&gvia(p))best=cost,finish=u;
 }else if(pr<0||abs(pr-u)<S)for(int z=0;z<L;z++)if(z!=l&&z!=1){
 int v=p+z*S;
 if(valid(v,n)&&(!hard||!occ[v].cnt)&&add(k,v,cost+charge(v),u))goto end;
 }
 }
 }
 if(finish>=0){
 for(int u=finish;u>=0;u=dista[u].prev)path.push_back(u);
 reverse(path.begin(),path.end());path.push_back(finish%S+S);
 }
 }
 end:
 expd+=seen.size();for(int u:seen)dista[u].c=0;
 return path;
}
void dump(string base){
 ofstream p(base+".paths"),out(base+".txt");out.precision(10);
 set<int>vs;
 set<tuple<int,int,int>>segs;
 for(auto&t:T){
 p<<t.i<<" "<<t.j<<" "<<t.drop;
 for(int u:t.p)p<<" "<<u;p<<"\n";
 if(t.drop)continue;
 const Path &v=t.p;int n=t.n;
 for(int i=0;i+1<v.size();){
 int u=v[i],j=i+1;while(j+1<v.size()&&v[j+1]-v[j]==v[i+1]-u)j++;
 int w=v[j];
 if((abs(u-w)<S||vs.insert(u%S).second)&&segs.emplace(n,min(u,w),max(u,w)).second)
 out<<n<<" "<<X(u)<<" "<<Y(u)<<" "<<u/S<<" "<<X(w)<<" "<<Y(w)<<" "<<w/S<<"\n";i=j;}
 }
}
void load(string base){
 ifstream p(base+".paths");string s;
 for(auto&t:T){
 getline(p,s);istringstream a(s);int i,j,u;a>>i>>j>>t.drop;
 if(!a||t.i!=i||t.j!=j)abort();
 while(a>>u)t.p.push_back(u);
 stamp(t,1);}
}
void incr(int i,int v){
 occ[i].hist=min<int>(5000,occ[i].hist+v);
}
int score(string tag,bool update){
 int conflictsum=0,ct=0,m=0;
 vector<int>bad;
 for(int n:order){
 unnet(n);
 for(int i:jobs[n]){
 auto&t=T[i];t.drop=false;
 t.bad=conflicts(t);
 if(t.bad>0||t.p.empty()){
 bad.push_back(i);conflictsum+=t.bad;
 if(update)each(t.p,[&](int u){
 if(occ[u].cnt){
 int am=iter<10?11:21;
 incr(u,am);
 for(int z:mv)incr(u+z,am/3);}
 });
 }}
 renet(n);
 }
 for(int i:bad)stamp(T[i],-1);
 sort(bad.begin(),bad.end(),[](int i,int j){return T[i].bad<T[j].bad;});
 ofstream f(tag+".bad");
 for(int i:bad){
 auto&t=T[i]; int n=t.n;
 for(int j:jobs[n])if(!T[j].bad)stamp(T[j],-1);
 if(t.p.empty()||conflicts(t)){
 t.drop=true;ct++;
 const auto &a=A[t.i],&b=t.j<0?Pad{}:A[t.j];
 f<<i<<" "<<n<<" "<<a.x<<" "<<a.y<<" "<<b.x<<" "<<b.y<<" "<<t.bad<<" "<<t.p.size()<<"\n";
 }else{stamp(t,1);t.bad=0;}
 for(int j:jobs[n])if(j!=i&&!T[j].bad)stamp(T[j],1);
 }
 for(int i:bad)if(T[i].drop)stamp(T[i],1);
 cerr<<" conflicts "<<conflictsum<<" /"<<bad.size()<<" drop "<<ct;
 return ct;
}
int main(int argc,char**argv){
 setup();masks();string tag=argv[1];int iters=atoi(argv[2]);if(argc>=4)load(argv[3]);
 int minbad=9999;
 for(iter=0;iter<iters;iter++){
 expd=0;int r=0,fail=0;
 penalty=min(900,55+iter*12);
 hard=iter==0;cap=iter==0?30000:45000;
 if(iter==0)stable_sort(order.begin(),order.end(),[](int i,int j){return jobs[i].front()<jobs[j].front();});
 if(iter)shuffle(order.begin(),order.end(),rng);
 hfactor=iter==0?16:13+rng()%4;
 for(int n:order){
 unnet(n);
 for(int i:jobs[n]){
 Job&t=T[i];
 if(!t.p.empty()&&!conflicts(t))continue;
 mine(t,-1);
 auto p=search(t);
 if(!p.empty())t.p=move(p);else fail++;
 mine(t,1);
 r++;
 }
 renet(n);
 }
 cerr<<iter<<" r "<<r<<" fail "<<fail<<" exp "<<expd;
 int cur=score(tag,true);
 if(cur<minbad){minbad=cur;dump(tag);}
 if(iter%5==0)dump(tag+to_string(iter));
 cerr<<" time "<<clock()/1000.<<endl;
 if(!cur)break;
 }
}
