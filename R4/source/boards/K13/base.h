#include <iostream>
#include <fstream>
#include <vector>
#include <array>
#include <algorithm>
#include <string>
#include <map>
#include <queue>
#include <cmath>
#include <iomanip>
#include <ctime>
using namespace std;
constexpr int W=2200,H=1440,S=W*H,L=4,T=L*S;
constexpr double D=.05;
int X(int i){return i%W;}int Y(int i){return i%S/W;} int Z(int i){return i/S;}
double mmx(int i){return 39+X(i)*D;} double mmy(int i){return 49+Y(i)*D;}
int pt(double x,double y){return int(round((x-39)/D))+W*int(round((y-49)/D));}
double sq(double x){return x*x;}
double dist(int a,int b){return hypot(X(a)-X(b),Y(a)-Y(b))*D;}
constexpr int K=8;
double widths[K]={.1,.125,.155,.182,.203,.25,.4,.6};
short obs[K][T],vobs[S],ground[T];
struct Pad{
 int n,l,pl,lt,i;double x,y,w,h,r,c,tw;string ref,p;
};
vector<Pad>P;
map<int,vector<int>>nets;
void mark(short &a,int n){if(!a)a=n;else if(a!=n)a=-1;}
void box(double x,double y,double w,double h,double r,int mask,int n,double c,bool pad){
 int x0=max(0,int((x-39-w/2-c-.3)/D)),x1=min(W-1,int((x-39+w/2+c+.3)/D));
 int y0=max(0,int((y-49-h/2-c-.3)/D)),y1=min(H-1,int((y-49+h/2+c+.3)/D));
 if(n==0)n=-1;
 for(int b=y0;b<=y1;b++)for(int a=x0;a<=x1;a++){
  int i=a+b*W;
  double d=hypot(max(0.,abs(mmx(i)-x)-w/2+r),max(0.,abs(mmy(i)-y)-h/2+r))-r;
  if(d<.225+c)mark(vobs[i],n);
  if(pad&&d<.235)vobs[i]=-1;
  if(d>c+.31)continue;
  for(int z=0;z<L;z++)if(mask>>z&1){
   for(int k=K-1;k>=0&&d<c+.004+widths[k]/2;k--)mark(obs[k][i+z*S],n);
  }
 }
}
void setup(){
 box(100.45,91.65,4.3,10.24,0,1,0,.15,true);
 ifstream fg("graphics.txt");string ref;int l;double x,y,w,h;
 while(fg>>ref>>l>>x>>y>>w>>h)box(x+w/2,y+h/2,w,h,0,l==0?1:2,0,.135,true);
 ifstream f("p.txt");Pad p;
 while(f>>p.n>>p.x>>p.y>>p.w>>p.h>>p.r>>p.l>>p.c>>p.tw>>p.pl>>p.lt>>p.ref>>p.p){
  p.i=pt(p.x,p.y)+(p.l==2?S:0);
  if(p.n>=189&&p.n<=194)p.tw=.182;
  if(p.n==1||p.n==164||p.n==165||p.n==166||p.n==175||p.n==176||p.n==228)p.tw=.6;
  if(p.n==3||p.n==204||p.n==208||p.n==220)p.tw=.4;
  if(p.n)nets[p.n].push_back(P.size());
  P.push_back(p);box(p.x,p.y,p.w,p.h,p.r,p.l==3?63:p.l,p.n,p.c,true);
 }
 vobs[pt(62.25,101.4)]=0;for(int i=0;i<S;i++){
  double x=mmx(i),y=mmy(i);
  if(y<53.55&&x>56.7&&x<120.3)vobs[i]=-1;
  if(y<51.6&&x>56.7&&x<120.3)for(int k=0;k<K;k++)obs[k][i]=obs[k][i+S]=-1;
  if(y<54.25&&(abs(x-72.2)<.74||abs(x-75.8)<.74||abs(x-108.7)<.74))vobs[i]=-1;
  if(x<40.4||x>147.6||y<50.4||y>119.6||(y<53.5&&(x<42||x>146))||
   (y<56.85&&((x>66.08&&x<69.16)||(x>86.68&&x<89.36)||(x>98.5&&x<102.07)))){
   vobs[i]=-1;
   for(int k=0;k<K;k++)for(int j=i;j<T;j+=S)obs[k][j]=-1;
  }
 }
}
struct Edge{int a,b;double d;int n=0,k=0;vector<int> r;int tries=0;};
vector<Edge> edges;
int roots[2000];int root(int i){return i==roots[i]?i:roots[i]=root(roots[i]);}
void mst(){
 for(int i=0;i<P.size();i++)roots[i]=i;
 for(auto &e:nets){
  auto &ids=e.second;vector<Edge>cand;
  if(P[ids[0]].pl){
   for(int a:ids)if(P[a].l!=3)edges.push_back({a,-1,1.4});
   continue;
  }
  for(int a:ids)for(int b:ids)if(a<b){
   double len=dist(P[a].i,P[b].i)+((P[a].l&P[b].l)?0:2);
   if(e.first==1&&len>25){
    auto test=[&](string f,string g){return (P[a].ref==f&&P[b].ref==g)||(P[b].ref==f&&P[a].ref==g);};
    if(test("U4","U9")||test("Q1","J1"))len-=20;
   }
   cand.push_back({a,b,len});
  }
  sort(cand.begin(),cand.end(),[](auto a,auto b){return a.d<b.d;});
  for(auto v:cand)if(root(v.a)!=root(v.b)){
   roots[root(v.a)]=root(v.b); edges.push_back(v);
  }
 }
 stable_sort(edges.begin(),edges.end(),[](auto a,auto b){return a.d<b.d;});
}
struct Node{int i,g,f;bool operator<(const Node &q)const{return f==q.f?g<q.g:f>q.f;}};
int cost[T],prevv[T];
int steps[8]={1,W+1,W,W-1,-1,-W-1,-W,1-W};
vector<int>seen;
bool legal(short x,int n){return x==0||x==n;}
int oct(int i,int j){int x=abs(X(i)-X(j)),y=abs(Y(i)-Y(j));return max(x,y)*10+min(x,y)*4;}
vector<int> path;
long long expanded=0;
int gd[T];
bool search(Edge e,int k,int limit,int viaCost=560){
 auto &a=P[e.a];bool plane=e.b<0;
 int n=a.n,s=a.i,t=plane?s:P[e.b].i;
 auto block=obs[k];
 for(int i:seen)cost[i]=0;seen.clear();
 priority_queue<Node>q;
 int lm=plane?0:(P[e.b].l==3?15:P[e.b].l);
 auto push=[&](int i,int g,int par){
  if(cost[i]&&cost[i]<=g)return;
  if(!cost[i])seen.push_back(i);
  cost[i]=g;prevv[i]=par;
  int h=plane?0:oct(i,t)*155/100+((lm>>Z(i)&1)?0:viaCost*125/100);
  q.push({i,g,g+h});
 };
 if(a.l==3){for(int i=s;i<T;i+=S)push(i,1,-1);}
 else push(s,1,-1);
 int goal=-1,best=100000000;
 while(!q.empty()&&seen.size()<limit){
  Node u=q.top(); q.pop();
  int i=u.i,g=u.g;if(cost[i]!=g)continue;
  expanded++;
  int v=i%S,z=Z(i);
  if(g>=best)break;
  int merit=ground[i]==n?g+gd[i]/3:(vobs[v]==0?g+viaCost:100000000);
  if(merit<best){best=merit;goal=i;}
  int last=i-prevv[i];
  for(int m=0;m<8;m++){
   int j=i+steps[m];
   if(!legal(block[j],n))continue;
   int ng=g+10+4*(m%2);
   if(cost[j]&&cost[j]<=ng)continue;
   if(prevv[i]>=0&&last!=steps[m]&&abs(last)<S)ng+=30;
   if(z==3)ng+=1;
   push(j,ng,i);
  }
  if(!plane&&vobs[v]==0){
   for(int j=v;j<T;j+=S)if(j!=i&&(!a.lt||Z(j)!=2))
    push(j,g+viaCost,i);
  }
 }
 if(goal!=-1){
  path.clear();int ad=0;
  if(ground[goal]!=n){path.push_back(goal%S+2*S);for(int j=goal%S;j<T;j+=S)gd[j]=0;}
  else ad=gd[goal];
  for(int i=goal;i>=0;i=prevv[i]){
   if(ground[i]!=n)gd[i]=ad;
   path.push_back(i);ad+=14;
  }
  return true;
 }
 return false;
}
ofstream out("routes.txt");
void add(Edge e,int k){
 auto &a=P[e.a];int n=a.n; double w=min(widths[k],a.tw);
 auto write=[&](int i,int j,int l){
  out<<n<<" "<<l<<" "<<mmx(i)<<" "<<mmy(i)<<" "<<mmx(j)<<" "<<mmy(j)<<" "<<w<<"\n";
 };
 for(int m=0;m<path.size();m++){
  int i=path[m];
  if(!a.pl)continue;if(gd[i]<615)ground[i]=n;
  if(m==0)continue;
  int j=path[m-1];
  if(Z(i)!=Z(j)){
   write(i,i,-1);
   box(mmx(i),mmy(i),.45,.45,.225,63,n,.126,true);
   if(a.pl)for(int b=i%S;b<T;b+=S)ground[b]=n;
  }
 }
 for(int m=1;m<path.size();){
  int i=path[m-1],delta=path[m]-i;
  if(abs(delta)>=S){m++;continue;}
  while(m+1<path.size()&&path[m+1]-path[m]==delta)m++;
  write(i,path[m],Z(i));
  if(a.pl)for(int b=i;;b+=delta){
   box(mmx(b),mmy(b),w,w,w/2,1<<Z(i),n,.13,false);
   if(b==path[m])break;
  }
  m++;
 }
}
