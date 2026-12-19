#include <vector>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <queue>
#include <cmath>
#include <string>
#include <ctime>
using namespace std;
const int W=1024,A=W*W,N=A*4;
int layers[]={0,2,5,7};
inline int X(int p){return p%W;}
inline int Y(int p){return p%A/W;}
inline int Z(int p){return p/A;}
inline int xy(int x,int y){return y*W+x;}
inline double sq(double x){return x*x;}
struct Pad{
 int n,l;
 double x,y,w,h,r,d,c;
 string ref;
 int p;
 vector<int> seeds;
};
vector<Pad> ps;
vector<int> nets[700];
int mask[N],vm[A],via[A],track[N];
void mark(int &v,int n){if(!v)v=n;else if(v!=n)v=-1;}
void init(){
 ifstream f("pads.txt");Pad a;
 for(int y=0;y<W;y++)for(int x=0;x<W;x++){
  double d=hypot(max(0,abs(x-500)-460),max(0,abs(y-500)-460));
  if(d>32.6)vm[xy(x,y)]=-1;
  if(d>34.2)for(int z=0;z<4;z++)mask[xy(x,y)+A*z]=-1;
 }
 while(f>>a.n>>a.x>>a.y>>a.l>>a.w>>a.h>>a.r>>a.d>>a.c>>a.ref){
  a.seeds.clear();
  a.x=(a.x-80)*10;a.y=(a.y-44)*10;
  int n=a.n?a.n:-1;
  a.p=xy(round(a.x),round(a.y))+(a.l==7?3*A:0);
  int rad=ceil((max(a.w,a.h)+a.r+1)*10);
  for(int x=max(0,X(a.p)-rad);x<=min(W-1,X(a.p)+rad);x++)
  for(int y=max(0,Y(a.p)-rad);y<=min(W-1,Y(a.p)+rad);y++){
   int k=xy(x,y);
   double dx=abs(x-a.x)*.1,dy=abs(y-a.y)*.1;
   double dd=hypot(max(0.,dx-a.w),max(0.,dy-a.h))-a.r,dh=hypot(dx,dy)-a.d;
   if(dd<.225+a.c+.001 || (a.d&&dh<.476))mark(vm[k],dd<.232||a.d&&dh<.476?-1:n);
   for(int z=0;z<4;z++)if(a.l==8 || layers[z]==a.l){
    int p=k+A*z;
    if(dd<a.c+.064+.014 || (a.d&&dh<.325))mark(mask[p],n);
    if(dd<=-.075 || a.r==0&&dx<=a.w-.032&&dy<=a.h-.032)a.seeds.push_back(p);
   }
  }
  nets[a.n].push_back(ps.size());
  ps.push_back(a);
 }
}
void paint(int k,int n,bool v){
 if(v)via[k%A]=n;
 else track[k]=n;
 int R=v?5:4;
 for(int i=-R;i<=R;i++)for(int j=-R;j<=R;j++){
  int d=i*i+j*j,p=k+i+j*W;
  if(d<=(v?33:17))mark(vm[p%A],v&&d<21?-1:n);
  if(v&&d<=17)for(int z=0;z<4;z++)mark(mask[p%A+z*A],n);
  if(!v&&d<=6)mark(mask[p],n);
 }
}
int dist(int a,int b){
 int u=abs(X(a)-X(b)),v=abs(Y(a)-Y(b));
 return max(u,v)*10+min(u,v)*4;
}
int dir[]={1,1+W,W,W-1,-1,-1-W,-W,1-W};
int cost[N],prevp[N],target[N];
struct State{
 int p,g,f;
 bool operator<(const State&s)const{return f>s.f || f==s.f&&g<s.g;}
};
ofstream out("r4.txt");
int nv=0,weight=16,vcost=230;
void commit(vector<int> path,int n,bool plane){
 out<<"# "<<n<<" "<<plane<<"\n";
 for(int i=0;i<path.size();i++){
  int p=path[i];
  if(i&&Z(p)!=Z(path[i-1])){
   paint(p,n,true);nv++;
  }
  paint(p,n,false);
 }
 for(int i=0;i+1<path.size();){
  int j=i+1;
  while(j+1<path.size()&&path[j+1]-path[j]==path[j]-path[j-1])j++;
  auto put=[&](int p){out<<" "<<80+X(p)*.1<<" "<<44+Y(p)*.1<<" "<<layers[Z(p)];};
  out<<n;put(path[i]);put(path[j]);out<<" 0.127\n";
  i=j;
 }
}
bool route(int ia,int ib,int limit){
 auto &a=ps[ia],&b=ps[ib<0?ia:ib];
 int n=a.n;
 bool plane=ib<0;
 priority_queue<State> q;vector<int> used;
 for(int p:b.seeds)target[p]=1;
 auto add=[&](int p,int from,int g){
  if(cost[p]&&cost[p]<=g)return;
  if(mask[p]&&mask[p]!=n)return;
  if(!cost[p])used.push_back(p);
  cost[p]=g;prevp[p]=from;
  int h=plane?0:dist(p,b.p)*weight/10+(Z(p)!=Z(b.p)&&b.l!=8?vcost*7/10:0);
  q.push({p,g,g+h});
 };
 for(int p:a.seeds)add(p,-1,1+dist(p,a.p)/5);
 vector<int> path;int best=100000000,ep=-1;bool drill=false;
 while(!q.empty()&&limit>0){
  auto [p,g,f]=q.top();q.pop();
  if(cost[p]!=g)continue;
  if(f>=best)break;
  --limit;
  if(plane){
   if(via[p%A]==n||track[p]==n){best=g;ep=p;drill=false;break;}
   if((!vm[p%A]||vm[p%A]==n)&&g+103<best){best=g+103;ep=p;drill=true;}
  }else if(target[p]){ep=p;break;}
  int last=prevp[p]<0?0:p-prevp[p];
  for(int i=0;i<8;i++){
   int r=p+dir[i];
   add(r,p,g+(i%2?14:10)+(last&&last!=dir[i]&&abs(last)<A?24:0));
  }
  if(!plane&&(!vm[p%A]||vm[p%A]==n))
   for(int z=0;z<4;z++)if(z!=Z(p))add(p%A+z*A,p,g+vcost);
 }
 if(ep>=0){
  if(drill)path.push_back(ep%A+(Z(ep)==0?A:0));
  for(int p=ep;p>=0;p=prevp[p])path.push_back(p);
  bool ok=true;
  for(int i=1;i<path.size();i++)if(Z(path[i-1])!=Z(path[i]))
   for(int j=i+1;j<path.size();j++)if(Z(path[j-1])!=Z(path[j])&&dist(path[i],path[j])<47)ok=false;
  if(ok)commit(path,n,plane);else ep=-1;
 }
 for(int p:used)cost[p]=0;
 for(int p:b.seeds)target[p]=0;
 return ep>=0;
}
int g2[2][N],pp[2][N];
bool bidi(int ia,int ib,int limit){
 auto &a=ps[ia],&b=ps[ib];
 int n=a.n;
 priority_queue<State> q[2];vector<int> used[2];
 int best=INT_MAX,ep=-1;
 auto add=[&](int s,int p,int from,int g){
  if(g2[s][p]&&g2[s][p]<=g)return;
  if(mask[p]&&mask[p]!=n)return;
  if(!g2[s][p])used[s].push_back(p);
  g2[s][p]=g;pp[s][p]=from;
  auto &t=s?a:b;
  int h=dist(p,t.p)*weight/10+(Z(p)!=Z(t.p)&&t.l!=8?vcost/2:0);
  q[s].push({p,g,g+h});
  if(g2[1-s][p]&&g+g2[1-s][p]<best){best=g+g2[1-s][p];ep=p;limit=min(limit,160);}
 };
 for(int p:a.seeds)add(0,p,-1,1+dist(p,a.p)/5);
 for(int p:b.seeds)add(1,p,-1,1+dist(p,b.p)/5);
 vector<int> path;
 while(limit>0){
  int s=--limit%2;
  if(q[s].empty())break;
  auto [p,g,f]=q[s].top();q[s].pop();
  if(g2[s][p]!=g)continue;
  int last=pp[s][p]<0?0:p-pp[s][p];
  for(int i=0;i<8;i++){
   int r=p+dir[i];
   add(s,r,p,g+(i%2?14:10)+(last&&last!=dir[i]&&abs(last)<A?27:0));
  }
  if(!vm[p%A]||vm[p%A]==n)
   for(int z=0;z<4;z++)if(z!=Z(p))add(s,p%A+z*A,p,g+vcost);
 }
 if(ep>=0){
  for(int p=pp[0][ep];p>=0;p=pp[0][p])path.push_back(p);
  reverse(path.begin(),path.end());
  for(int p=ep;p>=0;p=pp[1][p])path.push_back(p);
  bool ok=true;
  for(int i=1;i<path.size();i++)if(Z(path[i-1])!=Z(path[i]))
   for(int j=i+1;j<path.size();j++)if(Z(path[j-1])!=Z(path[j])&&dist(path[i],path[j])<50)ok=false;
  if(ok)commit(path,n,false);else ep=-1;
 }
 for(int s=0;s<2;s++)for(int p:used[s])g2[s][p]=0;
 return ep>=0;
}

struct Task{int a,b,d;};
vector<Task> tasks;
int main(int argc,char**argv){ if(argc>1)vcost=atoi(argv[1]);
 init();
 for(int n=1;n<700;n++){
  auto ids=nets[n];if(ids.size()<2)continue;
  if(n==423||n==425||n==426){
   for(int i:ids)if(ps[i].l!=8)tasks.push_back({i,-1,int(ps[i].seeds.size())-5000});
   continue;
  }
  for(int i=1;i<ids.size();i++){
   int d=INT_MAX,s,t;
   for(int j=0;j<i;j++)for(int k=i;k<ids.size();k++){
    int m=dist(ps[ids[j]].p,ps[ids[k]].p);
    if(m<d)d=m,s=j,t=k;
   }
   tasks.push_back({ids[s],ids[t],d});swap(ids[i],ids[t]);
  }
 }
 for(auto &t:tasks)if(t.b>=0){
  auto &a=ps[t.a],&b=ps[t.b];
  if(t.d<=200)t.d-=9000;
  else if(t.d>900){
    auto inner=[](Pad &p){
      if(p.ref.find("U1.")==0)return int(min(140-abs(p.x-500),140-abs(p.y-360)));
      if(p.ref.find("U2.")==0)return int(min(60-abs(p.x-155),60-abs(p.y-400)))*2;
      return 0;
    };
    t.d=t.d/4+1000-max(inner(a),inner(b))*atoi(argv[2]);
  }
 }
 stable_sort(tasks.begin(),tasks.end(),[](Task a,Task b){return a.d<b.d;});
 int done=0,fail=0;
 ofstream err("f4.txt");
 for(auto [a,b,d]:tasks){
  if(b<0?route(a,b,25000):bidi(a,b,150000))done++;
  else {err<<ps[a].n<<" "<<ps[a].ref<<" "<<(b<0?"plane":ps[b].ref)<<" "<<d<<"\n";fail++;}
  if((done+fail)%100==0){cout<<clock()<<" "<<done<<" "<<fail<<" "<<nv<<endl;out.flush();}
 }
 cout<<clock()<<" "<<done<<" "<<fail<<" "<<nv<<endl;
}
