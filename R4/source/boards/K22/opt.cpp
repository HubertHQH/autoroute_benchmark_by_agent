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
int bend=25,outer=0,attract=0,fav=0,extra=0,wide=0;
unsigned char pd[N];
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
 if(q[s].empty()||(first&&steps>first+min(6500,first/2+120)))break;
 auto [f,c,i]=q[s].top();q[s].pop();
 if(o<0&&c>=best)break;
 auto &a=states[s][i];
 if(a.g!=c||c>=best)continue;
 int dir=a.p<0?0:i-a.p,z=i/S;
 for(int j=0;j<8;j++){
 int b=i+del[j];if(!ok(block[b],n))continue;
 int cost=c+10+(j&1)*4+(z<2?outer:0)+(attract?attract*pd[b]/8:0)+(wide&& !ok(bl[wide][b],n)?extra:0);
 if(dir&&abs(dir)<S&&dir!=del[j]){
 cost+=bend;
 if(dir!=del[(j+1)&7]&&dir!=del[(j+7)&7])cost+=58;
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
int idx[3000],pairid[3000];
double length(const Path&r){
 double d=0;
 for(int i=1;i<r.path.size();i++){
 int p=r.path[i],q=r.path[i-1];
 d+=p/S!=q/S?abs(p/S==1?11:layers[p/S])>=0?abs(layers[p/S]-layers[q/S])*14.6:0:metric(p,q);
 }
 return d;
}
int vias(const Path&r){return int(r.points.size())-int(r.path.size());}
void field(const Path&r){
 for(int p:r.path)for(int j=-8;j<=8;j++)for(int k=-8;k<=8;k++){
 int &dummy=p;int q=p+j*W+k;
 int d=int(sqrt(double(j*j+k*k))+.1);
 pd[q]=min<int>(pd[q],max(0,d-3));
 }
}
void clearfield(const Path&r){
 for(int p:r.path)for(int j=-8;j<=8;j++)for(int k=-8;k<=8;k++)pd[p+j*W+k]=8;
}
double score(const Path&r,const Path*m=nullptr){
 int turns=0,sharp=0;
 double d=0;int near=0;int prev=0;
 if(r.points.empty())return 1e12;
 for(int j=1;j<r.path.size();j++){
 int a=r.path[j-1],b=r.path[j];
 if(a/S!=b/S){prev=0;continue;}
 int dir=b-a;
 int k=int(find(del,del+8,dir)-del);
 if(dir!=prev&&prev){
 turns++;
 if(k>=8|| (del[(k+1)&7]!=prev&&del[(k+7)&7]!=prev))sharp++;
 }
 prev=dir;
 d+=k&1?14.142:10.;
 if(m)near+=pd[b];
 }
 int nvia=vias(r);
 double s=d+turns*33+sharp*92+nvia*1250;
 if(m)s+=near*1.14+abs(length(*m)-length(r))*2.1+abs(vias(*m)-nvia)*440;
 return s;
}
bool fixedroute(const Path&r){
 int i=r.t.id;
 return i>=2500||i==318||i==316||i==322||i==325||i==289||i==358||i==120||i==119||i==118||i==121;
}
int main(int argc,char**argv){
 init();hard=true;
 fill(pd,pd+N,8);
 ifstream jobs("jobs");Job t;
 int rounds=argc>1?atoi(argv[1]):3;
 rng.seed(42);
 while(jobs>>t.id>>t.n>>t.x>>t.y>>t.l>>t.u>>t.v>>t.o>>t.w>>t.g){
 idx[t.id]=routes.size();routes.push_back({t});
 }
 ifstream pairs("paired");int a,b;
 while(pairs>>a>>b)pairid[a]=b;
 restore(argc>2?argv[2]:"bestpower");
 for(auto&r:routes)if(r.points.empty()&&r.t.id==2501){
 int i=loc(r.t.x,r.t.y,r.t.l);r.path={i,i+S};r.load();r.paint(1);
 }
 vector<int> ord(routes.size());iota(ord.begin(),ord.end(),0);
 for(int it=0;it<rounds;it++){
 counts=0;
 shuffle(ord.begin(),ord.end(),rng);
 int better=0;
 for(int j:ord){
 Path &a=routes[j];int id=a.t.id;
 if(fixedroute(a))continue;
 int pair=pairid[id];Path *m=pair?&routes[idx[pair]]:nullptr;
 if(!pair&&it>2&&vias(a)<2&&a.path.size()<50)continue;
 if(pair)field(*m);
 a.paint(-1);
 double best=score(a,m);
 int tries=1;
 if(pair)tries=2;
 for(int pass=0;pass<tries;pass++){
 outer=it%3==0?1:0;
 bend=(it%2==0?28:38);
 attract=m?(pass==0?8:19):0;
 wide=0;extra=0;
 if(it%2==1&&a.t.w>.1){wide=2;extra=1;}
 Path other;other.t=a.t;
 int fac=it%4==0?12:it%4==1?11:it%4==2?14:10;
 if(pair)fac=pass?14:11;
 int pv=it%3==0?880:it%3==1?1400:600;
 if(m&&vias(*m)<vias(a))pv+=700;
 if(!run(other,pair?160000:80000,fac,pv))continue;
 if(other.check())continue;
 double s=score(other,m);
 if(s<best-1.e-5&&vias(other)<=vias(a)){
 best=s;a=move(other);better++;
 }
 }
 a.paint(1);
 if(m)clearfield(*m);
 }
 int v=0,bad=0;double len=0;
 for(auto&r:routes){r.paint(-1);if(r.check()!=0)bad++;r.paint(1);v+=vias(r);len+=length(r);}
 lg<<"pass "<<it<<" bad "<<bad<<" better "<<better<<" vias "<<v<<" length "<<len/100<<" nodes "<<counts<<" ms "<<clock()<<endl;
 snapshot("opt"+to_string(it));if(!better)break;
 }
}
