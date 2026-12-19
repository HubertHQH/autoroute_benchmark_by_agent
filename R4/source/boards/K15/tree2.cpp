#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <queue>
#include <algorithm>
#include <cmath>
#include <string>
#include <ctime>
using namespace std;
const int W=2048,H=1150,S=W*H,L=5,N=S*L;
double X(int i){return 74+i%W*.05;}
double Y(int i){return 74+(i%S/W)*.05;}
int pos(double x,double y){return int(round((y-74)*20))*W+int(round((x-74)*20));}
struct Pad{int n,l,h,c;double x,y,w,t,d;string ref,pin,name;
int id(){return pos(x,y)+(l&&!h?3:0)*S;}
};
vector<Pad> pads,by[2000];
short tr[N],vi[S];
int dista[N],pr[N],done[N],tag;
int D[]={1,W+1,W,W-1,-1,-W-1,-W,1-W};
void mark(short &a,int n){if(!a)a=n;else if(a!=n)a=-1;}
bool ok(int a,int n){return !a||a==n;}
void init(){
for(int i=0;i<S;i++){
double x=X(i),y=Y(i),e=min({x-74.9584,175.184-x,y-74.906,129.906-y,max({132.3024-x,x-141.002,122.65-y})});
if(e<.2)for(int l=0;l<L;l++)tr[l*S+i]=-1;
if(e<.34||(x>86.39&&x<92.45&&y>98.32&&y<101.06))vi[i]=-1;
}
string line;ifstream in("objects");
while(getline(in,line)){
istringstream ss(line);Pad p;ss>>p.n>>p.l>>p.h>>p.c>>p.x>>p.y>>p.w>>p.t>>p.d>>p.ref>>p.pin>>p.name;
if(p.ref=="MASK"&&p.w<2)continue;pads.push_back(p);if(p.n)by[p.n].push_back(p);
int a=p.n?p.n:-1;
for(int y=max(0,int((p.y-74-p.t/2-.6)*20));y<H&&y*.05+74<p.y+p.t/2+.6;y++)
for(int x=max(0,int((p.x-74-p.w/2-.6)*20));x<W&&x*.05+74<p.x+p.w/2+.6;x++){
int i=y*W+x;
double dx=abs(X(i)-p.x),dy=abs(Y(i)-p.y);
double g=p.c?hypot(dx,dy)-p.w/2:hypot(max(0.,dx-p.w/2),max(0.,dy-p.t/2));
double h=p.h?(p.c?hypot(dx,dy)-p.d/2:g):-0+10;
if(g<.184||h<.315)for(int l=0;l<L;l++)if(p.h||l==(p.l?3:0))mark(tr[l*S+i],a);
if(g<.328||h<.453)mark(vi[i],a);
if(g<.14||h<.33)vi[i]=-1;
}
}
}

#include <random>
#include <cassert>
#include <set>
#include <iomanip>
using Path=vector<int>;
struct Entry{int idx,link;};
int head[N+S],seen[N+S],iter;
float hist[N+S];
vector<Entry> heap(1);
int freehead;
vector<int> tt,tv,vv,hard;
void templates(){
 for(int y=-11;y<=11;y++)for(int x=-11;x<=11;x++){
  int k=x*x+y*y,d=y*W+x;
  if(k<25)tt.push_back(d);
  if(k<58)tv.push_back(d);
  if(k<111)vv.push_back(d);
  if(k<65)hard.push_back(d);
 }
}
struct Result{Path path,vias;vector<int> mask;};
Result res[2000];int net[2000],hits[2000],id;
void mask(Result &r){
 ++iter;r.mask.clear();
 auto put=[&](int p){if(seen[p]!=iter)seen[p]=iter,r.mask.push_back(p);};
 for(int v:r.vias){
  for(int k:hard)put(N+v+k);
  for(int k:vv)put(N+v+k);
  for(int l=0;l<L;l++)for(int k:tv)put(v+l*S+k);
 }
 for(int i:r.path){
   for(int k:tt)put(i+k);
   for(int k:tv)put(N+i%S+k);
 }
}
void place(int t){
 for(int i:res[t].mask){
  int h=freehead;
  if(!h){h=heap.size();heap.push_back({t,head[i]});}
  else{freehead=heap[h].link;heap[h]={t,head[i]};}
  head[i]=h;
 }
}
void remove_edge(int t){
 for(int i:res[t].mask){
   int *p=head+i;
   while(heap[*p].idx!=t){assert(*p);p=&heap[*p].link;}
   int h=*p;*p=heap[h].link;heap[h].link=freehead;freehead=h;
 }
}
inline bool samehole(int j,int p){
 for(int v:res[j].vias){int dx=p%W-v%W,dy=p/W-v/W;if(dx*dx+dy*dy<65)return true;}return false;
}
inline bool block(int i,int n){
 for(int h=head[i];h;h=heap[h].link){
  int j=heap[h].idx;
  if(net[j]!=n||(i>=N&&samehole(j,i-N)))return true;
 }
 return false;
}
vector<int> conflicts(Result &r,int n,bool charge){
 vector<int> ids;
 auto collect=[&](int i){
 bool any=false;
 for(int h=head[i];h;h=heap[h].link){
  int j=heap[h].idx;
  if(net[j]!=n||(i>=N&&samehole(j,i-N))){
   if(find(ids.begin(),ids.end(),j)==ids.end())ids.push_back(j);
   any=true;
  }
 }
 if(any&&charge){
  if(i<N){for(int y=-2;y<=2;y++)for(int x=-2;x<=2;x++)hist[i+y*W+x]+=0.72f;}
  else {for(int k:tt)hist[i+k]+=38;}
 }
 };
 for(int i:r.path)collect(i);
 for(int i:r.vias)collect(N+i);
 return ids;
}
void dump(string file){
 ofstream out(file);
 for(int t=1;t<=id;t++){
 auto&r=res[t];auto&p=r.path;
 for(int i:r.vias)out<<net[t]<<" v "<<X(i)<<" "<<Y(i)<<"\n";
 for(int i=0,j;i+1<p.size();i=j){
   j=i+1;int a=p[i],step=p[j]-a;
   if(p[j]/S!=a/S)continue;
   while(j+1<p.size()&&p[j+1]-p[j]==step)j++;
   int b=p[j];out<<net[t]<<" "<<a/S<<" "<<X(a)<<" "<<Y(a)<<" "<<X(b)<<" "<<Y(b)<<"\n";
 }
 }
 ofstream state(file+".state");
 for(int t=1;t<=id;t++){
 state<<t<<" "<<res[t].path.size();
 for(int i:res[t].path)state<<" "<<i;state<<" "<<res[t].vias.size();
 for(int i:res[t].vias)state<<" "<<i;state<<"\n";}
}
struct Node{int f,g,i;bool operator<(const Node& a)const{return f>a.f||(f==a.f&&g<a.g);}};
struct Edge{Pad a,b;double length;};
vector<Edge>edges;
void tasks(){
for(auto &v:by)if(v.size()>1){
int n=v[0].n;
if(n==6||n==3||n==4){for(auto p:v)if(!p.h)edges.push_back({p,p,-1});continue;}
vector<double>d(v.size(),1e9);vector<int>p(v.size());
for(int j=0;j<v.size();j++){
int k=min_element(d.begin(),d.end())-d.begin();
if(j)edges.push_back({v[k],v[p[k]],d[k]});
d[k]=1e10;
for(int i=0;i<v.size();i++)if(d[i]<1e10){
double g=hypot(v[k].x-v[i].x,v[k].y-v[i].y);
if(g<d[i])d[i]=g,p[i]=k;
}
}
}
stable_sort(edges.begin(),edges.end(),[](auto&a,auto&b){auto score=[](auto& e){return e.length*(e.a.name.find("_N")!=string::npos||e.a.name.find("_P")!=string::npos?0.68:1)+(e.a.n==5?4:0);};return score(a)<score(b);});
}
mt19937 rng(63);
int heur,viafee,bend;
bool route(int t,int limit,int penalty,Result &ans){
Edge &e=edges[t-1];
int n=e.a.n,a=e.a.id(),b=e.b.id();bool plane=e.length<0;
if(!plane&&a%S==b%S&&(a==b||e.a.h||e.b.h)){ans.path={a};return true;}
priority_queue<Node>q[2];tag+=4;int side=0;
auto push=[&](int i,int g,int p){
 if(i<0||i>=N||!ok(tr[i],n)||done[i]>=tag+2)return;
 if(done[i]>=tag&&(done[i]!=tag+side||dista[i]<=g))return;
 if(block(i,n)){if(!penalty)return;g+=penalty;}
 if(penalty)g+=min(180,(int)hist[i]);
 if(done[i]==tag+side&&dista[i]<=g)return;
 int goal=side?a:b;
 int x=abs(i%W-goal%W),y=abs(i%S/W-goal%S/W);
 int h=plane?0:heur*max(x,y)+(heur*41/100)*min(x,y)+(!(side?e.a:e.b).h&&goal/S!=i/S?viafee/2:0);
 dista[i]=g;pr[i]=p;done[i]=tag+side;q[side].push({g+h,g,i});
};
if(e.a.h){for(int l=0;l<L;l++)push(a%S+l*S,0,-1);}else push(a,0,-1);
if(!plane){side=1;
if(e.b.h){for(int l=0;l<L;l++)push(b%S+l*S,0,-1);}else push(b,0,-1);}
int best=1e9,A=-1,B=-1,countdown=200;
while(limit-->0){
 if(!plane)side=1-side;
 if(q[side].empty())break;
 auto u=q[side].top();q[side].pop();int i=u.i;
 if(done[i]>=tag+2)continue;
 done[i]=tag+side+2;
 auto visit=[&](int j,int cost){
  if(done[j]>=tag&&((done[j]-tag)&1)!=side){
   int val=u.g+cost+dista[j];
   if(val<best)A=i,B=j,best=val;
   return;}
  push(j,u.g+cost,i);};
 for(int r=0;r<8;r++){
  int j=i+D[r];int l=i/S;visit(j,(r%2?14:10)+(l==1&&r%4==2||l==2&&r%4==0||l==4&&r%4==2?2:0)+(l==4)+(pr[i]>=0&&i-pr[i]!=D[r]?bend:0));}
 if(ok(vi[i%S],n)){
   int v=N+i%S;
   bool blocked=block(v,n);
   if(!blocked||penalty){
    int add=(blocked?penalty*11:0)+(penalty?min(2400,(int)hist[v]):0);
    if(plane){if(u.g+add<best)A=i,best=u.g+add;}
    else for(int l=0;l<L;l++)if(l!=i/S)visit(i%S+l*S,viafee+add);
   }
 }
 if(A!=-1&&(plane?u.g>=best:--countdown<=0))break;
}
if(A<0)return false;
for(int i=A;i>=0;i=pr[i])ans.path.push_back(i);
reverse(ans.path.begin(),ans.path.end());
for(int i=B;i>=0;i=pr[i])ans.path.push_back(i);
if(plane)ans.vias.push_back(A%S);
else for(int j=1;j<ans.path.size();j++)if(ans.path[j]/S!=ans.path[j-1]/S){
 int v=ans.path[j]%S;
 for(int w:ans.vias){
  int x=w%W-v%W,y=w/W-v/W;if(x*x+y*y<65)return false;}
 ans.vias.push_back(v);
}
return true;
}
void loadstate(string file){
 ifstream in(file+".state");int t,k;
 while(in>>t>>k){res[t].path.resize(k);for(int &i:res[t].path)in>>i;
  in>>k;res[t].vias.resize(k);for(int &i:res[t].vias)in>>i;
  mask(res[t]);place(t);
 }
}
struct Buckets{
 vector<int> arr[65000];
 vector<int> touched;
 int minimum;
 void reset(){for(int k:touched)arr[k].clear();touched.clear();minimum=65000;}
 void insert(int k,int i){
  if(k>=65000)return;
  if(arr[k].empty())touched.push_back(k);
  arr[k].push_back(i);minimum=min(minimum,k);
 }
 int pop(){
  while(minimum<65000&&arr[minimum].empty())minimum++;
  if(minimum==65000)return -1;
  int i=arr[minimum].back();arr[minimum].pop_back();return i;
 }
} bq;
int vprice=1680;
int objective(Result&r){
 int c=r.vias.size()*vprice,prev=0;
 for(int i=1;i<r.path.size();i++){
 int s=r.path[i]-r.path[i-1];if(abs(s)>=S){prev=0;continue;}
 c+=(abs(s)==1||abs(s)==W?10:14)+(prev&&prev!=s?46:0);
 prev=s;}
 return r.path.empty()?100000000:c;
}
bool singlesearch(int t,Result&ans,int mode,int maxcount){
 Edge e=edges[t-1];
 if(mode%2)swap(e.a,e.b);
 int n=e.a.n,a=e.a.id(),b=e.b.id(),bound=objective(res[t]);
 tag+=4;bq.reset();
 auto push=[&](int i,int g,int p){
   if(done[i]>tag||done[i]==tag&&dista[i]<=g||!ok(tr[i],n))return;
   int x=abs(i%W-b%W),y=abs(i%S/W-b%S/W),geo=10*max(x,y)+4*min(x,y);
   int h=geo+(!e.b.h&&b/S!=i/S?vprice:0);
   if(g+h>=bound||block(i,n))return;
   dista[i]=g;pr[i]=p;done[i]=tag;bq.insert(g+h+(mode<2?geo/10:mode<4?0:geo/5),i);
 };
 if(e.a.h){for(int l=0;l<L;l++)push(a%S+l*S,0,-1);}else push(a,0,-1);
 while(maxcount-->0){
   int i=bq.pop();if(i<0)return false;
   if(done[i]>tag)continue;
   done[i]=tag+1;int g=dista[i];
   if(i==b||e.b.h&&i%S==b%S){
    for(;i>=0;i=pr[i]){
     ans.path.push_back(i);
     if(pr[i]>=0&&pr[i]/S!=i/S){
      for(int v:ans.vias){int x=v%W-i%W,y=v/W-i%S/W;if(x*x+y*y<65)return false;}
      ans.vias.push_back(i%S);
     }
    }
    return true;
   }
   int prev=pr[i]<0?0:i-pr[i];if(abs(prev)>=S)prev=0;
   for(int r=0;r<8;r++){
     int s=D[r];
     push(i+s,g+(r%2?14:10)+(prev&&prev!=s?46:0),i);}
   if(g+vprice<bound&&ok(vi[i%S],n)&&!block(N+i%S,n))
    for(int l=0;l<L;l++)if(l!=i/S)push(i%S+l*S,g+vprice,i);
 }
 return false;
}
#include<map>
int mate[2000];bool fast[2000];
double mm(Result&r){
 double len=0;int prev=-1;
 for(int x:r.path){
  if(prev>=0&&prev/S==x/S){int d=abs(x-prev);
    len+=d==1||d==W?.05:.0707106781;}
  prev=x;
 }
 return len;
}
void costpair(){
 map<string,int> names;
 for(int n=1;n<1500;n++)if(by[n].size()>=2)names[by[n][0].name]=n;
 for(auto item:names){
   string nm=item.first;int n=item.second;
   if(nm.size()>=2&&nm.substr(nm.size()-2)=="_P"){
    nm.back()='N';if(names.count(nm)){
     int m=names[nm];mate[n]=m;mate[m]=n;fast[n]=fast[m]=true;
    }
   }
 }
}
double netmm(int n){double c=0;for(int j=1;j<=id;j++)if(net[j]==n)c+=mm(res[j]);return c;}
void protectvip(){
 ifstream f("clk");string line;
 while(getline(f,line)){
  istringstream s(line);int n;string l;double x,y,u,v;
  s>>n>>l>>x>>y;if(l!="5")continue;
  s>>u>>v;
  for(int j=0;j<=ceil(hypot(u-x,v-y)*40);j++){
    double t=j/ceil(hypot(u-x,v-y)*40);int i=pos(x+(u-x)*t,y+(v-y)*t);
    for(int a=-10;a<=10;a++)for(int b=-10;b<=10;b++)if(a*a+b*b<90)vi[i+a*W+b]=-1;
  }
 }
}
int dest[N],stamp;
map<int,int> par;
int leader(int x){if(!par.count(x)||par[x]==x)return x;return par[x]=leader(par[x]);}
bool steiner(int t,Result &ans,int mode,int maxcount){
 Edge e=edges[t-1];int n=e.a.n;
 if(mode%2)swap(e.a,e.b);
 vector<int> st,end,members;
 auto addpad=[&](Pad p,vector<int>&v){
   if(p.h)for(int j=0;j<L;j++)v.push_back(p.id()%S+j*S);
   else v.push_back(p.id());
 };
 addpad(e.a,st);addpad(e.b,end);
 par.clear();
 for(int j=1;j<=998;j++)if(net[j]==n&&t!=j){
   if(res[j].path.empty())continue;
   int u=leader(res[j].path[0]);
   auto join=[&](int i){int root=leader(i);if(root!=u)par[root]=u;};
   for(int i:res[j].path)join(i);
   for(int i:res[j].vias)for(int k=0;k<L;k++)join(i+k*S);
   members.push_back(j);
 }
 for(auto p:by[n])if(p.h){
   int u=leader(p.id());
   for(int l=0;l<L;l++){int root=leader(p.id()%S+l*S);if(u!=root)par[root]=u;}
 }
 int l1=leader(e.a.id()),l2=leader(e.b.id());
 if(l1==l2)return false;
 for(auto p:by[n])if(leader(p.id())!=l1&&leader(p.id())!=l2)return false;
 for(int j:members){
   int root=leader(res[j].path[0]);
   if(root!=l1&&root!=l2)return false;
   auto&v=root==l1?st:end;
   for(int i:res[j].path)v.push_back(i);
   for(int i:res[j].vias)for(int k=0;k<L;k++)v.push_back(i+k*S);

 }
 int xl=W,xr=0,yl=H,yr=0;int layers=0;
 stamp++;
 for(int i:end){
  dest[i]=stamp;xl=min(xl,i%W);xr=max(xr,i%W);yl=min(yl,i%S/W);yr=max(yr,i%S/W);layers|=1<<(i/S);
 }
 int bound=objective(res[t]);tag+=4;bq.reset();
 auto push=[&](int i,int g,int p){
   if(done[i]>tag||done[i]==tag&&dista[i]<=g||!ok(tr[i],n))return;
   int x=max({xl-i%W,i%W-xr,0}),y=max({yl-i%S/W,i%S/W-yr,0});
   int geo=10*max(x,y)+4*min(x,y);
   int h=geo+((layers>>(i/S))&1?0:vprice);
   if(g+h>=bound||block(i,n))return;
   dista[i]=g;pr[i]=p;done[i]=tag;bq.insert(g+h,i);
 };
 for(int i:st)push(i,0,-1);
 while(maxcount-->0){
   int i=bq.pop();if(i<0)return false;
   if(done[i]>tag)continue;
   done[i]=tag+1;int g=dista[i];
   if(dest[i]==stamp){
    for(;i>=0;i=pr[i]){
     ans.path.push_back(i);
     if(pr[i]>=0&&pr[i]/S!=i/S){
      for(int v:ans.vias){int x=v%W-i%W,y=v/W-i%S/W;if(x*x+y*y<65)return false;}
      ans.vias.push_back(i%S);
     }
    }
    return true;
   }
   int prev=pr[i]<0?0:i-pr[i];if(abs(prev)>=S)prev=0;
   for(int r=0;r<8;r++){
     int s=D[r];
     push(i+s,g+(r%2?14:10)+(prev&&prev!=s?46:0),i);}
   if(g+vprice<bound&&ok(vi[i%S],n)&&!block(N+i%S,n))
    for(int l=0;l<L;l++)if(l!=i/S)push(i%S+l*S,g+vprice,i);
 }
 return false;
}
int main(int argc,char**argv){
 init();templates();tasks();int last=id=edges.size();costpair();
 vector<int> todo;
 for(int t=1;t<=id;t++)net[t]=edges[t-1].a.n,todo.push_back(t);
 for(int j=1;j<=6;j++)net[id+j]=2;for(int j=7;j<=10;j++)net[id+j]=j<=8?217:218;
 id+=10;loadstate(argv[1]);protectvip();set<int>fixed;
 stable_sort(todo.begin(),todo.end(),[](int x,int y){
   return objective(res[x])-200*edges[x-1].length>objective(res[y])-200*edges[y-1].length;});
 int via=0,red=0,upd=0;
 for(int t:todo){
   int n=net[t];auto&r=res[t];
   if(edges[t-1].length<0||r.path.empty()||n==2||n==217||n==218||n==200||n==250||n==259||n==258||n==482||fixed.count(t)||n==40)continue;
   vprice=fast[n]?1350:1900;
   bool tree=by[n].size()>2&&!fast[n];
   if(!tree&&r.vias.size()<2)continue;
   remove_edge(t);Result alt,best;
   double win=0;
   for(int m=0;m<2;m++){
    alt=Result();
    bool good=tree?steiner(t,alt,m,1400000):singlesearch(t,alt,m+2,4000000);
    if(!good)continue;
    double gain=objective(r)-objective(alt);
    if(fast[n]){
      double skew=netmm(n)-netmm(mate[n]),change=mm(alt)-mm(r);
      gain+=(abs(skew)-abs(skew+change))*550;
      if(abs(skew+change)>max(2.0,abs(skew)+.65))gain=-1;
    }
    if(gain>win&&alt.vias.size()<=r.vias.size()){win=gain;best=move(alt);}
   }
   if(win>0){
     via+=int(r.vias.size())-int(best.vias.size());
     red+=objective(r)-objective(best);upd++;
     if(tree)for(int k=1;k<=last;k++)if(k!=t&&net[k]==n){
       for(int p:{best.path.front(),best.path.back()}){
         auto&z=res[k];
         if(find(z.path.begin(),z.path.end(),p)!=z.path.end()||find(z.vias.begin(),z.vias.end(),p%S)!=z.vias.end())fixed.insert(k);
       }
     }
     cerr<<clock()<<" "<<n<<" via "<<r.vias.size()<<" -> "<<best.vias.size()<<" mm "<<mm(r)<<" -> "<<mm(best)<<endl;
     r=move(best);mask(r);}
   place(t);
 }
 cerr<<clock()<<" fewer "<<via<<" gain "<<red<<" improved "<<upd<<endl;
 dump(argv[2]);
}
