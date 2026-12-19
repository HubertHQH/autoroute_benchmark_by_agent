#include <algorithm>
#include <vector>
#include <cmath>
#include <string>
#include <iostream>
#include <fstream>
#include <queue>
#include <random>
#include <numeric>
#include <chrono>
using namespace std;
const int W=820,H=660,N=W*H;
const double grid=.127;
int X(int i){return i%W;} int Y(int i){return (i%N)/W;}
double x(int i){return (X(i)+680)*grid;}
double y(int i){return (Y(i)+390)*grid;}
int pos(double a,double b){return (int)round(a/grid)-680+((int)round(b/grid)-390)*W;}
struct Pad {int n; string ref;double a,b,w,h,r,u,v,d;string name;int i;};
vector<Pad>P;
struct Link{int a,b,n;double l;vector<int>path;};
vector<Link>L;
int power(int n){if(n==12)return 2;return n==1||n==2||n==11||n==12||n==33||n==40;}
double widths[]={.4,.6,.6};
int block[3][2*N],par[2*N],cost[2*N],seen[2*N],goal[2*N],turn[2*N];
int dir[]={1,W+1,W,W-1,-1,-W-1,-W,-W+1};
int run;
void paint(int& m,int n){if(m==0)m=n;else if(m!=n)m=-1;}
void init(){
 ifstream f("pads.txt");Pad p;
 while(f>>p.n>>p.ref>>p.a>>p.b>>p.w>>p.h>>p.r>>p.u>>p.v>>p.d){
 getline(f,p.name);
 p.i=pos(p.a,p.b);P.push_back(p);
 }
 for(int s=0;s<3;s++){
 for(int i=0;i<2*N;i++)if(x(i)<88.85||x(i)>187.6||y(i)<52.8||y(i)>130.85)block[s][i]=-1;
 for(auto&p:P){
 for(int j=-26;j<=26;j++)for(int k=-26;k<=26;k++){
 int i=p.i+j*W+k;
 double dx=max(0.,abs(x(i)-p.a)-p.w/2+p.r),dy=max(0.,abs(y(i)-p.b)-p.h/2+p.r);
 if(hypot(dx,dy)<p.r+widths[s]/2+((s==2||p.n==12)?.525:.329))
 for(int l:{i,i+N})paint(block[s][l],p.n?p.n:-1);
 }
 }
 }
 vector<Link>A;
 for(int j=0;j<P.size();j++)for(int k=0;k<j;k++)if(P[j].n==P[k].n&&P[j].n!=11&&P[j].n){
 A.push_back({j,k,P[j].n,hypot(P[j].a-P[k].a,P[j].b-P[k].b)});
 }
 sort(A.begin(),A.end(),[](auto&a,auto&b){return a.l<b.l;});
 vector<int>group(P.size());iota(group.begin(),group.end(),0);
 for(auto&e:A)if(group[e.a]!=group[e.b]){
 int g=group[e.a];for(int&h:group)if(h==g)h=group[e.b];
 L.push_back(e);
 }
}
struct State{int i,g,f;bool operator<(const State& b)const{return f==b.f?g<b.g:f>b.f;}};
int oct(int a,int b){int dx=abs(X(a)-X(b)),dy=abs(Y(a)-Y(b));return max(dx,dy)*100+min(dx,dy)*41;}
vector<vector<int>>points;
vector<int>groups;
int bend=680,seed,off[2*N],axis[2*N];
int front(int n){return n==5||n==9||n==45||n==47||n==30||n==26||n==21||n==17;}
int attach(int i,int d){
 if(!axis[i])return off[i];
 int r=abs(axis[i]-1-d)%4;
 return r==2?0: r==0?bend:bend*2;
}

void route(Link&e){
 int n=e.n,s=power(n);int *m=block[s];
 int a=groups[e.a],b=groups[e.b];
 if(points[a].size()<points[b].size())swap(a,b);
 int tx=P[e.a].i,ty=P[e.b].i;
 if(a!=groups[e.a])swap(tx,ty);
 int x0=W,x1=0,y0=H,y1=0;
 ++run;
 for(int i:points[b]){
 goal[i]=run;x0=min(x0,X(i));x1=max(x1,X(i));y0=min(y0,Y(i));y1=max(y1,Y(i));
 }
 auto heu=[&](int i){int dx=max({0,x0-X(i),X(i)-x1}),dy=max({0,y0-Y(i),Y(i)-y1});return max(dx,dy)*100+min(dx,dy)*41;};
 priority_queue<State>q;
 for(int i:points[a]){
 if(m[i]&&m[i]!=n)continue;
 seen[i]=run;cost[i]=off[i];par[i]=-1;turn[i]=-1;
 q.push({i,cost[i],cost[i]+heu(i)});
 }
 while(!q.empty()){
 auto [i,g,z]=q.top();q.pop();
 if(cost[i]!=g)continue;
 if(goal[i]==run){
 for(;i!=-1;i=par[i])e.path.push_back(i);
 for(int k=0;k<(int)e.path.size();k++){
 int i=e.path[k];
 if(k!=0&&k+1<e.path.size()&&e.path[k+1]-i==i-e.path[k-1]&&off[i]==0){
 for(int d=0;d<8;d++)if(dir[d]==i-e.path[k-1])axis[i]=d+1;
 }
 off[i]=0;
 points[a].push_back(i);
 for(int l=-10;l<=10;l++)for(int k=-10;k<=10;k++){
 double d=grid*sqrt(l*l+k*k);
 for(int t=0;t<3;t++)if(d<((s==2||t==2)?.65:.34)+(widths[t]+widths[s])/2)paint(block[t][i+l*W+k],n);
 }
 }
 points[a].insert(points[a].end(),points[b].begin(),points[b].end());
 for(int&h:groups)if(h==b)h=a;
 return;
 }
 for(int d=0;d<8;d++){
 int j=i+dir[d];if(m[j]&&m[j]!=n)continue;
 int r=turn[i]<0?0:abs(turn[i]-d);r=min(r,8-r);
 int v=g+100+(d%2)*41+((i<N)!=front(n)?(n==5||n==9?16:4):0)+r*r*bend;
 if(turn[i]<0&&axis[i])v+=attach(i,d);
 if(goal[j]==run)v+=attach(j,d);
 if(seen[j]==run&&v>=cost[j])continue;
 int h=heu(j);
 if(v+h>int(800*max(20.,e.l*2.3)))continue;
 cost[j]=v;turn[j]=d;seen[j]=run;par[j]=i;q.push({j,v,v+h});
 }
 }
}
int main(int argc,char**argv){
 if(argc>1)seed=atoi(argv[1]);if(argc>2)bend=atoi(argv[2]);
 init();
 mt19937 rng(seed);
 vector<pair<double,int>>order;
 for(int k=0;k<L.size();k++){
 auto&e=L[k];double z=e.l;
 if(e.n==5||e.n==9)z*=.065;
 else if(e.n==40||e.n==1)z*=.34;
 else if(e.n==12)z*=.55;
 if(seed)z*=.4+(rng()%1500)/1000.;
 order.emplace_back(z,k);
 }
 sort(order.begin(),order.end());auto old=L;L.clear();for(auto [z,k]:order)L.push_back(old[k]);
 for(auto&p:P){
 groups.push_back((int)groups.size());points.emplace_back();
 for(int u=-4;u<=4;u++)for(int v=-4;v<=4;v++){
 int j=p.i+u+v*W;
 double r=hypot(u,v);
 if(r<=min(3.,p.d*.4/grid)&&abs(x(j)-p.a)+widths[power(p.n)]/2<=p.w/2-.05&&abs(y(j)-p.b)+widths[power(p.n)]/2<=p.h/2-.05)
 for(int i:{j,j+N}){points.back().push_back(i);off[i]=int(121*r);}
 }
 }
 ofstream f("tracks.txt");int fail=0,segs=0;double total=0;
 for(auto&e:L){
 route(e);auto&v=e.path;
 if(v.empty()){cerr<<"failed "<<e.n<<" "<<P[e.a].ref<<" "<<P[e.b].ref<<endl;fail++;continue;}
 double len=0;
 for(int j=0,k=1;k<v.size();k++)if(k+1==v.size()||v[k+1]-v[k]!=v[k]-v[k-1]){
 int a=v[j],b=v[k];
 f<<e.n<<" "<<widths[power(e.n)]<<" "<<(a/N)<<" "<<x(a)<<" "<<y(a)<<" "<<x(b)<<" "<<y(b)<<"\n";
 len+=hypot(x(a)-x(b),y(a)-y(b));j=k;segs++;
 }
 total+=len;cout<<e.n<<" "<<P[e.a].ref<<" "<<P[e.b].ref<<" "<<e.l<<" -> "<<len<<endl;
 }
 cerr<<L.size()<<" links, failed "<<fail<<" length "<<total<<" segments "<<segs<<endl;
}
