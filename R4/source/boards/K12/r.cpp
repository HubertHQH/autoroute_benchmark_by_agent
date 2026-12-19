#include <bits1.h>
using namespace std;
const int W=960,H=530,S=W*H,N=4*S;
int blk[N],vb[S],vused[S],g[N],pre[N],seen[N],tick,done,fail;
int dx[]={1,1,0,-1,-1,-1,0,1},dy[]={0,1,1,1,0,-1,-1,-1};
struct Pad{int n,l,i;double x,y,w,h,r,c;string name;};
vector<Pad>a;
vector<int> ns[500];
void mark(int&k,int n){if(!k||k==n) k=n;else k=-1;}
int x(int i){return i%W;}
int y(int i){return i%S/W;}
double X(int i){return 94.08+x(i)*.1;}
double Y(int i){return 61.4+y(i)*.1;}
void init(){
 ifstream f("pads");Pad b;
 while(f>>b.n>>b.x>>b.y>>b.w>>b.h>>b.r>>b.l>>b.c>>b.name){
  int n=b.n?b.n:-1;
  b.i=int(round((b.x-94.08)*10))+W*int(round((b.y-61.4)*10));
  if(n>0)ns[n].push_back(a.size());
  if(b.name.substr(0,2)=="RP"){
   int u=int(round((b.x+.62-94.08)*10)),v=int(round((b.y+(b.name.back()=='1'?-.52:.52)-61.4)*10));b.i=u+W*v;
  }
  if(b.name.substr(0,3)=="D9.")b.i+=b.x<165?-9:9;
  if(b.name.substr(0,4)=="D51."||b.name.substr(0,4)=="D52.")b.i+=b.y<67?-9*W:9*W;
  a.push_back(b);
  for(int j=-b.h*5-12;j<=b.h*5+12;j++)for(int k=-b.w*5-12;k<=b.w*5+12;k++){
   int i=int(round((b.x-94.08)*10))+W*int(round((b.y-61.4)*10))+j*W+k;if(i<0||i>=S)continue;
   double u=max(0.,abs(X(i)-b.x)-b.w/2+b.r),v=max(0.,abs(Y(i)-b.y)-b.h/2+b.r);
   double d=sqrt(u*u+v*v)-b.r;
   if(d<max(.35,b.c+.209499))mark(vb[i],d<.30||b.l==15?-1:n);
   if(d<b.c+.0635+(.009/(1+b.r*3)))for(int l=0;l<4;l++)if(b.l>>l&1)mark(blk[i+l*S],n);
  }
 }
 cerr<<"pads "<<a.size()<<endl;
 for(int i=0;i<S;i++){
  auto mask=[&](double a,double b,double w,double h){
   double u=max(0.,abs(X(i)-a)-w),v=max(0.,abs(Y(i)-b)-h);
   if(u*u+v*v<.735*.735)blk[i+3*S]=-1;
   if(u*u+v*v<.93*.93)vb[i]=-1;
  };
  mask(152.281,97.361,0,1);mask(149.472,78.311,0,1);mask(109.809,80.532,0,1);
  mask(164.854,73.9,2,0);mask(160.155,67.1,0,2);mask(155.68,67.1,0,2);
  if(abs(X(i)-138.48)<.36&&abs(Y(i)-87.8)<.36){blk[i]=-1;vb[i]=-1;} if(x(i)<8||x(i)>932||y(i)<8||y(i)>500)for(int l=0;l<4;l++)blk[i+l*S]=-1;
  if(x(i)<10||x(i)>930||y(i)<10||y(i)>498)vb[i]=-1;
 }
}
struct Edge{int u,v;double d;};
vector<Edge> edges;
int dist(int i,int j){int u=abs(x(i)-x(j)),v=abs(y(i)-y(j));return max(u,v)*10+min(u,v)*4;}
int vv,pen;void mst(){
 for(int n=1;n<500;n++){
  auto q=ns[n];if(q.size()<2)continue;
  if(n==1||n==5){
   for(int u:q)if(a[u].l!=15)edges.push_back({u,-1,9});
   continue;
  }
  vector<int> tree{q.back()};q.pop_back();
  while(q.size()){
   Edge best{0,0,1e9};
   for(int u:tree)for(int v:q){
    double d=dist(a[u].i,a[v].i)+(!(a[u].l&a[v].l))*150;
    if(d<best.d)best={u,v,d};
   }
   tree.push_back(best.v);q.erase(find(q.begin(),q.end(),best.v));edges.push_back(best);
  }
 }
 for(auto &e:edges)if(e.v>=0){
  auto depth=[](int i){return a[i].name.substr(0,3)=="U1."?8-max(abs(a[i].x-138.48),abs(a[i].y-87.8)):-1.;};
  if(depth(e.u)<depth(e.v))swap(e.u,e.v);
  if(depth(e.u)>0&&depth(e.v)<0&&e.d>500)e.d=850+(e.d-500)*.32+depth(e.u)*pen;
 }
 stable_sort(edges.begin(),edges.end(),[](Edge a,Edge b){return a.d<b.d;});
}
ofstream out("tr");
void block(int i,int n,bool via){
 int z=i/S;
 for(int j=-6;j<=6;j++)for(int k=-6;k<=6;k++){
  int r=j*j+k*k,t=i%S+j*W+k;
  if(via){
   if(r<18)for(int l=0;l<4;l++)mark(blk[t+l*S],n);
   if(r<32)mark(vb[t],r<21?-1:n);
  }else{
   if(r<7)mark(blk[t+z*S],n);
   if(r<18)mark(vb[t],n);
  }
 }
}
void emit(int n,vector<int> p){
 for(int j=0;j<p.size();j++){
  block(p[j],n,false);
  if(j&&p[j]/S!=p[j-1]/S){
   int t=p[j]%S;if(!vused[t]){
    vused[t]=n;block(t,n,true);
    out<<n<<" -1 "<<X(t)<<" "<<Y(t)<<" 0 0\n";
   }
  }
 }
 for(int j=0;j+1<p.size();){
  int i=j++;
  while(j+1<p.size()&&p[j+1]-p[j]==p[j]-p[j-1])j++;
  int t=p[i],u=p[j];
  if(t/S==u/S)out<<n<<" "<<t/S<<" "<<X(t)<<" "<<Y(t)<<" "<<X(u)<<" "<<Y(u)<<"\n";
 }
}
struct Node{int f,d,i;bool operator<(const Node&b)const{return f>b.f;}};
bool route(Edge e){
 Pad b=a[e.u],c=e.v<0?b:a[e.v];int n=b.n,m=c.l,T=c.i;
 bool plane=e.v<0;
 priority_queue<Node> q;tick++;
 auto add=[&](int i,int d,int from){
  if((blk[i]&&blk[i]!=n)||(seen[i]==tick&&g[i]<=d))return;
  g[i]=d;seen[i]=tick;pre[i]=from;
  int h=plane?0:(dist(i,T)*12/10+((m>>(i/S)&1)?0:175));
  q.push({h+d,d,i});
 };
 for(int l=0;l<4;l++)if(b.l>>l&1)add(b.i+l*S,0,-1);
 int count=0;
 while(q.size()&&count++<210000){
  auto [f,d,i]=q.top();q.pop();if(g[i]!=d)continue;
  int z=i/S,r=i%S;
  bool okvia=!vb[r]||vb[r]==n||vused[r]==n;
  if(plane?okvia:(r==T&&(m>>z&1))){
   vector<int> p;
   if(plane)p.push_back(r+S*(n==1?1:2));
   while(i>=0){p.push_back(i);i=pre[i];}
   emit(n,p);return true;
  }
  for(int k=0;k<8;k++){
   int h=dx[k]+W*dy[k];
   add(i+h,d+10+4*(k%2)+((pre[i]>=0&&i-pre[i]!=h)?18:0)+(z==1?3:z==2?1:0),i);
  }
  if(!plane&&okvia)for(int l=0;l<4;l++)if(z!=l)add(r+l*S,d+(vused[r]==n?2:vv+(abs(x(i)-444)<80&&abs(y(i)-264)<80?120:0)),i);
 }
 return false;
}
int main(int argc,char**argv){ vv=atoi(argv[1]); pen=atoi(argv[2]);
 init();mst();
 for(auto e:edges){
  if(route(e))done++;else{fail++;cout<<a[e.u].n<<" "<<a[e.u].name<<" "<<(e.v<0?"plane":a[e.v].name)<<" "<<e.d<<"\n";}
 }
 cerr<<"done "<<done<<" failed "<<fail<<" ms "<<clock()<<endl;
}

