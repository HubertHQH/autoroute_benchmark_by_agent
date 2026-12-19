#include "engine.h"
int vias(const vector<int>&r){
 int cnt=0;for(int m=1;m<r.size();m++)cnt+=Z(r[m-1])!=Z(r[m]);return cnt;
}
double len(const vector<int>&r){
 double d=0;
 for(int m=1;m<r.size();m++)if(Z(r[m-1])==Z(r[m]))d+=D*(dir(r[m]-r[m-1])%2?sqrt(2.):1);
 return d;
}
vector<int> touched,tv;
void resetNear(){
 for(int i:touched)nearP[i]=0;touched.clear();for(int i:tv)nearV[i]=0;tv.clear();
}
void paint(Edge &e){
 resetNear();
 // Distance from the previously routed leg of the pair.
 double target=e.k==2?.36:.39;
 vector<pair<int,int>> cells;
 for(int y=-14;y<=14;y++)for(int x=-14;x<=14;x++){
  double dd=hypot(x,y)*D;
  if(dd<=.68)cells.push_back({y*W+x,int(round(abs(dd-target)*57))+1});
 }
 int last=-1;
 for(int i:e.r){
  for(auto [d,v]:cells){
   int j=i+d;
   if(!nearP[j]){nearP[j]=v;touched.push_back(j);}
   else nearP[j]=min(int(nearP[j]),v);
  }
  if(last!=-1&&Z(i)!=Z(last)){
   for(int y=-22;y<=22;y++)for(int x=-22;x<=22;x++){
    int j=i%S+y*W+x;
    if(!nearV[j]){nearV[j]=1;tv.push_back(j);}
   }
  }
  last=i;
 }
}
int other(int n){
 if(n>=125&&n<=134||n>=189&&n<=194)return ((n-1)^1)+1;
 return n^1;
}
int mate(int j){
 auto&e=edges[j];if(!isdiff(e.n))return -1;
 int res=-1;double best=6;
 for(int m:family[other(e.n)]){
  Edge&u=edges[m];
  if(!u.r.empty())continue;
  auto d=[](int a,int b){return dist(P[a].i,P[b].i)+(P[a].l!=P[b].l?4:0);};
  double r=min(d(e.a,u.a)+d(e.b,u.b),d(e.a,u.b)+d(e.b,u.a));
  if(r<best){best=r;res=m;}
 }
 return res;
}
int extra=0;
void pairRoute(int j,int m){
 Edge &e=edges[j],&u=edges[m];
 int k=wk(e.a);
 double best=1e9;vector<int>A,B;
 
 vector<int>layers={-1};
 auto&a=P[e.a],&b=P[e.b];
 if(e.d>6){
  if(a.l!=b.l){layers.push_back(1);layers.push_back(0);}
  else layers.push_back(a.l-1);
  if(!a.lt)layers.push_back(2);
  if(a.lt||e.d>28)layers.push_back(3);
 }
 for(int layer:layers){
  for(int rev=0;rev<2;rev++){
   auto &p=rev?u:e,&q=rev?e:u;
   favor=layer;bias=layer<0?0:11;hfactor=layer<0?115:135;
   mynet(p.n,-1,rev?m:j);
   hfactor=layer<0?121:151;bias=6;
   bool first=bidir(p,k,150000,-1,1690,72);mynet(p.n,1,rev?m:j);if(!first)continue;
   p.r=path;p.k=k;
   stamp<0>(p,1);
   paint(p);paired=true;favor=-1;hfactor=115;
   mynet(q.n,-1,rev?j:m);hfactor=152;
   bool ok=bidir(q,k,115000,-1,1650,62);
   if(!ok){
    hardDir=rev?1:0;
    hfactor=172;
    ok=bidir(q,k,140000,-1,1650,62);
    hardDir=-1;
   }mynet(q.n,1,rev?j:m);
   stamp<0>(p,-1);paired=false;
   if(ok){
    q.r=path;q.k=k;
    double d1=len(p.r),d2=len(q.r);
    double unc=0;for(int i:q.r)unc+=!nearP[i]?1.:nearP[i]*.035;
    double sc=(scorePath(p.r,2100,68)+scorePath(q.r,2100,68))/200.+
      6*abs(d1-d2)+19*abs(vias(p.r)-vias(q.r))+unc*.225;
    if(sc<best){best=sc;A=e.r;B=u.r;}
    q.r.clear();
   }
   p.r.clear();
  }
  if(!A.empty()&&vias(A)+vias(B)==(a.l==b.l?0:2)&&abs(len(A)-len(B))<.55&&best<e.d*2.5+28)break;
 }
 favor=-1;hfactor=130;paired=false;
 e.r=A;u.r=B;e.k=u.k=k;
 
 if(!A.empty()){
  stamp<0>(e,1);stamp<0>(u,1);
  cerr<<"Pair "<<e.n<<" "<<u.n<<" len "<<len(A)<<" "<<len(B)<<" vias "<<vias(A)<<" "<<vias(B)<<" score "<<best<<" t "<<clock()/1000.<<endl;
 }else cerr<<"Pair failed "<<e.n<<" "<<u.n<<" t "<<clock()/1000.<<endl;
}
bool plain(int j){
 auto&e=edges[j];
 mynet(e.n,-1,j);int k=wk(e.a);
 hfactor=e.d<12?114:125;
 int v=1950;
 bool ok=bidir(e,k,75000,-1,v,57);
 if(!ok&&power(e.n)&&k>5){k=6;hfactor=115;ok=bidir(e,k,180000,-1,v,57);}
 if(power(e.n)&&!ok&&k>5){k=5;ok=bidir(e,k,160000,-1,v,57);}
 if(!ok){k=0;hfactor=142;ok=bidir(e,k,180000,-1,950,55);}
 if(ok){e.k=k;e.r=path;stamp<0>(e,1);}
 mynet(e.n,1,j);return ok;
}
void construct(){
 plane();
 for(auto&p:P)if(p.ref=="J1"&&p.n&&p.n!=219){
  for(int j=0;j<18;j++)for(int k=0;k<K;k++)
   for(int d=-4;d<=4;d++)mark(obs[k][p.i+(17+j)*W+d],p.n);
 }
 int cnt=0,miss=0;
 vector<int>order;
 auto rank=[](int j){
  auto &e=edges[j];
  if(e.d<2)return e.d;
  if(e.n>=86&&e.n<=93)return 2.93+((e.n%4)<2?0:.01);
  if(e.n>=24&&e.n<=35)return 2.84+e.d*.001;
  if(e.n>=125&&e.n<=141&&e.n!=135)return 2.92+e.d*.001;
  if(e.n==4||e.n==5||e.n==6||e.n==7)return 3.08;
  if(power(e.n))return 2.0+e.d*.01;
  if(isdiff(e.n))return 3.+e.d*.01;
  return e.d+4;
 };
 for(int j=0;j<edges.size();j++)if(edges[j].b>=0)order.push_back(j);
 stable_sort(order.begin(),order.end(),[&](int a,int b){return rank(a)<rank(b);});
 for(int j:order){
  auto &e=edges[j];if(!e.r.empty())continue;
  int m=mate(j);
  if(m>=0&&e.d>=2)pairRoute(j,m);
  if(e.r.empty()&&!plain(j))miss++;
  if(isdiff(e.n)||power(e.n)){
   freeze(j);if(m>=0)freeze(m);
  }
  if(++cnt%40==0)cerr<<"init "<<cnt<<" miss "<<miss<<" exp "<<expanded<<" t "<<clock()/1000.<<endl;
 }
}
int main(int argc,char**argv){
 start();
 if(argc>2)load(argv[2]);else construct();
 if(argc>3)mode=atoi(argv[3]);
 for(int j=0;j<edges.size();j++){
  auto&e=edges[j];
  if(argc>2&&e.b>=0&&(isdiff(e.n)||power(e.n)))freeze(j);
  priorities(e,1);
 }
 retry(argc>1?atoi(argv[1]):40);return 0;
}
