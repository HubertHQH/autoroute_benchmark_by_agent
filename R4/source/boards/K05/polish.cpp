// RoyalBlue54L grid router
#include <iostream>
#include <fstream>
#include <cmath>
#include <iomanip>
#include <algorithm>
#include <queue>
#include <vector>
#include <random>
#include <chrono>
#include <set>
using namespace std;
constexpr int W=1200,H=480,N=W*H,L=4,M=N*L,V=3,R=V*M,K=R+N;
constexpr double S=.05,X0=119.,Y0=93.;
constexpr double widths[]={.1,.15,.2,.35};
double X(int i){return X0+(i%W)*S;}
double Y(int i){return Y0+(i%N/W)*S;}
int ind(double x,double y){return lround((x-X0)/S)+W*lround((y-Y0)/S);}
int del[]={1,1+W,W,W-1,-1,-1-W,-W,1-W};
struct Pad{int n;double x,y,w,h,r;int l,usb;int id(){return ind(x,y);}};
Pad p[500];int P;
struct Cell{short block=0,busy=0;};
Cell cells[K];
int hist[M+N],bad[M+N],d[M],pr[M],par[500],target[M],tooClose[N];bool done[M];
int root(int i){return par[i]==i?i:par[i]=root(par[i]);}
void put(int i,int n){auto &a=cells[i].block;if(!a)a=n;else if(a!=n)a=-1;}
int mask(int l){return l==3?15:l;}
bool usb(int n){return n==34||n==37;}
bool plane(int n){return n==1||n==28||n==5;}
int thickness(int n){
 switch(n){
 case 4:case 15:case 29:case 35:case 36:case 82:return 2;
 case 1:case 28:case 5:case 52:case 54:case 55:case 62:return 1;
 default:return 0;}
}
void paint(double x,double y,double w,double h,double r,int ls,int n,double noVia=0){
 int i0=ind(x,y),dx=int((w/2+.6)/S),dy=int((h/2+.6)/S);
 for(int yy=max(0,i0/W-dy);yy<=min(H-1,i0/W+dy);yy++)
 for(int xx=max(0,i0%W-dx);xx<=min(W-1,i0%W+dx);xx++){
  int i=yy*W+xx;
  double a=max(0.,abs(X(i)-x)-w/2+r),b=max(0.,abs(Y(i)-y)-h/2+r),ds=sqrt(a*a+b*b)-r;
  if(ds<noVia&&noVia>0)put(i+R,-1);
  ds-=usb(n)?.2032:.15;
  if(ds<.176)put(i+R,n);
  for(int t=0;t<V;t++)if(ds<widths[t]/2+.0031){
   for(int z=0;z<L;z++)if((ls>>z)&1)put(i+z*N+t*M,n);
  }
 }
}
vector<int> disc[V+1][V+1],same;
struct Line{int a,b,t;};
struct Net{
 int n=0,th=0;
 vector<int> pads;
 vector<vector<int>> paths;
 vector<int> occ,points,vias;
 vector<Line> lines;
 int misses=0;
 void stamp(int add){for(int i:occ)cells[i].busy+=add;}
 void clear(){occ.clear();points.clear();vias.clear();lines.clear();paths.clear();misses=0;}
 void draw(){
  for(auto &path:paths){
   int st=0;
   for(int j=0;j<path.size();j++){
    int i=path[j],z=i/N,k=i%N;
    if(z<L){
     points.push_back(i);
     for(int t=0;t<=V;t++){
      int pos=t==V?R+k:t*M+i;
      for(int delta:disc[th][t])occ.push_back(pos+delta);
     }
    }
    if(!j)continue;
    if(path[j-1]/N!=z){
     vias.push_back(k);
     for(int t=0;t<=V;t++)for(int l=0;l<(t==V?1:L);l++)
      for(int delta:disc[V][t])occ.push_back(k+t*M+l*N+delta);
    }
    if(j==path.size()-1||path[j+1]-i!=i-path[j-1]){
     lines.push_back({path[st],i,path[st]/N!=z?V:th});st=j;
    }
   }
  }
  sort(occ.begin(),occ.end());occ.erase(unique(occ.begin(),occ.end()),occ.end());
 }
 int conflicts(bool history){
  int c=0;
  for(int i:points)if(cells[th*M+i].busy){
   c++;
   if(history)bad[i]=1;
  }
  for(int i:vias)if(cells[R+i].busy){
   c+=8;if(history)bad[M+i]=1;
  }
  return c;
 }
};
Net nets[150];
vector<int> ns;
void init(){
 for(int i=0;i<N;i++){
  double x=X(i),y=Y(i);
  if(x<119.5||x>171.9||y<93.95||y>116.0||(x>171.18&&y>99.25&&y<110.7)){
   put(i+R,-1);
   for(int j=0;j<V*L;j++)put(i+j*N,-1);
  }
  if(x>127.77&&x<129.45&&y>103.5&&y<106.45)put(i+R,-1);
 }
 for(int y=-12;y<=12;y++)for(int x=-12;x<=12;x++){
  double d=hypot(x,y)*S;
  for(int a=0;a<=V;a++)for(int b=0;b<=V;b++){
   double minD=.15+.5*(widths[a]+widths[b]);
   if(d<minD-1e-6 || (a==0&&b==0&&abs(x)+abs(y)==7&&abs(abs(x)-abs(y))==1))disc[a][b].push_back(y*W+x);
  }
  if(d<.48)same.push_back(y*W+x);
 }
 ifstream in("data");
 while(true){
  int i=P;auto &a=p[i];par[i]=i;
  if(!(in>>a.n>>a.x>>a.y>>a.w>>a.h>>a.r>>a.l>>a.usb))break;
  P++;if(!a.l)continue;
  paint(a.x,a.y,a.w,a.h,a.r,mask(a.l),a.n,a.l==3?.24:(.215));
  if(a.n<1)continue;
  for(int j=0;j<i;j++){
   auto b=p[j];if(a.n!=b.n||!(a.l&b.l))continue;
   if(abs(a.x-b.x)<(a.w+b.w)/2-.01&&abs(a.y-b.y)<(a.h+b.h)/2-.01)par[root(i)]=root(j);
  }
 }
 int n,l;double x,y,u,v,w;
 ifstream fixed("fixed");
 while(fixed>>n>>x>>y>>u>>v>>l>>w){
  int steps=1+int(hypot(u-x,v-y)/.02);
  for(int k=0;k<=steps;k++)
   paint(x+(u-x)*k/steps,y+(v-y)*k/steps,w,w,w/2,l<0?15:1<<l,n,l<0?.29:0);
 }
 for(int i=0;i<P;i++){
  int n=p[i].n;if(n<1||!p[i].l||usb(n)||root(i)!=i)continue;
  nets[n].pads.push_back(i);
 }
 for(int n=1;n<150;n++)if(nets[n].pads.size()>1){
  ns.push_back(n);nets[n].n=n;nets[n].th=thickness(n);
 }
}
struct State{int f,g,i;bool operator<(const State &s)const{return f==s.f?g<s.g:f>s.f;}};
vector<int> changed;
int penalty=20,vc=430,turn=27,factor=115,roundno;
bool hard=false; int variant=0; int planeVia=280;
int expanded=0;
vector<int> findpath(Net &net,const vector<int>&src,int t,bool power){
 int n=net.n,th=net.th,goal=p[t].id(),gl=mask(p[t].l);
 Cell *B=cells+th*M,*Vb=cells+R;
 priority_queue<State> q;
 for(int i:changed)d[i]=0,done[i]=false;
 changed.clear();
 auto add=[&](int i,int g,int prev){
  if(done[i]||(d[i]&&d[i]<=g))return;
  if(!d[i])changed.push_back(i);
  d[i]=g;pr[i]=prev;
  int x=abs(i%W-goal%W),y=abs(i%N/W-goal/W);
  int h=power?0:((max(x,y)*10+min(x,y)*4)*factor/100+((gl&(1<<(i/N)))?0:vc));
  q.push({h+g,g,i});
 };
 auto valid=[&](Cell b){return (!b.block||b.block==n)&&(!hard||!b.busy);};
 for(int i:src)if(valid(B[i]))add(i,1,-1);
 int end=-1,best=1e9;bool lastVia=false;
 while(!q.empty()&&changed.size()<(hard?280000:750000)){
  auto [f,g,i]=q.top();q.pop();if(f>=best)break;if(done[i])continue;done[i]=true;expanded++;
  int k=i%N,z=i/N;
  if(power?target[i]:k==goal&&(gl&(1<<z))){end=i;lastVia=false;break;}
  if(!tooClose[k]&&valid(Vb[k])){
   int h=g+(power?planeVia:vc)+hist[M+k]+(Vb[k].busy?penalty*8:0);
   if(power){if(h<best){end=i;best=h;lastVia=true;}}
   else for(int l=0;l<L;l++)if(l!=z&&valid(B[k+l*N]))add(k+l*N,h,i);
  }
  for(int j=0;j<8;j++){
   int a=i+del[j];if(done[a]||!valid(B[a]))continue;
   int bend=pr[i]<0||pr[i]/N!=z||i-pr[i]==del[j]?0:turn;
   if(bend){
    int prev=pr[i],dot=(i%W-prev%W)*(a%W-i%W)+(i%N/W-prev%N/W)*(a%N/W-i%N/W);
    if(dot<=0)bend+=75;
    if(hard&&pr[prev]>=0&&prev-pr[prev]!=i-prev)bend+=20;
   }
   int cost=10+(j%2)*4+bend+hist[a]+(B[a].busy?penalty:0);
   add(a,g+cost,i);
  }
 }
 vector<int> path;
 if(end<0)return path;
 if(lastVia)path.push_back(end%N+M);
 for(int i=end;i>=0;i=pr[i])path.push_back(i);
 return path;
}
vector<int> pins(int i){
 vector<int> res;
 for(int j=0;j<P;j++)if(root(j)==i&&p[j].l){
  int a=p[j].id();
  if(p[j].n==1&&p[j].l==1&&p[j].w>=2.0){
   int dx=(p[j].w/2-.10)/S,dy=(p[j].h/2-.10)/S;
   for(int x=-dx;x<=dx;x++){res.push_back(a+x+dy*W);res.push_back(a+x-dy*W);}
   for(int y=-dy;y<=dy;y++){res.push_back(a+dx+y*W);res.push_back(a-dx+y*W);}
  }
  if(X(a)<119.5||X(a)>171.9||Y(a)<93.95||Y(a)>116.)continue;
  for(int z=0;z<L;z++)if(mask(p[j].l)&(1<<z))res.push_back(a+z*N);
 }
 return res;
}
void route(Net&net){
 net.clear();int n=net.n;bool power=plane(n);
 vector<int> tree,holes,left;
 auto include=[&](int i){if(!target[i])tree.push_back(i),target[i]=1;};
 auto addpad=[&](int i){for(int k:pins(i))include(k);};
 for(int i:net.pads){
  auto pp=pins(i);
  if(power&&pp.size()>=4&&i!=223)addpad(i);else left.push_back(i);
 }
 if(!power){
  int first=left.front();double best=1e9;
  for(int i:left)for(int j:left)if(i!=j){
   double a=hypot(p[i].x-p[j].x,p[i].y-p[j].y)+((p[i].l&p[j].l)?0:1.8);
   if(a<best)first=i,best=a;
  }
  if(variant)first=left[(variant-1)%left.size()]; addpad(first);left.erase(find(left.begin(),left.end(),first));
 }else{
  if(variant)shuffle(left.begin(),left.end(),mt19937(variant));else stable_sort(left.begin(),left.end(),[](int a,int b){return min(p[a].w,p[a].h)<min(p[b].w,p[b].h);});
 }
 while(!left.empty()){
  int t=left.front();
  if(!power){
   double best=1e12;
   for(int j:left)for(int i:tree){
    double a=hypot(p[j].x-X(i),p[j].y-Y(i))+((mask(p[j].l)&(1<<(i/N)))?0:1.8);
    if(a<best)t=j,best=a;
   }
  }
  left.erase(find(left.begin(),left.end(),t));
  vector<int> path=power?findpath(net,pins(t),t,true):findpath(net,tree,t,false);
  if(path.empty()){
   cerr<<"missing "<<n<<" "<<t<<"\n";net.misses++;continue;
  }
  for(int j=0;j<path.size();j++){
   int i=path[j];
   if(i<M)include(i);
   if(j&&path[j-1]/N!=i/N){
    int k=i%N;holes.push_back(k);
    for(int l=0;l<L;l++)include(k+l*N);
    for(int a:same)tooClose[k+a]=1;
   }
  }
  net.paths.push_back(path);addpad(t);
 }
 for(int i:tree)target[i]=0;
 for(int i:holes)for(int a:same)tooClose[i+a]=0;
 net.draw();
}
void save(string filename){
 ofstream out(filename);
 out<<setprecision(10);
 for(int n:ns)for(auto [i,j,t]:nets[n].lines){
  int l=t==V?-1:i/N;
  out<<n<<" "<<X(i)<<" "<<Y(i)<<" "<<X(j)<<" "<<Y(j)<<" "<<l<<" "<<widths[t]<<"\n";
 }
}
void history(int h){
 for(int i=0;i<M+N;i++)if(bad[i]){
  bad[i]=0;
  for(int y=-3;y<=3;y++)for(int x=-3;x<=3;x++){
   int r=x*x+y*y;
   if(r>10)continue;
   int pos=i+W*y+x;
   hist[pos]+=i>=M?h*(12-r)/2:(r<2?h/2:1);
  }
 }
}
void load(const string& name){
 ifstream f(name);
 int n,l;double x,y,u,v,w;
 while(f>>n>>x>>y>>u>>v>>l>>w){
  Net& net=nets[n];
  int i=ind(x,y),j=ind(u,v);vector<int> path;
  if(l==-1)path={i,i+N};
  else{
   int dx=j%W-i%W,dy=j/W-i/W;
   int count=max(abs(dx),abs(dy));
   for(int a=0;a<=count;a++)path.push_back(i+a*(dx/count+W*(dy/count))+l*N);
  }
  net.paths.push_back(path);
 }
 for(int n:ns){nets[n].draw();nets[n].stamp(1);}
}
double score(Net& net){
 double c=0;int prev=-1,last=-1;
 for(auto [a,b,t]:net.lines){
  double len=hypot(X(a)-X(b),Y(a)-Y(b));
  if(t==V)c+=plane(net.n)?2.1:4.2;
  else{
   c+=len+.28;
   if(len<.15)c+=.14;
   if(a==last&&prev/N==a/N&&prev>=0){
    double dot=(X(a)-X(prev))*(X(b)-X(a))+(Y(a)-Y(prev))*(Y(b)-Y(a));
    if(dot<.00001)c+=1.;
   }
  }
  prev=a;last=b;
 }
 return c;
}
int main(int argc,char**argv){
 auto start=chrono::steady_clock::now();
 init();load(argv[1]);
 mt19937 rng(136);
 hard=true;
 int passes=argc>2?atoi(argv[2]):6;
 for(roundno=0;roundno<passes;roundno++){
  vector<int> list=ns;shuffle(list.begin(),list.end(),rng);
  factor=roundno==0?108:roundno%2==1?100:103;
  turn=roundno==0?49:roundno%3==1?65:42;
  vc=roundno%2==0?790:620;
  planeVia=roundno%3==0?308:roundno%3==1?370:245;
  int vias=0,lines=0,changedN=0;
  double sc=0;expanded=0;
  for(int n:list){
   Net& net=nets[n];net.stamp(-1);
   Net keep=move(net);
   net=Net{};net.n=n;net.th=keep.th;net.pads=keep.pads;
   variant=roundno==0?0:(plane(n)?rng()%901+1:1+(roundno-1)%net.pads.size());
   route(net);
   if(net.misses||((!plane(n)||roundno)&&score(net)>=score(keep)-.001)) net=move(keep);
   else changedN++;
   net.stamp(1);
   vias+=net.vias.size();lines+=net.lines.size();
   sc+=score(net);
  }
  cerr<<"round "<<roundno<<" score "<<sc<<" vias "<<vias<<" lines "<<lines<<" changed "<<changedN<<" exp "<<expanded<<" sec "<<chrono::duration<double>(chrono::steady_clock::now()-start).count()<<"\\n";
  save("out");
 }
}
