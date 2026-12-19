#include "swap.h"
int edgeLong(int n){int a=-1;for(int j:family[n])if(a<0||edges[j].d>edges[a].d)a=j;return a;}
void rebuild(int n){
 int j=edgeLong(n),m=edgeLong(n+1);
 auto&e=edges[j];auto&u=edges[m];
 Edge A=e,B=u;
 stamp<0>(e,-1);stamp<0>(u,-1);e.r.clear();u.r.clear();
 double best=1e9;
 for(int rev=0;rev<2;rev++){
  auto &p=rev?u:e,&q=rev?e:u;
  for(int layer:{-1,2,3,1,0,-2})for(int attempt=0;attempt<2;attempt++){
   int kw=attempt?1:wk(p.a);
   hfactor=layer<0?145:172;
   favor=layer;bias=7;
   int pen=attempt?16:7;
   if(layer==-2){
    auto&orig=rev?B:A;p.r=orig.r;p.k=orig.k;
   }else{
    mynet(p.n,-1,rev?m:j);
    bool ok=bidir(p,kw,115000,pen,1590,58);
    mynet(p.n,1,rev?m:j);
    if(!ok)continue;
    p.r=path;p.k=kw;
   }
   paint(p);stamp<1>(p,1);paired=true;reserve=true;
   favor=-1;hfactor=173;
   mynet(q.n,-1,rev?j:m);
   bool ok=bidir(q,kw,155000,pen,1620,61);
   if(!ok){hardDir=rev;hfactor=205;ok=bidir(q,kw,90000,pen,1300,55);hardDir=-1;}
   mynet(q.n,1,rev?j:m);stamp<1>(p,-1);reserve=paired=false;
   if(ok){
    q.r=path;q.k=kw;
    double unc=0;
    for(int i:q.r)unc+=nearP[i]?nearP[i]*.02:1.;
    double x=len(p.r),y=len(q.r);
    auto cc=conflicts(p,false),dd=conflicts(q,false);
    set<int>ids(cc.begin(),cc.end());ids.insert(dd.begin(),dd.end());
    double sc=x+y+10*(vias(p.r)+vias(q.r))+0.18*unc+6*abs(x-y)+15*abs(vias(p.r)-vias(q.r))+3*ids.size()+17*(wk(p.a)-kw);
    for(int a:ids)if(locked[a])sc+=5000;
    if(sc<best&&sc<2000){
     best=sc;A=e;B=u;
     cerr<<"pair "<<n<<" k "<<kw<<" L "<<layer<<" score "<<sc<<" length "<<x<<"/"<<y<<" v "<<vias(p.r)<<"/"<<vias(q.r)<<" unc "<<unc*.05<<" victims "<<ids.size()<<" t "<<clock()/1000.<<endl;
    }
   }
   p.r.clear();q.r.clear();
  }
 }
 favor=-1;hfactor=130;
 set<int>ids;
 for(auto&x:{A,B}){
  for(int a:conflicts(const_cast<Edge&>(x),false))ids.insert(a);
 }
 for(int b:ids){stamp<0>(edges[b],-1);edges[b].r.clear();}
 e=A;u=B;stamp<0>(e,1);stamp<0>(u,1);freeze(j);freeze(m);
 cerr<<"committed "<<n<<" score "<<best<<" removed";
 for(int b:ids)cerr<<" "<<b<<"/"<<edges[b].n;cerr<<endl;
}
int main(int argc,char**argv){
 start();load(argv[1]);mode=atoi(argv[2]);
 set<int>open;
 for(int a=3;a<argc;a++){int n=atoi(argv[a]);open.insert(edgeLong(n));open.insert(edgeLong(n+1));}
 for(int i=0;i<edges.size();i++)if(edges[i].b>=0&&protect(edges[i])&&!open.count(i))freeze(i);
 for(int a=3;a<argc;a++)rebuild(atoi(argv[a]));
 for(auto&e:edges)priorities(e,1);
 retry(42);return 0;
}
