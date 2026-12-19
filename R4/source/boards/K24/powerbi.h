#include "geom.h"
#include <random>
#include <unordered_map>
#include <cstdio>
#include <ctime>
using Clock=chrono::steady_clock;
auto start=Clock::now();
double sec(){return chrono::duration<double>(Clock::now()-start).count();}
constexpr int W=1024,S=1<<20,L=6,VL=L*S,N=VL+S;
constexpr int dx[8]={1,W+1,W,W-1,-1,-W-1,-W,1-W};
inline int X(int k){return k&(W-1);}
inline int Y(int k){return (k&(S-1))>>10;}
inline int Z(int k){return k>>20;}
inline int xy(int k){return k&(S-1);}
int ix(P a){return int(round((a.x-29)*10))+W*int(round((a.y-29)*10));}
P pos(int k){return {29+X(k)*.1,29+Y(k)*.1};}
inline int oct(int a,int b){int x=abs(X(a)-X(b)),y=abs(Y(a)-Y(b));return 10*max(x,y)+4*min(x,y);}
struct Cell{short pad,occ;unsigned short hist;unsigned char target,pairpref;};
Cell grid[N];int vv[S];
int visited[VL],distg[VL],pred[VL],viavis[S],gen;
int mate[1000];string names[1000];
struct Pad{int p,m;};
Pad pad[4000];
struct Net{
 int n=0,bad=0,miss=0,numvia=0,tlen=0,bends=0;
 bool plane=false;vector<int> order,anchor;
 vector<vector<int>> paths;
};
Net routes[1000];vector<int> ids;
vector<int> tt,tv,vvlist;
void restrictpad(int k,int n){short &v=grid[k].pad;if(!n||(v&&v!=n))v=-1;else v=n;}
void init(){
 readpads();ifstream f("nets");string line;map<string,int> byname;
 while(getline(f,line)){istringstream s(line);int n;s>>n>>names[n];byname[names[n]]=n;}
 for(auto [name,n]:byname)if(name.size()>2&&name.substr(name.size()-2)=="_P"){
 string q=name;q.back()='N';if(byname.count(q))mate[n]=byname[q],mate[mate[n]]=n;
 }
 for(int k=0;k<S;k++){
 P p=pos(k);
 if(!inside(p,R))for(int z=0;z<L;z++)grid[k+z*S].pad=-1;
 if(!inside(p,V)||(p.x<39.41&&p.y<32.21))grid[k+VL].pad=-1;
 }
 for(int i=0;i<np;i++){
 auto g=obs[i];int n=g.n;
 P a=g.a;int c=ix(a);
 int m=g.l&((1<<L)-1);pad[i]={c,m};
 double r=max(g.r+max(g.h.x,g.h.y),g.d)+.62;
 for(int u=-int(10*r);u<=int(10*r);u++)for(int v=-int(10*r);v<=int(10*r);v++){
 int k=c+u+v*W; P p=pos(k);
 double ds=g.dist(p,p);
 if(ds<sq(g.r+R+C+((n==8&&p.y>104.25&&p.y<104.35&&p.x<59&&p.x>57)?.0001:g.r?.007:((abs(p.x-a.x)>g.h.x && abs(p.y-a.y)>g.h.y)?.015:.0001)))||(g.d&&(p-a).norm()<sq(g.d+H+R+.006))){
 for(int z=0;z<L;z++)if((m>>z)&1)restrictpad(k+z*S,n);
 }
 if(ds<sq(g.r+V+C)||ds<sq(g.r+D+H)||(g.d&&(p-a).norm()<sq(g.d+H+V))){
 bool hard=g.d?((p-a).norm()<sq(g.d+H+D)||ds<sq(g.r+D+.05)):ds<sq(g.r+D+.078);
 restrictpad(k+VL,hard?0:n);
 }
 }
 }
 for(int i=0;i<np;i++){
 int best=1<<28;auto &t=pad[i];int c=t.p;
 for(int x=-15;x<=15;x++)for(int y=-15;y<=15;y++){
 int k=c+x+y*W;
 if(x*x+y*y>=best)continue;
 bool legal=true;
 for(int z=0;z<L;z++)if((t.m>>z)&1){
 int v=grid[z*S+k].pad;if(v&&v!=obs[i].n)legal=false;
 }
 if(legal&&obs[i].dist(pos(k),pos(k))<sq(obs[i].r+.001))t.p=k,best=x*x+y*y;
 }
 if(best>=1<<27&&obs[i].n&&nets[obs[i].n].size()>1)cerr<<"NO PAD "<<i<<" "<<refs[i]<<" "<<obs[i].a<<endl;
 }
 for(int x=-6;x<=6;x++)for(int y=-6;y<=6;y++){
 int d=x*x+y*y,k=x+y*W;
 if(d<=3)tt.push_back(k);
 if(d<=15)tv.push_back(k);
 if(d<=30)vvlist.push_back(k);
 }
 for(int n=1;n<1000;n++)if(nets[n].size()>1){
 Net &r=routes[n];r.n=n;ids.push_back(n);
 r.plane=(n==1||n==3||n==8||n==13||n==16);
 vector<int> pool=nets[n];
 if(r.plane){r.order=pool;continue;}
 int a=pool[0];
 for(int i:pool)if(obs[i].d||refs[i]=="J5")a=i;
 r.order.push_back(a);r.anchor.push_back(a);pool.erase(find(pool.begin(),pool.end(),a));
 while(!pool.empty()){
 int u,v,best=1<<30;
 for(int i:pool)for(int j:r.order){
 int d=oct(pad[i].p,pad[j].p)+((pad[i].m&pad[j].m)?0:180);
 if(d<best)best=d,u=i,v=j;
 }
 r.order.push_back(u);r.anchor.push_back(v);pool.erase(find(pool.begin(),pool.end(),u));
 }
 }
}
void stamp(const Net&r,int sign){
 for(auto &path:r.paths)for(int k:path){
 if(k>=VL){
 int a=xy(k);for(int d:vvlist)grid[k+d].occ+=sign;
 for(int z=0;z<L;z++)for(int d:tv)grid[a+z*S+d].occ+=sign;
 }else{
 for(int d:tt)grid[k+d].occ+=sign;
 int a=xy(k)+VL;for(int d:tv)grid[a+d].occ+=sign;
 }
 }
}
vector<int> tree,viaown;
void addnode(int k){if(!grid[k].target){grid[k].target=1;tree.push_back(k);}}
void addpad(int i){
 for(int z=0;z<L;z++)if(pad[i].m&(1<<z))addnode(pad[i].p+z*S);
}
void addpath(const vector<int>&p){
 for(int k:p)if(k>=VL){
 int a=xy(k);for(int z=0;z<L;z++)addnode(a+z*S);
 for(int d:vvlist)vv[a+d]=1;
 viaown.push_back(a);
 }else addnode(k);
}
void cleartree(){
 for(int k:tree)grid[k].target=0;tree.clear();
 for(int a:viaown)for(int d:vvlist)vv[a+d]=0;viaown.clear();
}
struct Qnode{int k,g;};
constexpr int B=65536;
vector<Qnode> bucket[B];vector<int> touched;int lo;
inline void push(int k,int g,int f){
 f=min(f/4,B-1);
 if(bucket[f].empty())touched.push_back(f);
 bucket[f].push_back({k,g});lo=min(lo,f);
}
int pen=30,viaCost=320,bendCost=18,budget=70000,weight=125,iter;
bool hard=false;long long popped=0;
#include "pwr.h"
vector<int> search(int n,int id,int goal,int goalmask,bool power){
 int src=pad[id].p;int m=pad[id].m;
 for(int a:touched)bucket[a].clear();touched.clear();lo=B;gen++;
 for(int z=0;z<L;z++)if((m>>z)&1){
 int k=src+z*S;
 if(grid[k].target)return {k};
 if(hard&&grid[k].occ)continue;
 visited[k]=gen;pred[k]=0;distg[k]=0;push(k,0,0);
 }
 int count=0,best=1<<29,end=0;bool vend=false;
 int bias[12]={};
 if(!power)for(int z=0;z<L;z++)if(!((goalmask>>z)&1))bias[z]=viaCost*55/100;
 while(count<(power?40000:budget)){
 while(lo<B&&bucket[lo].empty())lo++;
 if(lo==B||lo*4>=best)break;
 auto [k,g]=bucket[lo].back();bucket[lo].pop_back();
 if(g!=distg[k])continue;
 if(grid[k].target){best=g;end=k;vend=false;break;}
 count++;int z=Z(k),a=xy(k);
 int pd=pred[k];int prev=k-pd;
 for(int u=0;u<8;u++){
 int d=dx[u],b=k+d;
 Cell &c=grid[b];
 if((c.pad&&c.pad!=n)||(hard&&c.occ))continue;
 int cost=g+10+4*(u&1);
 if(pd&&abs(prev)<S/2&&prev!=d)cost+=bendCost;
 if(visited[b]==gen&&distg[b]<=cost)continue;
 cost+=c.hist+(c.occ?pen:0);
 if(c.pairpref)cost-=2;
 if(visited[b]==gen&&distg[b]<=cost)continue;
 visited[b]=gen;distg[b]=cost;pred[b]=k;
 int h=(power||c.target)?0:oct(b,goal)*weight/100+bias[z];
 push(b,cost,cost+h);
 }
 if(viavis[a]==gen||vv[a])continue;
 Cell &c=grid[VL+a];if((c.pad&&c.pad!=n)||(hard&&c.occ))continue;
 viavis[a]=gen;
 int cost=g+(power?(n==1?119:148):viaCost)+c.hist+(c.occ?pen*5:0);
 if(power){if(!area(n,k))continue;if(cost<best){end=k;best=cost;vend=true;}continue;}
 for(int l=0;l<L;l++)if(l!=z){
 int b=a+l*S;
 if(visited[b]==gen&&distg[b]<=cost)continue;
 visited[b]=gen;distg[b]=cost;pred[b]=k;
 int h=grid[b].target?0:oct(b,goal)*weight/100+bias[l];
 push(b,cost,cost+h);
 }
 }
 popped+=count;
 if(!end)return {};
 vector<int> path;
 if(vend)path.push_back(VL+xy(end));
 for(int k=end;k;k=pred[k]){
 path.push_back(k);
 if(pred[k]&&Z(k)!=Z(pred[k]))path.push_back(xy(k)+VL);
 }
 return path;
}
void stats(Net&r){
 r.tlen=r.numvia=r.bends=0;
 for(auto&p:r.paths){
 int last=0,d=0;
 for(int k:p){
 if(k>=VL)r.numvia++;
 if(last&&Z(last)==Z(k)){
 r.tlen+=oct(k,last);
 if(d&&k-last!=d)r.bends++;
 d=k-last;
 }else d=0;
 last=k;
 }
 }
}
void pairfield(int n,int sign){
 if(!mate[n])return;
 for(auto &p:routes[mate[n]].paths)for(int k:p)if(k<VL)for(int x=-5;x<=5;x++)for(int y=-5;y<=5;y++)grid[k+x+W*y].pairpref=sign;
}
#include "bis.h"
bool usebi=true; void solve(Net&r){
 int n=r.n;r.paths.clear();r.miss=0;
 pairfield(n,1);
 if(r.plane)for(int i:r.order)if(obs[i].d)addpad(i);
 for(int q=0;q<r.order.size();q++){
 int i=r.order[q];
 if(!r.plane&&q==0){addpad(i);continue;}
 if(r.plane&&obs[i].d)continue;
 int j=r.plane?i:r.anchor[q];
 int a=pad[j].p,mask=pad[j].m;
 if(!r.plane&&q>1){
 int best=oct(pad[i].p,a);
 for(int k:tree){int d=oct(pad[i].p,k)+(pad[i].m&(1<<Z(k))?0:120);if(d<best)best=d,a=xy(k),mask=1<<Z(k);}
 }
 auto path=!r.plane&&usebi?bsearchpath(n,i,a,mask):search(n,i,a,mask,r.plane);
 if(path.empty()){r.miss++;continue;}
 addpad(i);addpath(path);
 r.paths.push_back(move(path));
 }
 cleartree();pairfield(n,0);stats(r);
}
int conflict(Net&r,bool history){
 int cnt=0;
 for(auto&p:r.paths)for(int k:p)if(grid[k].occ){
 cnt++;
 if(history){
 int a=k>=VL?72:14;
 grid[k].hist=min(18000,int(grid[k].hist)+a);
 for(int u:dx)grid[k+u].hist=min(18000,int(grid[k+u].hist)+a/4);
 }
 }
 return cnt;
}
void output(string file){
 obs.resize(np);
 for(int n:ids){
 auto&r=routes[n];
 for(auto&p:r.paths){
 for(int t=0;t<p.size();){
 int a=p[t];if(a>=VL){via(n,pos(a));t++;continue;}
 if(t+1>=p.size()||p[t+1]>=VL){t++;continue;}
 int d=p[t+1]-a;int i=t+1;while(i+1<p.size()&&p[i+1]-p[i]==d)i++;
 track(n,1<<Z(a),pos(a),pos(p[i]));t=i;
 }
 }
 }
 save(file+".txt");
}
void checkpoint(string file){
 ofstream o(file+".bin",ios::binary);
 auto put=[&](int x){o.write((char*)&x,4);};
 for(int n:ids){
 auto&r=routes[n];put(n);put(r.miss);put(r.paths.size());
 for(auto&p:r.paths){put(p.size());o.write((char*)p.data(),p.size()*4);}
 }
 for(int k=0;k<N;k++)if(grid[k].hist){put(k);put(grid[k].hist);}
 put(-1);
}
void restore(string file){
 ifstream f(file+".bin",ios::binary);
 auto get=[&](){int a;f.read((char*)&a,4);if(!f)exit(3);return a;};
 for(int i:ids){
 int n=get();Net&r=routes[n];r.miss=get();int c=get();r.paths.clear();
 while(c--){int l=get();vector<int> p(l);f.read((char*)p.data(),l*4);r.paths.push_back(move(p));}
 stamp(r,1);stats(r);
 }
 while(true){int k=get();if(k<0)break;grid[k].hist=get();}
}
mt19937 rng(1);
int main(int argc,char**argv){
 init();
 string file=argv[1];int rounds=atoi(argv[2]),begin=0;
 if(argc>3){restore(argv[3]);begin=atoi(argv[4]);}
 vector<int> order=ids;
 stable_sort(order.begin(),order.end(),[](int a,int b){
 auto key=[](int n){return routes[n].plane?0:mate[n]?min(n,mate[n]):n+1000;};
 return key(a)<key(b);
 });
 cerr<<"init "<<sec()<<endl;
 for(iter=begin;iter<rounds;iter++){
 pen=24+iter*4;weight=iter==0?146:138;
 popped=0;int count=0;
 if(iter)shuffle(order.begin(),order.end(),rng);
 for(int n:order){
 Net&r=routes[n];
 stamp(r,-1);
 if(!iter||r.miss||conflict(r,false)){
 solve(r);count++;
 if(!iter&&count%100==0)cerr<<count<<" "<<popped<<" "<<sec()<<endl;
 }
 stamp(r,1);
 }
 int cn=0,cc=0,miss=0,v=0,len=0,b=0;
 for(int n:ids){
 Net&r=routes[n];stamp(r,-1);r.bad=conflict(r,true);stamp(r,1);
 if(r.bad)cn++;
 cc+=r.bad;miss+=r.miss;v+=r.numvia;len+=r.tlen;b+=r.bends;
 }
 cerr<<iter<<" t "<<sec()<<" searched "<<count<<" pop "<<popped<<" conflicts "<<cn<<" "<<cc<<" miss "<<miss<<" via "<<v<<" len "<<len/100<<" bends "<<b<<endl;
 if(iter%3==0||iter+1==rounds||!cc)checkpoint(file+to_string(iter));
 if(!cc)break;
 }
 output(file);checkpoint(file);
}
