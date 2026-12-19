#include "base.h"
#include <random>
#include <set>
#include <numeric>
#include <cassert>
using Count=unsigned short;
Count hit[K][T],vhit[S],samehole[S];
int hist[T],vhist[S];
bool temp[K][T],vtemp[S];
struct Stencil{
 vector<int> offsets[9];
 void init(double rad){
  auto inside=[&](int x,int y){return (x*x+y*y)*D*D<rad*rad;};
  for(int y=-20;y<=20;y++)for(int x=-20;x<=20;x++)if(inside(x,y)){
   int j=x+y*W;offsets[8].push_back(j);
   for(int m=0;m<8;m++){
    int dy=int(round(steps[m]*1./W)),dx=steps[m]-dy*W;
    if(!inside(x+dx,y+dy))offsets[m].push_back(j);
   }
  }
 }
};
Stencil stencil[K+1][K+1],hole;
void initStamp(){
 for(int a=0;a<=K;a++)for(int b=0;b<=K;b++)
 stencil[a][b].init(((a==K?.45:widths[a])+(b==K?.45:widths[b]))*.5+.1251+(a==K&&b==K?0:.003));
 hole.init(.4501);
}
inline int dir(int i){
 switch(i){case 1:return 0;case W+1:return 1;case W:return 2;case W-1:return 3;case -1:return 4;case -W-1:return 5;case -W:return 6;case 1-W:return 7;default:return 8;}
}
template<int mode>void stamp(const Edge &e,int sign){
 auto &r=e.r;
 int last=-10*S;
 for(int i:r){
  int m=dir(i-last);
  int v=i%S;
  for(int k=0;k<K;k++)for(int j:stencil[e.k][k].offsets[m]){
   if constexpr(mode==0)hit[k][i+j]+=sign;
   else temp[k][i+j]=sign>0;
  }
  for(int j:stencil[e.k][K].offsets[m]){
   if constexpr(mode==0)vhit[v+j]+=sign;
   else vtemp[v+j]=sign>0;
  }
  if(last>=0&&m==8){
   for(int k=0;k<K;k++)for(int b=v;b<T;b+=S)for(int j:stencil[K][k].offsets[8]){
    if constexpr(mode==0)hit[k][b+j]+=sign;
    else temp[k][b+j]=sign>0;
   }
   for(int j:stencil[K][K].offsets[8]){
    if constexpr(mode==0)vhit[v+j]+=sign;
    else vtemp[v+j]=sign>0;
   }
  }
  last=i;
 }
}
vector<int> family[500];bool inactive[1000];
void mynet(int n,int sign,int skip){
 for(int b:family[n])if(!inactive[b]&&b!=skip&&!edges[b].r.empty()){
  auto &e=edges[b];stamp<0>(e,sign);
  int last=-1;
  for(int i:e.r){
   if(last>=0&&Z(last)!=Z(i))for(int j:hole.offsets[8])samehole[i%S+j]-=sign;
   last=i;
  }
 }
}
int g2[T],p2[T];
struct Side{
 int *g,*parent,t,lm;
 priority_queue<Node> q;
 vector<int> visited;
 void clear(){for(int i:visited)g[i]=0;visited.clear();q=priority_queue<Node>();}
};
Side sides[2]={{cost,prevv},{g2,p2}};
bool locked[1000];
vector<int>seeds[2];
int bbox[2][4];
int hfactor=135;
int mode=0;
int hardDir=-1;
void freeze(int j){
 auto&e=edges[j];if(e.r.empty()||locked[j])return;
 locked[j]=true;
 int last=-1;double w=widths[e.k];
 for(int i:e.r){
  box(mmx(i),mmy(i),w,w,w/2,1<<Z(i),e.n,.129,false);
  if(last!=-1&&Z(last)!=Z(i))box(mmx(i),mmy(i),.45,.45,.225,63,e.n,.126,true);
  last=i;
 }
}

int favor=-1,bias=0;
bool paired=false,reserve=false;
unsigned char nearP[T],nearV[S];
int ps[T],pvs[S];
bool isdiff(int n){return n>=4&&n<=35||n>=86&&n<=93||n>=125&&n<=141&&n!=135||n>=146&&n<=149||n>=152&&n<=155||n>=158&&n<=159||n>=189&&n<=194;}
bool power(int n){return n==1||n==3||n>=164&&n<=166||n==175||n==176||n==228||n==204||n==208||n==220;}

int guide[T];
int scorePath(const vector<int>&r,int via,int bend){
 int score=0,d=0;
 for(int m=1;m<r.size();m++){
  int dd=r[m]-r[m-1];if(abs(dd)>=S){score+=via;d=0;continue;}
  if(d&&d!=dd)score+=bend;
  d=dd;score+=10+4*(dir(dd)%2);
 }
 return score;
}
bool goodvia(const vector<int>&r){
 vector<int>v;
 for(int m=1;m<r.size();m++)if(Z(r[m])!=Z(r[m-1])){
  for(int b:v)if(dist(b,r[m])<.45001)return false;
  v.push_back(r[m]);
 }
 return true;
}
bool bidir(Edge &e,int k,int limit,int penalty,int via=820,int bend=40){
 int n=e.n;
 auto &a=P[e.a];auto &b=P[e.b];
 auto block=obs[k];auto dyn=hit[k];
 bool hard=penalty<0;
 path.clear();
 int best=1000000000,stop=limit;
 for(int h=0;h<2;h++){
  auto &s=sides[h];s.clear();auto &p=h?b:a;auto &t=h?a:b;
  s.t=t.i;s.lm=t.l==3?15:t.l;
  if(seeds[h].size()){
   int*bb=bbox[h];bb[0]=W;bb[1]=H;bb[2]=bb[3]=0;
   for(int i:seeds[h]){
    if(!legal(block[i],n)||(hard&&dyn[i])||(reserve&&temp[k][i]))continue;
    bb[0]=min(bb[0],X(i));bb[1]=min(bb[1],Y(i));bb[2]=max(bb[2],X(i));bb[3]=max(bb[3],Y(i));
    s.g[i]=1;s.parent[i]=-1;s.visited.push_back(i);s.q.push({i,1,0});
   }
   continue;
  }
  for(int i=p.i;i<T;i+=S){
   if(i!=p.i&&p.l!=3)break;
   if(!legal(block[i],n)||(hard&&dyn[i])||(reserve&&temp[k][i]))continue;
   s.g[i]=1;s.parent[i]=-1;s.visited.push_back(i);s.q.push({i,1,0});
  }
 }
 for(int count=0;count<stop;count++){
  int h=hardDir<0?(count&1):hardDir;
  auto &s=sides[h],&o=sides[1-h];
  auto &q=s.q;
  while(!q.empty()&&s.g[q.top().i]!=q.top().g)q.pop();
  if(q.empty())break;
  Node u=q.top();q.pop();int i=u.i,g=u.g,z=Z(i),v=i%S;
  s.g[i]=-g;
  if(o.g[i]&&g+abs(o.g[i])<best){
   vector<int> r;
   for(int j=i;j!=-1;j=sides[0].parent[j])r.push_back(j);
   reverse(r.begin(),r.end());
   for(int j=sides[1].parent[i];j!=-1;j=sides[1].parent[j])r.push_back(j);
   if(goodvia(r)){
    best=g+abs(o.g[i]);path=move(r);
    stop=min(stop,count+min(2000,80+count/5));
   }
  }
  if(g>=best)continue;
  expanded++;
  int last=i-s.parent[i];
  auto push=[&](int j,int ng){
   int old=s.g[j];if(old&&old<=ng)return;
   if(!old)s.visited.push_back(j);
   s.g[j]=ng;s.parent[j]=i;
   int heur=oct(j,s.t)*hfactor/100+((s.lm>>Z(j)&1)?0:via);
   if(!seeds[h].empty()){
    int*bb=bbox[1-h];int dx=max(0,max(bb[0]-X(j),X(j)-bb[2])),dy=max(0,max(bb[1]-Y(j),Y(j)-bb[3]));
    heur=(10*max(dx,dy)+4*min(dx,dy))*hfactor/100;
   }
   q.push({j,ng,ng+heur});
  };
  for(int m=0;m<8;m++){
   int j=i+steps[m],old=s.g[j];
   int ng=g+10+4*(m&1);
   if(old&&old<=ng)continue;
   if(!legal(block[j],n)||(hard&&dyn[j])||(reserve&&temp[k][j]))continue;
   if(s.parent[i]>=0&&last!=steps[m]&&abs(last)<S)ng+=bend;
   if(z==3&&favor!=3)ng+=2;
   if(favor>=0&&z!=favor)ng+=bias;
   if(paired)ng+=nearP[j]?nearP[j]-1:16;
   if(!hard)ng+=ps[j];
   if(!hard)ng+=hist[j]+(dyn[j]?penalty/3+(dyn[i]?0:penalty*6):0);
   ng+=guide[j];
   push(j,ng);
  }
  if((!reserve||!vtemp[v])&&vobs[v]==0&&!samehole[v]&&(!hard||!vhit[v])){
   int ng=g+via+((paired&&!nearV[v])?620:0)+(hard?0:pvs[v]+vhist[v]+(vhit[v]?penalty*10:0));
   for(int j=v;j<T;j+=S)if(j!=i&&(!a.lt||Z(j)!=2)&&legal(block[j],n)&&(!hard||!dyn[j]))push(j,ng);
  }
 }
 return !path.empty();
}
int wk(int a){
 int k=0;while(k<K-1&&widths[k]<P[a].tw-.000001)k++;
 return k;
}
vector<int>conflicts(Edge&e,bool history){
 stamp<1>(e,1);
 vector<int>res;
 for(int j=0;j<edges.size();j++){
  auto &u=edges[j];if(u.n==e.n||u.r.empty()||u.b<0)continue;
  bool coll=false;int last=-1;
  for(int i:u.r){
   if(temp[u.k][i]){
    coll=true;if(!history)break;
    hist[i]+=22;
    hist[i-1]+=5;hist[i+1]+=5;hist[i-W]+=5;hist[i+W]+=5;
   }
   if(last!=-1&&Z(last)!=Z(i)&&vtemp[i%S]){
    coll=true;if(!history)break;
    for(int d:hole.offsets[8])vhist[i%S+d]+=45;
   }
   last=i;
  }
  if(coll)res.push_back(j);
 }
 stamp<1>(e,-1);
 return res;
}
void dump(string file){
 out.close();out.open(file);
 int vias=0,bends=0,miss=0;double len=0;
 for(auto &e:edges){
  if(e.r.empty()){miss++;continue;}
  path=e.r;
  auto write=[&](int i,int j,int l){
   out<<e.n<<" "<<l<<" "<<mmx(i)<<" "<<mmy(i)<<" "<<mmx(j)<<" "<<mmy(j)<<" "<<widths[e.k]<<"\n";
  };
  for(int m=1;m<path.size();){
   int i=path[m-1],d=path[m]-i;
   if(abs(d)>=S){write(i,i,-1);vias++;m++;continue;}
   while(m+1<path.size()&&path[m+1]-path[m]==d)m++;
   write(i,path[m],Z(i));len+=dist(i,path[m]);bends++;m++;
  }
 }
 out.flush();cerr<<"Dump "<<file<<" missing "<<miss<<" vias "<<vias<<" segments "<<bends<<" length "<<len<<" time "<<clock()/1000.<<endl;
 ofstream bf(file+".bin",ios::binary);
 for(auto&e:edges){
  int len=e.r.size();bf.write((char*)&len,4);bf.write((char*)&e.k,4);bf.write((char*)e.r.data(),len*4);
 }
}
void plane(){
 for(auto&e:edges)if(e.b<0){
  auto &p=P[e.a];int share=p.ref=="J1"?110:(p.n==2?580:410);
  if(p.ref=="U5"&&p.p=="25")share=0;
  int k=wk(e.a);if(!search(e,k,30000,share)){k=1;if(!search(e,k,60000,share))continue;}
  e.r=path;e.k=k;add(e,k);
 }
}
void load(string file){
 ifstream bf(file+".bin",ios::binary);assert(bf);
 for(auto &e:edges){
  int len;bf.read((char*)&len,4);bf.read((char*)&e.k,4);e.r.resize(len);
  if(len)bf.read((char*)e.r.data(),len*4);
  if(e.b<0){path=e.r;add(e,e.k);}
  else stamp<0>(e,1);
 }
}
void start(){
 setup();mst();initStamp();
 for(int i=0;i<edges.size();i++){
  auto&e=edges[i];e.n=P[e.a].n;family[e.n].push_back(i);
 }
}
void priorities(Edge&e,int sign){
 if(!isdiff(e.n)&&!power(e.n))return;
 int d=sign*(isdiff(e.n)?355:200);
 for(int i:e.r){
  for(int j:stencil[e.k][0].offsets[8])ps[i+j]+=d;
  for(int j:stencil[e.k][K].offsets[8])pvs[i%S+j]+=d;
 }
}
void initial(){
 plane();int cnt=0;int miss=0;
 for(int j=0;j<edges.size();j++){
  auto&e=edges[j];if(e.b<0)continue;
  mynet(e.n,-1,j);
  int k=wk(e.a);bool ok=bidir(e,k,40000,-1);
  if(!ok){k=0;ok=bidir(e,k,125000,-1,650);}
  if(ok){e.k=k;e.r=path;stamp<0>(e,1);}
  else {cerr<<"failed "<<j<<" "<<e.a<<" "<<e.b<<" "<<e.n<<" "<<e.d<<endl;miss++;}
  mynet(e.n,1,j);
  if(++cnt%50==0)cerr<<cnt<<" "<<miss<<" "<<expanded<<" "<<clock()/1000.<<endl;
 }
}

bool subsection(Edge&e,int l,int rr,int k,int limit,int vc,int bend=65){
 auto&r=e.r;int a=r[l],b=r[rr];
 Edge tmp=e;tmp.r.clear();tmp.a=P.size();tmp.b=tmp.a+1;
 Pad p=P[e.a];p.l=1<<Z(a);p.i=a;P.push_back(p);
 p.l=1<<Z(b);p.i=b;P.push_back(p);
 bool ok=bidir(tmp,k,limit,-1,vc,bend);
 P.pop_back();P.pop_back();
 if(!ok)return false;
 path.insert(path.begin(),r.begin(),r.begin()+l);
 path.insert(path.end(),r.begin()+rr+1,r.end());
 return goodvia(path);
}
bool localfix(int j){
 auto&e=edges[j];
 if(e.r.empty())return false;
 mynet(e.n,-1,j);
 auto&r=e.r;int k=e.k;
 int l=r.size(),rr=-1,prev=-1;
 for(int a=0;a<r.size();a++){
  int i=r[a];
  if(hit[k][i]||(a>0&&Z(prev)!=Z(i)&&vhit[i%S])){l=min(l,a);rr=max(rr,a);}
  prev=i;
 }
 bool ok=false;
 if(rr<0)ok=true;
 else if(isdiff(e.n)||power(e.n)||e.d>5){
  for(int d:{16,75,250}){
   int a=max(0,l-d),b=min(int(r.size())-1,rr+d);
   if(subsection(e,a,b,k,d==16?22000:85000,1300)){
    e.r=path;ok=true;break;
   }
   if(!a&&b==r.size()-1)break;
  }
 }
 mynet(e.n,1,j);
 if(ok){stamp<0>(e,1);priorities(e,1);}
 else e.r.clear();
 return ok;
}
void retry(int rounds){
 mt19937 rng(413+mode);
 int best=10000;
 for(int it=0;it<=rounds;it++){
  vector<int>q;
  for(int j=0;j<edges.size();j++)if(edges[j].r.empty())q.push_back(j);
  cerr<<"Round "<<it<<" missing "<<q.size()<<" time "<<clock()/1000.<<" IDs";
  for(int j:q)cerr<<" "<<j<<":"<<edges[j].n;cerr<<endl;
  if(q.size()<best){dump("routes.txt");best=q.size();}
  if(q.empty()||it==rounds)break;
  if(it>0&&it%12==0){
   for(int i=0;i<T;i++)hist[i]=hist[i]*3/5;
   for(int i=0;i<S;i++)vhist[i]=vhist[i]*3/5;
  }
  shuffle(q.begin(),q.end(),rng);
  for(int j:q){
   auto&e=edges[j];if(e.b<0)continue;
   mynet(e.n,-1,j);e.tries++;
   hfactor=123+rng()%40;
   int via=710+rng()%410;
   vector<int>doFix;
   bool ok=bidir(e,0,200000,-1,via);
   e.k=0;
   if(!ok){
    int pen=45+(it%7)*17;
    ok=bidir(e,0,350000,pen,via);
    if(ok){
     e.r=path;
     auto victims=conflicts(e,true);
     cerr<<"rip "<<j<<" n "<<e.n<<" victims";
     for(int m:victims)cerr<<" "<<m<<":"<<edges[m].n;cerr<<endl;
     for(int m:victims)if(locked[m])ok=false;
     if(victims.size()>12)ok=false;
     if(ok)for(int m:victims){auto&u=edges[m];priorities(u,-1);stamp<0>(u,-1);inactive[m]=true;doFix.push_back(m);}
     else e.r.clear();
    }else cerr<<"no path "<<j<<endl;
   }
   if(ok){e.r=path;stamp<0>(e,1);priorities(e,1);}
   mynet(e.n,1,j);
   for(int m:doFix){inactive[m]=false;if(!localfix(m))edges[m].r.clear();}
  }
 }
}
int oldmain(int argc,char**argv){
 start();
 if(argc>2)load(argv[2]);else initial();
 retry(argc>1?atoi(argv[1]):0);return 0;
}
