#include <algorithm>
#include <vector>
#include <cmath>
#include <iostream>
#include <fstream>
#include <queue>
#include <string>
#include <tuple>
#include <map>
using namespace std;
const int W=1220,H=770,S=W*H,N=S*3;
const double step=.1;
int X(int p){return p%W;}
int Y(int p){return p%S/W;}
double x(int p){return 59.05+X(p)*step;}
double y(int p){return 99+Y(p)*step;}
int id(double a,double b){return lround((a-59.05)/step)+W*lround((b-99)/step);}
struct Pad{
 int n;double a,b;int z;double w,h;int oval;double drill,clr,angle;string ref;
 int pt(){return id(a,b)+(z==1?S:0);}
};
vector<Pad>P;
map<int,vector<int>> nets;
int plane[S];int anchor[N];int tr[N],via[S],g[N],pa[N];
void mark(int &v,int n){if(!v)v=n;else if(v!=n)v=-1;}
void setup(){
 ifstream in("pads");Pad p;
 while(in>>p.n>>p.a>>p.b>>p.z>>p.w>>p.h>>p.oval>>p.drill>>p.clr>>p.angle>>p.ref){
 if(p.n)nets[p.n].push_back(P.size());P.push_back(p);
 int n=p.n?p.n:-1;
 double a=p.angle*acos(-1)/180,r=p.oval?min(p.w,p.h)/2:0;
 int d=ceil((hypot(p.w,p.h)*.5+1)/step);
 for(int i=-d;i<=d;i++)for(int j=-d;j<=d;j++){
 int u=p.pt()%S+i+W*j;if(u<0||u>=S)continue;
 double A=x(u)-p.a,B=y(u)-p.b;
 double dx=max(0.,abs(A*cos(a)-B*sin(a))-p.w/2+r),dy=max(0.,abs(A*sin(a)+B*cos(a))-p.h/2+r);
 double dc=hypot(dx,dy)-r,dh=hypot(A,B)-p.drill/2;
 if(dc<p.clr+.075 || (p.drill&&dh<.326))
 for(int z=0;z<3;z++)if(z==p.z||p.z==3)mark(tr[u+S*z],n);
 if(n==192 && (p.z==3||p.ref=="U4.0"||p.ref=="U17.0"||p.ref=="U18.0"||p.ref=="U19.0"||p.ref=="U21.0")&&dc<-.045){anchor[u]=1;if(p.z==3) anchor[u+S]=1;}
 if(dc<.2286+max(.153,p.clr)+.001 ||(p.drill&&dh<.484))mark(via[u],n);
 if(dc<.23||(p.drill&&dh<.385))via[u]=-1;
 }
 }
 for(int u=0;u<S;u++){
 double a=x(u),b=y(u);
 if(a<(b>155?61.5:60.5)||a>(b<139?179.35:178.48)||b<100.5||b>174.5||hypot(max(0.,abs(a-120)-56),max(0.,abs(b-137.5)-33.5))>3.48){
 tr[u]=tr[u+S]=tr[u+2*S]=via[u]=-1;
 }
 if((abs(b-112.77)<.34&&min(abs(a-146.36),abs(a-159.06))<.97)||(abs(a-84.13)<.34&&abs(b-126.74)<.97))tr[u]=-1;
 if((abs(b-112.77)<.52&&min(abs(a-146.36),abs(a-159.06))<1.16)||(abs(a-84.13)<.52&&abs(b-126.74)<1.16))via[u]=-1;
 if(a>178.08&&min(abs(b-121.625),abs(b-126.375))<.68)tr[u]=tr[u+S]=tr[u+2*S]=via[u]=-1;
 if((a<65.55&&abs(b-161)<2.5)||(a>174.45&&min(abs(b-145),abs(b-163))<2.5))via[u]=tr[u+2*S]=-1;
 }
}

void reserve(){
 ifstream zin("planes");int n,k,z;
 while(zin>>n>>k){
 vector<double>px(k),py(k);
 for(int i=0;i<k;i++)zin>>px[i]>>py[i];
 for(int u=0;u<S;u++){
 double a=x(u),b=y(u);bool inside=false;
 for(int i=0,j=k-1;i<k;j=i++){
 if((py[i]>b)!=(py[j]>b)&&a<px[i]+(b-py[i])*(px[j]-px[i])/(py[j]-py[i]))inside=!inside;
 }
 if(inside)plane[u]=n;
 double dis=hypot(a-171.90,b-124.875);
 if(dis<.455)tr[u]=tr[u+S]=tr[u+S*2]=-1;
 if(dis<.62)via[u]=-1;
 }
 }
 ifstream in("usb");
 double a,b,c,d,w;
 while(in>>n>>z>>a>>b>>c>>d>>w){
 int steps=ceil(hypot(c-a,d-b)*22);
 for(int i=0;i<=steps;i++){
 double A=a+(c-a)*i/steps,B=b+(d-b)*i/steps;
 for(int dx=-6;dx<=6;dx++)for(int dy=-6;dy<=6;dy++){
 int u=id(A,B)+dx+W*dy;
 double dis=hypot(x(u)-A,y(u)-B);
 if(dis<.204+w*.5)tr[u]=-1;
 if(dis<.383+w*.5)via[u]=-1;
 }
 }
 }
}
bool rf(int n){
 return (n>=39&&n<=41)||n==206||n==216||n==314||(n>=221&&n<=278&&n!=275&&n!=261)||(n>=295&&n<=298)||n==164||n==165||n==33||n==34;
}
#include <random>
#include <ctime>
struct Node{int f,d,p;bool operator<(const Node&b)const{return f>b.f;}};
struct Task{int n,i,j;double len;vector<int> path;int bad=1;};
vector<Task>T;
vector<int> bynet[500],kt,kv,kh,kk;
int occ[N+S],hist[N+S],ban[S];
void apply(Task& t,int v,bool hole=true){
 int prev=-1;
 for(int p:t.path){
 int u=p%S;
 for(int i:kt)occ[p+i]+=v;
 for(int i:kv)occ[N+u+i]+=v;
 if(prev==u){
 for(int i:kv){occ[u+i]+=v;occ[S+u+i]+=v;occ[S*2+u+i]+=v;}
 for(int i:kh)occ[N+u+i]+=v;
 if(hole)for(int i:kk)ban[u+i]+=v;
 }
 prev=u;
 }
}
int conflict(Task&t,bool update=false){
 int prev=-1,bad=0;
 for(int p:t.path){
 int u=p%S;
 auto test=[&](int a,int wt){
 if(!occ[a])return;
 bad++;if(update){
 hist[a]+=wt;
 for(int j:{1,-1,W,-W})hist[a+j]+=wt/3;
 }
 };
 test(p,14);
 if(prev==u)test(N+u,80);
 prev=u;
 }
 return bad;
}
int rate=15;
vector<int> route(int A,int B,int iter){
 Pad a=P[A],b=P[B<0?A:B];int n=a.n,t=b.pt();
 bool fast=rf(n);int viaPrice=fast?1600:475;
 vector<int> touched,path;
 priority_queue<Node> q;
 auto add=[&](int p,int d,int parent){
 if(g[p]&&g[p]<=d)return;
 if(!g[p])touched.push_back(p);
 pa[p]=parent;g[p]=d;
 int dx=abs(X(t)-X(p)),dy=abs(Y(t)-Y(p));
 int h=B<0?0:(iter>3?16:14)*max(dx,dy)+6*min(dx,dy)+((p/S!=t/S&&b.z!=3)?320:0);
 q.push({d+h,d,p});
 };
 for(int z=0;z<3;z++)if(z==a.z||a.z==3)add(a.pt()%S+z*S,1,-1);
 int off[]={1,W,-1,-W,1+W,1-W,-1+W,-1-W};
 int goal=0,best=100000000;
 while(q.size()&&touched.size()<(B<0?10000:(iter>4?750000:145000))){
 auto [f,d,p]=q.top();q.pop();if(g[p]!=d)continue;
 int u=p%S;
 bool can=(!via[u]||via[u]==n)&&!ban[u];
 if(B<0){
 if(d>=best)break;
 if(n==192&&anchor[p]){goal=p;break;}
 if(can&&(n==192||plane[u]==n)){
 int cost=d+120+hist[N+u]+(occ[N+u]?rate*6:0);
 if(cost<best)best=cost,goal=p;
 }
 }else if(p==t||(b.z==3&&u==t%S)){goal=p;break;}
 for(int i=0;i<8;i++){
 int v=p+off[i];if(tr[v]&&tr[v]!=n)continue;
 if(g[v]&&g[v]<=d+10)continue;
 int cost=(i<4?10:14)+(pa[p]>=0&&p-pa[p]!=off[i]?28:0)+(p>=2*S?12:0);
 if(occ[v])cost+=fast?rate*2/3:rate;
 add(v,d+cost+hist[v],p);
 }
 if(B>=0&&can)for(int z=0;z<3;z++)if(z!=p/S)add(u+S*z,d+viaPrice+hist[N+u]+(occ[N+u]?rate*6:0),p);
 }
 if(goal){
 if(B<0&&!(n==192&&anchor[goal]))path.push_back(goal%S+(goal<S?S:0));
 for(int p=goal;p!=-1;p=pa[p])path.push_back(p);
 }
 for(int p:touched)g[p]=0;
 return path;
}
void output(Task&t,ofstream&out){
 auto&path=t.path;int last=-1;
 for(int k=0;k<path.size();k++){
 int p=path[k],z=p/S,u=p%S;
 bool v=k&&path[k-1]%S==u;
 if(k==0||k+1==path.size()||path[k+1]-p!=p-path[k-1]){
 if(last>=0)out<<t.n<<" "<<(v?3:z)<<" "<<x(last)<<" "<<y(last)<<" "<<x(p)<<" "<<y(p)<<"\n";
 last=p;
 }
 }
}
void init(){
 setup();reserve();
 for(int i=-7;i<=7;i++)for(int j=-7;j<=7;j++){
 double d=hypot(i,j)*step;int a=i+W*j;
 if(d<.26)kt.push_back(a);
 if(d<.45)kv.push_back(a);
 if(d<.62)kh.push_back(a);
 if(d<.51)kk.push_back(a);
 }
 ifstream cl("clusters");
 int m,i1,i2;double len;while(cl>>m>>i1>>i2>>len)T.push_back({m,i1,i2,len});
 for(auto [n,L]:nets){
 if(n==218||n==219||n==84||n==85||n==293||n==294)continue;
 if(n==192){for(int i:L)if(P[i].ref!="U15.2"&&P[i].z!=3&&!anchor[P[i].pt()])T.push_back({n,i,-1,1.8});continue;}
 vector<int> done{L.back()};L.pop_back();
 while(L.size()){
 double d=1e5;int ii=0,jj=0;
 for(int i:L)for(int j:done){
 if(n==159&&P[j].ref=="U15.5"&&P[i].ref!="FB1.2")continue;
 double t=hypot(P[i].a-P[j].a,P[i].b-P[j].b);if(t<d)d=t,ii=i,jj=j;}
 if(P[ii].ref[0]!='U'&&P[jj].ref[0]=='U')T.push_back({n,jj,ii,d});
 else T.push_back({n,ii,jj,d});
 L.erase(find(L.begin(),L.end(),ii));done.push_back(ii);
 }
 }
 sort(T.begin(),T.end(),[](auto&a,auto&b){return a.len<b.len;});
 for(int i=0;i<T.size();i++)bynet[T[i].n].push_back(i);
}
int main(int argc,char**argv){
 init();mt19937 rng(17);int best=100000;
 vector<int> order;
 for(int i=0;i<T.size();i++)order.push_back(i);
 for(int it=0;it<atoi(argv[1]);it++){
 int fail=0,bad=0,nh=0,cnt=0;
 if(it)shuffle(order.begin(),order.end(),rng);
 rate=65+min(it*9,300);
 for(int i:order){
 auto&t=T[i];if(!t.bad)continue;
 cnt++;apply(t,-1);
 for(int j:bynet[t.n])if(j!=i)apply(T[j],-1,false);
 int a=t.i,b=t.j;if(b>=0&&it%2)swap(a,b);
 auto path=route(a,b,it);
 if(path.empty()&&b>=0)path=route(b,a,it);
 if(!path.empty())t.path=move(path);
 for(int j:bynet[t.n])if(j!=i)apply(T[j],1,false);
 apply(t,1);
 }
 for(auto& L:bynet){
 for(int j:L)apply(T[j],-1);
 for(int j:L){
 auto&t=T[j];int c=conflict(t,true);
 t.bad=c||t.path.empty();
 fail+=t.path.empty();nh+=c;bad+=t.bad;
 }
 for(int j:L)apply(T[j],1);
 }
 vector<int> removed;
 for(int i:order){
 auto&t=T[i];if(!t.bad||t.path.empty())continue;
 for(int j:bynet[t.n])if(find(removed.begin(),removed.end(),j)==removed.end())apply(T[j],-1);
 int c=conflict(t);
 for(int j:bynet[t.n])if(find(removed.begin(),removed.end(),j)==removed.end())apply(T[j],1);
 if(c){apply(t,-1);removed.push_back(i);}
 }
 int score=fail+removed.size();
 cout<<it<<" "<<clock()<<" routed "<<cnt<<" fail "<<fail<<" conflict "<<bad<<" hits "<<nh<<" missing "<<score<<endl;
 if(score<best){
 best=score;
 ofstream out(string(argv[2])+to_string(it)), log(string(argv[2])+to_string(it)+".log");
 out<<ifstream("usb").rdbuf();
 out<<"192 0 170.975 124.875 171.9 124.875 .18\n192 3 171.9 124.875 171.9 124.875\n";
 ofstream ck(string(argv[2])+to_string(it)+".paths");
 for(auto&t:T){
 ck<<t.n<<" "<<t.i<<" "<<t.j<<" "<<t.path.size();for(int p:t.path)ck<<" "<<p;ck<<'\n';
 }
 for(int i=0;i<T.size();i++){
 auto&t=T[i];if(t.path.empty()||find(removed.begin(),removed.end(),i)!=removed.end())log<<t.n<<" "<<P[t.i].ref<<" "<<(t.j<0?"GND":P[t.j].ref)<<endl;
 else output(t,out);
 }
 }
 for(int i:removed)apply(T[i],1);
 if(!score)break;
 }
}
