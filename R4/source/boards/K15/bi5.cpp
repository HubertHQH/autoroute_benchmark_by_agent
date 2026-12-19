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
ofstream out("routes");
void addvia(int i,int n){
i%=S;
out<<n<<" v "<<X(i)<<" "<<Y(i)<<"\n";
for(int y=-11;y<=11;y++)for(int x=-11;x<=11;x++){
int j=i+y*W+x;double d=hypot(x,y)*.05;
if(d<.526)mark(vi[j],n);
if(d<.401)vi[j]=-1;
if(d<.381)for(int l=0;l<L;l++)mark(tr[l*S+j],n);
}}
void addline(int a,int b,int n){
out<<n<<" "<<a/S<<" "<<X(a)<<" "<<Y(a)<<" "<<X(b)<<" "<<Y(b)<<"\n";
int s=(b%W>a%W)-(b%W<a%W)+W*((b/W>a/W)-(b/W<a/W));
for(int i=a;;i+=s){
for(int y=-8;y<=8;y++)for(int x=-8;x<=8;x++){
int j=i+y*W+x,k=x*x+y*y;
if(k<25)mark(tr[j],n);
if(k<58)mark(vi[j%S],n);
}
if(i==b)break;
}}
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
bool route(Edge e,int limit){
int n=e.a.n,a=e.a.id(),b=e.b.id();bool plane=e.length<0;
priority_queue<Node>q[2];tag+=4;
int side=0;
auto push=[&](int i,int g,int p){
if(i<0||i>=N||!ok(tr[i],n)||done[i]>=tag+2)return;
int goal=side?a:b;
int x=abs(i%W-goal%W),y=abs(i%S/W-goal%S/W);
int h=plane?0:19*max(x,y)+8*min(x,y)+(!(side?e.a:e.b).h&&goal/S!=i/S?180:0);
if(done[i]<tag||done[i]==tag+side&&dista[i]>g){
dista[i]=g;pr[i]=p;done[i]=tag+side;q[side].push({g+h,g,i});}
};
if(e.a.h){for(int l=0;l<L;l++)push(a%S+l*S,0,-1);}else push(a,0,-1);
if(!plane){side=1;
if(e.b.h){for(int l=0;l<L;l++)push(b%S+l*S,0,-1);}else push(b,0,-1);}
while(limit-->0){
if(!plane)side=1-side;

if(q[side].empty())break;
auto u=q[side].top();q[side].pop();int i=u.i;
if(done[i]>=tag+2)continue;
done[i]=tag+side+2;
int meet=-1;
auto visit=[&](int j,int cost){
if(done[j]>=tag&&((done[j]-tag)&1)!=side){meet=j;return;}
push(j,u.g+cost,i);};
for(int r=0;r<8;r++){
int j=i+D[r];visit(j,(r%2?14:10)+(pr[i]>=0&&i-pr[i]!=D[r]?32:0));}
if(!plane&&ok(vi[i%S],n))for(int l=0;l<L;l++)if(l!=i/S)visit(i%S+l*S,e.length>14?420:860);
if(plane?ok(vi[i%S],n):meet>=0){
if(!plane){
int u=i;
while(u!=-1){int t=pr[u];pr[u]=meet;meet=u;u=t;}
i=meet;}
vector<int>vias;if(plane)vias.push_back(i%S);
int t=i;
while(pr[t]!=-1){
int j=pr[t];
if(j/S!=t/S){
for(int v:vias)if(hypot(v%W-t%W,v/W-t%S/W)<8)return false;
vias.push_back(t%S);}
t=j;
}
for(int v:vias)addvia(v,n);
while(pr[i]!=-1){
int j=pr[i],s=j-i;
if(j/S==i/S){
while(pr[j]!=-1&&pr[j]-j==s)j=pr[j];
addline(i,j,n);}
i=j;
}
return true;}
}
return false;
}
int main(){init();tasks();int i=0,t=0;
for(auto e:edges){
bool good=route(e,500000);t+=good;i++;
if(!good)cerr<<"fail "<<e.a.n<<" "<<e.a.ref<<" "<<e.b.ref<<" "<<e.length<<endl;
if(i%50==0){out.flush();cerr<<clock()<<" "<<i<<" "<<t<<endl;}
}
cerr<<clock()<<" total "<<i<<" "<<t<<endl;
}
