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
double lengthreal(const Path&r){
 double z[]={0,.1665,.2845,.4425,.5605,.7185,.8365,.9945,1.1125,1.2705,1.3885,1.555};
 double d=0;
 for(int i=1;i<r.path.size();i++){
 int a=r.path[i],b=r.path[i-1];
 d+=a/S==b/S?hypot(X(a)-X(b),Y(a)-Y(b)):abs(z[layers[a/S]]-z[layers[b/S]]);
 }
 return d;
}
int self[N];
int tune(Path&a,Path&mate){
 double target=lengthreal(mate)-lengthreal(a);
 if(target<.105)return 0;
 a.paint(-1);field(mate);
 vector<int>&p=a.path;
 for(int i=0;i<p.size();i++){
 for(int y=-4;y<=4;y++)for(int x=-4;x<=4;x++)if(x*x+y*y<=16)self[p[i]+x+W*y]=i+1;
 }
 double best=target*1000;vector<int> good;
 int size=p.size();
 for(int j=1;j<size;){
 int start=j-1;int step=p[j]-p[j-1];
 j++;
 while(j<size&&p[j]-p[j-1]==step)j++;
 int end=j-1;
 if(abs(step)>=S||end-start<8)continue;
 int d=int(find(del,del+8,step)-del);
 int mul=d%2?1:2;
 double unit=d%2?sqrt(2.):1.;
 for(int c=2;c<=min(21,(end-start-4)/mul);c++){
 for(int h=0;h<=(c>=4&&c<=6?17:0);h++){
 double add=c*(d%2?2-sqrt(2.):2*sqrt(2.)-2)*.1+2*h*unit*.1;
 if(add>target+.07)break;
 double err=abs(target-add);
 if(err*1000>=best)continue;
 for(int flat:{7,10,14,5,18,24,4}){
 if(flat*unit<min(10.,h+3.)||flat*unit<4.8)continue;
 int span=mul*c+flat;
 for(int k=start+1;k+span<end;k++){
 for(int side:{1,-1}){
 int q=p[k];vector<int> sub;bool okk=true;
 double score=err*1000+(h?14:0)+flat*.25+c*.4+max(0,7-flat)*4;
 auto part=[&](int turn,int steps){
 if(!okk)return;
 int delta=del[(d+turn*side+8)&7];
 for(int t=0;t<steps;t++){
 q+=delta;
 if(!ok(bl[0][q],a.t.n)||occ[q].bad(a.t.n)){okk=false;return;}
 if(self[q]&&(self[q]<k-5||self[q]>k+span+7)){okk=false;return;}
 if(!ok(bl[2][q],a.t.n))score+=.6;
 if(pd[q]>3)score+=.18;
 for(int z:{1,W,-1,-W})if(occ[q+z].bad(a.t.n))score+=.35;
 sub.push_back(q);
 }
 };
 int c1=h?c/2:c,c2=c-c1;
 part(1,c1);part(2,h);part(1,c2);part(0,flat);part(-1,c2);part(-2,h);part(-1,c1);
 if(!okk||q!=p[k+span])continue;
 if(score<best){
 best=score;
 good.assign(p.begin(),p.begin()+k+1);
 good.insert(good.end(),sub.begin(),sub.end());
 good.insert(good.end(),p.begin()+k+span+1,p.end());
 }
 }
 }
 }
 }
 }
 }
 for(int a:p)for(int y=-4;y<=4;y++)for(int x=-4;x<=4;x++)self[a+x+W*y]=0;
 clearfield(mate);
 if(!good.empty()){
 p.swap(good);a.load();a.paint(1);return 1;
 }
 a.paint(1);return 0;
}
int main(int argc,char**argv){
 init();hard=true;
 fill(pd,pd+N,8);
 ifstream jobs("jobs");Job t;
 while(jobs>>t.id>>t.n>>t.x>>t.y>>t.l>>t.u>>t.v>>t.o>>t.w>>t.g){
 idx[t.id]=routes.size();routes.push_back({t});
 }
 ifstream pairs("paired");int a,b;
 while(pairs>>a>>b)pairid[a]=b;
 restore(argv[1]);
 for(auto&r:routes)if(r.points.empty()&&r.t.id==2501){
 int i=loc(r.t.x,r.t.y,r.t.l);r.path={i,i+S};r.load();r.paint(1);
 }
 for(auto&r:routes){
 int id=r.t.id;
 if(pairid[id]<=id||pairid[pairid[id]]!=id||lengthreal(r)<5)continue;
 auto&m=routes[idx[pairid[id]]];
 double old=lengthreal(r)-lengthreal(m);
 auto&x=old>0?m:r;auto&y=old>0?r:m;
 for(int it=0;it<3;it++)if(!tune(x,y))break;
 lg<<id<<" "<<pairid[id]<<" "<<old<<" "<<lengthreal(r)-lengthreal(m)<<"\n";
 }
 int bad=0;
 for(auto&r:routes){r.paint(-1);if(r.check()!=0)bad++;r.paint(1);}
 lg<<"bad "<<bad<<" ms "<<clock()<<endl;
 snapshot("tuned");
}
