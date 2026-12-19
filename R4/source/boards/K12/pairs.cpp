#include "grid.h"
const int M=N+S;
struct Resource { int occ=0,hist=0; };
Resource b[M];
int occupied[M],stamp,closed[N],ownVia[S],ownTrack[N],sameHole[S];
vector<int> ts[4],vs,hs;
vector<int> bynet[500];
int viaPrice=int(27/G),bend=16,pressure,iteration,weight=114,keepG=9;
int expanded=0,unrouted=0,conflicts=0,attempts=0;
mt19937 rng(33);
void stencils(){
 for(int i=-DIV;i<=DIV;i++)for(int j=-DIV;j<=DIV;j++){
  double d=hypot(i,j)*G;int u=j*W+i;
  if(d<.254001)for(auto&t:ts)t.push_back(u);
  if(d<.413501)for(int z=0;z<4;z++){
   vs.push_back(z*S+u);ts[z].push_back(N-z*S+u);
  }
  if(d<.559501)vs.push_back(N+u);
  if(d<.450001&&u)hs.push_back(u);
 }
}
template<class F> void pathitems(const Edge&e,F f){
 int last=-1;
 for(int i:e.path){
  if(last>=0&&i/S!=last/S)f(N+i%S);
  f(i);last=i;
 }
}
void occupy(Edge&e){
 e.footprint.clear();stamp++;
 pathitems(e,[&](int i){
  for(int t:i<N?ts[i/S]:vs){
   int p=(i<N?i:i-N)+t;
   if(occupied[p]==stamp)continue;
   occupied[p]=stamp;e.footprint.push_back(p);b[p].occ++;
  }
 });
}
void change(Edge&e,int d){for(int i:e.footprint)b[i].occ+=d;}
void own(Edge&e,int d){
 for(int k:bynet[e.n]){
  Edge&o=edges[k];
  if(&o==&e)continue;
  change(o,-d);
  pathitems(o,[&](int i){
   if(i<N) ownTrack[i]+=d;
   else{
    ownVia[i-N]+=d;
    for(int p:hs)sameHole[i-N+p]+=d;
   }
  });
 }
}
struct Node{int f,d,i;bool operator<(const Node&b)const{return f>b.f;}};
struct Buckets {
 static const int SZ=65536;
 vector<Node> bins[SZ];int lo=SZ,hi=-1;
 void clear(){
  for(int i=lo;i<=hi;i++)bins[i].clear();
  lo=SZ;hi=-1;
 }
 bool empty(){
  while(lo<=hi&&bins[lo].empty())lo++;
  return lo>hi;
 }
 void push(Node n){
  int k=min(n.f>>2,SZ-1);
  bins[k].push_back(n);lo=min(lo,k);hi=max(hi,k);
 }
 Node top(){return bins[lo].back();}
 void pop(){bins[lo].pop_back();}
} q;
int layercost[4]={0,9,2,1};
int mincost=10;
int viaOver=5;
bool hard=false;
int maxexpand=145000;
int pairCost[N],pairBias,paired[500];
bool locked=false;
void prepare(int n){
 int mate=paired[n];
 if(!mate)return;
 fill(pairCost,pairCost+N,pairBias);
 for(int k:bynet[mate])for(int i:edges[k].path){
  for(int a=-13;a<=13;a++)for(int c=-13;c<=13;c++){
   int t=i+a+c*W;if(t>=N||t<0)continue;
   double d=hypot(a,c);
   int value=int(pairBias*min(1.,max(0.,(d-3.25)/9.)));
   if(d<1.95)value+=700;
   else if(d<2.8)value+=2;
   pairCost[t]=min(pairCost[t],value);
  }
 }
}
vector<int> search(Edge&e,bool rev=false){
 Pad u=a[e.u],v=e.v<0?u:a[e.v];
 bool plane=e.v<0;
 if(rev&&!plane&&(iteration%5==0||u.name.substr(0,3)!="U1."))swap(u,v);
 int n=e.n,T=v.i,m=v.l;
 int tx=x(T),ty=y(T),vc=plane?int(.97*10/G):viaPrice;
 int vpotential=vc*9/10;
 q.clear();tick++;attempts++;
 auto add=[&](int i,int d,int prev){
  if(closed[i]==tick||(blk[i]&&blk[i]!=n)||(seen[i]==tick&&g[i]<=d))return;
  auto o=b[i];
  if(hard&&o.occ)return;
  d+=o.occ*pressure+o.hist+(paired[n]?pairCost[i]:0);
  if(seen[i]==tick&&g[i]<=d)return;
  g[i]=d;seen[i]=tick;pre[i]=prev;
  int h=0;
  if(!plane) {
   int dx=abs(tx-x(i)),dy=abs(ty-y(i));
   h=((max(dx,dy)*10+min(dx,dy)*4)*weight)/100+((m>>(i/S)&1)?0:vpotential);
  }
  q.push({h+d,d,i});
 };
 for(int l=0;l<4;l++)if(u.l>>l&1)add(u.i+l*S,0,-1);
 int end=-1,best=1000000000,cnt=0;
 while(!q.empty()&&cnt<maxexpand){
  auto [f,d,i]=q.top();q.pop();if(g[i]!=d||closed[i]==tick)continue;
  if(f>=best)break;
  closed[i]=tick;cnt++;
  int z=i/S,r=i%S;
  if(!plane&&r==T&&(m>>z&1)){end=i;break;}
  if((!vb[r]||vb[r]==n)&&!sameHole[r]){
   auto o=b[N+r];
   if(!hard||!o.occ){
    int cost=d+(ownVia[r]?1:vc)+pressure*viaOver*o.occ+o.hist;
    if(plane){
     if(cost<best)best=cost,end=i;
    }else{
     for(int l=0;l<4;l++)if(z!=l)add(r+l*S,cost,i);
    }
   }
  }
  int dir=pre[i]>=0?i-pre[i]:0;
  int bump=layercost[z];
  for(int k=0;k<8;k++){
   int h=dx[k]+W*dy[k];
   int step=10+4*(k&1)+bump;
   if(ownTrack[i+h])step=4;
   if(dir&&dir!=h&&abs(dir)<S)step+=bend;
   add(i+h,d+step,i);
  }
 }
 expanded+=cnt;
 vector<int> p;
 if(end>=0){
  if(plane)p.push_back(end%S+S*(n==1?1:2));
  while(end>=0){p.push_back(end);end=pre[end];}
 }
 return p;
}
int price(const vector<int>&p,int n,bool plane){
 if(p.empty())return 100000000;
 int last=-1,dir=0,d=0;
 for(int i:p){
  if(last>=0&&i/S!=last/S){
   int r=i%S;auto o=b[N+r];d+=(ownVia[r]?1:plane?int(.97*10/G):viaPrice)+o.occ*pressure*viaOver+o.hist;
   dir=0;
  }else if(last>=0){
   int h=i-last;
   int cost=10+(x(i)!=x(last)&&y(i)!=y(last)?4:0)+layercost[i/S];
   if(ownTrack[i])cost=4;
   if(dir&&dir!=h)cost+=bend;
   d+=cost; dir=h;
  }
  d+=b[i].occ*pressure+b[i].hist+(paired[n]?pairCost[i]:0);
  last=i;
 }
 return d;
}
void route(Edge&e,bool rev=false){
 prepare(e.n);change(e,-1);own(e,1);
 vector<int> p=search(e,rev);
 if(p.empty()&&e.v>=0)p=search(e,!rev);
 if(!p.empty()&&price(p,e.n,e.v<0)>price(e.path,e.n,e.v<0))p=e.path;
 own(e,-1);
 if(!p.empty()){e.path=move(p);occupy(e);}
 else{change(e,1);unrouted++;}
}
int histBase=18;
int audit(bool update){
 int bad=0;conflicts=0;
 vector<pair<int,int>> incr;
 for(int n=1;n<500;n++)if(bynet[n].size()){
  for(int k:bynet[n])change(edges[k],-1);
  for(int k:bynet[n]){
   auto &e=edges[k];e.bad=e.path.empty();
   pathitems(e,[&](int i){
    if(!b[i].occ)return;
    conflicts++;e.bad=true;
    if(!update)return;
    int fac=i<N?1:viaOver;
    incr.emplace_back(i,histBase*fac);
    for(int j=0;j<8;j++)incr.emplace_back(i+dx[j]+dy[j]*W,histBase*fac/4);
   });
   bad+=e.bad;
  }
  for(int k:bynet[n])change(edges[k],1);
 }
 for(auto it:incr)b[it.first].hist+=it.second;
 return bad;
}
void save(string fn){
 ofstream out(fn+".tr"),state(fn+".state"),err(fn+".bad");
 out<<fixed<<setprecision(6);
 vector<int> used(S,0);
 int omitted=0;
 for(auto&e:edges){
  state<<e.u<<" "<<e.v<<" "<<e.path.size();
  for(int i:e.path)state<<" "<<i;
  state<<"\n";
  if(e.bad)err<<e.n<<" "<<a[e.u].name<<" "<<(e.v<0?"plane":a[e.v].name)<<" "<<e.path.size()<<"\n";
 }
 vector<int> order(edges.size());iota(order.begin(),order.end(),0);
 stable_sort(order.begin(),order.end(),[](int i,int j){
  auto val=[](Edge&e){int n=e.n;return e.path.size()+1000*(n==1||n==5||n==13||n==165||n==250)+700*((n>=41&&n<=78)||(n>=232&&n<=247)||n==98||n==99||n==147||n==128);};
  return val(edges[i])>val(edges[j]);
 });
 vector<int> mark(M);
 for(int id:order){
  auto&e=edges[id];int n=e.n;
  auto&p=e.path;
  bool ok=p.size();
  pathitems(e,[&](int t){if(mark[t]&&mark[t]!=n)ok=false;});
  if(!ok){omitted++;continue;}
  for(int t:e.footprint)if(mark[t]!=n)mark[t]=mark[t]?-1:n;
  pathitems(e,[&](int t){
   if(t>=N&&!used[t-N]){
    used[t-N]=n;out<<n<<" -1 "<<X(t)<<" "<<Y(t)<<" 0 0\n";
   }
  });
  for(int j=0;j+1<p.size();){
   int i=j++;
   while(j+1<p.size()&&p[j+1]-p[j]==p[j]-p[j-1])j++;
   int t=p[i],u=p[j];
   if(t/S==u/S)out<<n<<" "<<t/S<<" "<<X(t)<<" "<<Y(t)<<" "<<X(u)<<" "<<Y(u)<<"\n";
  }
 }
 cerr<<" omit "<<omitted<<endl;
}
void load(string fn){
 ifstream f(fn+".state");
 for(auto&e:edges){
  int i,j,c;if(!(f>>i>>j>>c))break;
  if(i!=e.u||j!=e.v){cerr<<"mismatch "<<i<<" "<<j<<" vs "<<e.u<<" "<<e.v<<endl;exit(1);}
  e.path.resize(c);for(int&t:e.path)f>>t;occupy(e);
 }
 audit(false);
}
int main(int argc,char**argv){
 init();stencils();mst();
 int rounds=atoi(argv[1]);string label=argv[2];
 if(argc>3)layercost[1]=atoi(argv[3]);
 if(argc>4)rng.seed(atoi(argv[4]));
 int u,v;
 ifstream extra(string(argv[2])+".links");
 while(extra>>u>>v){
  if(a[u].n!=a[v].n)abort();
  Edge e{u,v,0};e.n=a[u].n;
  edges.push_back(e);
 }
 vector<int> ids;
 for(int i=0;i<edges.size();i++){ids.push_back(i);bynet[edges[i].n].push_back(i);}
 if(argc>5)load(argv[5]);
 if(argc>6)histBase=atoi(argv[6]);
 auto pairup=[](int u,int v){paired[u]=v;paired[v]=u;};
 pairup(98,99);pairup(128,147);
 for(int i=232;i<240;i++)pairup(i,i+8);
 pairBias=atoi(argv[7]);
 int best=100000000;
 viaPrice=340;bend=22;
 for(iteration=0;iteration<rounds;iteration++){
  expanded=unrouted=attempts=0;
  pressure=atoi(argv[8])+min(600,iteration*17);
  weight=iteration%3==0?107:119;
  if(iteration)shuffle(ids.begin(),ids.end(),rng);
  for(int k:ids){
   Edge&e=edges[k];
   if(!e.bad&&(!paired[e.n]||iteration>=4))continue;
   hard=paired[e.n]&&(iteration>=2||atoi(argv[8])>=10000);
   route(e,iteration&&rng()%2);
  }
  int bad=audit(true),score=bad*10+conflicts;
  cerr<<iteration<<" "<<clock()<<"ms "<<attempts<<" searched "<<expanded<<" exp "<<bad<<" bad "<<conflicts<<" hits "<<unrouted<<" stuck";
  if(score<best||iteration==rounds-1){
   string name=score<best?label:label+"last";
   best=min(best,score);save(name);
  }else cerr<<endl;
  if(!bad&&iteration>=3)break;
 }
 return 0;
}
