#include "base.h"
#include <random>
#include <set>
#include <numeric>
#include <limits>
#include <array>
using vi=vector<int>;
const int V=M*L;
int dirs[]={1,W+1,W,W-1,-1,-W-1,-W,-W+1};
struct Cell{short count=0;short hist=0;};
Cell occ[N+M];
bool ownVia[M];
int iter,penalty,viaCost=400,bend=22,planeCost=150,hs=12,hh=5;
int limit=350000;
bool hard=false;
int work=0;
mt19937 rng(235);
vi offT,offV,offVV,offOwn;
#include "areas.h"
void init(){
 readpads();loadplanes();
 for(int i=-6;i<=6;i++)for(int j=-6;j<=6;j++){
  int d=i*i+j*j,q=i+j*W;
  if(d<=5)offT.push_back(q);
  if(d<16)offV.push_back(q);
  if(d<34)offVV.push_back(q);
  if(d<25)offOwn.push_back(q);
 }
}
struct Item{int f,g,c;bool operator<(const Item&b)const{return f!=b.f?f>b.f:g<b.g;}};
struct Wire{
 vector<vi> paths;
 vi pts,vias;
 int fails=0,conf=0,bends=0,len=0;
 void block(int delta){
  for(int a:pts){
   for(int i:offT)occ[a+i].count+=delta;
   int b=V+a%M;
   for(int i:offV)occ[b+i].count+=delta;
  }
  for(int c:vias){
   for(int i:offVV)occ[V+c+i].count+=delta;
   for(int l=0;l<L;l++)for(int i:offV)occ[c+l*M+i].count+=delta;
  }
 }
 void addvia(int c){
  vias.push_back(c);
  for(int l=0;l<L;l++)goal[c+l*M]=1;
  for(int i:offOwn)ownVia[c+i]=true;
 }
 void clearGoals(){
  for(int c:vias){
   for(int l=0;l<L;l++)goal[c+l*M]=0;
   for(int i:offOwn)ownVia[c+i]=false;
  }
  for(int a:pts)goal[a]=0;
 }
 int conflicts(int inc){
  conf=0;
  auto test=[&](int c){
   if(occ[c].count){
    conf++;
    if(inc){
     int f=c>=V?inc*5:inc;
     occ[c].hist=min(30000,int(occ[c].hist)+f);
     for(int i:dirs)occ[c+i].hist=min(30000,int(occ[c+i].hist)+f/5);
    }
   }
  };
  for(int a:pts)test(a);
  for(int c:vias)test(V+c);
  return conf;
 }
 void emit(ofstream&out,int n)const{
  for(int c:vias)out<<n<<" -1 "<<fx(c)<<" "<<fy(c)<<"\n";
  for(const vi &path:paths){
   for(int i=1;i<path.size();){
    int a=path[i-1],b=path[i++];
    if(a/M!=b/M)continue;
    int dir=b-a;
    while(i<path.size()&&path[i]-b==dir)b=path[i++];
    out<<n<<" "<<a/M<<" "<<fx(a)<<" "<<fy(a)<<" "<<fx(b)<<" "<<fy(b)<<" 0.1\n";
   }
  }
 }
};
map<int,Wire> wires;
bool critical(int n){
 return n==6||n==7||n>=44&&n<=51||n>=68&&n<=71||n>=332&&n<=353||n>=393&&n<=396||n>=488&&n<=500||n>=519&&n<=527||n>=648&&n<=651||n>=663&&n<=670;
}
int closest(int a,int b){
 int dx=abs(xx(a)-xx(b)),dy=abs(yy(a)-yy(b));
 return 10*max(dx,dy)+4*min(dx,dy);
}
void search(Wire &w,Pad t,bool plane){
 int n=t.n;priority_queue<Item> heap;
 vi visited;
 int vc=viaCost+(critical(n)?80:0);
 auto add=[&](int a,int b,int g){
  if(obs[b]&&obs[b]!=n||dista[b]&&dista[b]<=g)return;
  if(occ[b].count){if(hard)return;g+=penalty;}
  if(!hard)g+=occ[b].hist;
  if(dista[b]&&dista[b]<=g)return;
  if(!dista[b])visited.push_back(b);
  dista[b]=g;prevv[b]=a;
  int dx=abs(xx(b)-xx(t.c)),dy=abs(yy(b)-yy(t.c));
  int h=plane?0:(hs*max(dx,dy)+hh*min(dx,dy)+(b/M!=t.l&&!t.drill?vc:0));
  heap.push({g+h,g,b});
 };
 if(plane)add(-1,t.c+t.l*M,1);
 else{
  for(int a:w.pts)add(-1,a,1);
  for(int c:w.vias)for(int l=0;l<L;l++)add(-1,c+l*M,1);
 }
 int end=-1,best=10000000;bool usevia=false;
 while(!heap.empty()&&visited.size()<(plane?160000:limit)){
  Item e=heap.top();heap.pop();
  int a=e.c,c=a%M;
  if(dista[a]!=e.g)continue;
  if(e.g>=best)break;
  if(plane?goal[a]:(c==t.c&&(t.drill||a/M==t.l))){end=a;usevia=false;break;}
  if((!vo[c]||vo[c]==n)&&!ownVia[c]&&(!hard||!occ[V+c].count)){
   int extra=hard?0:occ[V+c].hist+(occ[V+c].count?penalty*6:0);
   if(plane){
    int pc=planeCost;
    if(n==5&&t.r=="J9"&&t.x>155&&t.x<173)pc=110;
    if(t.r[0]=='R'&&n==459)pc+=150;
    int cost=e.g+pc+extra;
    if(cost<best&&planeHere(n,c))end=a,best=cost,usevia=true;
   }else for(int l=0;l<L;l++)if(a/M!=l)add(a,c+l*M,e.g+vc+extra);
  }
  int old=prevv[a],od=old<0||a/M!=old/M?0:a-old;
  for(int i=0;i<8;i++){
   int dir=dirs[i],b=a+dir;
   if(dista[b]&&dista[b]<=e.g+10||obs[b]&&obs[b]!=n)continue;
   int cost=(i%2?14:10)+(od&&dir!=od?bend:0);
   add(a,b,e.g+cost);
  }
 }
 work+=int(visited.size());
 for(int a:visited)dista[a]=0;
 if(end<0){w.fails++;return;}
 vi path;
 int last=0;
 for(int a=end;a>=0;a=prevv[a]){
  path.push_back(a);w.pts.push_back(a);goal[a]=1;
  int b=prevv[a];if(b<0)break;
  if(b/M!=a/M){w.addvia(a%M);last=0;}
  else{
   if(last&&last!=b-a)w.bends++;
   last=b-a;w.len+=(abs(last)==1||abs(last)==W)?10:14;
  }
 }
 if(usevia)w.addvia(end%M);
 w.paths.push_back(move(path));
}
Wire route(int n,int order){
 auto &v=pads[n];
 Wire w;
 vi idx(v.size());iota(idx.begin(),idx.end(),0);
 auto seedpad=[&](Pad &p){for(int l=0;l<L;l++)if(l==p.l||p.drill){w.pts.push_back(p.c+l*M);goal[p.c+l*M]=1;}};
 bool plane=planes[n];
 if(order==1)reverse(idx.begin(),idx.end());else if(order>1)shuffle(idx.begin(),idx.end(),rng);
 if(plane){
  for(auto &p:v)if(p.drill)seedpad(p);
  for(int i:idx)if(!v[i].drill)search(w,v[i],true);
 }else{
  seedpad(v[idx[0]]);
  for(int k=1;k<v.size();k++){
   int best=1e9,m=k;
   for(int j=k;j<v.size();j++){
    auto &t=v[idx[j]];
    for(int a:w.pts){
     int d=closest(a,t.c)+(a/M==t.l||t.drill?0:viaCost/2);
     if(d<best)best=d,m=j;
    }
   }
   swap(idx[k],idx[m]);
   auto &t=v[idx[k]];
   search(w,t,false);
   if(t.drill)seedpad(t);
  }
 }
 w.clearGoals();
 return w;
}
string prefix="a";
ofstream diary;
void save(string name){
 ofstream out(prefix+name+".txt");out<<fixed<<setprecision(6);
 for(auto &it:wires)it.second.emit(out,it.first);
}
vi nets;
void stats(string msg){
 int vias=0,fail=0,b=0,len=0,c=0;
 for(auto &it:wires){auto &w=it.second;vias+=w.vias.size();fail+=w.fails;b+=w.bends;len+=w.len;c+=w.conf;}
 cout<<msg<<" vias "<<vias<<" failed "<<fail<<" conflicts "<<c<<" len "<<len/100.<<" bends "<<b<<" time "<<clock()<<" work "<<work<<endl;
 diary<<msg<<" vias "<<vias<<" failed "<<fail<<" conflicts "<<c<<" len "<<len/100.<<" bends "<<b<<" time "<<clock()<<" work "<<work<<endl;
 work=0;
}
int main(int argc,char **argv){
 if(argc>1)prefix=argv[1];if(argc>2)viaCost=atoi(argv[2]);if(argc>3)planeCost=atoi(argv[3]);
 if(argc>4)rng.seed(atoi(argv[4]));
 diary.open(prefix+".log");init();
 for(auto &it:pads)if(it.second.size()>=2)nets.push_back(it.first);
 vi todo=nets;
 for(iter=0;iter<130;iter++){
  penalty=min(560,22+iter*7);
  if(iter||argc>4)shuffle(todo.begin(),todo.end(),rng);
  for(int n:todo){
   Wire &w=wires[n];w.block(-1);
   if(iter&&w.fails==0&&w.conf&&w.conflicts(0)==0){w.block(1);continue;}
   Wire next=route(n,iter%2);
   if(next.fails&&iter&&w.fails==0){}else w=move(next);
   w.block(1);
  }
  todo.clear();
  for(int n:nets){
   Wire &w=wires[n];
   w.block(-1);
   if(w.conflicts(14+iter/2)||w.fails){todo.push_back(n);diary<<" "<<n<<"("<<w.conf<<","<<w.fails<<")";}
   w.block(1);
  }
  diary<<endl;
  stats(to_string(iter)+" remain "+to_string(todo.size()));
  if(todo.empty()){save("full");break;}
  if(iter%30==29)save("i"+to_string(iter));
 }
}
