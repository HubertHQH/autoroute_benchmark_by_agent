#include "common.h"
#include <random>
#include <set>
#include <numeric>
#include <sstream>
const int V=N,HH=N+S,M=HH+S;
struct Occ{
 int cnt,sum,sq,h;
 void add(int n,int a){cnt+=a;sum+=a*n;sq+=a*n*n;}
 bool bad(int n)const{return cnt&&(sum!=cnt*n||sq!=sum*n);}
};
Occ occ[M];
int pressure=35;
bool hard;
int penalty(int i,int n){
 int c=occ[i].h;
 bool via=i>=V;
 bool conflict=occ[i].bad(n)||(via&&occ[i+S].cnt);
 if(conflict){
 if(hard)return 20000000;
 c+=pressure*(via?6:1);
 }
 return c;
}
struct Path{
 Job t;
 vector<int> path;
 vector<int> points;
 int val=0;
 void load(){
 points.clear();val=0;
 for(int j=0;j<path.size();j++){
 int a=path[j];points.push_back(a);
 if(!j)continue;
 int prev=path[j-1];
 if(a/S!=prev/S)points.push_back(V+a%S),val+=430;
 else{
 val+=abs(a-prev)==1||abs(a-prev)==W?10:14;
 if(j>=2&&a-prev!=prev-path[j-2])val+=21;
 }
 }
 }
 void paint(int d){
 int n=t.n;
 for(int a:points){
 if(a<V){
 for(int j=-W;j<=W;j+=W)for(int k=-1;k<=1;k++)occ[a+j+k].add(n,d);
 for(int j=-3;j<=3;j++)for(int k=-3;k<=3;k++)if(j*j+k*k<=14)occ[V+a%S+j*W+k].add(n,d);
 }else{
 int q=a-V;
 for(int j=-5;j<=5;j++)for(int k=-5;k<=5;k++){
 int p=q+j*W+k;
 int r=j*j+k*k;
 if(r<=14)for(int z=0;z<K;z++)occ[p+z*S].add(n,d);
 if(r<=30)occ[V+p].add(n,d);
 if(r<=24)occ[HH+p].cnt+=d;
 }
 }
 }
 }
 int check(bool hist=false){
 if(points.empty())return -1;
 int count=0;
 for(int a:points){
 if(occ[a].bad(t.n)||(a>=V&&occ[a+S].cnt)){
 count++;
 if(hist){
 bool via=a>=V;
 int inc=via?48:10;
 occ[a].h+=inc;
 for(int j:del)occ[a+j].h+=inc/4;
 }
 }
 }
 return count;
 }
 void save(ostream&out)const{
 for(int j=1;j<path.size();){
 int a=path[j-1],b=path[j++],d=b-a;
 while(j<path.size()&&path[j]-b==d&&abs(d)<S)b=path[j++];
 int z=a/S==b/S?layers[a/S]:-1;
 out<<t.id<<" "<<t.n<<" "<<z<<" "<<X(a)<<" "<<Y(a)<<" "<<X(b)<<" "<<Y(b)<<" "<<(z<0?.45:.1)<<"\n";
 }
 }
};
int counts=0;
bool run(Path& r,int limit,int fac,int pv){
 auto [id,n,x,y,l,u,v,o,w,g]=r.t;
 int e[]={loc(x,y,l),o<0?-1:loc(u,v,o)};
 auto block=bl[0];auto vi=vb[0];
 if(e[0]<0||!ok(block[e[0]],n)||(o>=0&&(e[1]<0||!ok(block[e[1]],n))))return false;
 ++tick;
 priority_queue<Cell> q[2];
 int best=1<<29,meet=-1,first=0,steps=0;
 auto push=[&](int s,int i,int c,int p){
 State&a=states[s][i];if(a.t==tick&&a.g<=c)return;
 if(c>=20000000)return;
 a={c,p,tick};
 if(o<0){
 if(ok(vi[i%S],n)&&(id!=2502||(Y(i)<190.5&&Y(i)>188.3&&X(i)>178.5&&X(i)<185.6))){
 int price=c+penalty(V+i%S,n);
 if(price<best&&price<20000000)best=price,meet=i;
 }
 q[s].push({c,c,i});return;
 }
 State&other=states[1-s][i];
 if(other.t==tick){
 int cost=c+other.g;
 if(a.p>=0&&other.p>=0&&i-a.p!=other.p-i)cost+=25;
 if(cost<best){
 best=cost;meet=i;
 if(!first)first=steps+1;
 }
 }
 int tar=e[1-s];
 int h=metric(i,tar)*fac/10;
 if(i/S!=tar/S)h+=pv*2/3;
 q[s].push({c+h,c,i});
 };
 push(0,e[0],0,-1);if(o>=0)push(1,e[1],0,-1);
 for(;steps<limit;steps++){
 int s=o==-1?0:steps&1;
 if(q[s].empty()||(first&&steps>first+min(1200,first/4+60)))break;
 auto [f,c,i]=q[s].top();q[s].pop();
 if(o<0&&c>=best)break;
 auto &a=states[s][i];
 if(a.g!=c||c>=best)continue;
 int dir=a.p<0?0:i-a.p,z=i/S;
 for(int j=0;j<8;j++){
 int b=i+del[j];if(!ok(block[b],n))continue;
 int cost=c+10+(j&1)*4+(z<2?1:0);
 if(dir&&abs(dir)<S&&dir!=del[j]){
 cost+=19;
 if(dir!=del[(j+1)&7]&&dir!=del[(j+7)&7])cost+=32;
 }
 if(states[s][b].t==tick&&states[s][b].g<=cost)continue;
 push(s,b,cost+penalty(b,n),i);
 }
 if(o>=0&&ok(vi[i%S],n)&&(!dir||abs(dir)<S)){
 int add=pv+penalty(V+i%S,n);
 for(int j=0;j<K;j++)if(z!=j)push(s,i%S+j*S,c+add,i);
 }
 }
 counts+=steps;
 if(meet<0)return false;
 vector<int> path,vias;
 for(int i=meet;i!=-1;i=states[0][i].p)path.push_back(i);
 reverse(path.begin(),path.end());
 if(o>=0)for(int i=states[1][meet].p;i!=-1;i=states[1][i].p)path.push_back(i);
 else path.push_back(meet%S+((meet/S+1)%K)*S);
 for(int j=1;j<path.size();j++)if(path[j]/S!=path[j-1]/S){
 for(int a:vias)if(hypot(X(a)-X(path[j]),Y(a)-Y(path[j]))<.46)return false;
 vias.push_back(path[j]);
 }
 r.path=move(path);r.load();return true;
}
vector<Path> routes;
mt19937 rng;
void snapshot(string name){
 ofstream file(name);file<<setprecision(10);
 for(auto &a:routes)a.save(file);
}
#include "reload.h"
int main(int argc,char**argv){
 init();
 ifstream jobs("jobs");Job t;
 int rounds=argc>1?atoi(argv[1]):30;
 rng.seed(argc>2?atoi(argv[2]):42);
 while(jobs>>t.id>>t.n>>t.x>>t.y>>t.l>>t.u>>t.v>>t.o>>t.w>>t.g)routes.push_back({t});
 if(argc>3)restore(argv[3]);vector<int> ord(routes.size());iota(ord.begin(),ord.end(),0);
 int best=99999;
 for(int it=0;it<rounds;it++){
 counts=0;
 if(it)shuffle(ord.begin(),ord.end(),rng);
 pressure=min(550,80+it*9);
 int stuck=0;
 for(int i:ord){
 Path &a=routes[i];
 a.paint(-1);
 if(a.check()!=0){
 bool good=run(a,95000,it?14+rng()%3:13,380);
 if(!good)good=run(a,450000,18,300);
 if(!good)stuck++;
 }
 a.paint(1);
 }
 vector<int> bad;
 int cf=0,fail=0;
 for(int i=0;i<routes.size();i++){
 auto&a=routes[i];a.paint(-1);
 int c=a.check(true);
 if(c){
 bad.push_back(i);
 if(c==-1)fail++,lg<<"impossible "<<a.t.id<<" "<<a.t.n<<"\n";
 else cf+=c;
 }
 a.paint(1);
 }
 lg<<"iter "<<it<<" bad "<<bad.size()<<" cf "<<cf<<" fail "<<fail<<" stuck "<<stuck<<" nodes "<<counts<<" ms "<<clock()<<endl;
 if(bad.size()<best||it==rounds-1||it%5==0){
 hard=true;
 vector<int> skip;
 vector<Path> backup=routes;
 shuffle(bad.begin(),bad.end(),rng);
 for(int i:bad){
 auto &a=routes[i];a.paint(-1);
 if(a.check()!=0&&(!run(a,130000,15,325)||a.check()!=0)){
 skip.push_back(a.t.id);a.path.clear();a.points.clear();
 }else a.paint(1);
 }
 lg<<"hard "<<skip.size()<<" : ";for(int j:skip)lg<<j<<" ";lg<<endl;
 if(skip.size()<=best){
 snapshot("best");best=skip.size();
 if(!best)break;
 }
 for(auto&a:routes)a.paint(-1);
 routes=move(backup);for(auto&a:routes)a.paint(1);
 hard=false;
 }
 ord=bad;
 }
 cout<<"best "<<best<<" "<<clock()<<endl;
}
