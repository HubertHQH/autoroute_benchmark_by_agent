#define _CRT_SECURE_NO_WARNINGS
#include <algorithm>
#include <cmath>
#include <vector>
#include <queue>
#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <numeric>
#include <random>
#include <ctime>
#include <tuple>
#include <set>
using namespace std;
constexpr int W=1088,H=848,S=W*H,Z=3,V=S*Z,N=V+S,G=4;
int off[]={1,W+1,W,W-1,-1,-1-W,-W,1-W};
inline int X(int p){return p%W;}
inline int Y(int p){return p%S/W;}
double x(int p){return 55+.1*X(p);}
double y(int p){return 52+.1*Y(p);}
int pos(double x,double y){return round((x-55)*10)+W*int(round((y-52)*10));}
struct Pad{int i,n;double x,y,w,h;int s,l;double c;string ref;
 int p(){return pos(x,y)+(l==2?S:0);}
};
Pad a[1000]; vector<int> nets[200];
struct Cell{short fixed,used;};
Cell board[G][N];
unsigned short hist[N];
double rad[G]={.08,.08,.12,.15},clr[G]={.2,.23,.23,.25};
int group(int n,int i){return n==1||n==10||n==12?(a[i].ref=="U6"?1:2):n==2||n==14?3:0;}
void mergeo(short &v,int n){if(!v)v=n;else if(v!=n)v=-1;}
void fixedObj(int n,double u,double v,double h,double k,double r,int l,double c,int pad=0){
 int p=pos(u,v);
 int j0=int(10+(r+k)*10),i0=int(10+(r+h)*10);
 for(int j=-j0;j<=j0;j++)for(int i=-i0;i<=i0;i++){
 int q=p+j*W+i;if(q<0||q>=S)continue;
 double dx=max(0.,abs(x(q)-u)-h),dy=max(0.,abs(y(q)-v)-k);
 double d=sqrt(dx*dx+dy*dy)-r;
 for(int g=0;g<G;g++){
 double need=(c==.18?.18:max(c,clr[g]));
 if(d<need+rad[g]+.009)
 for(int z=0;z<Z;z++)if(l>>z&1)mergeo(board[g][q+z*S].fixed,n);
 if(d<need+.25+.002)mergeo(board[g][q+V].fixed,n);
 if(pad&&d<.34)board[g][q+V].fixed=-1;
 }}
}
int dist(int a,int b){int i=abs(X(a)-X(b)),j=abs(Y(a)-Y(b));return 10*max(i,j)+4*min(i,j);}
struct Path{int g,i; vector<int> pts,vs;};
struct Net{vector<Path> paths; int fail=0;};
Net sol[200];
vector<int> kern[G][G][4][9];
void initKernel(){
 for(int u=0;u<G;u++)for(int v=0;v<G;v++)for(int m=0;m<4;m++){
 double d=10*((m&1?.25:rad[u])+(m&2?.25:rad[v])+max(clr[u],clr[v])+(m==3?-.00001:.0075));
 for(int i=-9;i<=9;i++)for(int j=-9;j<=9;j++)if(i*i+j*j<d*d){
  int o=i+W*j;kern[u][v][m][8].push_back(o);
  for(int k=0;k<8;k++){
   int t=i+((off[k]+W+1)%W)-1;
   int r=j+(off[k]>2?1:off[k]<-2?-1:0);
   if(t*t+r*r>=d*d)kern[u][v][m][k].push_back(o);
  }
 }
 }
}
void paint(const Path &r,int val){
 for(int g=0;g<G;g++){
  auto &k=kern[r.g][g];Cell *c=board[g];
  int pr=-1;
  for(int p:r.pts){
   int dir=8;
   if(pr>=0)for(int i=0;i<8;i++)if(p-pr==off[i]){dir=i;break;}
   for(int o:k[0][dir])c[p+o].used+=val;
   int q=p%S+V;
   for(int o:k[2][dir])c[q+o].used+=val;
   pr=p;
  }
  for(int q:r.vs){
   for(int o:k[1][8])for(int z=0;z<Z;z++)c[q+o+z*S].used+=val;
   for(int o:k[3][8])c[q+o+V].used+=val;
  }
 }
}
void paint(int n,int val){for(auto &r:sol[n].paths)paint(r,val);}
void init(){
 initKernel();
 for(int p=0;p<S;p++)for(int m=0;m<2;m++){
  double border=m?.57:.48;
  if(x(p)<56.5+border||x(p)>161-border||y(p)<53.5+border||y(p)>134.5-border||
   (x(p)>80.13-border&&x(p)<89.37+border&&y(p)<60.1+border)||
   hypot(max(0.,abs(x(p)-108.75)-49.25),max(0.,abs(y(p)-94)-37.5))>3-border)
   for(int j=0;j<G;j++)for(int z=m?Z:0;z<(m?Z+1:Z);z++)board[j][p+z*S].fixed=-1;
 }
 ifstream in("in.txt");Pad b;
 while(in>>b.i>>b.n>>b.x>>b.y>>b.w>>b.h>>b.s>>b.l>>b.c>>b.ref){
 int i=++b.i;a[i]=b;if(b.n)nets[b.n].push_back(i);
 if(b.ref=="U6")b.c=.18;
 double r=(b.s==0||b.s==2)?min(b.w,b.h)*.5:(b.ref=="U6"&&b.s==4?.05:0.);
 fixedObj(b.n?b.n:-1,b.x,b.y,b.w/2-r,b.h/2-r,r,b.l==3?7:b.l,b.c,1);
 }
 fixedObj(-1,67.5,116.4,.25,.06,0,1,.2,1);
 ifstream inp("usb.txt");int n;string l;double x1,y1,x2,y2,w;
 while(inp>>n>>l>>x1>>y1>>x2>>y2>>w){
 int steps=1+int(hypot(x2-x1,y2-y1)*25);
 for(int i=0;i<=steps;i++)fixedObj(n,x1+(x2-x1)*i/steps,y1+(y2-y1)*i/steps,0,0,w/2,l=="F"?1:l=="B"?2:7,.2,l=="v");
 }
}
struct State{int cost,pr;};
State info[V];int owned[V],viaNear[S],stamps,goal[V];
vector<int> touched;
struct BinQ{
 static constexpr int M=150000;
 struct Node{int p,c;};
 vector<Node> b[M];vector<int> used;
 int low=M,sz=0;
 void push(int p,int c,int f){
  if(f>=M)return;
  if(b[f].empty())used.push_back(f);
  low=min(low,f);b[f].push_back({p,c});sz++;
 }
 Node pop(){
  while(b[low].empty())++low;
  Node n=b[low].back();b[low].pop_back();sz--;return n;
 }
 void clear(){for(int f:used)b[f].clear();used.clear();sz=0;low=M;}
}Q;
int pcost=180,bend=31;int penalty=30,vprice=400,inner=9,nlayers=3,heur=115,hard=0,hscale=100;
long long expansions;
mt19937 rng(135);
vector<int> tree;
vector<int> accessPts[1000];
void accessInit(){
 for(auto &b:a)if(b.i){
  int p=b.p()%S;
  for(int z=0;z<Z;z++)if(b.l==3||(b.l>>z&1)){
   auto &v=accessPts[b.i];
   v.push_back(p+z*S);
   if(b.s!=0&&b.l!=3){
    int rx=int(5*b.w-1.15),ry=int(5*b.h-1.15);
    for(int j=1;j<=rx;j++)for(int k:{1,-1})v.push_back(p+z*S+j*k);
    for(int j=1;j<=ry;j++)for(int k:{1,-1})v.push_back(p+z*S+j*k*W);
   }
  }
 }
}
void addTree(int p){
 if(owned[p]!=stamps){owned[p]=stamps;tree.push_back(p);}
}
void addPath(const Path&r){
 for(int p:r.pts)addTree(p);
 for(int p:r.vs){
  for(int z=0;z<Z;z++)addTree(p+z*S);
  for(int i=-6;i<=6;i++)for(int j=-6;j<=6;j++)if(i*i+j*j<36)viaNear[p+i+j*W]=stamps;
 }
}
void addPad(int i){for(int p:accessPts[i])addTree(p);}
bool search(int n,int i,bool pw,Path &path){
 int g=group(n,i),t=a[i].p(),mask=a[i].l==3?7:a[i].l;
 path.g=g;path.i=i;
 Cell *c=board[g];
 int vcost=vprice;
 if(n==19||n==20||n==100||n==79)vcost+=350;
 int maxcost=1000000,end=-1;bool endVia=false;
 auto push=[&](int p,int cost,int prev){
  if(info[p].cost&&info[p].cost<=cost)return;
  auto cc=c[p];if((cc.fixed&&cc.fixed!=n)||(cc.used&&hard))return;
  cost+=hist[p]*hscale/100+(cc.used?penalty:0);
  auto &st=info[p];if(st.cost&&st.cost<=cost)return;
  if(!st.cost)touched.push_back(p);
  int h=pw?0:dist(p,t)*heur/100+((mask>>(p/S)&1)?0:vcost);
  st={cost,prev};Q.push(p,cost,cost+h);
 };
 for(int p:accessPts[i]){
  if(owned[p]==stamps){for(int q:accessPts[i])goal[q]=0;return true;}
  goal[p]=i;
 }
 if(pw){
  for(int p:accessPts[i])push(p,1+dist(p,t)/5,-1);
 }else for(int p:tree)if(p<nlayers*S)push(p,1,-1);
 int lim=pw?13000:hard?230000:2100000;
 while(Q.sz&&touched.size()<lim){
  auto [p,d]=Q.pop();if(d!=info[p].cost)continue;
  expansions++;
  int z=p/S,v=p%S;
  if(pw){
   if(d>=maxcost)break;
   if(owned[p]==stamps){end=p;endVia=false;break;}
  }else if(goal[p]==i){end=p;break;}
  int prev=info[p].pr;
  int dir=prev<0||abs(p-prev)>=S?0:p-prev;
  for(int j=0;j<8;j++){
   int q=p+off[j];
   int nd=d+10+4*(j&1);
   if(info[q].cost&&info[q].cost<=nd)continue;
   if(dir&&dir!=off[j])nd+=dir==off[(j+1)&7]||dir==off[(j+7)&7]?bend:100;
   if(z==2)nd+=inner+(j&1)*inner/2;
   push(q,nd,p);
  }
  auto cv=c[v+V];
  if((!cv.fixed||cv.fixed==n)&&viaNear[v]!=stamps&&!(cv.used&&hard)){
   int nd=d+(pw?(a[i].ref=="U6"?110:pcost):vcost)+hist[v+V]*hscale/100+(cv.used?penalty*6:0);
   if(pw){if(nd<maxcost){maxcost=nd;end=p;endVia=true;}}
   else if(!prev||abs(p-prev)<S)
    for(int k=0;k<nlayers;k++)if(k!=z)push(v+k*S,nd,p);
  }
 }
 if(end>=0){
  if(endVia)path.vs.push_back(end%S);
  for(int p=end;p>=0;p=info[p].pr){
   path.pts.push_back(p);
   if(info[p].pr>=0&&abs(p-info[p].pr)>=S)path.vs.push_back(p%S);
  }
 }
 for(int p:touched)info[p].cost=0;
 touched.clear();Q.clear();
 for(int p:accessPts[i])goal[p]=0;
 return end>=0;
}
int iter,root=-1;
void routeNet(int n){
 auto &s=sol[n];s.paths.clear();s.fail=0;
 stamps++;tree.clear();
 bool pw=n==1||n==10;
 vector<int> todo,done;
 for(int i:nets[n]){
  if(pw&&(a[i].l==3||a[i].ref=="U6"&&a[i].w>3)){addPad(i);continue;}
  if(a[i].s==6)continue;
  todo.push_back(i);
 }
 if(pw){
  stable_sort(todo.begin(),todo.end(),[](int i,int j){return a[i].w*a[i].h<a[j].w*a[j].h;});
 if(root>=0)shuffle(todo.begin(),todo.end(),rng);
 }else if(todo.size()){
  int first=todo[0];
  for(int i:todo)if(a[i].ref=="U6")first=i;
  if(root>=0)first=todo[root%todo.size()];else if(iter>1&&rng()%4==0)first=todo[rng()%todo.size()];
  addPad(first);done.push_back(first);todo.erase(find(todo.begin(),todo.end(),first));
 }
 while(todo.size()){
  int k=todo[0];
  if(!pw){
   int best=100000;
   for(int i:todo)for(int j:done){
    int d=dist(a[i].p(),a[j].p());
    if(d<best){best=d;k=i;}
   }
  }
  todo.erase(find(todo.begin(),todo.end(),k));
  Path r;
  if(search(n,k,pw,r)){
   addPath(r);addPad(k);done.push_back(k);if(!r.pts.empty())s.paths.push_back(move(r));
  }else{
   if(!hard&&iter>5)cerr<<"failed "<<n<<" "<<k<<" "<<a[k].ref<<"\n";
   s.fail++;
  }
 }
}
void dump(string file){
 ofstream out(file);
 ifstream u("usb.txt");out<<u.rdbuf();
 for(int n=1;n<200;n++)for(auto &r:sol[n].paths){
 for(int p:r.vs)out<<n<<" v "<<x(p)<<" "<<y(p)<<" "<<x(p)<<" "<<y(p)<<" 0.5 "<<r.i<<"\n";
 for(int i=0,j;i+1<r.pts.size();i=j){
  int p=r.pts[i],d=r.pts[i+1]-p;j=i+1;
  if(abs(d)>=S)continue;
  while(j+1<r.pts.size()&&r.pts[j+1]-r.pts[j]==d)j++;
  int q=r.pts[j];
  out<<n<<" "<<(p>=2*S?"In2":p>=S?"B":"F")<<" "<<x(p)<<" "<<y(p)<<" "<<x(q)<<" "<<y(q)<<" "<<2*rad[r.g]<<" "<<r.i<<"\n";
 }
 }
}
void bump(int p,int d){
 auto inc=[](int p,int d){hist[p]=min(3000,hist[p]+d);};
 inc(p,d);
 for(int j=0;j<8;j++)inc(p+off[j],d/3);
}
int conflicts(int n,bool upd){
 auto &s=sol[n];int cnt=0;
 paint(n,-1);
 for(auto &r:s.paths){
 auto *c=board[r.g];
 for(int p:r.pts)if(c[p].used){
  if(upd)bump(p,7+min(iter,16)/3);
  cnt++;
 }
 for(int p:r.vs)if(c[p+V].used){
  if(upd)bump(p+V,85+min(iter,16)*3);
  cnt+=6;
 }
 }
 paint(n,1);
 return cnt;
}
void save(string fn){
 ofstream f(fn);
 for(int n=1;n<200;n++)for(auto &r:sol[n].paths){
 f<<n<<" "<<r.i<<" "<<r.g<<" "<<r.pts.size()<<" "<<r.vs.size();
 for(int p:r.pts)f<<" "<<p;
 for(int p:r.vs)f<<" "<<p;
 f<<"\n";
 }
}
void readsol(string fn){
 ifstream f(fn);int n,i,g,u,v;
 while(f>>n>>i>>g>>u>>v){
 Path r{g,i}; r.pts.resize(u);r.vs.resize(v);
 for(int &p:r.pts)f>>p;
 for(int &p:r.vs)f>>p;
 paint(r,1);sol[n].paths.push_back(move(r));
 }
}
int start(int argc,char**argv){
 string prefix=argc>1?argv[1]:"n";
 int rounds=argc>2?atoi(argv[2]):60;
 if(argc>3)inner=atoi(argv[3]);if(argc>4)nlayers=atoi(argv[4]);if(argc>5)heur=atoi(argv[5]);
 init();accessInit();
 vector<int> all,order;
 for(int n=1;n<200;n++)if(nets[n].size()>1&&n!=83&&n!=84)all.push_back(n);
 order=all;int best=1000000;
 for(iter=0;iter<rounds;iter++){
 expansions=0;
 penalty=min(480,20+iter*6);
 if(iter)shuffle(order.begin(),order.end(),rng);
 for(int n:order){
  if(iter&&!conflicts(n,false)&&!sol[n].fail)continue;
  paint(n,-1);routeNet(n);paint(n,1);
 }
 order.clear();int cnt=0,fail=0,nv=0,ni=0,nt=0;
 for(int n:all){
  int c=conflicts(n,true);
  cnt+=c;fail+=sol[n].fail;
  if(c||sol[n].fail){order.push_back(n);cerr<<n<<":"<<c<<" ";}
  for(auto &r:sol[n].paths){nv+=r.vs.size();for(int p:r.pts){nt++;ni+=p>=2*S;}}
 }
 cerr<<"\n"<<iter<<" t="<<clock()*.001<<" exp="<<expansions<<" conflict="<<cnt<<" nets="<<order.size()<<" fail="<<fail<<" vias="<<nv<<" steps="<<nt<<" inner="<<ni<<endl;
 int score=cnt+fail*100;
 if(cnt==0){dump(prefix+"clean.txt");save(prefix+"clean.sol");} if(score<best||iter==0){
  best=score;
  dump(prefix+".txt");save(prefix+".sol");
 }
 if(!order.size())break;
 }
 return 0;
}


