#include "setup7.h"
#include <set>
#include <random>
#include <numeric>
#include <iomanip>
#include <cstdio>
using Path=vector<int>;
vector<Point> viaPos[2000];
bool canblind(int k){Point p=pos(k);return p.x>=170&&p.x<=197&&p.y>=76&&p.y<=104;}
bool thin(int i,int j){return ((i/N==2&&j/N==0)||(i/N==0&&j/N==2))&&canblind(i);}
void writepath(Path &p,int n,double w,bool hard){
 for(int j=0;j+1<p.size();){
 int k=j+1,d=p[k]-p[j];
 int l=0;
 if(abs(d)<N){
 l=layers[p[j]/N];
 while(k+1<p.size()&&p[k+1]-p[k]==d)k++;
 }
 Point a=pos(p[j]),b=pos(p[k]);
 if(hard)draw(n,l,a,b,l?w:.45,true);
 else out<<n<<" "<<(l==0&&thin(p[j],p[k])?-2:l)<<" "<<a.x<<" "<<a.y<<" "<<b.x<<" "<<b.y<<" "<<(l?w:.45)<<"\n";
 j=k;}
}
void finishPower(){
 ifstream is("base3.txt");int n,l;Point p,q;double w;
 while(is>>n>>l>>p.x>>p.y>>q.x>>q.y>>w)if(!l)viaPos[n].push_back(p);
 int bad=0,added=0;
 for(int net:rails)for(int r:nets[net])if(!done[root(r)]){
 epoch++;
 priority_queue<Q> heap;
 set<int> targets;
 for(auto t:viaPos[net])targets.insert(loc(t));
 auto push=[&](int u,int i,int g){
 if(stamp[i]==epoch&&dista[i]<=g)return;
 if(block[i]&&block[i]!=net)return;
 stamp[i]=epoch;dista[i]=g;prevv[i]=u;heap.push({g,g,i});
 };
 for(int j:nets[net])if(root(j)==root(r))push(-1,loc(pads[j].p)+(pads[j].l==1?0:N),0);
 int best=600,at=-1;bool hole=false;
 while(!heap.empty()){
 auto [f,g,i]=heap.top();heap.pop();
 if(g!=dista[i])continue;if(g>=best)break;
 if(targets.count(i%N)){at=i;hole=false;break;}
 if((!via[i%N]||via[i%N]==net)&&g+110<best&&goodplane(pos(i),net)){
 best=g+110;at=i;hole=true;}
 int last=i-prevv[i];
 for(int k=0;k<8;k++)push(i,i+dirs[k],g+(k<4?10:14)+(last==dirs[k]||prevv[i]==-1?0:13));
 }
 if(at==-1){cerr<<"power open "<<net<<" "<<pads[r].p.x<<" "<<pads[r].p.y<<"\n";bad++;}
 else{
 Path chain;for(int u=at;u!=-1;u=prevv[u])chain.push_back(u);
 if(hole){draw(net,0,pos(at),pos(at),.45,true);viaPos[net].push_back(pos(at));}
 writepath(chain,net,.075,true);added++;
 }
 done[root(r)]=true;
 }
 cerr<<"power links "<<added<<" failed "<<bad<<"\n";
 out.close();
}
struct Task{
 int n,a,b;double len;Path p;int hits=0;
};
vector<Task> jobs;
vector<int> bynet[2000];
void tasks(){
 vector<tuple<double,int,int>> todo;
 for(auto &[net,v]:nets)if(!plane(net)){
 for(int i:v)for(int j:v)if(j<i&&root(i)!=root(j))todo.emplace_back((pads[i].p-pads[j].p).len(),i,j);
 }
 sort(todo.begin(),todo.end());
 for(auto [d,i,j]:todo)if(root(i)!=root(j)){
 int net=pads[i].n;
 if(pads[j].p.x>170&&pads[j].p.x<197&&pads[j].l==1)swap(i,j);
 bynet[net].push_back(int(jobs.size()));
 jobs.push_back({net,i,j,d});
 pa[root(i)]=root(j);
 }
}
struct Congest{short occ=0,hist=0;};
Congest cost[N*L],vc[N],bc[N];
short holegrid[N];
vector<int> tt,tv,vv;
void stencils(){
 for(int x=-6;x<=6;x++)for(int y=-6;y<=6;y++){
 int k=x*x+y*y,off=x+y*W;
 if(k<4)tt.push_back(off);
 if(k<=14)tv.push_back(off);
 if(k<=30)vv.push_back(off);
 }
}
void update(Path &p,int delta,bool skipholes=false){
 int u=-1;
 for(int i:p){
 for(int d:tt)cost[i+d].occ+=delta;
 for(int d:tv)vc[i%N+d].occ+=delta;if(i/N==0||i/N==2)for(int d:tv)bc[i%N+d].occ+=delta;
 if(u>=0&&abs(i-u)>=N){
 int k=i%N;
 for(int j=0;j<L;j++)if(!thin(i,u)||j==0||j==2)for(int d:tv)cost[k+j*N+d].occ+=delta;
 for(int d:vv){vc[k+d].occ+=delta;bc[k+d].occ+=delta;}
 if(!skipholes)for(int d:vv)holegrid[k+d]+=delta;
 }
 u=i;
 }
}
void updateNet(int n,int delta){for(int j:bynet[n])update(jobs[j].p,delta,true);}
int conflicts(Path &p,bool hist){
 int u=-1,hits=0;
 for(int i:p){
 if(cost[i].occ){
 hits++;if(hist)for(int d:tt)cost[i+d].hist+=d?4:15;
 }
 if(u>=0&&abs(i-u)>=N&&(thin(i,u)?bc:vc)[i%N].occ){
 hits+=5;if(hist)for(int d:tv)(thin(i,u)?bc:vc)[i%N+d].hist+=d?12:56;
 }
 u=i;
 }
 return hits;
}
mt19937 rnd(8932);
static int closed[N*L];
int iteration,penalty;
bool search(Task &task,bool flip,int limit,double weight){
 Ob a=pads[flip?task.b:task.a],b=pads[flip?task.a:task.b];
 int n=a.n,src=loc(a.p),dst=loc(b.p);
 epoch++;priority_queue<Q> heap;
 if((b.l==1||b.l==2)&&block[dst+(b.l==1?0:N)]&&block[dst+(b.l==1?0:N)]!=n)return false;
 auto push=[&](int u,int i,int g){
 if(closed[i]==epoch||(stamp[i]==epoch&&dista[i]<=g))return;
 if(block[i]&&block[i]!=n)return;
 auto c=cost[i];
 g+=c.hist+(c.occ?penalty:0);
 if(stamp[i]==epoch&&dista[i]<=g)return;
 stamp[i]=epoch;dista[i]=g;prevv[i]=u;
 int x=abs(i%W-dst%W),y=abs(i%N/W-dst/W);
 int h=int(weight*(10*max(x,y)+4*min(x,y)));
 if(!(layers[i/N]&b.l))h+=220;
 heap.push({g+h,g,i});
 };
 for(int j=0;j<L;j++)if(a.l&layers[j])push(-1,src+j*N,0);
 int count=0;
 while(!heap.empty()&&count<limit){
 auto [f,g,i]=heap.top();heap.pop();
 if(g!=dista[i])continue;
 count++;pops++;closed[i]=epoch;
 if(i%N==dst&&(b.l&layers[i/N])){
 Path path;
 for(int u=i;u!=-1;u=prevv[u])path.push_back(u);
 vector<Point> holes;
 for(int j=1;j<path.size();j++)if(path[j]/N!=path[j-1]/N){
 Point q=pos(path[j]);for(auto t:holes)if((q-t).len()<.45)return false;
 holes.push_back(q);}
 task.p=move(path);return true;
 }
 int last=i-prevv[i];
 for(int k=0;k<8;k++)push(i,i+dirs[k],g+(k<4?10:14)+(last==dirs[k]||abs(last)>=N?0:17));
 int at=i%N;
 if((!via[at]||via[at]==n)&&holegrid[at]==0){
 int vcost=g+265+vc[at].hist+(vc[at].occ?penalty*6:0);
 for(int k=0;k<L;k++)if(k!=i/N)push(i,at+k*N,vcost);
 }
 }
 return false;
}
void save(int round){
 out.open("pathst"+to_string(round)+".txt");out.precision(10);
 for(auto &job:jobs){
 out<<"# "<<job.n<<" "<<job.a<<" "<<job.b<<" "<<job.hits<<"\n";
 writepath(job.p,job.n,.075,false);
 }
 out.close();
}
void run(int maxround){
 vector<int> order(jobs.size());
 iota(order.begin(),order.end(),0);
 for(iteration=0;iteration<maxround;iteration++){
 penalty=min(180,20+iteration*6);
 int fails=0,routed=0; pops=0;
 if(iteration)shuffle(order.begin(),order.end(),rnd);
 for(int j:order){
 auto &job=jobs[j];
 if(iteration&&!job.hits&&!job.p.empty())continue;
 int n=job.n;
 update(job.p,-1);Path old=move(job.p);job.p.clear();updateNet(n,-1);
 bool flip=iteration&&(rnd()%2);
 bool success=search(job,flip,60000,1.24)||search(job,!flip,110000,1.32);
 if(!success){job.p=move(old);fails++;}
 else routed++;
 Path fresh=move(job.p);job.p.clear();updateNet(n,1);job.p=move(fresh);update(job.p,1);
 }
 int clashes=0,bad=0,opens=0;
 for(auto &job:jobs){
 if(job.p.empty()){opens++;continue;}
 updateNet(job.n,-1);
 job.hits=conflicts(job.p,true);
 updateNet(job.n,1);
 clashes+=job.hits;bad+=job.hits!=0;
 }
 cerr<<"round "<<iteration<<" cpu "<<clock()<<" success "<<routed<<" fail "<<fails<<" opens "<<opens<<" bad "<<bad<<" clashes "<<clashes<<" pops "<<pops<<endl;
 save(iteration);
 if(!bad)break;
 }
}
#include "bitune.h"
#ifndef FINALIZE
int main(int argc,char**argv){
 freopen("run4.log","w",stderr);
 setup();finishPower();stencils();tasks();
 cerr<<"jobs "<<jobs.size()<<endl;
 solve(atoi(argv[1]));
}



#endif
