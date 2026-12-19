#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include <algorithm>
#include <cmath>
#include <queue>
#include <ctime>
using namespace std;
const int W=1420,H=900,N=W*H;
const double S=.1;
int X(int i){return i%W;}
int Y(int i){return i%N/W;}
double xx(int i){return 13.996+S*X(i);}
double yy(int i){return 12.007+S*Y(i);}
int idx(double x,double y){return round((x-13.996)/S)+W*round((y-12.007)/S);}
int L(int i){return i/N;}
struct Pad{int n,l;double x,y,w,h,r,d,a;string ref; int i()const{return idx(x,y);}};
vector<Pad>P;
vector<int>nets[400];
bool rs(int n){return n==212||n==214||n==158||n==159;}
short cost[4*N],vc[N];short owned[N*4]; short blk[N*4],vb[N],special[4*N],vs[N];
bool plane(int n){return n==191||n==2;}
void mark(short &v,int n){if(!v||v==n)v=n;else v=-1;}
void put(Pad p,bool fixed=false,bool via=false){
 int k=p.i(),n=p.n?p.n:-1;
 int rx=ceil((p.w/2+.64)/S),ry=ceil((p.h/2+.64)/S);
 for(int y=-ry;y<=ry;y++)for(int x=-rx;x<=rx;x++){
  int j=k+x+y*W;if(j<0||j>=N)continue;
  double dx=max(0.,abs(xx(j)-p.x)-p.w/2+p.r),dy=max(0.,abs(yy(j)-p.y)-p.h/2+p.r);
  double dist=sqrt(dx*dx+dy*dy)-p.r;
  if(dist<.579){
   bool hard=(fixed&&dist<.26&&p.ref!="U1.GND")||(via&&dist<.64);
   mark(vs[j],hard?-1:n);
   if(dist<(rs(n)?.579:.529))mark(vb[j],hard?-1:n);
  }
  if(dist<.39)for(int l=0;l<4;l++)if(p.l>>l&1){
   int t=j+l*N;
   mark(special[t],n);
   if(dist<(rs(n)?.39:.338))mark(blk[t],n);
  }
 }
}
struct Task{int n,a,b;double len;};
vector<Task>tasks;
struct Item{int f,g,i;bool operator<(const Item& b)const{return f>b.f||(f==b.f&&g<b.g);}};
struct State{int g,par,t;};
State st[4*N];int it;
int dirs[]={1,-1,W,-W,W+1,W-1,-W+1,-W-1};
ofstream out("fourth.txt");
int nv=0,ok=0;
bool route(Task task,int trial=0){
 int n=task.n;bool pl=plane(n);auto A=P[task.a],B=P[task.b];int b=B.i();
 if((min(A.w,A.h)>min(B.w,B.h))!=(trial==1))swap(A,B),b=B.i();
 short *bl=rs(n)?special:blk,*vbl=rs(n)?vs:vb;
 auto h=[&](int i){
 if(pl)return 0;
 int x=abs(X(i)-X(b)),y=abs(Y(i)-Y(b));return (max(x,y)*(trial?21:13)+min(x,y)*(trial?9:6))+((B.l>>L(i)&1)?0:330);
 };
 if(B.l!=15&&bl[b+(B.l==1?0:3)*N]&&bl[b+(B.l==1?0:3)*N]!=n) {cout<<"blocked "; return false;}
 priority_queue<Item>pq;
 it++;
 auto add=[&](int i,int g,int par){
 if((bl[i]&&bl[i]!=n)||(st[i].t==it&&st[i].g<=g))return;
 st[i]={g,par,it};pq.push({g+h(i),g,i});
 };
 for(int l=0;l<4;l++)if(A.l>>l&1) add(A.i()+N*l,0,-1);
 int end=-1,lim=pl?10000:200000;
 while(!pq.empty()&&lim--){
 auto [f,g,i]=pq.top();pq.pop(); if(g!=st[i].g)continue; st[i].g=-1;
 int j=i%N,l=L(i);
 if(pl?(vbl[j]==0||vbl[j]==n||owned[i]==n):(j==b&&(B.l>>l&1))){end=i;break;}
 for(int d=0;d<8;d++){
 int dd=dirs[d];add(i+dd,g+(cost[i+dd]&&cost[i+dd]!=n?45:0)+(d<4?10:14)+(st[i].par>=0&&i-st[i].par!=dd?28:0)+(l==1?12:l==2?5:0),i);
 }
 if(!pl&&(!vbl[j]||vbl[j]==n))for(int z=0;z<4;z++)if(z!=l)add(j+N*z,g+350+((vc[j]&&vc[j]!=n)?850:0),i);
 }
 if(end<0)return false;
 vector<int>path;
 if(pl&&owned[end]!=n)path.push_back(end%N+(n==191?1:2)*N);
 for(int i=end;i>=0;i=st[i].par)path.push_back(i);
 for(int j=0;j<path.size();j++){
 int i=path[j];
 bool via=j&&L(i)!=L(path[j-1]);
 double r=via?.3175:.127;
 put({n,via?15:1<<L(i),xx(i),yy(i),2*r,2*r,r},false,via);
 nv+=via;if(pl){owned[i]=n;if(via)for(int t=0;t<4;t++)owned[i%N+N*t]=n;}
 }
 out<<n<<" "<<task.a<<" "<<task.b;
 for(int j=0;j<path.size();j++){
 int i=path[j];
 if(j&&j+1<path.size()&&i-path[j-1]==path[j+1]-i)continue;
 out<<" "<<xx(i)<<" "<<yy(i)<<" "<<L(i);
 }
 out<<endl;ok++;return true;
}
int main(){
 ifstream in("pads");Pad p;
 while(in>>p.n>>p.l>>p.x>>p.y>>p.w>>p.h>>p.r>>p.d>>p.a>>p.ref){
 if(p.a==160&&!p.r)p.w=p.h=5.12;
 nets[p.n].push_back(P.size());P.push_back(p);put(p,true);
 }
 for(auto p:P)if(p.n&&p.l!=15){
 int i=p.i()+N*(p.l==1?0:3);
 if(min(p.w,p.h)<.32&&nets[p.n].size()>1){
 int r=(p.w>p.h)?1:W;
 int k=(p.w>p.h)?W:1;
 for(int a=-23;a<=23;a++)for(int b=-6;b<=6;b++){
 int j=i+a*r+b*k;
 if(abs(b)<5)mark(cost[j],p.n);
 if(abs(a)<18)mark(vc[j%N],p.n);
 }
 }
 if(blk[i]&&blk[i]!=p.n)cout<<"bad "<<p.ref<<endl;
 }
 for(int j=0;j<N;j++){
 double d=min({xx(j)-15.2645,153.8645-xx(j),yy(j)-13.7365,99.9335-yy(j)});
 if(d<.82)vs[j]=vb[j]=-1;
 if(d<.63)for(int i=j;i<N*4;i+=N)special[i]=blk[i]=-1;
 }
 for(int n=1;n<376;n++){
 auto u=nets[n];if(u.empty())continue;
 if(plane(n)){
 for(int a:u)if(P[a].l!=15)tasks.push_back({n,a,a,2.});
 continue;
 }
 vector<int>v{u.back()};u.pop_back();
 while(u.size()){
 double best=1e5;int a,b;
 for(int i:u)for(int j:v){
 double d=hypot(P[i].x-P[j].x,P[i].y-P[j].y)+((P[i].l&P[j].l)?0:2);
 if(d<best)best=d,a=i,b=j;
 }
 double scale=1;
 if(min({P[a].w,P[a].h,P[b].w,P[b].h})<.31)scale=.32;
 if((n>=117&&n<=125)||n==47||n==72||n==127||n==128)scale*=.33;
 tasks.push_back({n,a,b,best*scale});v.push_back(a);u.erase(find(u.begin(),u.end(),a));
 }
 }
 stable_sort(tasks.begin(),tasks.end(),[](auto a,auto b){return a.len<b.len;});
 for(auto t:tasks)if(!route(t)&&!route(t,1))cout<<"fail "<<t.n<<" "<<P[t.a].ref<<" "<<P[t.b].ref<<endl;
 cout<<ok<<"/"<<tasks.size()<<" vias "<<nv<<" time "<<clock()<<endl;
}

