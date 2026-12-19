#include <algorithm>
#include <vector>
#include <cmath>
#include <queue>
#include <cstdio>
#include <string>
#include <fstream>
#include <sstream>
#include <ctime>
using namespace std;
constexpr double S=.1016,X=101.6,Y=25.4;
constexpr int W=3001,H=3251,B=W*H;
int x(int p){return p%W;}
int y(int p){return p%B/W;}
int z(int p){return p/B;}
double xx(int p){return X+x(p)*S;}
double yy(int p){return Y+y(p)*S;}
struct Pad{int n,p,m;double a,b,w,h,r,d;string name;};
vector<Pad>P;
vector<int> nets[1000];
short occ[4*B],via[B];
void add(short& a,int n){if(!a)a=n;else if(a!=n)a=-1;}
void init(){
 ifstream f("pads.txt");string l;
 while(getline(f,l)){
 istringstream i(l);Pad t;string s;
 i>>t.n>>t.a>>t.b>>t.w>>t.h>>t.r>>t.d>>t.m>>s>>s>>t.name;
 t.p=lround((t.a-X)/S)+W*lround((t.b-Y)/S);
 int n=t.n?t.n:-1;
 for(int j=max(0,y(t.p)-int(11+t.h/2/S));j<=min(H-1,y(t.p)+int(11+t.h/2/S));++j)
 for(int k=max(0,x(t.p)-int(11+t.w/2/S));k<=min(W-1,x(t.p)+int(11+t.w/2/S));++k){
 int p=j*W+k;
 double a=max(0.,abs(xx(p)-t.a)-t.w/2+t.r),b=max(0.,abs(yy(p)-t.b)-t.h/2+t.r);
 double dis=sqrt(a*a+b*b)-t.r;
 if(dis<.462)via[p]=-1;
 if(dis<.311){
 if(t.m&1)add(occ[p],n);
 if(t.m==15) add(occ[p+2*B],n),add(occ[p+3*B],n);if(t.m&2)add(occ[p+B],n);}
 }
 nets[t.n].push_back(P.size());P.push_back(t);
 }
}
struct Edge{int a,b,d;bool operator<(const Edge&e)const{return d<e.d;}};
vector<Edge>E;
int dist(int a,int b){
 int u=abs(x(a)-x(b)),v=abs(y(a)-y(b));
 return max(u,v)*10+min(u,v)*4;
}
void mst(){
 for(int n=1;n<1000;n++){
 auto s=nets[n];if(s.empty())continue;
 if(n<=2){for(int a:s)if(P[a].m!=15)E.push_back({a,-1,0});continue;}
 vector<int> q={s.back()};s.pop_back();
 while(s.size()){
 Edge e={0,0,10000000};
 for(int a:q)for(int b:s){int d=dist(P[a].p,P[b].p);if(d<e.d)e={a,b,d};}
 q.push_back(e.b);s.erase(find(s.begin(),s.end(),e.b));E.push_back(e);
 }
 }
 stable_sort(E.begin(),E.end());
}
int delta[]={1,W+1,W,W-1,-1,-W-1,-W,1-W};
struct Q{int f,g,p;bool operator<(const Q&t)const{return f>t.f;}};
int D[4*B],pre[4*B];
vector<int> seen;
vector<int> route(Edge e){
 Pad a=P[e.a],b=e.b<0?a:P[e.b];int n=a.n;bool power=e.b<0;
 for(int p:seen)D[p]=0;seen.clear();
 priority_queue<Q> q;
 auto push=[&](int p,int g,int prev){
 if(D[p]&&D[p]<=g)return;
 if(!D[p])seen.push_back(p);
 D[p]=g;pre[p]=prev;
 int h=power?0:dist(p,b.p)*24/10+((b.m>>z(p)&1)?0:410);
 q.push({h+g,g,p});
 };
 for(int l=0;l<4;l++)if(a.m>>l&1)push(a.p+l*B,1,-1);
 int lim=power?4000:500000;
 while(!q.empty()&&lim--){
 auto [f,g,p]=q.top();q.pop();if(g!=D[p])continue;
 if(power?!via[p%B]:(p%B==b.p&&(b.m>>z(p)&1))){
 vector<int> r;while(p!=-1){r.push_back(p);p=pre[p];}return r;}
 int prev=pre[p];
 for(int i=0;i<8;++i){
 int u=p+delta[i];if(occ[u]&&occ[u]!=n)continue;
 if(x(u)<8||x(u)>W-9||y(u)<8||y(u)>H-9)continue;
 int ng=g+10+(i%2)*4+(prev>=0&&p-prev!=delta[i]?24:0);
 if(!power)ng+=(z(p)%2?(i%4==2?8:0):(i%4==0?8:0))+(z(p)==2?5:z(p)==3?11:0);
 push(u,ng,p);
 }
 if(!power&&!via[p%B])for(int j=0;j<4;j++)if(j!=z(p))push(p%B+j*B,g+370+(j>=2?200:0),p);
 }
 return {};
}
FILE* out;
void stamp(int p,int n,bool v){
 int l=v?7:5;
 for(int j=-l;j<=l;j++)for(int k=-l;k<=l;k++){
 int u=p+j*W+k; double r=hypot(j,k)*S;
 if(r<(v?.721:.568))via[u%B]=-1;
 if(v){if(r<.568)for(int b=0;b<4;b++)add(occ[u%B+b*B],n);}
 else if(r<.408)add(occ[u],n);
 }
}
void putvia(int p,int n){
 stamp(p,n,true);
 fprintf(out," (via (at %.6f %.6f) (size 0.52) (drill 0.3) (layers F.Cu B.Cu) (net %d))\n",xx(p),yy(p),n);
}
void emit(vector<int>&r,int n){
 if(n<=2)putvia(r[0],n);
 for(int p:r)stamp(p,n,false);
 for(int i=1;i<r.size();){
 int p=r[i-1],d=r[i]-p;
 if(abs(d)>=B){putvia(p,n);i++;continue;}
 while(i+1<r.size()&&r[i+1]-r[i]==d)i++;
 int u=r[i++];
 fprintf(out," (segment (start %.6f %.6f) (end %.6f %.6f) (width 0.2) (layer %s.Cu) (net %d))\n",xx(p),yy(p),xx(u),yy(u),z(p)==0?"F":z(p)==1?"B":z(p)==2?"In2":"In1",n);
 }
}
int main(){
 init();mst();int a=0,b=0;out=fopen("tracks.txt","w");
 for(auto e:E){
 auto r=route(e);if(r.size())emit(r,P[e.a].n),a++;
 if(++b%200==0)fprintf(stderr,"%d/%d %.2f\n",a,b,clock()*.001);
 }
 fclose(out);fprintf(stderr,"%d/%d %.2f\n",a,b,clock()*.001);
}

