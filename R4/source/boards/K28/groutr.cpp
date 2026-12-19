#include <algorithm>
#include <vector>
#include <cmath>
#include <queue>
#include <cstdio>
#include <string>
#include <fstream>
#include <sstream>
#include <ctime>
#include <random>
#include <numeric>
#include <tuple>
#include <set>
#include <cassert>
using namespace std;
constexpr double S=.1016,X=101.6,Y=25.4;
constexpr int W=3001,H=3251,B=W*H,N=4*B;
int x(int p){return p%W;}
int y(int p){return p%B/W;}
int z(int p){return p/B;}
double xx(int p){return X+x(p)*S;}
double yy(int p){return Y+y(p)*S;}
double sec(){return .001*clock();}
int dist(int a,int b){
 int u=abs(x(a)-x(b)),v=abs(y(a)-y(b));
 return max(u,v)*10+min(u,v)*4;
}
struct Pad{int n,p,m;double a,b,w,h,r,d;string name,ref,num;};
vector<Pad>P;
vector<int> nets[1000],edges[1000];
bool supply(int n){
 switch(n){case 1:case 2:case 84:case 85:case 205:case 244:case 300:case 747:case 230:case 508:case 604:case 400:return true;default:return false;}
}
bool clk(int n){
 switch(n){case 44:case 139:case 140:case 199:case 303:case 532:return true;default:return false;}
}
using Path=vector<int>;
struct Edge{int a,b,d,n;Path r;int width=200;int trials=0;};
vector<Edge>E;
int first;
void init(){
 ifstream f("pads.txt");string l;
 while(getline(f,l)){
 istringstream i(l);Pad t;
 i>>t.n>>t.a>>t.b>>t.w>>t.h>>t.r>>t.d>>t.m>>t.ref>>t.num>>t.name;
 t.p=lround((t.a-X)/S)+W*lround((t.b-Y)/S);
 nets[t.n].push_back(P.size());P.push_back(t);
 }
 for(int n=1;n<1000;n++){
 auto s=nets[n];if(s.empty())continue;
 if(n<=2){for(int a:s)if(P[a].m!=15)E.push_back({a,-1,0,n});continue;}
 vector<int> q={s.back()};s.pop_back();
 while(s.size()){
 Edge e={0,0,10000000,n};
 for(int a:q)for(int b:s){int d=dist(P[a].p,P[b].p);if(d<e.d)e={a,b,d,n};}
 q.push_back(e.b);s.erase(find(s.begin(),s.end(),e.b));E.push_back(e);
 }
 }
 stable_sort(E.begin(),E.end(),[](auto&a,auto&b){
 auto key=[](const Edge&e){return supply(e.n)?e.d:1000000+(clk(e.n)?e.d/8:e.d);};
 return key(a)<key(b);});
 int sum=0;
 for(int i=0;i<E.size();i++){edges[E[i].n].push_back(i);if(supply(E[i].n))first=i+1;sum+=E[i].d;}
 fprintf(stderr,"MST %.1f %d power %d edges\n",sum*S/10,first,(int)E.size());
}
constexpr int V=510;
constexpr int delta[]={1,W+1,W,W-1,-1,-W-1,-W,1-W};
struct Cell{short pad;short cnt;unsigned short hist;short flag;};
Cell C[N],T[B];
int D[N],prevp[N];
inline void add(short& a,int n){if(!a)a=n;else if(a!=n)a=-1;}
inline bool block(short a,int n){return a&&a!=n;}
void pads(int width){
 for(auto&t:P){
 int n=t.n?t.n:-1;
 for(int j=max(0,y(t.p)-int(13+t.h/2/S));j<=min(H-1,y(t.p)+int(13+t.h/2/S));++j)
 for(int k=max(0,x(t.p)-int(13+t.w/2/S));k<=min(W-1,x(t.p)+int(13+t.w/2/S));++k){
 int p=j*W+k;
 double a=max(0.,abs(xx(p)-t.a)-t.w/2+t.r),b=max(0.,abs(yy(p)-t.b)-t.h/2+t.r);
 double dis=sqrt(a*a+b*b)-t.r;
 if(dis<.459)T[p].pad=-1;
 if(dis<.211+width*.0005)for(int l=0;l<4;l++)if(t.m>>l&1)add(C[p+l*B].pad,n);
 }
 }
}
template<class F> void visit(const Edge&e,F f){
 int last=-1;
 if(e.b<0&&e.r.size())f(e.r[0]%B,true);
 for(int p:e.r){
 if(last>=0&&z(last)!=z(p))f(p%B,true);
 else f(p,false);
 last=p;
 }
}
struct Stamp{
 vector<int> tt,tv,vt,vv;
 Stamp(int w=200,int current=200){
 for(int j=-10;j<=10;++j)for(int k=-10;k<=10;k++){
 int d=j*W+k;double r=hypot(j,k)*S;
 if(r<.207+(w+current)*.0005)tt.push_back(d);
 if(r<.206+(w+V)*.0005)tv.push_back(d);
 if(r<.206+(current+V)*.0005)vt.push_back(d);
 if(r<.201+V*.001)vv.push_back(d);
 }
 }
};
Stamp stencil;
void fix(const Edge&e,int width){
 Stamp s(e.width,width);
 visit(e,[&](int p,bool via){
 if(via){
 for(int d:s.vv)T[p+d].pad=-1;
 for(int d:s.vt)for(int j=0;j<4;j++)add(C[p+d+j*B].pad,e.n);
 }else{
 for(int d:s.tv)T[p%B+d].pad=-1;
 for(int d:s.tt)add(C[p+d].pad,e.n);
 }
 });
}
void setup(int width){
 memset(C,0,sizeof(C));memset(T,0,sizeof(T));pads(width);
 for(int i=0;i<first;i++)if(!E[i].r.empty())fix(E[i],width);
}
void paint(const Edge&e,int sign){
 visit(e,[&](int p,bool via){
 if(via){
 for(int d:stencil.vv)T[p+d].cnt+=sign;
 for(int d:stencil.vt)for(int j=0;j<4;j++)C[p+d+j*B].cnt+=sign;
 }else{
 for(int d:stencil.tv)T[p%B+d].cnt+=sign;
 for(int d:stencil.tt)C[p+d].cnt+=sign;
 }
 });
}
void own(int n,int sign){
 for(int i:edges[n])if(i>=first&&E[i].r.size()){
 paint(E[i],-sign);
 visit(E[i],[&](int p,bool via){
 if(via)for(int d:stencil.vv)T[p+d].flag+=sign;
 else C[p].flag+=sign;
 });
 }
}
struct Q{int f,g,p;bool operator<(const Q&t)const{return f>t.f;}};
struct Settings{
 int lim=75000,weight=19,bend=35,vc=580,pen=0,vert=4,in2=6,in1=10;
 bool rev=false;
};
vector<int> seen;
long long work=0;
struct Bucket{
 static constexpr int MAX=200000;
 vector<Q> v[MAX];int cur=MAX,hi=0;
 void clear(){for(int i=cur;i<=hi;i++)v[i].clear();cur=MAX;hi=0;}
 bool empty(){while(cur<=hi&&v[cur].empty())++cur;return cur>hi;}
 void push(Q a){int i=min(MAX-1,a.f);v[i].push_back(a);cur=min(cur,i);hi=max(hi,i);}
 Q top(){return v[cur].back();}
 void pop(){v[cur].pop_back();}
}q;
Path route(Edge&e,Settings s){
 bool power=e.b<0;
 auto&a=P[s.rev?e.b:e.a];auto&b=P[power?e.a:s.rev?e.a:e.b];int n=e.n;
 for(int p:seen)D[p]=0;seen.clear();
 q.clear();
 auto push=[&](int p,int g,int prev){
 if(D[p]&&D[p]<=g)return;
 if(!D[p])seen.push_back(p);
 D[p]=g;prevp[p]=prev;
 int h=power?0:dist(p,b.p)*s.weight/10+((b.m>>z(p)&1)?0:s.vc);
 q.push({h+g,g,p});
 };
 for(int l=0;l<4;l++)if(a.m>>l&1)if(l!=3||s.in1<100)push(a.p+l*B,1+(l==3?500:l==2?180:0),-1);
 while(!q.empty()&&s.lim--){
 auto [f,g,p]=q.top();q.pop();if(g!=D[p])continue;work++;D[p]=-1;
 int layer=z(p);
 if(power?!T[p%B].pad:(p%B==b.p&&(b.m>>layer&1))){
 Path r;while(p!=-1){r.push_back(p);p=prevp[p];}
 if(s.rev)reverse(r.begin(),r.end());
 return r;}
 int prev=prevp[p],dir=prev==-1?0:p-prev;
 for(int i=0;i<8;++i){
 int u=p+delta[i];auto& c=C[u];if(block(c.pad,n)||(!s.pen&&c.cnt))continue;
 if(x(u)<10||x(u)>W-11||y(u)<10||y(u)>H-11)continue;
 int ng=g+10+(i%2)*4+(dir&&abs(dir)<B&&dir!=delta[i]?s.bend:0);
 if(!power){
 ng+=(layer==0?(i%4==2?s.vert:0):layer==1?(i%4==0?s.vert:0):0)+(layer==2?s.in2:layer==3?s.in1:0);
 if(c.flag)ng=g+4;
 if(s.pen)ng+=c.hist+(c.cnt?s.pen:0);
 }
 push(u,ng,p);
 }
 if(!power){
 auto& t=T[p%B];
 if(!t.pad&&!t.flag&&(!t.cnt||s.pen)){
 int ng=g+s.vc+(s.pen?t.hist+(t.cnt?s.pen*7:0):0);
 for(int j=0;j<4;j++)if(j!=layer&&(j!=3||s.in1<100))
 push(p%B+j*B,ng+(j==3?s.in1*30:j==2?s.in2*30:0),p);
 }
 }
 }
 return {};
}
void fixed(){
 Settings s;s.weight=22;s.vc=950;s.in1=100;s.in2=13;s.lim=350000;
 for(int w:{450,350,250,200}){
 setup(w);int k=0;
 for(int i=0;i<first;i++){
 auto&e=E[i];if(!e.r.empty())continue;
 if(e.n<=2&&w>350)continue;
 if(e.n>2&&w>350&&e.n!=84&&e.n!=85&&e.n!=205)continue;
 s.rev=w==350&&e.n>2;s.weight=w==450?21:27;e.width=w;e.r=route(e,s);
 if(e.r.size()){fix(e,w);k++;}
 }
 fprintf(stderr,"fixed %d x %d %.2f\n",w,k,sec());
 }
 for(int i=0;i<first;i++)if(E[i].r.empty())fprintf(stderr,"power failed %d %d\n",i,E[i].n);
}
FILE* out;
void putvia(int p,int n){
 fprintf(out," (via (at %.6f %.6f) (size 0.510) (drill 0.3) (layers F.Cu B.Cu) (net %d))\n",xx(p),yy(p),n);
}
void emit(const Edge&e){
 auto&r=e.r;int n=e.n;
 if(r.empty())return;
 if(e.b<0)putvia(r[0],n);
 for(int i=1;i<r.size();){
 int p=r[i-1],d=r[i]-p;
 if(abs(d)>=B){putvia(p,n);i++;continue;}
 while(i+1<r.size()&&r[i+1]-r[i]==d)i++;
 int u=r[i++];
 fprintf(out," (segment (start %.6f %.6f) (end %.6f %.6f) (width %.3f) (layer %s.Cu) (net %d))\n",xx(p),yy(p),xx(u),yy(u),e.width*.001,z(p)==0?"F":z(p)==1?"B":z(p)==2?"In2":"In1",n);
 }
}
void save(string name){
 ofstream f(name+".dat");
 out=fopen((name+".txt").c_str(),"w");
 double len[4]={};int vias=0,bends=0,k=0;
 for(auto&e:E){
 if(e.r.empty())k++;
 f<<e.a<<" "<<e.b<<" "<<e.n<<" "<<e.width<<" "<<e.r.size();
 int last=-1,dir=0;
 if(e.b<0)vias++;
 for(int p:e.r){
 f<<" "<<p;
 if(last>=0){
 if(z(last)!=z(p))vias++,dir=0;
 else{len[z(p)]+=S*hypot(x(last)-x(p),y(last)-y(p));if(dir&&dir!=p-last)bends++;dir=p-last;}
 }
 last=p;
 }
 f<<"\n";emit(e);
 }
 fclose(out);
 fprintf(stderr,"%s missing %d vias %d bends %d len %.1f %.1f %.1f %.1f work %.1fM time %.2f\n",name.c_str(),k,vias,bends,len[0],len[1],len[2],len[3],work*1e-6,sec());
}
void load(string name){
 ifstream f(name+".dat");
 for(auto&e:E){
 int k;f>>e.a>>e.b>>e.n>>e.width>>k;assert(f);e.r.resize(k);
 for(auto&p:e.r)f>>p;
 }
 setup(200);
 for(int i=first;i<E.size();i++)paint(E[i],1);
}
void greedy(Settings s){
 fixed();
 int k=0;
 for(int i=first;i<E.size();i++){
 auto&e=E[i];
 own(e.n,1);
 auto t=s;
 if(e.d>4500)t.weight+=2;
 if(clk(e.n))t.weight=15,t.vc=900,t.in1=24,t.in2=15,t.lim=200000;
 auto rr=route(e,t);
 own(e.n,-1);e.r=move(rr);paint(e,1);
 if(e.r.empty())++k;
 if(i%200==0)fprintf(stderr,"greedy %d missing %d %.2f\n",i,k,sec());
 }
}
#ifndef INCLUDE
int main(){
 init();greedy({130000,20,36,640,0,5,6,11});save("g2");
}
#endif
