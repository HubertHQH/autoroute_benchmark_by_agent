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
int forced=-1;int cutoff=100000;int penalty,viaPrice=360,turn=21,heur=11;
Mask avoid;
int gen;
bool freeat(int i,int k,int n){int b=g[i].block[k];return b==0||b==n;}
vector<int> route(Edge e){
 int n=e.n,k=kind(n);
 Pad p=pads[e.a],q=pads[e.b];
 if(q.z!=2)swap(p,q);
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
 for(int z=0;z<2;z++)if((forced<0||z==forced)&&(p.z==2||p.z==z)&&freeat(p.i+z*L,k,n))insert(p.i+z*L,0,-1);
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

int m;
int nvia(const vector<int>&p){
 int v=0;for(int j=1;j<p.size();j++)v+=abs(p[j]-p[j-1])==L;
 return v;
}
int lower(int r){
 auto e=edges[r];int a=pads[e.a].i,b=pads[e.b].i;
 int u=abs(X(a)-X(b)),v=abs(Y(a)-Y(b));
 return 10*max(u,v)+4*min(u,v);
}
int viaValue=2180;
int merit(int r,const vector<int>&p){
 if(p.empty())return 900000;
 int len=0,v=0,t=0,back=-1;
 for(int j=1;j<p.size();j++){
  int move=p[j]-p[j-1];
  int a=0;while(a<10&&move!=d[a])a++;
  if(a>=8)v++;
  else{
   len+=a%2?14:10;
   if(back>=0&&back<8&&a!=back){
    t+=min(abs(back-a),8-abs(back-a))==1?1:3;
   }
  }
  back=a;
 }
 int extra=max(0,len-lower(r)-530);
 return len+t*30+v*viaValue+extra+max(0,extra-380)*3;
}
vector<int> original[256];
int startcost[256];
vector<int> changed,dirty;
int quality(){
 int total=0,vias=0;for(int r=0;r<m;r++)if(!paths[r].empty())total+=merit(r,paths[r]),vias+=nvia(paths[r]);
 cerr<<"merit "<<total<<" vias "<<vias<<" time "<<clock()<<endl;
 return total;
}
mt19937 rg;
int prefer=-1;int alt=0;
void improve(int root,int factor,bool flip,int depth){
 if(root==139&&alt)edges[root].b=edges[110].b;
 int tries[256]={};
 bool debug=false;
 int stepP=18+rg()%48;
 int targetLayer=prefer<0?rg()%2:prefer;
 vector<int> todo;
 Mask touched;
 auto push=[&](int r){
  if(!touched[r]){
   touched.set(r);changed.push_back(r);
   startcost[r]=merit(r,paths[r]);paint(r,false);original[r]=move(paths[r]);
  }else{paint(r,false);paths[r].clear();}
  todo.push_back(r);
 };
 push(root);
 int step=0;int slack=0;
 for(;!todo.empty()&&step<depth;step++){
  int r=todo.back();todo.pop_back();
  auto e=edges[r];int k=kind(e.n);
  avoid=other[r];
  if((flip^(step>0 && (rg()&1)))&&pads[e.a].z==2&&pads[e.b].z==2)swap(e.a,e.b);
  viaPrice=10000;
  turn=step?14+rg()%13:12+rg()%20;heur=step?11:10;
  if(r==root)viaPrice=100000;
  penalty=step==0?factor:(step+1==depth?0:min(450,stepP+int(rg()%25)+step*2));
  if(r==root&&step)penalty=min(penalty,125);
  cutoff=step==0?startcost[r]+4:min(startcost[r]+990+max(0,slack),lower(r)+1860);
  if(r==root)forced=targetLayer;
  else forced=-1;
  tries[r]++;
  cutoff=min(lower(r)+2000,cutoff+830);
  auto p=route(e);
  if(p.empty()){todo.push_back(r);break;}
  int gain=startcost[r]-merit(r,p);
  if(step==0&&gain<=0){todo.push_back(r);break;}
  Mask rip;
  if(penalty)for(int l=0;l<p.size();l++){
   int i=p[l];Mask o=occ[i][k]&avoid;
   if(l&&p[l]/L!=p[l-1]/L)o|=occ[i%L][2]&avoid;
   if(o.any()){
    dirty.push_back(i);hist[i]+=21;
    for(int t=0;t<8;t++)dirty.push_back(i+d[t]),hist[i+d[t]]+=6;
    rip|=o;
   }
  }
  if(rip.any())for(int u=0;u<m;u++)if(rip.test(u))push(u);
  paths[r]=move(p);paint(r,true);
  slack=0;
  for(int u:changed)if(!paths[u].empty())slack+=startcost[u]-merit(u,paths[u]);
  if(debug){cerr<<"move "<<e.n<<" side "<<paths[r][0]/L<<" remaining "<<todo.size()<<" slack "<<slack<<" conflicts ";for(int u:todo)cerr<<edges[u].n<<" ";cerr<<endl;}
  if(slack<-1900||todo.size()>8)break;
 }
 int gain=0,v=0;
 bool ok=todo.empty();
 for(int r:changed){
  gain+=startcost[r]-merit(r,paths[r]);v+=nvia(original[r])-nvia(paths[r]);
 }
 if(ok&&gain>-900&&v>0){
  cerr<<"upgrade "<<edges[root].n<<" steps "<<step<<" gain "<<gain<<" via reduction "<<v<<endl;
 }else{
  if(root==139&&alt)edges[root].b=edges[110].a;
  for(int r:changed){
   paint(r,false);paths[r]=move(original[r]);paint(r,true);
  }
 }
 for(int i:dirty)hist[i]=0;
 dirty.clear();changed.clear();
}

// Dijkstra on headings with an octile lower bound. Disallow right and acute angles.
struct Label{int cost,gen,prev;};
Label lbl[N][9];
int metric(Edge e,const vector<int>&p){
 int sum=0,prev=(pads[e.a].z==2?-1:6);
 for(int j=1;j<p.size();j++){
  int a=0;while(a<10&&d[a]!=p[j]-p[j-1])++a;
  if(a>=8){prev=-1;continue;}
  sum+=a%2?14:10;
  if(prev>=0&&a!=prev)sum+=turn*(min(abs(a-prev),8-abs(a-prev))==1?1:3);
  prev=a;
 }
 return sum;
}
vector<int> smooth(Edge e,int cap,int v){
 int k=kind(e.n),n=e.n;
 Pad src=pads[e.a],dst=pads[e.b];
 int tx=X(dst.i),ty=Y(dst.i);
 priority_queue<Node> heap;
 gen++;
 auto put=[&](int i,int a,int c,int prev){
  auto &l=lbl[i][a];
  if(l.gen==gen&&l.cost<=c)return;
  int u=abs(X(i)-tx),w=abs(Y(i)-ty);
  int f=c+10*max(u,w)+4*min(u,w);
  if(f>=cap)return;
  l.gen=gen;l.cost=c;l.prev=prev;
  heap.push({f,i*9+a,c});
 };
 for(int z=0;z<2;z++)if(src.z==2||src.z==z)put(src.i+z*L,src.z==2?8:6,0,-1);
 while(!heap.empty()){
  auto [f,id,c]=heap.top();heap.pop();
  int i=id/9,a=id%9;
  if(lbl[i][a].cost!=c)continue;
  if(i%L==dst.i){
   vector<int> ans;
   while(id>=0){ans.push_back(id/9);id=lbl[id/9][id%9].prev;}
   reverse(ans.begin(),ans.end());
   return ans;
  }
  for(int u=a==8?0:a-1;u<=(a==8?7:a+1);u++){
   int t=(u+8)%8;
   int j=i+d[t];
   if(!freeat(j,k,n)||(occ[j][k]&avoid).any())continue;
   int cost=c+(t&1?14:10)+((a==8||a==t)?0:turn);
   put(j,t,cost,id);
  }
  if(v&&i/L==src.z&&freeat(i%L,2,n)&&!(occ[i%L][2]&avoid).any())
   put((i+L)%N,8,c+7,id);
 }
 return {};
}
int main(int argc,char** argv){
 init();mst();
 for(int a=0;a<3;a++)for(int b=0;b<3;b++)for(int dx=-5;dx<=5;dx++)for(int dy=-5;dy<=5;dy++)
 if(hypot(dx,dy)*pitch<rad[a]+rad[b]+.274)stamp[a][b].push_back(dx+dy*W);
 vector<int> ids;
 m=edges.size();
 for(int r=0;r<m;r++){
  ids.push_back(r);
  for(int u=0;u<m;u++)if(edges[r].n!=edges[u].n)other[r].set(u);
 }

 string file=argv[2]; ifstream in(string(argv[1])+".paths");
 int i,n,a,b,l;
 int count=0;
 while(in>>i>>n>>a>>b>>l){
  if(i==139)edges[i].b=b; if(edges[i].n!=n)return 3;edges[i].a=a;edges[i].b=b;
  paths[i].resize(l);for(auto&x:paths[i])in>>x;
  paint(i,true);count++;
 }
 if(count<159)return 2;


 mt19937 rng(atoi(argv[3]));
 int loops=atoi(argv[4]);turn=atoi(argv[5]);
 int mode=atoi(argv[6]);
 for(int r:ids)if(edges[r].n==100&&pads[edges[r].a].z==2&&pads[edges[r].b].z==2){
  if(mode==1||mode==2&&(r==126||r==127||r==109||r==131||r==145||r==87)||
     mode==3&&!(r==36||r==38||r==54||r==71||r==56||r==69||r==65||r==127||r==126)){
   paint(r,false);paths[r].clear();
  }
 }
 for(int pass=0;pass<loops;pass++){
  shuffle(ids.begin(),ids.end(),rng);
  int count=0,gain=0;
  for(int r:ids){
   if(paths[r].empty())continue;
   auto e=edges[r];avoid=other[r];
   if(pads[e.b].z!=2 || (pads[e.a].z==2 && (rng()&1)))swap(e.a,e.b);
   auto &p=paths[r];
   if(p.front()%L!=pads[e.a].i)reverse(p.begin(),p.end());
   int old=metric(e,p);
   if(old<=lower(r))continue;
   int v=nvia(p);
   auto q=smooth(e,old,v);
   if(q.empty())continue;
   int val=metric(e,q);
   if(val<old&&nvia(q)<=v){
    gain+=old-val;
    paint(r,false);p=move(q);paint(r,true);
    count++;
   }
  }
  cerr<<"round "<<pass<<" changes "<<count<<" gain "<<gain<<" time "<<clock()<<endl;
  if(count==0)break;
 }
 save(file);
}
