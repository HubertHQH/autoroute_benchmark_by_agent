#include <algorithm>
#include <vector>
#include <queue>
#include <cmath>
#include <string>
#include <iostream>
#include <fstream>
#include <ctime>
#include <random>
using namespace std;
constexpr int W=1024,H=624,S=W*H,L=3,N=S*L;
int X(int u){return u%W;}
int Y(int u){return u%S/W;}
int Z(int u){return u/S;}
double mmx(int u){return 25+X(u)*.1;}
double mmy(int u){return 25+Y(u)*.1;}
int oct(int x,int y){return 10*max(x,y)+4*min(x,y);}
int dist(int a,int b){return oct(abs(X(a)-X(b)),abs(Y(a)-Y(b)));}
struct Pad{int n,z,u;double x,y,a,b,r,h;string ref;};
vector<Pad> pads[260];
int fixedT[N],fixedV[S],cntT[N],cntV[S],ourV[S];
int goal[N],seen[N],prevU[N],cost[N],epoch=0;
int D[]={1,W+1,W,W-1,-1,-W-1,-W,1-W};
struct Route{int n;vector<int> pts;};
vector<Route> routes[260];
vector<int> tree[260];
void mergeObs(int &v,int n){if(v==0)v=n;else if(v!=n)v=-1;}
void load(){
 ifstream f("pads.txt");
 for(int u=0;u<S;u++){
  double x=mmx(u),y=mmy(u);
  double d=min({x-25.4,125.476-x,y-25.4,85.598-y,(x+y-54)*.707,(x-y+57)*.707,(154-x-y+54)*.707,(y-x+97)*.707});
  if(d<.62)for(int z=0;z<L;z++) fixedT[u+z*S]=-1;
  if(d<.8)fixedV[u]=-1;
 }
 Pad p;
 while(f>>p.n>>p.x>>p.y>>p.a>>p.b>>p.r>>p.z>>p.h>>p.ref){
  p.u=lround((p.x-25)*10)+W*lround((p.y-25)*10)+max(p.z,0)*S;
  pads[p.n].push_back(p);
  int n=p.n?p.n:-1;
  for(int y=max(0,Y(p.u)-int(10*(p.b+p.r+1)));y<=min(H-1,Y(p.u)+int(10*(p.b+p.r+1)));y++)
  for(int x=max(0,X(p.u)-int(10*(p.a+p.r+1)));x<=min(W-1,X(p.u)+int(10*(p.a+p.r+1)));x++){
   int u=y*W+x;
   double a=abs(mmx(u)-p.x),b=abs(mmy(u)-p.y);
   double d=hypot(max(a-p.a,0.),max(b-p.b,0.))-p.r;
   if(p.h)d=min(d,hypot(a,b)-p.h*.5-.1);
   if(d<.25-1e-8)for(int z=0;z<L;z++)if(p.z<0||z==p.z)mergeObs(fixedT[z*S+u],n);
   if(d<.4-1e-8)mergeObs(fixedV[u],d<.30||p.h?-1:n);
  }
 }
}
vector<int> st,sv,vv;
vector<int> initial[260];
bool done[260];
int powerCost=170;
void custom(){
 ifstream f("locked.txt");
 int n;double x,y,X2,Y2,w;string l;
 while(f>>n>>x>>y>>X2>>Y2>>w>>l){
  int z=l=="F.Cu"?0:l=="B.Cu"?1:l=="In2.Cu"?2:-1;
  if(n!=7&&n!=11)done[n]=1;
  double dx=X2-x,dy=Y2-y,len=dx*dx+dy*dy;
  for(int a=max(0,int((min(x,X2)-25-w-1)*10));a<=min(W-1,int((max(x,X2)-25+w+1)*10));a++)
  for(int b=max(0,int((min(y,Y2)-25-w-1)*10));b<=min(H-1,int((max(y,Y2)-25+w+1)*10));b++){
   int u=a+W*b;
   double rx=mmx(u)-x,ry=mmy(u)-y;
   double ratio=len?clamp((dx*rx+dy*ry)/len,0.,1.):0.;
   double r=hypot(rx-dx*ratio,ry-dy*ratio);
   if(r<w*.5+.249)for(int k=0;k<L;k++)if(k==z||z<0)mergeObs(fixedT[u+k*S],n);
   if(r<w*.5+.401)mergeObs(fixedV[u],z<0?-1:n);
   if(!done[n]&&r<.02)initial[n].push_back(u+z*S);
  }
 }
}
void init(){
 for(int x=-7;x<=7;x++)for(int y=-7;y<=7;y++){
  int r=x*x+y*y,d=x+y*W;
  if(r<=10)st.push_back(d);
  if(r<=24)sv.push_back(d);
  if(r<=42)vv.push_back(d);
 }
}
void mark(Route &r,int add){
 int p=-1;
 for(int u:r.pts){
  for(int d:st)cntT[u+d]+=add;
  for(int d:sv)cntV[u%S+d]+=add;
  if(p>=0&&Z(p)!=Z(u)){
   for(int d:sv)for(int z=0;z<L;z++)cntT[u%S+d+z*S]+=add;
   for(int d:vv)cntV[u%S+d]+=add;
  }
  p=u;
 }
}
void pin(Pad &p,vector<int> &t){
 t.push_back(p.u);
 if(p.z<0)for(int z=1;z<L;z++)t.push_back(p.u+z*S);
}
struct Node{
 int u,g,f;
 bool operator<(const Node &o)const{return f!=o.f?f>o.f:g<o.g;}
};
int viaCost=420,inner=4,weight=118,turn=28;
int expanded;
int hist[N],histV[S],closed[N],penalty=0,rounds=60;
bool strict=false;
int bad[260];
mt19937 rng(91);
bool checkNet(int n,int incr){
 bool clash=false;
 for(auto &r:routes[n])mark(r,-1);
 for(auto &r:routes[n]){
  int last=-1;
  for(int u:r.pts){
   if(cntT[u]){
    clash=true;
    if(incr){
     for(int d:st)hist[u+d]+=incr/(1+(abs(d+10*W)%W!=0));
     for(int d:sv)histV[u%S+d]+=incr*2;
    }
   }
   if(last>=0&&Z(last)!=Z(u)&&cntV[u%S]){
    clash=true;
    if(incr){
     for(int d:sv)for(int z=0;z<L;z++)hist[u%S+z*S+d]+=incr*2;
     for(int d:vv)histV[u%S+d]+=incr*8;
    }
   }
   last=u;
  }
 }
 for(auto &r:routes[n])mark(r,1);
 return clash;
}

bool okG(int i){
 double x=mmx(i),y=mmy(i);
 return !(x>56.4&&x<64.8&&y>62&&y<70.3 || x>64&&x<66.8&&y>65.4&&y<68.9 || x>85.4&&x<90.6&&y>51.1&&y<59.4 || x>90&&x<93.7&&y>54.2&&y<57.8);
}
int tail[N],merit,deepest;
bool powerPhase=false;
int factor=48;
bool astar(Pad &p,int target){
 int n=p.n;
 bool power=n<=2;
 auto &t=tree[n];epoch++;
 for(int i:t)goal[i]=epoch;
 priority_queue<Node> q;
 auto push=[&](int u,int g,int v){
  seen[u]=epoch;cost[u]=g;prevU[u]=v;
  int h=power?0:dist(target,u);
  if(!power&&Z(u)!=Z(target)&&goal[target%S+Z(u)*S]!=epoch)h+=viaCost*8/10;
  if(goal[u]==epoch)h=0;
  q.push({u,g,g+h*weight/100});
 };
 auto freeT=[&](int u){return (!fixedT[u]||fixedT[u]==n)&&(!strict||!cntT[u]);};
 vector<int> sources;pin(p,sources);
 for(int i:sources)if(freeT(i))push(i,0,-1);
 int end=-1,best=1<<29,steps=0;
 bool addvia=false;
 while(!q.empty()){
  auto [u,g,f]=q.top();q.pop();
  if(g!=cost[u]||closed[u]==epoch)continue;closed[u]=epoch;
  if(f>=best||++steps>(strict?225000:1200000))break;
  if(goal[u]==epoch){
   if(!powerPhase){end=u;addvia=false;break;}
   int extra=tail[u]*factor/100+max(0,tail[u]+g-345);
   if(g+extra<best){best=g+extra;end=u;addvia=false;}
   continue;
  }
  int i=u%S;
  bool via=(!fixedV[i]||fixedV[i]==n)&&(!strict||!cntV[i])&&!ourV[i];
  if(power&&via&&(n==1||okG(i))){
   int cg=g+powerCost+histV[i]+(cntV[i]?penalty*7:0);if(cg<best){best=cg;end=u;addvia=true;}
  }
  int dir=u-prevU[u];
  for(int d:D){
   int v=u+d;
   if(closed[v]==epoch||!freeT(v))continue;
   int a=g+(abs(d)==1||abs(d)==W?10:14)+(Z(u)==2?inner:0)+hist[v]+(cntT[v]?penalty:0);
   if(prevU[u]>=0&&dir!=d&&abs(dir)<S)a+=turn;
   if(seen[v]==epoch&&cost[v]<=a)continue;
   push(v,a,u);
  }
  if(via&&!power)for(int z=0;z<L;z++){
   int v=i+z*S,a=g+viaCost+histV[i]+(cntV[i]?penalty*7:0);
   if(closed[v]!=epoch&&(z!=2||inner<100)&&v!=u&&freeT(v)&&(seen[v]!=epoch||cost[v]>a))push(v,a,u);
  }
 }
 expanded+=steps;
 if(end<0){cerr<<"failed "<<n<<" "<<p.ref<<" "<<steps<<endl;return false;}
 Route r{n};
 if(addvia)r.pts.push_back(end%S+(Z(end)==0?1:0)*S);
 for(int u=end;u!=-1;u=prevU[u])r.pts.push_back(u);
 if(powerPhase){
  int depth=addvia?0:tail[end];
  int last=end;
  for(int u:r.pts){
   if(Z(last)!=Z(u))for(int z=0;z<L;z++)tail[u%S+z*S]=0;
   depth+=dist(last,u);
   tail[u]=depth;
   last=u;
  }
  deepest=max(deepest,depth);
  int limit=p.ref[0]=='C'||p.ref[0]=='U'||p.ref[0]=='F'||p.ref[0]=='N'||p.ref[0]=='R'&&p.ref[1]=='E'?315:370;
  merit+=(addvia?420:0)+cost[end]+depth*20/100+max(depth-limit,0)*2;
 }
 int last=-1;
 for(int u:r.pts){
  t.push_back(u);
  if(last>=0&&Z(u)!=Z(last)){
   for(int z=0;z<L;z++)t.push_back(u%S+z*S);
   for(int d:vv)ourV[u%S+d]++;
  }
  last=u;
 }
 pin(p,t);
 if(r.pts.size()>1)routes[n].push_back(r);
 return true;
}
int route(int n){
 auto &t=tree[n];t.clear();routes[n].clear();
 vector<Pad> a=pads[n];
 if(initial[n].size()){
  t=initial[n];
  vector<Pad> b;
  for(auto &p:a){
   bool hit=false;
   for(int u:initial[n])if(Z(u)==p.z&&abs(mmx(u)-p.x)<p.a+.06&&abs(mmy(u)-p.y)<p.b+.06){hit=true;break;}
   if(hit)pin(p,t);else b.push_back(p);
  }
  a=b;
 }else if(n<=2){
  for(auto &p:a)if(p.z<0)pin(p,t);
  for(int u:t)tail[u]=0;
  a.erase(remove_if(a.begin(),a.end(),[](Pad p){return p.z<0;}),a.end());
  if(!strict)sort(a.begin(),a.end(),[](Pad p,Pad q){return min(p.a,p.b)+p.r<min(q.a,q.b)+q.r;});
 }else{
  pin(a.back(),t);a.pop_back();
 }
 int misses=0;
 while(a.size()){
  int best=1<<28,k=0,target=-1;
  if(n>2)for(int i=0;i<a.size();i++)for(int v:t){
   int d=dist(a[i].u,v);
   if(d<best){best=d;k=i;target=v;}
  }
  if(!astar(a[k],target))misses++;
  a.erase(a.begin()+k);
 }
 for(auto &r:routes[n]){
  mark(r,1);
  int last=-1;
  for(int u:r.pts){
   if(last>=0&&Z(u)!=Z(last))for(int d:vv)ourV[u%S+d]--;
   last=u;
  }
 }
 return misses;
}
void dump(string filename){
 ofstream f(filename);ifstream lck("locked.txt");f<<lck.rdbuf();
 int count=0,via=0,len=0;
 for(auto &rs:routes)for(auto &r:rs){
  auto &a=r.pts;
  for(int i=0;i+1<a.size();){
   int j=i+1;
   
   while(j+1<a.size()&&a[j+1]-a[j]==a[i+1]-a[i])j++;
   int u=a[i],v=a[j];bool hole=Z(u)!=Z(v);
   f<<r.n<<" "<<mmx(u)<<" "<<mmy(u)<<" "<<mmx(v)<<" "<<mmy(v)<<" "<<(hole?.5:.18)<<" "<<(hole?"V":Z(u)==0?"F.Cu":Z(u)==1?"B.Cu":"In2.Cu")<<"\n";
   count++;via+=hole;len+=dist(u,v);i=j;
  }
 }
 cerr<<count<<" items "<<via<<" vias "<<len*.01<<"mm "<<expanded<<" expansions "<<clock()<<"ms\n";
}
int score(vector<Route>&rs){
 int total=0;
 for(auto &r:rs){
  auto &a=r.pts;
  int d=0;
  for(int i=1;i<a.size();i++){
   int u=a[i-1],v=a[i];
   if(Z(u)!=Z(v)){total+=r.n<=2?285:815;d=0;}
   else{
    total+=dist(u,v);
    if(d&&d!=v-u)total+=45;
    d=v-u;
   }
  }
 }
 return total;
}
#include "smoothing.inc"
void improve(vector<pair<int,int>> order,string file){
 strict=true;
 fill(hist,hist+N,0);fill(histV,histV+S,0);
 vector<int> nets;
 for(auto [d,n]:order)nets.push_back(n);
 for(int j=0;j<4;j++){
  expanded=0;
  shuffle(nets.begin(),nets.end(),rng);
  viaCost=j%2==0?785:570;
  turn=j%2==0?45:32;
  weight=j==0?109:j==1?104:101;
  powerCost=j%2?220:205;
  int improved=0;
  for(int n:nets){
   auto before=routes[n];
   auto ps=pads[n];
   if(ps.size()==2){if(j%2==0)reverse(pads[n].begin(),pads[n].end());}
   else if(j>0)shuffle(pads[n].begin(),pads[n].end(),rng);
   for(auto &r:before)mark(r,-1);
   int miss=route(n);
   if(miss||score(routes[n])>=score(before)){
    for(auto &r:routes[n])mark(r,-1);
    routes[n]=before;
    for(auto &r:routes[n])mark(r,1);
   }else improved++;
   pads[n]=ps;
  }
  cerr<<"strict improved "<<improved<<endl;
  if(j==1||j==3)smooth();
  dump(file);dump(file+"."+to_string(j));
 }
}
void powerFocus(string file,int num){
 strict=true;
 vector<Pad> temp[3];
 for(int it=0;it<2;it++){
  for(int n:{2,1}){
   powerPhase=true;
   int best=100000000;
   vector<Route> backup=routes[n],result=backup;
   vector<Pad> saved=pads[n];
   for(auto &r:backup)mark(r,-1);
   int pc=305,fac=48;
   for(int j=0;j<num;j++){
    pads[n]=saved;
    powerCost=pc;factor=fac;
    turn=32;
    if(j<8||j%17==0)shuffle(pads[n].begin(),pads[n].end(),rng);
    else for(int k=0;k<1+j%9;k++)swap(pads[n][rng()%saved.size()],pads[n][rng()%saved.size()]);
    if(j%7==1){powerCost=245+rng()%106;factor=35+rng()%36;}
    merit=0;deepest=0;
    int misses=route(n);
    for(auto &r:routes[n])mark(r,-1);
    if(!misses&&merit<=best){
     best=merit;pc=powerCost;fac=factor;
     saved=pads[n];result=routes[n];
     cerr<<"supply "<<n<<" iteration "<<j<<" cost "<<best<<" max "<<deepest<<endl;
    }
   }
   pads[n]=saved;routes[n]=result;
   for(auto &r:routes[n])mark(r,1);
   powerPhase=false;
  }
  dump(file);dump(file+".s"+to_string(it));
 }
}
void restore(string input){
 ifstream f(input),g("locked.txt");
 string line;
 while(getline(g,line))getline(f,line);
 int n;double x,y,X2,Y2,w;string l;
 while(f>>n>>x>>y>>X2>>Y2>>w>>l){
  int z=l=="F.Cu"?0:l=="B.Cu"?1:l=="In2.Cu"?2:-1;
  int u=lround((x-25)*10)+W*lround((y-25)*10);
  Route r{n};
  if(z==-1)r.pts={u,u+S};
  else{
   int dx=lround((X2-x)*10),dy=lround((Y2-y)*10);
   int d=max(abs(dx),abs(dy));
   for(int j=0;j<=d;j++)r.pts.push_back(u+S*z+j*(dx+W*dy)/d);
  }
  auto &rs=routes[n];
  if(!rs.empty()&&rs.back().pts.back()==r.pts[0]&&z!=-1){
    rs.back().pts.insert(rs.back().pts.end(),r.pts.begin()+1,r.pts.end());
  }else rs.push_back(r);
 }
 for(auto &rs:routes)for(auto &r:rs)mark(r,1);
}
int main(int argc,char **argv){
 load();init();custom();
 if(argc>2)inner=atoi(argv[2]);
 if(argc>3)viaCost=atoi(argv[3]);
 if(argc>4)weight=atoi(argv[4]);
 if(argc>5)turn=atoi(argv[5]);
 if(argc>6)powerCost=atoi(argv[6]);
 if(argc>7)rng.seed(atoi(argv[7]));
 if(argc>8)rounds=atoi(argv[8]);
 vector<pair<int,int>> order;
 for(int n=1;n<260;n++)if(!done[n]&&pads[n].size()>1){
  int d=0;
  for(auto &p:pads[n])for(auto &q:pads[n])d=max(d,dist(p.u,q.u));
  if(n<=2)d=285+n;
  if(n==13)d=1400;
  if(n==92||n==93||n==173||n==174)d=660;
  if(n==29||n==31)d=215;
  if(n==187)d=330;
  if(n==170||n==49)d=1330;
  
  order.push_back({d,n});
 }
 sort(order.begin(),order.end());
 vector<int> todo;
 if(argc>9){
  restore(argv[9]);
  for(int i=10;i<argc;i++)todo.push_back(atoi(argv[i]));
 }else for(auto [d,n]:order)todo.push_back(n);
 for(int round=0;round<rounds;round++){
  expanded=0;
  penalty=min(225,90+round*5);
  if(round)shuffle(todo.begin(),todo.end(),rng);
  for(int n:todo){
   for(auto &r:routes[n])mark(r,-1);
   bad[n]=route(n);
  }
  todo.clear();
  for(auto [d,n]:order)if(checkNet(n,3+round/10)||bad[n])todo.push_back(n);
  cerr<<"pass "<<round<<" conflict "<<todo.size()<<" : ";
  for(int n:todo)cerr<<n<<" ";
  cerr<<endl;
  dump(argv[1]);
  if(!todo.size()){
   dump(string(argv[1])+".base");
   powerFocus(argv[1],110);
   order.erase(remove_if(order.begin(),order.end(),[](auto a){return a.second<3;}),order.end());
   improve(order,argv[1]);
   break;
  }
 }
}
