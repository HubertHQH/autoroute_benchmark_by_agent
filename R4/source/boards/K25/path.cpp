#include "base.h"
#include <random>
#include <ctime>
#include <string>
#include <sstream>
#include <numeric>
#include <cstdint>
constexpr int V=L*S,M=V+S;
struct Region{
 int sum=0; unsigned sq=0;
 short count=0,hist=0;
 bool occupied(int n) const{return sum!=count*n||sq!=unsigned(sum*n);}
 void add(int n,int d){sum+=n*d;count+=d;sq+=d*n*n;}
};
Region spaceMap[M];
short drills[S];
int taboo[S];
struct Route{
 int n,a,b,d,id;
 vector<int> line,holes;
 Route(int i,int n_,int a_,int b_,int d_):n(n_),a(a_),b(b_),d(d_),id(i){}
};
vector<Route> R;
vector<int> TT[9],TV[9],VV;
int step(int d){for(int i=0;i<8;i++)if(dirs[i]==d)return i;return 8;}
void offsets(){
 for(int i=-9;i<=9;i++)for(int j=-9;j<=9;j++){
 int t=i*i+j*j,q=i+j*W;
 if(t<81)VV.push_back(q);
 for(int k=0;k<=8;k++){
 int u=k==8?100:dirs[k],dx=u==100?100:u%W,dy=u/W;
 if(k!=8){dy=int(round(u*1./W));dx=u-W*dy;}
 int b=(i+dx)*(i+dx)+(j+dy)*(j+dy);
 if(t<16&&b>=16)TT[k].push_back(q);
 if(t<38&&b>=38)TV[k].push_back(q);
 }
 }}
void paint(const Route& r,int delta){
 int last=-1000000;
 for(int p:r.line){
 int k=step(p-last);
 for(int j:TT[k])spaceMap[p+j].add(r.n,delta);
 for(int j:TV[k])spaceMap[V+p%S+j].add(r.n,delta);
 last=p;
 }
 for(int h:r.holes){
 for(int j:VV)drills[h+j]+=delta;
 for(int l=0;l<L;l++)for(int j:TV[8])spaceMap[l*S+h+j].add(r.n,delta);
 }}
int penalty=20,weight=145,viaCost=410,layerCount=4,hscale=1,bend=20;
long long expanded=0;
bool collision(int p,int n){return spaceMap[p].occupied(n)||(p>=V&&drills[p-V]);}
int conflict(Route& r,int hist){
 int c=0;
 auto check=[&](int p){
 if(!collision(p,r.n))return;
 c++;
 if(hist)for(int i=-3;i<=3;i++)for(int j=-3;j<=3;j++){
 int t=i*i+j*j;if(t>9)continue;
 short &h=spaceMap[p+i+j*W].hist;
 h=min(25000,h+(p>=V?hist*5:hist)*(t==0?6:t<5?3:1)/6);
 }
 };
 for(int p:r.line)check(p);
 for(int h:r.holes){
 if(drills[h]>1||spaceMap[V+h].occupied(r.n))check(V+h);
 }
 return c;
}
struct Node{
 int f,g,p;
 bool operator<(const Node&o)const{return f!=o.f?f>o.f:g<o.g;}
};
struct Open:priority_queue<Node>{
 void reset(){c.clear();}
} pq;
vector<int> touched;
unsigned char hard[V+S];
inline int vc(int h,int n){
 if(!ok(via[h],n)||taboo[h]||hard[V+h])return 100000000;
 auto &m=spaceMap[V+h];
 int c=m.hist*hscale;
 if(drills[h]||m.occupied(n)){if(penalty>100000)return 100000000;c+=9*penalty;}
 return c;
}
int pairnet;
unsigned char paired[V];
int heuristic(int p,int b){
 if(b<0)return 0;
 return dist(p,b)*weight/100+(p/S!=b/S?viaCost:0);
}
bool search(Route&r,int limit,bool rev,int depth=0){
 int n=r.n,a=r.a,b=r.b;
 if(rev&&b>=0)swap(a,b);
 if(!ok(obs[a],n)||(b>=0&&!ok(obs[b],n)))return false;
 pq.reset();touched.clear();
 auto push=[&](int p,int g,int from){
 if(cost[p]&&cost[p]<=g)return;
 if(!cost[p])touched.push_back(p);
 cost[p]=g;pre[p]=from;
 pq.push({g+heuristic(p,b),g,p});
 };
 push(a,1,-1);
 int end=-1,best=100000000;
 while(!pq.empty()&&limit-->0){
 auto [f,g,p]=pq.top();pq.pop();if(g!=cost[p])continue;
 if(f>=best)break;
 cost[p]=-1;expanded++;
 if(b>=0&&p==b){end=p;break;}
 int z=p%S,l=p/S;
 int hcost=vc(z,n);
 if(b<0&&hcost+g<best&&!(n==1&&X(p)>1550&&X(p)<1632&&Y(p)>349&&Y(p)<444)){
 best=hcost+g;end=p;
 if(!hcost)break;
 }
 int pd=p-pre[p];
 for(int k=0;k<8;k++){
 int q=p+dirs[k];
 if(hard[q]||!ok(obs[q],n)||(cost[q]&&cost[q]<=g+10))continue;
 int inc=(k<4?10:14)+(pre[p]>=0&&pd!=dirs[k]&&abs(pd)<S?bend:0);
 if(l==4)inc+=5;
 else if(l==2&&k>=2&&k<4)inc+=2;
 else if(l==3&&k<2)inc+=2;
 auto &s=spaceMap[q];
 int ng=g+inc+s.hist*hscale+(n==pairnet?paired[q]:0);
 if(s.occupied(n)){if(penalty>100000)continue;ng+=penalty;}
 if(ng<best)push(q,ng,p);
 }
 if(b>=0&&hcost<10000000&&(pre[p]<0||abs(pd)<S)){
 for(int k=0;k<layerCount;k++)if(k!=l){
 int q=z+k*S;
 if(ok(obs[q],n))push(q,g+viaCost+hcost+(k==4?550:0),p);
 }}
 }
 for(int p:touched)cost[p]=0;
 if(end<0)return false;
 vector<int> path,holes;
 if(b<0)holes.push_back(end%S);
 for(int p=end;p>=0;p=pre[p]){
 path.push_back(p);
 if(pre[p]>=0&&pre[p]/S!=p/S)holes.push_back(p%S);}
 for(int i=1;i<holes.size();i++)for(int j=0;j<i;j++)if(hypot(X(holes[i])-X(holes[j]),Y(holes[i])-Y(holes[j]))<9){
 if(depth>=2)return false;
 int h=holes[i];for(int o:TT[8])taboo[h+o]++;
 bool success=search(r,limit+30000,!rev,depth+1);
 for(int o:TT[8])taboo[h+o]--;
 return success;
 }
 r.line.swap(path);r.holes.swap(holes);return true;
}
void emit(ostream&out,const Route &r){
 if(r.line.empty())return;
 int n=r.n;
 for(int p:r.holes)out<<n<<" "<<p<<" -1\n";
 int u=r.line.front();
 for(int i=1;i<r.line.size();i++){
 int p=r.line[i];
 if(r.line[i-1]/S!=p/S)u=p;
 if(u!=p&&(i+1==r.line.size()||r.line[i+1]-p!=p-r.line[i-1])){
 out<<n<<" "<<u<<" "<<p<<"\n";u=p;}
 }}
void save(const string &file){
 ofstream out(file+".state"),log(file+".bad");
 for(auto &r:R){
 if(conflict(r,0)||r.line.empty())log<<r.n<<" "<<r.a<<" "<<r.b<<"\n";
 out<<r.id<<" "<<r.n<<" "<<r.a<<" "<<r.b<<" "<<r.line.size()<<" "<<r.holes.size();
 for(int p:r.line)out<<" "<<p;
 for(int p:r.holes)out<<" "<<p;out<<"\n";
 }}
void restore(const string &file){
 ifstream f(file+".state");int i,n,a,b,m,h;
 while(f>>i>>n>>a>>b>>m>>h){
 if(i==R.size())R.emplace_back(i,n,a,b,0);
 auto&r=R[i];if(n!=r.n||r.a!=a||r.b!=b)abort();
 r.line.resize(m);r.holes.resize(h);
 for(int&p:r.line)f>>p;
 for(int&p:r.holes)f>>p;
 paint(r,1);
 }}
mt19937 rng(4371);
void start(){
 offsets();init();
 for(auto [d,n,a,b]:jobs)R.emplace_back(int(R.size()),n,a,b,d);
}
#ifndef INCLUDE
int main(int argc,char**argv){
 start();
 int iter=0,rounds=atoi(argv[2]);
 string root=argv[1];
 if(argc>3){restore(argv[3]);iter=atoi(argv[4]);}
 int best=99999;
 vector<int> order;
 for(;iter<rounds;iter++){
 order.clear();expanded=0;
 penalty=min(500,40+iter*7);
 weight=iter==0?145:147+int(rng()%40);
 layerCount=iter<4?4:5;
 for(auto &r:R)if(r.line.empty()||conflict(r,0))order.push_back(r.id);
 if(iter)shuffle(order.begin(),order.end(),rng);
 int routed=0,fail=0;
 for(int id:order){
 auto&r=R[id];
 if(!r.line.empty()&&!conflict(r,0))continue;
 paint(r,-1);
 bool dir=iter>0&&rng()%2;
 int wt=weight;
 if(!search(r,85000,dir)&&!search(r,110000,!dir)){
 weight=225;
 if(r.line.empty()){
 int tmp=penalty;penalty=16;
 if(!search(r,450000,dir)&&!search(r,480000,!dir))fail++;
 penalty=tmp;
 }else fail++;
 }
 weight=wt;
 paint(r,1);routed++;
 }
 int count=0,c=0,missing=0,holes=0;
 for(auto &r:R){
 int k=conflict(r,16+min(20,iter));
 if(k)count++;c+=k;
 if(r.line.empty())missing++;
 holes+=r.holes.size();
 }
 cerr<<iter<<" t="<<clock()/1000.<<" exp="<<expanded<<" reroute="<<routed<<" fail="<<fail<<" conflict="<<count<<" cells="<<c<<" empty="<<missing<<" vias="<<holes<<endl;
 if(count+missing<best||iter%10==0||iter+1==rounds){
 save(root+to_string(iter));best=min(best,count+missing);
 }
 if(!count&&!missing)break;
 }}
#endif
