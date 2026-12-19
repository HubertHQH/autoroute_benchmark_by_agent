#include <algorithm>
#include <array>
#include <vector>
#include <map>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <cmath>
#include <queue>
#include <ctime>
#include <random>
#include <numeric>
#include <set>
using namespace std;
#ifndef RES
#define RES 12
#endif
constexpr int R=RES,W=122*R,H=62*R,S=W*H,Z=6,V=Z*S,M=S*(Z+1),C=5;
constexpr double X=29,Y=68,D=1./R;
constexpr int L[]={0,2,5,7,4,3,8};
int id(int x,int y,int z=0){return x+W*y+S*z;}
int x(int p){return p%W;}
int y(int p){return p%S/W;}
int z(int p){return p/S;}
double xx(int p){return X+x(p)*D;}
double yy(int p){return Y+y(p)*D;}
int dist(int p,int q){int a=abs(x(p)-x(q)),b=abs(y(p)-y(q));return 10*max(a,b)+4*min(a,b);}
struct Pad{
 int n,mask,shape; double l,t,r,b,u,v;string c,ref,num,name;
 int p;
};
struct Edge{
 int i,j;
 vector<int> path;
 int bad=0;
};
struct Net{
 int n=0,k=0,pair=0,len=0,fail=0,conf=0;
 vector<int> pts;
 vector<Edge> edges;
 string name;
};
vector<Pad> pads;
Net nets[2000];
vector<int> order;
bool plane(int n){return n==1||n==87||n==99;}
double rad(int k){return k>=3?.08:.0625;}
int cls(string c){
 if(c=="Default")return 0;
 if(c=="PoE")return 1;
 if(c.find("100Ohm")!=string::npos)return 2;
 if(c.find("PCIE")!=string::npos||c.find("2.0")!=string::npos)return 4;
 return 3;
}
double gap(int a,int b,bool tracks){
 if((a==1&&b==0)||(a==0&&b==1))return .5;
 return tracks&&(a==2||b==2||a==3||b==3)?.2:.125;
}
struct Space{short fixed; unsigned short used;};
Space occ[C][M];
unsigned short hist[M];
int vias,done,failed;
int dirs[8]={1,W+1,W,W-1,-1,-1-W,-W,1-W};
void mark(short &a,int n){if(!a)a=n?n:-1;else if(a!=n)a=-1;}
void block(const Pad&a){
 int n=a.n,k=cls(a.c);
 double radius=(a.shape==0||a.shape==2)?min(a.r-a.l,a.b-a.t)/2:0.;
 const double h=.8;
 for(int i=max(0,int((a.l-X-h)/D));i<=min(W-1,int((a.r-X+h)/D));i++)
 for(int j=max(0,int((a.t-Y-h)/D));j<=min(H-1,int((a.b-Y+h)/D));j++){
  int p=id(i,j);
  double dx=max({a.l+radius-xx(p),xx(p)-a.r+radius,0.}),dy=max({a.t+radius-yy(p),yy(p)-a.b+radius,0.});
  double g=sqrt(dx*dx+dy*dy)-radius;
  if(a.ref=="R50"){
    double u=xx(p)-a.u,v=yy(p)-a.v;
    dx=max(0.,abs(u-v)*.7071067812-.05);
    dy=max(0.,abs(u+v)*.7071067812-.15);
    g=hypot(dx,dy)-.05;
  }
  bool thermal=(a.ref=="U10"&&a.num=="41"||a.ref=="U36"&&a.num=="43");
  for(int c=0;c<C;c++){
   double clr=n<0?.004:gap(k,c,false);
   if(g<clr+.225-1e-7)mark(occ[c][p+V].fixed,((g<.145&&!thermal)||a.mask==255)?-1:n);
   if(g<clr+rad(c)+.008-1e-7)for(int m=0;m<Z;m++)if((a.mask>>L[m])&1)mark(occ[c][p+m*S].fixed,n);
  }
 }
}
vector<int> kernel[C][C][4],closevia;
void init(){
 ifstream in("pads.txt");
 Pad a;
 map<string,int> names;
 while(in>>a.n>>a.mask>>a.shape>>a.l>>a.t>>a.r>>a.b>>a.u>>a.v>>a.c>>a.ref>>a.num>>a.name){
  a.p=id(round((a.u-X)/D),round((a.v-Y)/D),a.mask==128?3:0);
  if(a.n>0){
   Net &t=nets[a.n];t.n=a.n;t.k=cls(a.c);t.name=a.name;names[t.name]=t.n;
   t.pts.push_back(pads.size());
  }
  pads.push_back(a);block(a);
 }
 for(Pad &a:pads)if(a.ref=="J7"&&a.num=="MP1")a.p=id(round((144-X)/D),round((80.25-Y)/D),3);
 for(int p=0;p<S;p++){
  double edge=min({xx(p)-29.75,149.75-xx(p),yy(p)-68.75,128.75-yy(p)});
  if(edge>.63)continue;
  for(int k=0;k<C;k++){
   if(edge<.626)occ[k][p+V].fixed=-1;
   if(edge<.401+rad(k))for(int e=0;e<Z;e++)occ[k][p+e*S].fixed=-1;
  }
 }
 for(int i=-R;i<=R;i++)for(int j=-R;j<=R;j++){
   double d=hypot(i,j)/R;
   if(d<.46)closevia.push_back(id(i,j));
   for(int a=0;a<C;a++)for(int b=0;b<C;b++)for(int type=0;type<4;type++){
    double safe=gap(a,b,!type)+(type&1?.225:rad(a))+(type&2?.225:rad(b));
    double check=d;
    if(type!=3&&abs(abs(i)-abs(j))==1)check=(abs(i)+abs(j))*D/sqrt(2.);
    if(check<safe-1e-7)kernel[a][b][type].push_back(id(i,j));
   }
 }
 for(auto&t:nets)if(t.pts.size()>1){
  order.push_back(t.n);
  string s=t.name;
  if(t.k>1){
   char &c=s.back();if(c=='P'||c=='N')c=c=='P'?'N':'P';else if(c=='+'||c=='-')c=c=='+'?'-':'+';else s="";
   if(names.count(s))t.pair=names[s];
  }
  if(plane(t.n)){
   for(int i:t.pts)if(pads[i].mask!=255||pads[i].ref=="SP8")t.edges.push_back({i,-1});
   continue;
  }
  vector<int> todo=t.pts;
  int best=1e9,first=0;
  for(int i:todo)for(int j:todo)if(i!=j){
    int d=dist(pads[i].p,pads[j].p)+((pads[i].mask&pads[j].mask)?0:300);
    if(d<best)best=d,first=i;
  }
  todo.erase(find(todo.begin(),todo.end(),first));vector<int> tree{first};
  while(todo.size()){
   int val=1e9,bi=-1,bj=-1;
   for(int i:todo)for(int j:tree){
    int d=dist(pads[i].p,pads[j].p)+((pads[i].mask&pads[j].mask)?0:300);
    if(d<val)val=d,bi=i,bj=j;
   }
   todo.erase(find(todo.begin(),todo.end(),bi));tree.push_back(bi);
   t.edges.push_back({bi,bj});t.len+=val;
  }
 }
 sort(order.begin(),order.end(),[](int a,int b){auto&A=nets[a],&B=nets[b];return A.len<B.len;});
}
void paint(Net&t,int delta){
 for(int b=0;b<C;b++){
  auto grid=occ[b];
  auto &ker=kernel[t.k][b];
  for(auto &e:t.edges)for(int p:e.path){
   if(p<V){
    for(int d:ker[0])grid[p+d].used+=delta;
    int q=p%S+V;
    for(int d:ker[2])grid[q+d].used+=delta;
   }else{
    for(int q=p-V;q<V;q+=S)for(int d:ker[1])grid[q+d].used+=delta;
    for(int d:ker[3])grid[p+d].used+=delta;
   }
  }
 }
}
struct Visit{int g,prev;};
Visit vis[M];
short owner[M];unsigned char closed[M];
unsigned char ownvia[S],pref[M];
vector<int> touches;
vector<int> targets;
void own(int p){
 if(p>=V){
   for(int d:closevia)ownvia[p-V+d]++;
   for(int q=p-V;q<V;q+=S)own(q);
 }
 if(!owner[p]){owner[p]=1;targets.push_back(p);}
}
void clearown(){
 for(int p:targets){
   owner[p]=0;
   if(p>=V)for(int d:closevia)ownvia[p-V+d]--;
 }
 targets.clear();
}
void ownpad(int i){
 Pad&a=pads[i];
 if(a.mask==255){
  for(int p=a.p;p<V;p+=S)own(p);
 }else own(a.p);
}
int tcost=15,vcost=90,viaFee=380,weight=16,iteration;
long long visits;
struct Item{int f,g,p;bool operator<(const Item&a)const{return f>a.f||(f==a.f&&g<a.g);}};
vector<int> seen;
bool search(Net&t,Edge&e,int cap,bool strict){
 int n=t.n,k=t.k;
 auto grid=occ[k];int a=pads[e.i].p,b=e.j<0?-1:pads[e.j].p;
 int goal[2]={b,a};
 bool through[2]={b>=0&&pads[e.j].mask==255,pads[e.i].mask==255};
 int costLimit=strict?100000000:0;
 priority_queue<Item> Q[2];
 int fin[2]={-1,-1},opt=100000000,last=0;
 int sign=1,side=0;
 auto add=[&](int p,int g,int parent){
   auto [fixed,used]=grid[p];
   if(fixed&&fixed!=n)return;
   if(strict&&used)return;
   int old=vis[p].g*sign;
   if(old>0&&(old<=g||closed[p]))return;
   if(old<0){
     if(g-old<opt){
      opt=g-old;fin[side]=parent;fin[1-side]=p;
     }
     return;
   }
   if(used)g+=tcost;
   if(!strict)g+=hist[p];
   if(old&&old<=g)return;
   int h=b<0?0:dist(p,goal[side])*weight/10+((!through[side]&&z(p)!=z(goal[side]))?viaFee/3:0);
   if(!old)seen.push_back(p);
   vis[p]={sign*g,parent};
   Q[side].push({g+h,g,p});
 };
 auto start=[&](int i){
   int v=pads[i].p;
   add(v,1,-1);
   if(pads[i].mask==255&&b>=0)for(int p=v+S;p<V;p+=S)add(p,1,-1);
 };
 start(e.i);
 if(b>=0){sign=-1;side=1;start(e.j);}
 bool vfinal=false;
 int counter=0; int closest=100000000,first=-1;
 while(cap-->0){
  side=b<0?0:(counter++&1);sign=side?-1:1;
  if(Q[side].empty())break;
  auto [f,g,p]=Q[side].top();Q[side].pop();
  if(g!=sign*vis[p].g)continue;closed[p]=1;
  if(opt<100000000&&(b>=0||g>=opt))break;
  if(!side&&owner[p]){
    fin[0]=p;fin[1]=-1;opt=g;vfinal=false;break;
  }
  int d0=vis[p].prev<0?0:p-vis[p].prev;
  int level=z(p);
  if(b>=0){
   int dg=dist(p,goal[side]);
   if(dg<closest){closest=dg;first=p;}
  }
  for(int c=0;c<8;c++){
   int d=dirs[c],q=p+d;
   int bend=d0&&abs(d0)<S&&d0!=d?22:0;
   int extra=(level==4?2:level==5?4:0);
   if(k>1&&pref[q])extra-=3;
   add(q,g+10+4*(c&1)+bend+extra,p);
  }
  int v=p%S+V;
  auto [fx,used]=grid[v];
  if((fx&&fx!=n)||ownvia[v-V]||(used&&strict)||abs(d0)>=S)continue;
  int viaCost=(used?vcost:0)+(strict?0:hist[v]);
  if(b<0){
    int cost=g+viaCost+47;
    if(cost<opt)opt=cost,fin[0]=p,vfinal=true;
  }else{
    for(int q=v-V;q<V;q+=S)if(q!=p)add(q,g+viaCost+viaFee,p);
  }
 }
 vector<int> path;
 if(fin[0]!=-1){
  for(int p=fin[0];p!=-1;p=vis[p].prev)path.push_back(p);
  reverse(path.begin(),path.end());
  for(int p=fin[1];p!=-1;p=vis[p].prev)path.push_back(p);
 }
 visits+=seen.size();
 for(int p:seen)vis[p].g=0,closed[p]=0;
 seen.clear();
 if(path.empty()&&b>=0&&!strict&&costLimit==0&&cap<=0){
    int w=weight;weight=12;
    if(w!=12){
      bool ok=search(t,e,280000,false);
      weight=w;return ok;
    }
  }
  if(path.empty())return false;
 for(int p:path){
   if(e.path.size()&&z(e.path.back())!=z(p))e.path.push_back(p%S+V);
   e.path.push_back(p);
 }
 if(vfinal)e.path.push_back(path.back()%S+V);
 return true;
}
void favor(Net&t,bool on){
 if(!t.pair)return;
 if(!on){for(int p:touches)pref[p]=0;touches.clear();return;}
 for(auto&e:nets[t.pair].edges)for(int p:e.path)if(p<V){
  for(int d:kernel[0][0][2])if(!pref[p+d])pref[p+d]=1,touches.push_back(p+d);
 }
}
bool joint(int i,int j){
 auto&a=pads[i];auto&b=pads[j];
 if(!(a.mask&b.mask))return false;
 double g=min(a.r,b.r)-max(a.l,b.l),h=min(a.b,b.b)-max(a.t,b.t);
 return g>.04&&h>.04&&((a.u>=b.l&&a.u<=b.r&&a.v>=b.t&&a.v<=b.b)||(b.u>=a.l&&b.u<=a.r&&b.v>=a.t&&b.v<=a.b)||a.num==b.num&&a.ref==b.ref);
}
void route(Net&t,bool strict){
 t.fail=0;
 for(auto&e:t.edges)e.path.clear();
 favor(t,true);
 vector<int> existing;
 if(plane(t.n)){
  for(int i:t.pts)if(pads[i].mask==255&&pads[i].ref!="SP8")ownpad(i),existing.push_back(i);
 }
 for(auto&e:t.edges){
  bool skip=false;
  if(e.j<0){
    for(int u:existing)if(joint(e.i,u)){skip=true;break;}
  }else skip=joint(e.i,e.j);
  if(skip)e.path={pads[e.i].p};
  else if(!search(t,e,e.j<0?18000:strict?60000:85000,strict)){
    t.fail++;
    if(e.j>=0)ownpad(e.i);
    continue;
  }
  ownpad(e.i);
  if(e.j>=0)ownpad(e.j);
  for(int p:e.path)own(p);
  existing.push_back(e.i);
 }
 favor(t,false);clearown();
}
void history(int p,int amt){
 bool via=p>=V;
 for(int i=-2;i<=2;i++)for(int j=-2;j<=2;j++){
  int q=p+id(i,j),r=i*i+j*j;
  int add=r==0?amt:r<=2?amt/2:amt/5;
  hist[q]=min(6000,hist[q]+add);
 }
}
int check(Net&t,bool bump){
 t.conf=0;
 for(auto&e:t.edges){
  e.bad=0;
  for(int p:e.path)if(occ[t.k][p].used){
    e.bad++;
    if(bump)history(p,p>=V?180:23);
  }
  t.conf+=e.bad>0;
 }
 return t.conf+t.fail;
}
void save(string name){
 ofstream out(name+".txt");out<<fixed<<setprecision(6);
 ofstream fail(name+".fail");
 int count=0,failc=0,vc=0;
 for(int n:order){
   Net&t=nets[n];
   for(auto&e:t.edges){
    auto &v=e.path;
    if(v.empty()||e.bad){
     fail<<n<<" "<<t.name<<" "<<e.i<<" "<<e.j<<" "<<pads[e.i].ref<<" "<<pads[e.i].num<<" "<<(e.j<0?"plane":pads[e.j].ref)<<" "<<e.bad<<"\n";
     failc++;continue;
    }
    count++;
    out<<"# "<<n<<" "<<e.i<<" "<<e.j<<"\n";
    for(int i=0;i<v.size();){
     int p=v[i];
     if(p>=V){out<<n<<" 8 "<<xx(p)<<" "<<yy(p)<<" 0 0 0.45\n";vc++;i++;continue;}
     if(i+1==v.size()||v[i+1]>=V){i++;continue;}
     int d=v[i+1]-p;
     i++;
     while(i+1<v.size()&&v[i+1]-v[i]==d&&v[i+1]<V)i++;
     int q=v[i];
     out<<n<<" "<<L[z(p)]<<" "<<xx(p)<<" "<<yy(p)<<" "<<xx(q)<<" "<<yy(q)<<" "<<(t.k>=3?(z(p)==0||z(p)==3?.155:.16):.125)<<"\n";
    }
   }
 }
 cerr<<"saved "<<name<<" done "<<count<<" failed "<<failc<<" vias "<<vc<<" time "<<clock()<<endl;
}
void legal(string name){
 vector<Net> backup;
 for(int n:order)if(nets[n].conf||nets[n].fail){
   Net&t=nets[n];backup.push_back(t);
   paint(t,-1);
   if(check(t,false))route(t,true);
   check(t,false);
   paint(t,1);
 }
 save(name);
 for(auto&t:backup){
   paint(nets[t.n],-1);
   nets[t.n]=move(t);paint(nets[t.n],1);
 }
}
int main(int argc,char**argv){
 int rounds=argc>1?atoi(argv[1]):20;
 string name=argc>2?argv[2]:"try";
 mt19937 rng(31);
 init();
 cerr<<"initialized "<<order.size()<<" nets "<<clock()<<endl;
 vector<int> work=order;
 for(iteration=0;iteration<rounds;iteration++){
  visits=0;
  tcost=min(450,84+iteration*15);vcost=tcost*6;
  int cnt=0;
  for(int n:work){
    Net&t=nets[n];
    if(iteration)paint(t,-1);
    if(!iteration||check(t,false)){
      Net old=t;
      route(t,false);
      if(iteration&&t.fail>old.fail)t=move(old);
      cnt++;
    }
    paint(t,1);
  }
  work.clear();int cf=0,fl=0,cells=0;
  for(int n:order){
   Net&t=nets[n];
   paint(t,-1);
   if(check(t,true))work.push_back(n);
   paint(t,1);
   cf+=t.conf;fl+=t.fail;
   for(auto&e:t.edges)cells+=e.bad;
  }
  cerr<<"iteration "<<iteration<<" rerouted "<<cnt<<" pending "<<work.size()<<" conflicts "<<cf<<" cells "<<cells<<" failed "<<fl<<" visited "<<visits<<" time "<<clock()<<endl;
  if(!cf||iteration+1==rounds||iteration==2||iteration==7||iteration%12==11)legal(name+to_string(iteration));
  if(!cf)break;
  shuffle(work.begin(),work.end(),rng);
 }
}
