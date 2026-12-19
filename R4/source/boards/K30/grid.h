#define _CRT_SECURE_NO_WARNINGS
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <queue>
#include <random>
#include <ctime>
#include <string>
#include <vector>
#include <numeric>
#include <cassert>
#include <unordered_map>
#include <unordered_set>
using namespace std;
constexpr int W=1232,H=1752,S=W*H,N=S*4;
constexpr double g=.2;
int X(int p){return p%W-W/2;}
int Y(int p){return p%S/W-H/2;}
int id(int x,int y){return (y+H/2)*W+x+W/2;}
int inc[]={1,W+1,W,W-1,-1,-W-1,-W,1-W};
struct Pad{
 int n;double x,y,w,h;int s;double d;int l;double b,c;int t;
 int kind,gx,gy;double u,v; int p;
};
vector<Pad>A;vector<int> grp[1000];string names[1000];
struct Cell{short fixed,occ,own,hist;};
Cell T[N],V[S];
void add(short &b,int n){if(!b)b=n;else if(b!=n)b=-1;}
bool pass(Cell &b,int n){return !b.fixed||b.fixed==n;}
void init(){
 FILE*f=fopen("geo.txt","r");Pad a;
 while(fscanf(f,"%d%lf%lf%lf%lf%d%lf%d%lf%lf%d%d%d%d%lf%lf",&a.n,&a.x,&a.y,&a.w,&a.h,&a.s,&a.d,&a.l,&a.b,&a.c,&a.t,&a.kind,&a.gx,&a.gy,&a.u,&a.v)==16){
 int x=round(a.x/g),y=round(a.y/g);a.p=id(a.gx,a.gy);
 A.push_back(a);
 int n=a.n?a.n:-1;
 int rx=int(max(a.w,a.b)/g/2+6),ry=int(max(a.h,a.c)/g/2+6);
 for(int i=-rx;i<=rx;i++)for(int j=-ry;j<=ry;j++){
 double dx=abs((x+i)*g-a.x),dy=abs((y+j)*g-a.y);
 double r=hypot(dx,dy);
 int p=id(x+i,y+j);if(p<0||p>=S)continue;
 for(int l=0;l<4;l++)if(a.l>>l&1){
 double w=(l==1?a.b:a.w)*.5,h=(l==1?a.c:a.h)*.5;bool rect=(l==1?a.t:a.s);
 double d=rect?hypot(max(0.,dx-w),max(0.,dy-h)):r-w;
 // Include the sagitta of a 45 degree grid step; keep straight slots available.
 double margin=rect?((dx<=w-.145||dy<=h-.145)?.30002:.332):sqrt((w+.3)*(w+.3)+.02001)-w;
 if(d<margin || (a.d&&r<sqrt(pow(a.d/2+.35,2)+.02001)))add(T[p+l*S].fixed,n);
 if(d<.45-1e-7 || (a.d&&r<a.d/2+.4))add(V[p].fixed,d<.32?-1:n);
 }
 }
 }
 fclose(f);
 for(int k=0;k<A.size();k++){
 auto&a=A[k]; if(a.kind!=2)continue;
 double dx=a.gx*g-a.u,dy=a.gy*g-a.v;
 for(int i=-14;i<=14;i++)for(int j=-14;j<=14;j++){
 int p=a.p+i+j*W;
 double x=X(p)*g-a.u,y=Y(p)*g-a.v;
 double t=clamp((x*dx+y*dy)/(dx*dx+dy*dy+1e-18),0.,1.);
 double d=hypot(x-t*dx,y-t*dy);
 if(d<((k==1216||k==2211)?.49:.42427))add(T[p].fixed,a.n);
 if(d<((k==1216||k==2211)?.62:.55))add(V[p].fixed,d<.33?-1:a.n);
 }
 }
 for(int k=0;k<A.size();k++){
 auto&a=A[k];if(!a.d)a.l=1;if(!a.kind)continue;
 bool ok=false;
 for(int l=0;l<4;l++)if((a.l>>l&1)&&pass(T[a.p+l*S],a.n))ok=true;
 if(!ok&&a.kind==1){
 double best=1e9;int opt=-1;
 for(int i=-15;i<=15;i++)for(int j=-15;j<=15;j++){
 int r=a.p+i+j*W;if(!pass(T[r],a.n))continue;
 double dx=abs(X(r)*g-a.x),dy=abs(Y(r)*g-a.y);
 if(dx>a.w/2-.05||dy>a.h/2-.05)continue;
 double q=hypot(dx,dy);if(q<best)best=q,opt=r;
 }
 if(opt>=0){a.p=opt;a.gx=X(opt);a.gy=Y(opt);ok=true;}
 }
 if(!ok){printf("bad pad %d\n",k);a.kind=0;}
 else grp[a.n].push_back(k);
 }
 f=fopen("names.txt","r");char buf[256];int i=0;while(fgets(buf,256,f))names[i++]=string(buf,strlen(buf)-1);fclose(f);
}
struct Link{
 int a,b,n;double len;vector<int>P;
 int tries=0;
 bool power()const{return n<=2;}
};
vector<Link>E;
vector<int> bynet[1000];
void links(){
 for(int n=1;n<1000;n++){
 auto v=grp[n];if(v.empty())continue;
 if(n<=2){for(int a:v)if(A[a].l==1)E.push_back({a,a,n,0});continue;}
 vector<int>tree={v.back()};v.pop_back();
 while(v.size()){
 Link e={0,0,n,1e9};
 for(int i:tree)for(int j:v){
 double d=hypot(A[i].x-A[j].x,A[i].y-A[j].y);
 if(d<e.len)e={i,j,n,d};
 }
 tree.push_back(e.b);v.erase(find(v.begin(),v.end(),e.b));E.push_back(e);
 }
 }
 stable_sort(E.begin(),E.end(),[](const Link&a,const Link&b){return a.len<b.len;});
 for(int k=0;k<E.size();k++)bynet[E[k].n].push_back(k);
}
vector<int>st,sv,vv;
void masks(){
 for(int i=-4;i<=4;i++)for(int j=-4;j<=4;j++){
 int d=i*i+j*j,o=i+j*W;
 if(d<4)st.push_back(o);if(d<8)sv.push_back(o);if(d<13)vv.push_back(o);
 }
}
template<class F,class G>void visit(const Link&e,F track,G via){
 int prev=-1;
 for(int p:e.P){
 if(p>=0)track(p);
 if(p<0||(prev>=0&&p/S!=prev/S))via(prev%S);
 prev=p;
 }
}
void mark(const Link&e,int sign){
 visit(e,[&](int p){
 for(int d:st)T[p+d].occ+=sign;
 for(int d:sv)V[p%S+d].occ+=sign;
 },[&](int p){
 for(int d:sv)for(int l=0;l<4;l++)T[p+d+l*S].occ+=sign;
 for(int d:vv)V[p+d].occ+=sign;
 });
}
void same(const Link&e,int sign){
 visit(e,[&](int p){T[p].own+=sign;},[&](int p){
 V[p].own+=sign;for(int d:sv)if(d)V[p+d].own-=sign*32;
 });
}
void removeOthers(int k,int sign){
 auto&e=E[k];if(e.power())return;
 for(int j:bynet[e.n])if(j!=k){
 mark(E[j],-sign);same(E[j],sign);
 }
}
bool conflict(const Link&e){
 bool hit=false;
 visit(e,[&](int p){if(T[p].occ)hit=true;},[&](int p){if(V[p].occ||V[p].own<0)hit=true;});
 return hit;
}
void dump(string s){
 FILE*f=fopen((s+".paths").c_str(),"w");
 for(auto&e:E){
 fprintf(f,"%d %d %d %d",e.n,e.a,e.b,int(e.P.size()));
 for(int p:e.P)fprintf(f," %d",p);
 fprintf(f,"\n");
 }fclose(f);
}
void restore(string s){
 FILE*f=fopen((s+".paths").c_str(),"r");assert(f);
 for(auto&e:E){int n,a,b,d;fscanf(f,"%d%d%d%d",&n,&a,&b,&d);assert(e.n==n&&e.a==a&&e.b==b);e.P.resize(d);for(auto&p:e.P)fscanf(f,"%d",&p);mark(e,1);}
 fclose(f);
}
double secNow(){return clock()*.001;}
void stats(){
 int miss=0,vias=0,len[4]={},cnt=0;
 for(auto&e:E){
 if(!e.P.size())miss++;
 visit(e,[&](int p){len[p/S]++;},[&](int p){vias++;});
 }
 printf("%.2fs links %d miss %d vias %d steps %d %d %d %d\n",secNow(),int(E.size()),miss,vias,len[0],len[1],len[2],len[3]);fflush(stdout);
}
