#include "legallib.h"
short owner[N];bool locknet[1000];int calls;
void tag(const Net&r,int val){for(auto&p:r.paths)for(int k:p)owner[k]=val?r.n:0;}
void paint(int n,int val){auto&r=routes[n];stamp(r,val);tag(r,val>0);}
vector<int> bound;
const int LIMIT=18000;
int flood(int n,int i,bool collect=false){
 gen++;static vector<int> q;q.clear();
 if(collect)bound.clear();
 for(int z=0;z<L;z++)if((pad[i].m>>z)&1){
 int k=pad[i].p+z*S;
 if(!grid[k].occ)visited[k]=gen,q.push_back(k);else if(collect)bound.push_back(k);
 }
 for(int t=0;t<q.size()&&q.size()<LIMIT;t++){
 int k=q[t];
 for(int d:dx){
 int u=k+d;Cell&c=grid[u];
 if(abs(visited[u])==gen||(c.pad&&c.pad!=n))continue;
 if(!c.occ)visited[u]=gen,q.push_back(u);
 else if(collect)bound.push_back(u),visited[u]=-gen;
 }
 int a=xy(k);Cell&v=grid[VL+a];
 if(viavis[a]!=gen&&(!v.pad||v.pad==n)){
 viavis[a]=gen;
 if(v.occ){if(collect)bound.push_back(VL+a);continue;}
 for(int l=0;l<L;l++)if(visited[a+l*S]!=gen)visited[a+l*S]=gen,q.push_back(a+l*S);
 }
 }
 return q.size();
}
int closepad(int n){
 int u=-1,best=LIMIT;
 for(int i:nets[n]){
 int a=flood(n,i);
 if(a<best)best=a,u=i;
 if(best<200)break;
 }
 return u;
}
vector<int> victims(int n,int padid,int level){
 int orig=flood(n,padid,true);
 int counts[1000]={};
 for(int k:bound){
 if(k<VL){
 for(int d:tt)counts[owner[k+d]]++;
 for(int d:tv)counts[owner[VL+xy(k)+d]]++;
 }else{
 for(int d:vvlist)counts[owner[k+d]]++;
 for(int z=0;z<L;z++)for(int d:tv)counts[owner[xy(k)+z*S+d]]++;
 }}
 vector<pair<double,int>> opt;
 for(int m:ids)if(counts[m]&&!locknet[m]&&!routes[m].miss){
 stamp(routes[m],-1);
 int a=flood(n,padid);
 stamp(routes[m],1);
 if(a<=orig)continue;
 double cost=log(1.+a-orig)+((a>=LIMIT)?5:0)-.45*log(1.+nets[m].size())+(rng()%100)*.005;
 opt.push_back({-cost,m});
 }
 sort(opt.begin(),opt.end());vector<int> result;
 for(auto [d,m]:opt)result.push_back(m);
 return result;
}
double timeout;
bool solveHard(int n,int allowed=0){
 auto&r=routes[n];
 calls++;
 usebi=true;weight=130+rng()%22;budget=200000;
 solve(r);
 if(r.miss>allowed&&r.order.size()<=12&&r.order.size()>2){
 vector<int> rev=r.order;reverse(rev.begin(),rev.end());
 auto order=r.order,anchor=r.anchor;
 r.order=rev;r.anchor[0]=rev[0];
 for(int t=1;t<rev.size();t++){
 int best=100000,a;
 for(int i=0;i<t;i++)if(oct(pad[rev[t]].p,pad[rev[i]].p)<best)best=oct(pad[rev[t]].p,pad[rev[i]].p),a=rev[i];
 r.anchor[t]=a;
 }
 solve(r);r.order=order;r.anchor=anchor;
 }
 return r.miss<=allowed;
}
bool displace(int n,int deep,int maxdrop,int allowed=0,bool start=true){
 if(sec()>=timeout)return false;
 Net&r=routes[n],old=r;
 if(start&&solveHard(n,allowed)){
 paint(n,1);return true;
 }
 r=old;
 if(deep<=0)return false;
 int p=closepad(n);if(p<0)return false;
 auto list=victims(n,p,deep);
 if(list.size()>9)list.resize(9);
 vector<int> possible;
 for(int m:list){
 if(sec()>=timeout)break;
 paint(m,-1);locknet[m]=true;
 if(solveHard(n,allowed)){
 paint(n,1);
 auto temp=routes[m];
 if(solveHard(m)){
 paint(m,1);locknet[m]=false;
 cerr<<m<<"->"<<n<<" ";return true;
 }
 routes[m]=move(temp);
 paint(n,-1);possible.push_back(m);
 }
 r=old;locknet[m]=false;paint(m,1);
 }
 if(deep>1){
 for(int m:possible){
 if(sec()>=timeout)break;
 paint(m,-1);locknet[m]=true;
 if(solveHard(n,allowed)){
 paint(n,1);
 if(displace(m,deep-1,maxdrop,0,true)){
 locknet[m]=false;cerr<<m<<"->"<<n<<" ";return true;
 }
 paint(n,-1);
 }
 r=old;locknet[m]=false;paint(m,1);
 }
 }
 if(maxdrop>1&&deep>1){
 for(int m:list){
 if(sec()>=timeout)break;
 if(find(possible.begin(),possible.end(),m)!=possible.end())continue;
 auto backup=vector<Net>(routes,routes+1000);
 locknet[m]=true;paint(m,-1);
 if(displace(n,deep-1,1,allowed,false)){
 if(displace(m,deep-1,1)){
 locknet[m]=false;cerr<<m<<"*>"<<n<<" ";return true;
 }
 for(int z:ids)if(z!=m&&(z==n||routes[z].paths!=backup[z].paths)){
 paint(z,-1);routes[z]=move(backup[z]);if(z!=n)paint(z,1);
 }
 }
 locknet[m]=false;paint(m,1);
 }
 }
 r=old;
 return false;
}
int pushmain(int argc,char**argv){
 init();string file=argv[1];restore(argv[2]);info();hard=true;
 for(int k=0;k<N;k++)grid[k].hist=0;
 for(int n:ids)tag(routes[n],1);
 vector<int> order=ids;
 for(int d=1;d<=atoi(argv[3]);d++){
 shuffle(order.begin(),order.end(),rng);
 for(int n:order)if(routes[n].miss){
 paint(n,-1);locknet[n]=true;calls=0;
 timeout=sec()+atof(argv[4]);
 cerr<<"d"<<d<<" n"<<n<<" ";
 bool success=displace(n,d,2,routes[n].miss-1);
 if(!success)paint(n,1);
 locknet[n]=false;
 cerr<<(success?"success":"fail")<<" calls "<<calls<<" "<<sec()<<endl;
 if(success)checkpoint(file);
 }
 info();checkpoint(file+to_string(d));
 }
 checkpoint(file);output(file);
 return 0;
}
