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
double x(int p){return 59+X(p)*step;}
double y(int p){return 99+Y(p)*step;}
int id(double a,double b){return lround((a-59)/step)+W*lround((b-99)/step);}
struct Pad{
 int n;double a,b;int z;double w,h;int oval;double drill,clr,angle;string ref;
 int pt(){return id(a,b)+(z==1?S:0);}
};
vector<Pad>P;
map<int,vector<int>> nets;
int tr[N],via[S],g[N],pa[N];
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
 if(dc<p.clr+.077 || (p.drill&&dh<.326))
 for(int z=0;z<3;z++)if(z==p.z||p.z==3)mark(tr[u+S*z],n);
 if(dc<.2286+max(.153,p.clr)+.001 ||(p.drill&&dh<.484))mark(via[u],n);
 if(dc<.23||(p.drill&&dh<.385))via[u]=-1;
 }
 }
 for(int u=0;u<S;u++){
 double a=x(u),b=y(u);
 if(a<(b>155?61.5:60.5)||a>178||b<100.5||b>174.5||hypot(max(0.,abs(a-120)-56),max(0.,abs(b-137.5)-33.5))>3.48){
 tr[u]=tr[u+S]=tr[u+2*S]=via[u]=-1;
 }
 if((a<65.55&&abs(b-161)<2.5)||(a>174.45&&min(abs(b-145),abs(b-163))<2.5))via[u]=tr[u+2*S]=-1;
 }
}
void commit(vector<int> path,int n,ofstream& out){
 int last=-1;
 for(int k=0;k<path.size();k++){
 int p=path[k],z=p/S,u=p%S;
 bool v=k&&path[k-1]%S==u;
 for(int i=-7;i<=7;i++)for(int j=-7;j<=7;j++){
 double d=hypot(i,j)*step;int a=u+i+W*j;
 if(d<.26)mark(tr[a+S*z],n);
 if(d<.451)mark(via[a],n);
 if(v){
 if(d<.451)for(int l=0;l<3;l++)mark(tr[a+S*l],n);
 if(d<.62)mark(via[a],n);
 if(d<.51)via[a]=-1;
 }
 }
 if(k==0||k+1==path.size()||path[k+1]-p!=p-path[k-1]){
 if(last>=0)out<<n<<" "<<(v?3:z)<<" "<<x(last)<<" "<<y(last)<<" "<<x(p)<<" "<<y(p)<<"\n";
 last=p;
 }
 }
}
struct Node{int f,d,p;bool operator<(const Node&b)const{return f>b.f;}};
vector<int> route(int A,int B){
 Pad a=P[A],b=P[B<0?A:B];int n=a.n,t=b.pt();
 vector<int> touched,path;
 priority_queue<Node> q;
 auto add=[&](int p,int d,int parent){
 if(g[p]&&g[p]<=d)return;
 if(!g[p])touched.push_back(p);
 pa[p]=parent;g[p]=d;
 int dx=abs(X(t)-X(p)),dy=abs(Y(t)-Y(p));
 int h=B<0?0:13*max(dx,dy)+5*min(dx,dy)+((p/S!=t/S&&b.z!=3)?330:0);
 q.push({d+h,d,p});
 };
 for(int z=0;z<3;z++)if(z==a.z||a.z==3)add(a.pt()%S+z*S,1,-1);
 int off[]={1,W,-1,-W,1+W,1-W,-1+W,-1-W};
 while(q.size()&&touched.size()<(B<0?2000:80000)){
 auto [f,d,p]=q.top();q.pop();if(g[p]!=d)continue;
 int u=p%S;
 if(B<0?(!via[u]||via[u]==n):(p==t||(b.z==3&&u==t%S))){
 if(B<0)path.push_back(u+S);
 for(;p!=-1;p=pa[p])path.push_back(p);
 break;
 }
 for(int i=0;i<8;i++){
 int v=p+off[i];if(tr[v]&&tr[v]!=n)continue;
 add(v,d+(i<4?10:14)+(pa[p]>=0&&p-pa[p]!=off[i]?24:0)+(p>=2*S?4:0),p);
 }
 if(B>=0&&(!via[u]||via[u]==n))for(int z=0;z<3;z++)if(z!=p/S)add(u+S*z,d+370,p);
 }
 for(int p:touched)g[p]=0;
 return path;
}
int main(){
 setup();vector<tuple<double,int,int>> tasks;
 for(auto [n,L]:nets){
 if(n==192){for(int i:L)if(P[i].z!=3)tasks.push_back({2,i,-1});continue;}
 vector<int> done{L.back()};L.pop_back();
 while(L.size()){
 double d=1e5;int ii=0,jj=0;
 for(int i:L)for(int j:done){
 double t=hypot(P[i].a-P[j].a,P[i].b-P[j].b);if(t<d)d=t,ii=i,jj=j;}
 tasks.push_back({d,ii,jj});
 L.erase(find(L.begin(),L.end(),ii));done.push_back(ii);
 }
 }
 sort(tasks.begin(),tasks.end());
 ofstream out("r0");int ok=0;
 for(auto [d,i,j]:tasks){
 auto path=route(i,j);if(path.empty()){cerr<<P[i].n<<" "<<P[i].ref<<" "<<(j<0?"GND":P[j].ref)<<endl;continue;}
 commit(path,P[i].n,out);ok++;
 }
 cout<<ok<<"/"<<tasks.size()<<endl;
}
