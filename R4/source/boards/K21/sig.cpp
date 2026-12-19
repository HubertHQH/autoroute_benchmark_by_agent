#include "b.h"
#include <random>
#include <set>
#include <map>
#include <sstream>
#include <iomanip>
#include <numeric>
struct Task {
 int a,b,d,n;
 vector<int> path;
 int bad=0,turns=0;
 bool plane(){return b<0;}
};
vector<Task> tasks;
int region[2][A],pl[700];
void setup(){
 init();
 pl[423]=1;
 ifstream f("zones.txt");
 int n,l,k;
 while(f>>n>>l>>k){
  pl[n]=l;
  vector<int>x(k),y(k);
  for(int i=0;i<k;i++){double u,v;f>>u>>v;x[i]=round((u-80)*10);y[i]=round((v-44)*10);}
  for(int j=*min_element(y.begin(),y.end());j<*max_element(y.begin(),y.end());j++){
   vector<int> c;
   for(int i=0;i<k;i++)if((y[i]<=j)!=(y[(i+1)%k]<=j))c.push_back(x[i]);
   sort(c.begin(),c.end());
   for(int i=0;i<c.size();i+=2)for(int u=c[i];u<c[i+1];u++)region[l-3][xy(u,j)]=n;
  }
 }
 for(int n=1;n<700;n++){
  auto ids=nets[n];if(ids.size()<2)continue;
  if(pl[n]){
   for(int i:ids)if(ps[i].l!=8)tasks.push_back({i,-1,int(ps[i].seeds.size())-5000,n});
   continue;
  }
  for(int i=1;i<ids.size();i++){
   int d=INT_MAX,s,t;
   for(int j=0;j<i;j++)for(int k=i;k<ids.size();k++){
    int m=dist(ps[ids[j]].p,ps[ids[k]].p);
    if(m<d)d=m,s=j,t=k;
   }
   tasks.push_back({ids[s],ids[t],d,n});swap(ids[i],ids[t]);
  }
 }
 stable_sort(tasks.begin(),tasks.end(),[](const Task&a,const Task&b){return a.d<b.d;});
}
struct Occ {
 int cnt,sum,sq,hist;
 inline void add(int n,int v){cnt+=v;sum+=v*n;sq+=v*n*n;}
 inline bool blocked(int n)const{return cnt&&(sum!=cnt*n||sq!=sum*n);}
};
Occ tr[N],vi[A];
int vc[A],tc[N],vhole[A];
vector<int> tdist,vdist,bdist,hdist;
void offsets(){
 for(int i=-5;i<=5;i++)for(int j=-5;j<=5;j++){
  int k=i*i+j*j,u=i*W+j;
  if(k<=6)tdist.push_back(u);
  if(k<=17)vdist.push_back(u);
  if(k<=33)bdist.push_back(u);
  if(k>0&&k<=20)hdist.push_back(u);
 }
}
void paintVia(int r,int n,int v){
 vc[r]+=v;via[r]+=v*n;
 for(int k:bdist)vi[r+k].add(n,v);
 for(int k:hdist)vhole[r+k]+=v;
 for(int k:vdist)for(int z=0;z<4;z++)tr[r+k+A*z].add(n,v);
}
template<class T,class V>void walk(Task&t,T trackfn,V viafn){
 int last=-1;
 for(int p:t.path){
  if(last!=-1&&Z(p)!=Z(last))viafn(p%A);
  trackfn(p);
  last=p;
 }
 if(t.plane()&&last>=0)viafn(last%A);
}
void paint(Task&t,int v){
 int n=t.n;
 walk(t,[&](int p){
  tc[p]+=v;track[p]+=v*n;
  for(int k:tdist)tr[p+k].add(n,v);
  if(!vm[p%A]||vm[p%A]>0)for(int k:vdist)vi[p%A+k].add(n,v);
  else for(int k:vdist)vi[p%A+k].add(n,v);
 },[&](int p){paintVia(p,n,v);});
}
int check(Task&t,int inc=0){
 int n=t.n,c=0;
 walk(t,[&](int p){
  if(tr[p].blocked(n)){
   ++c;
   if(inc){
    tr[p].hist+=inc;
    for(int k:tdist)tr[p+k].hist+=inc/(abs(k)<=1||k==W||k==-W?3:7);
   }
  }
 },[&](int p){
  if(vi[p].blocked(n)||vhole[p]){
   c+=6;
   if(inc){
    vi[p].hist+=inc*3;
    for(int k:vdist)vi[p+k].hist+=inc*(find(tdist.begin(),tdist.end(),k)!=tdist.end()?2:1);
   }
  }
 });
 return c;
}
int g2[2][N],pp[2][N],closed[2][N];
int goalnet; int attract[N];
int pen=12,weight=12,vcost=315,bend=19,hscale=10;
long long visited;
bool hard=false;
inline int tcost(int p,int n){
 if(mask[p]&&mask[p]!=n)return -1;
 if(n==151&&Y(p)>510||n==152&&Y(p)>435)return -1;
 bool block=tr[p].blocked(n);
 if(hard&&block)return -1;
 int bonus=0;
 if(n==goalnet){
  if(Z(p)>1)return -1;
  if(Z(p)==0&&X(p)<1550-800&&X(p)>(n==151?520:665))return -1;
  bonus=attract[p];
 }
 return tr[p].hist*hscale/10+block*pen+bonus;
}
inline int vprice(int r,int n,int base){
 if(vm[r]&&vm[r]!=n)return -1;
 bool block=vi[r].blocked(n)||vhole[r];
 if(hard&&block)return -1;
 if(!block&&vc[r])return 5;
 return (n==goalnet?base+820:base)+vi[r].hist*hscale/10+block*pen*7;
}
int weightVia=5;
vector<int> route(Task&t,int limit){
 int n=t.n;
 auto &a=ps[t.a],&b=ps[t.plane()?t.a:t.b];
 bool plane=t.plane();
 priority_queue<State> q[2];
 vector<int> used[2];
 int best=INT_MAX,ep=-1;
 auto add=[&](int s,int p,int from,int g){
  if(closed[s][p]||g2[s][p]&&g2[s][p]<=g)return;
  int extra=tcost(p,n);
  if(extra<0)return;
  g+=extra;
  if(g2[s][p]&&g2[s][p]<=g)return;
  if(!g2[s][p])used[s].push_back(p);
  g2[s][p]=g;pp[s][p]=from;
  auto &tgt=s?a:b;
  int h=plane?0:dist(p,tgt.p)*weight/10+(Z(p)!=Z(tgt.p)&&tgt.l!=8?vcost*weightVia/10:0);
  q[s].push({p,g,g+h});
  if(!plane&&g2[1-s][p]&&g+g2[1-s][p]<best){
   best=g+g2[1-s][p];ep=p;limit=min(limit,400);
  }
 };
 for(int p:a.seeds)add(0,p,-1,1+dist(p,a.p)/4);
 if(!plane)for(int p:b.seeds)add(1,p,-1,1+dist(p,b.p)/4);
 vector<int> path;
 while(limit>0){
  int s=--limit%2;
  if(plane)s=0;
  if(q[s].empty())break;
  auto [p,g,f]=q[s].top();q[s].pop();
  if(g2[s][p]!=g)continue;
  if(plane&&g>=best)break;
  closed[s][p]=1;
  visited++;
  int last=pp[s][p]<0?0:p-pp[s][p];
  for(int i=0;i<8;i++){
   int r=p+dir[i];
   int c=(i%2?14:10)+(last&&last!=dir[i]&&abs(last)<A?bend:0);
   if(tc[r]&&track[r]==n*tc[r])c=c/2+1;
   add(s,r,p,g+c);
  }
  int r=p%A;
  if(plane){
   if(n!=423){
    int *reg=region[pl[n]-3];
    if(reg[r]!=n||reg[r+2]!=n||reg[r-2]!=n||reg[r-2*W]!=n||reg[r+2*W]!=n)continue;
   }
   int c=vprice(r,n,132);
   if(c>=0&&g+c<best)best=g+c,ep=p;
  }else if(abs(last)<A){
   int c=vprice(r,n,vcost);
   if(c>=0)for(int z=0;z<4;z++)if(z!=Z(p))add(s,r+z*A,p,g+c);
  }
 }
 if(ep>=0){
  for(int p=ep;p>=0;p=pp[0][p])path.push_back(p);
  reverse(path.begin(),path.end());
  if(!plane)for(int p=pp[1][ep];p>=0;p=pp[1][p])path.push_back(p);
  for(int i=1;i+1<path.size();i++){
   if(Z(path[i-1])!=Z(path[i])&&Z(path[i+1])!=Z(path[i])){
    path.erase(path.begin()+i);
    if(path[i-1]==path[i])path.erase(path.begin()+i);
    --i;
   }
  }
  for(int i=1;i<path.size();i++)if(Z(path[i-1])!=Z(path[i]))
   for(int j=i+1;j<path.size();j++)if(Z(path[j-1])!=Z(path[j])&&dist(path[i],path[j])<48)path.clear();
 }
 for(int s=0;s<2;s++)for(int p:used[s])closed[s][p]=g2[s][p]=0;
 return path;
}
void save(string name,vector<Task>&board){
 ofstream paths(name+".paths"),out(name+".txt"),fail(name+".fail");
 set<int> vias;
 for(int id=0;id<board.size();id++){
  auto &t=board[id];int n=t.n;
  paths<<id<<" "<<t.a<<" "<<t.b<<" "<<n;
  for(int p:t.path)paths<<" "<<p;
  paths<<"\n";
  if(t.path.empty()){
   fail<<id<<" "<<n<<" "<<ps[t.a].ref<<" "<<(t.plane()?"plane":ps[t.b].ref)<<"\n";
   continue;
  }
  out<<"# "<<id<<" "<<n<<"\n";
  auto path=t.path;
  if(t.plane())path.push_back(path.back()%A+(Z(path.back())==0?A:0));
  for(int i=0;i+1<path.size();){
   int j=i+1;
   while(j+1<path.size()&&path[j+1]-path[j]==path[j]-path[j-1])j++;
   if(Z(path[i])==Z(path[j])||vias.insert(path[i]%A).second){
    auto put=[&](int p){out<<" "<<80+X(p)*.1<<" "<<44+Y(p)*.1<<" "<<layers[Z(p)];};
    out<<n;put(path[i]);put(path[j]);out<<" 0.127\n";
   }
   i=j;
  }
 }
}
mt19937 rng(24);
vector<int> order;
int assess(int inc){
 int nf=0,nb=0,c=0;
 for(auto &t:tasks){
  t.bad=check(t,inc);
  if(t.bad)nb++,c+=t.bad;
  if(t.path.empty())nf++;
 }
 cout<<clock()/1000.<<"s "<<visited/1000<<"k empty="<<nf<<" bad="<<nb<<" cells="<<c;
 return nf+nb;
}
void greedy(string name){
 auto copy=tasks;
 int fail=0;
 hard=true;hscale=0;
 for(auto&t:tasks)if(t.bad)paint(t,-1);
 stable_sort(order.begin(),order.end(),[](int a,int b){return tasks[a].bad<tasks[b].bad;});
 vector<int> todo;
 for(int id:order){
  auto&t=tasks[id];
  if(t.path.empty()||t.bad&&check(t))todo.push_back(id);
  else if(t.bad)paint(t,1);
 }
 cout<<" cut="<<todo.size();
 for(int id:todo){
  auto&t=tasks[id];
  t.path=route(t,125000);
  if(t.path.empty())fail++;else paint(t,1);
 }
 cout<<" fail="<<fail<<endl;
 save(name,tasks);
 for(auto&t:tasks)paint(t,-1);
 tasks=move(copy);
 for(auto&t:tasks)paint(t,1);
 hard=false;hscale=10;
}
void read(string name){
 ifstream f(name+".paths");
 string line;
 while(getline(f,line)){
  istringstream s(line);int id,a,b,n,p;s>>id>>a>>b>>n;
  auto&t=tasks.at(id);
  if(t.a!=a||t.b!=b||t.n!=n)throw runtime_error("order");
  while(s>>p)t.path.push_back(p);
  paint(t,1);
 }
}
int main(int argc,char **argv){
 setup();offsets();string name=argv[1];
 if(argc>3)read(argv[3]);
 for(int i=0;i<tasks.size();i++)order.push_back(i);
 for(int iter=0;iter<atoi(argv[2]);iter++){
  pen=min(550,40+iter*6);
  visited=0; if(iter%8==5)weight=14;else weight=12;
  if(iter)shuffle(order.begin(),order.end(),rng);
  for(int id:order){
   auto&t=tasks[id];
   if(!t.path.empty()&&!check(t))continue;
   paint(t,-1);
   auto path=route(t,iter?220000:100000);
   if(!path.empty())t.path=move(path);
   paint(t,1);
  }
  cout<<"it "<<iter<<" ";
  int err=assess(12);
  if(iter%10==0){
   ofstream file(name+"hits.txt");
   for(auto&t:tasks)if(t.bad){
    auto report=[&](int p,char c){file<<t.n<<" "<<c<<" "<<80+X(p)*.1<<" "<<44+Y(p)*.1<<" "<<Z(p)<<" "<<ps[t.a].ref<<" "<<(t.plane()?"plane":ps[t.b].ref)<<"\n";};
    walk(t,[&](int p){if(tr[p].blocked(t.n))report(p,'T');},[&](int p){if(vi[p].blocked(t.n)||vhole[p])report(p,'V');});
   }
  }
  if(iter%15==0||!err||iter+1==atoi(argv[2])){
   save(name+"raw",tasks);
   greedy(name+to_string(iter));
  }else cout<<endl;
  if(!err)break;
 }
}

