#include <algorithm>
#include <cmath>
#include <queue>
#include <vector>
#include <fstream>
#include <iostream>
#include <map>
#include <tuple>
using namespace std;
const int W=1960,H=1160,S=W*H,L=5;
short obs[S*L],via[S],goal[S*L];
int cost[S*L],pre[S*L];
int dirs[]={1,-1,W,-W,W-1,W+1,-W-1,-W+1};
void add(short &a,int n){if(!a)a=n;else if(a!=n)a=-1;}
int X(int p){return p%W;}
int Y(int p){return p%S/W;}
int dist(int a,int b){int x=abs(X(a)-X(b)),y=abs(Y(a)-Y(b));return 10*max(x,y)+4*min(x,y);}
int ok(int a,int n){return !a||a==n;}
map<int,vector<int>> pads;
vector<tuple<int,int,int,int>> jobs;
void init(){
 for(int i=0;i<S;i++){
 double t=hypot(max(0.,abs(X(i)*.05+114-162.8)-43),max(0.,abs(Y(i)*.05+79-108.2)-23));
 if(t>3.83)via[i]=-1;
 if(t>3.94)for(int l=0;l<L;l++)obs[i+l*S]=-1;
 }
 ifstream f("data");int n,l,s; double x,y,w,h,d,r,ang;
 while(f>>n>>l>>x>>y>>w>>h>>s>>d>>r>>ang){
 x-=114;y-=79;
 double co=cos(ang*.01745329252),si=sin(ang*.01745329252);
 double ww=w*abs(co)+h*abs(si),hh=w*abs(si)+h*abs(co);
 int p=int(round(x*20))+W*int(round(y*20))+l*S;
 if(n<9000&&!(d&&n<=2))pads[n].push_back(p);
 for(int i=max(0,int((x-ww/2-.6)*20));i<=min(W-1,int((x+ww/2+.6)*20));i++)
 for(int j=max(0,int((y-hh/2-.6)*20));j<=min(H-1,int((y+hh/2+.6)*20));j++){
 int q=i+j*W;
 double t=hypot(max(0.,abs((i*.05-x)*co-(j*.05-y)*si)-w/2+r),max(0.,abs((j*.05-y)*co+(i*.05-x)*si)-h/2+r))-r;
 if(t<(n==9999?.21:.15)){
 if(d)for(int k=0;k<L;k++)add(obs[q+k*S],n);
 else add(obs[q+l*S],n);
 }
 if(t<(n==9999?.351:.262))add(via[q],(d||t<.158)?-1:n);
 }}
 for(auto &kv:pads){
 int n=kv.first;auto v=kv.second;
 if(n<=2){for(int a:v) jobs.emplace_back(330,n,a,-1);continue;}
 for(int i=1;i<v.size();i++){
 int best=1e8,a,b;
 for(int j=0;j<i;j++)for(int k=i;k<v.size();k++){
 int z=dist(v[j],v[k])+(v[j]/S!=v[k]/S?260:0);
 if(z<best)best=z,a=j,b=k;}
 swap(v[i],v[b]);jobs.emplace_back(best,n,v[a],v[i]);
 }}
 sort(jobs.begin(),jobs.end());
}
void block(int p,int n,bool hole){
 for(int i=-9;i<=9;i++)for(int j=-9;j<=9;j++){
 int t=i*i+j*j,q=p+i+j*W;
 if(hole){
 if(t<81)via[q%S]=-1;
 if(t<38)for(int k=0;k<L;k++)add(obs[q%S+k*S],n);
 }else{
 if(t<16)add(obs[q],n);
 if(t<38)add(via[q%S],n);
 }}
}
struct Node{int f,g,p;bool operator<(const Node&o)const{return f!=o.f?f>o.f:g<o.g;}};
ofstream out("routes");
bool route(int n,int a,int b,int limit){
 if(!ok(obs[a],n)|| (b>=0&&!ok(obs[b],n)))return false;
 priority_queue<Node> pq;vector<int> seen,path;
 auto push=[&](int p,int g,int from){
 if(cost[p]&&cost[p]<=g)return;
 if(!cost[p])seen.push_back(p);
 cost[p]=g;pre[p]=from;
 int h=b<0?0:(dist(p,b)*15/10+(p/S!=b/S?360:0));
 pq.push({h+g,g,p});
 };
 push(a,1,-1);
 while(!pq.empty()&&limit--){
 auto [f,g,p]=pq.top();pq.pop();if(g!=cost[p])continue;
 if(b<0?((ok(via[p%S],n)&&!(n==1&&X(p)>1550&&X(p)<1632&&Y(p)>349&&Y(p)<444))||goal[p]==n):p==b){
 for(int q=p;q!=-1;q=pre[q])path.push_back(q);break;}
 for(int k=0;k<8;k++){
 int q=p+dirs[k];
 if(!ok(obs[q],n))continue;
 int l=p/S;
 int z=g+(k<4?10:14)+(l==4?6:l==2?(k<2?0:k<4?5:1):l==3?(k<2?5:k<4?0:1):1)+(pre[p]>=0&&p-pre[p]!=dirs[k]?18:0);
 if(!cost[q]||cost[q]>z)push(q,z,p);}
 if(b>=0&&ok(via[p%S],n))for(int k=0;k<L;k++){
 int q=p%S+k*S;if(q!=p&&ok(obs[q],n))push(q,g+340+(q/S==4?500:0),p);}
 }
 for(int p:seen)cost[p]=0;
 if(path.empty())return false;
 vector<int> holes;
 if(b<0&&goal[path.front()]!=n)holes.push_back(path.front()%S);
 for(int i=1;i<path.size();i++)if(path[i]/S!=path[i-1]/S)holes.push_back(path[i]%S);
 for(int p:holes)for(int q:holes)if(p!=q&&hypot(X(p)-X(q),Y(p)-Y(q))<9)return false;
 for(int p:holes){block(p,n,true);out<<n<<" "<<p<<" -1\n";for(int k=0;k<L;k++)goal[p+k*S]=n;}
 int u=path.front();
 for(int i=0;i<path.size();i++){
 int p=path[i];block(p,n,false);if(b<0)goal[p]=n;
 if(i&&path[i-1]/S!=p/S)u=p;
 if(i&&u!=p&&(i+1==path.size()||path[i+1]-p!=p-path[i-1])){
 out<<n<<" "<<u<<" "<<p<<"\n";u=p;}
 }return true;}
int main(int argc,char**argv){
 init();
 for(auto &job:jobs){
 auto &[d,n,a,b]=job;
 if(d>1600&&d<8000){
 int x=X(a);int y=Y(a);
 if(x>=880&&x<=1150&&y>=450&&y<=722&&a/S==0)d=d/3+1050;
 }
 }
 sort(jobs.begin(),jobs.end());
 int count=0,ma=atoi(argv[1]),lim=atoi(argv[2]);
 for(auto [d,n,a,b]:jobs)if(d<=ma){
 if(route(n,a,b,lim)|| (b>=0 &&route(n,b,a,lim)))count++;
 else cout<<n<<" "<<a<<" "<<b<<endl;
}
 cerr<<count<<"/"<<jobs.size()<<endl;}
