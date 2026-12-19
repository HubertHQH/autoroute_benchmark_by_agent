#include <bitset>
#include <random>
#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <queue>
#include <map>
#include <chrono>
#include <iomanip>
using namespace std;
const double pitch=.254, ox=76.327, oy=30.48;
const int W=480,H=420,L=W*H,N=2*L;
int X(int i){return i%W;}
int Y(int i){return i%L/W;}
double x(int i){return ox+pitch*X(i);}
double y(int i){return oy+pitch*Y(i);}
int pos(double a,double b){return lround((a-ox)/pitch)+W*lround((b-oy)/pitch);}
struct Pad{int net;double x,y,w,h,r;int z;string ref;int i;};
vector<Pad> pads;
map<int,vector<int>> nets;
int d[]={1,W+1,W,W-1,-1,-1-W,-W,1-W,L,-L};
struct Cell{short block[3]; int gen,cost,back;};
Cell g[N];
void mark(int i,int k,int n){
 short &b=g[i].block[k]; if(b==0)b=n;else if(b!=n)b=-1;
}
double rad[]={.10,.175,.45};
int kind(int n){return (n==100||n==101)?1:0;}
void init(){
 for(int i=0;i<N;i++)for(int k=0;k<3;k++){
  if(x(i)<79.7+rad[k]||x(i)>194.62-rad[k]||y(i)<34.63+rad[k]||y(i)>133.085-rad[k])mark(i,k,-1);
 }
 ifstream in("pads");Pad p;
 while(in>>p.net>>p.x>>p.y>>p.w>>p.h>>p.r>>p.z>>p.ref){
  p.i=pos(p.x,min(p.y,132.8));
  if(false){
   for(int j=0;j<L;j++){
    double dist=hypot(x(j)-p.x,max(132.0-y(j),0.));
    for(int k=0;k<3;k++)if(dist<rad[k]+.582)mark(j+(k<2?L:0),k,-1);
   }
  }
  if(p.net)nets[p.net].push_back(pads.size());
  pads.push_back(p);
  for(int a=-16;a<=16;a++)for(int b=-24;b<=24;b++){
   int i=p.i+a+b*W;if(i<0||i>=L)continue;
   double dist=hypot(max(0.,abs(x(i)-p.x)-p.w/2+p.r),max(0.,abs(y(i)-p.y)-p.h/2+p.r))-p.r;
   for(int k=0;k<3;k++)if(dist<rad[k]+.27){
    if(k==2)mark(i,k,-1);
    else for(int z=0;z<=1;z++)if(p.z==2||p.z==z)mark(i+z*L,k,p.net?p.net:-1);
   }
  }
 }
}
struct Edge{double len;int n,a,b;};
vector<Edge> edges;
void mst(){
 for(auto &[n,v]:nets){
  int m=v.size();
  for(int j=1;j<m;j++){
   double best=1e6;int u,w;
   for(int a=0;a<j;a++)for(int b=j;b<m;b++){
    Pad &p=pads[v[a]],&q=pads[v[b]];
    double t=hypot(p.x-q.x,p.y-q.y);
    if(t<best)best=t,u=a,w=b;
   }
   edges.push_back({best,n,v[u],v[w]});swap(v[j],v[w]);
  }
 }
 sort(edges.begin(),edges.end(),[](Edge a,Edge b){return a.len<b.len;});
}
struct Node{int f,i,c;bool operator<(const Node&o)const{return f>o.f;}};

using Mask=bitset<256>;
Mask occ[N][3],other[256];
int hist[N];
vector<int> paths[256];
vector<int> stamp[3][3];
void paint(int r,bool add){
 auto& p=paths[r];int k=kind(edges[r].n);
 auto set=[&](int i,int a){
  for(int b=0;b<3;b++)for(int t:stamp[a][b]){
   int j=i+t;if(b==2)j%=L;
   occ[j][b].set(r,add);
  }
 };
 for(int l=0;l<p.size();l++){
  set(p[l],k);
  if(l&&p[l]/L!=p[l-1]/L)set(p[l],2),set(p[l-1],2);
 }
}
int cutoff=900000;int penalty,viaPrice=360,turn=21,heur=11;
Mask avoid;
int gen;
bool freeat(int i,int k,int n){int b=g[i].block[k];return b==0||b==n;}
vector<int> route(Edge e){
 int n=e.n,k=kind(n);
 Pad p=pads[e.a],q=pads[e.b];
 if(p.z!=2)swap(p,q);
 int tx=X(q.i),ty=Y(q.i);
 priority_queue<Node> heap;
 gen++;
 auto insert=[&](int i,int c,int back){
  Cell &a=g[i];
  if(a.gen==gen&&a.cost<=c)return;
  a.gen=gen;a.cost=c;a.back=back;
  int u=abs(tx-X(i)),v=abs(ty-Y(i));
  heap.push({c+heur*max(u,v)+(heur*4/10)*min(u,v),i,c});
 };
 for(int z=0;z<2;z++)if((p.z==2||p.z==z)&&freeat(p.i+z*L,k,n))insert(p.i+z*L,0,-1);
 while(!heap.empty()){
  auto [f,i,c]=heap.top();heap.pop();
  if(f>=cutoff)break;
  if(g[i].cost!=c)continue;
  if(i%L==q.i&&(q.z==2||q.z==i/L)){
   vector<int> path;
   for(;;){path.push_back(i);if(g[i].back<0)break;i-=d[g[i].back];}
   return path;
  }
  int last=g[i].back;
  for(int t=0;t<8;t++){
   int j=i+d[t]; if(!freeat(j,k,n))continue;
   int bend=last<0||last>=8?0:min(abs(last-t),8-abs(last-t));
   int cost=c+(t%2?14:10)+(bend==0?0:(bend==1?turn:3*turn));
   if(last<0&&p.z!=2&&t!=6)cost+=t%2?turn:turn*3;
   
   if(g[j].gen==gen&&g[j].cost<=cost)continue;
   if((occ[j][k]&avoid).any()){
    if(!penalty)continue;
    cost+=penalty;
   }
   if(penalty)cost+=hist[j];
   insert(j,cost,t);
  }
  if(last<8&&freeat(i%L,2,n)){
   int j=(i+L)%N;
   if(g[j].gen==gen&&g[j].cost<=c+viaPrice)continue;
   bool bad=(occ[i%L][2]&avoid).any();
   if(!bad||penalty)insert(j,c+viaPrice+(bad?penalty*5:0)+(penalty?hist[i]+hist[j]:0),8+i/L);
  }
 }
 return {};
}
ofstream out;
void line(int n,int z,double ax,double ay,double bx,double by){
 out<<n<<" "<<z<<" "<<ax<<" "<<ay<<" "<<bx<<" "<<by<<" "<<2*rad[kind(n)]<<"\n";
}

void save(string file){
 out.open(file);out<<fixed<<setprecision(5);
 for(auto& p:pads)if(false)out<<"100 1 "<<p.x<<" 132.0 "<<p.x<<" 135.15 0.6\n";
 ofstream dump(file+".paths");
 int success=0,via=0;
 for(int r=0;r<edges.size();r++){
  auto e=edges[r];auto &path=paths[r];if(path.empty())continue;
  dump<<r<<" "<<e.n<<" "<<e.a<<" "<<e.b<<" "<<path.size();for(int t:path)dump<<" "<<t;dump<<'\n';
  success++;
  int n=e.n;
  for(int id:{e.a,e.b}){
   Pad p=pads[id];
   if(p.y>134)line(n,p.z,x(p.i),y(p.i),x(p.i),135.15);
  }
  int a=0;
  for(int b=1;b<path.size();b++){
   if(b+1<path.size()&&path[b]-path[b-1]==path[b+1]-path[b])continue;
   int i=path[a],j=path[b];
   if(i/L!=j/L){via++;line(n,2,x(i),y(i),x(i),y(i));}
   else line(n,i/L,x(i),y(i),x(j),y(j));
   a=b;
  }

 }
 out.close();cerr<<"success "<<success<<" vias "<<via<<endl;
}

int score(const vector<int>&p){
 int sum=0,prev=0;
 for(int j=1;j<p.size();j++){
  int a=abs(p[j]-p[j-1]);
  sum+=a==L?viaPrice:(a==1||a==W?10:14);
  if(prev&&abs(prev)!=L&&a!=L&&prev!=p[j]-p[j-1])sum+=turn;
  prev=p[j]-p[j-1];
 }
 return sum;
}
int main(int argc,char** argv){
 init();mst();
 for(int a=0;a<3;a++)for(int b=0;b<3;b++)for(int dx=-5;dx<=5;dx++)for(int dy=-5;dy<=5;dy++)
 if(hypot(dx,dy)*pitch<rad[a]+rad[b]+.274)stamp[a][b].push_back(dx+dy*W);
 vector<int> ids;
 int m=edges.size();
 for(int r=0;r<m;r++){
  ids.push_back(r);
  for(int u=0;u<m;u++)if(edges[r].n!=edges[u].n)other[r].set(u);
 }
 mt19937 rng(argc>4?atoi(argv[4]):13);
 int best=m+1;
 string file=argc>1?argv[1]:"neg";
 if(argc>2)viaPrice=atoi(argv[2]);
 int fin=0; if(argc>5)turn=atoi(argv[5]);int price=viaPrice; int rounds=argc>3?atoi(argv[3]):5;

 Mask conflicts;
 conflicts.set();
 for(int epoch=0;epoch<180;epoch++){
  penalty=min(360,15+epoch*6);
  viaPrice=epoch<rounds?price*3:price;
  if(epoch>=35)penalty=min(1250,180+int(epoch-35)*15);
  int curr=penalty;
  shuffle(ids.begin(),ids.end(),rng);
  int count=0;
  for(int r:ids){
   if(epoch>=4&&!conflicts[r]&&!paths[r].empty())continue;
   if(!paths[r].empty()){paint(r,false);paths[r].clear();}
   count++;
   avoid=other[r];auto e=edges[r];
   viaPrice=(epoch<rounds?price*3:price);
   if((pads[e.a].z==0||pads[e.b].z==0)&&((e.n>=57&&e.n<=58)||e.n==61||e.n==62||e.n==69))viaPrice=min(420,price);
   if(pads[e.b].z==0 && e.n>=63 && e.n<=68)viaPrice=price*2;
   if((e.n==101||e.n==100) && (pads[e.b].z==1||pads[e.a].z==1))viaPrice=price*2;
   if(e.n==81||e.n==78||e.n==79)viaPrice=price*2;
   penalty=curr*(85+rng()%34)/100;
   if(epoch>5&&pads[e.a].z==2&&pads[e.b].z==2&&(rng()&1))swap(e.a,e.b);
   cutoff=int(48*e.len+max(950,epoch*24));
   auto p=route(e);
   if(p.empty()){cutoff=100000;penalty=curr/3+1;p=route(e);}
   if(epoch>5){
    Mask rip;
    int k=kind(e.n);
    for(int l=0;l<p.size();l++){
     int i=p[l];Mask o=occ[i][k]&avoid;
     if(l&&p[l]/L!=p[l-1]/L)o|=occ[i%L][2]&avoid;
     if(o.any()){
      int a=min(45,epoch*2+2);
      hist[i]+=a;
      for(int t=0;t<8;t++)hist[i+d[t]]+=a/4;
      rip|=o;
     }
    }
    if(rip.any())for(int u=0;u<m;u++)if(rip.test(u)){
     paint(u,false);paths[u].clear();
    }
   }
   if(p.empty()){cerr<<"impossible "<<r<<" net "<<e.n<<endl;return 1;}
   paths[r]=move(p);paint(r,true);
  }
  int overlap=0;
  conflicts.reset();
  int vias=0;
  for(int r:ids){
   auto& p=paths[r];if(p.empty()){conflicts.set(r);overlap++;continue;}
   avoid=other[r];int k=kind(edges[r].n);
   for(int l=0;l<p.size();l++){
    int i=p[l];
    Mask o=occ[i][k]&avoid;
    if(l&&p[l]/L!=p[l-1]/L){o|=occ[i%L][2]&avoid;vias++;}
    if(o.any()){
     int scale=min(15,2+epoch/3);
     hist[i]+=scale*2;
     for(int t=0;t<8;t++)hist[i+d[t]]+=scale/2;
     conflicts.set(r);conflicts|=o;overlap++;
    }
   }
  }
  cerr<<epoch<<" routed "<<count<<" conflicts "<<conflicts.count()<<" overlap "<<overlap<<" vias "<<vias<<" time "<<clock()<<endl;
  if(epoch>20 && epoch%10==0){for(int r:ids)if(conflicts[r])cerr<<" "<<edges[r].n;cerr<<endl;}
  if(!overlap){fin=1;save(file);break;}
  if(epoch>10&&epoch%6==0)for(int &v:hist)v=v*83/100;
 }
 if(fin){
  for(int iter=0;iter<3;iter++){
   shuffle(ids.begin(),ids.end(),rng);
   penalty=0;heur=10;viaPrice=max(900,price);turn=24;
   for(int r:ids){
    avoid=other[r];
    cutoff=100000;auto p=route(edges[r]);
    if(!p.empty()&&score(p)<score(paths[r])){
     paint(r,false);paths[r]=move(p);paint(r,true);
    }
   }
   save(file+to_string(iter));
  }
 }
}
