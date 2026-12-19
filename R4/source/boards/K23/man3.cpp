#define SHARED
#include "smooth.cpp"
int P(double x,double y,int l=0){return id(round((x-29)*R),round((y-68)*R),l);}
Edge& findedge(int n,int i){for(auto&e:nets[n].edges)if(e.i==i)return e;abort();}
void man(int n,int i,vector<int> way){
 auto&v=findedge(n,i).path;v={way[0]};
 for(int q:way){
   int p=v.back();
   if(z(p)!=z(q)){
     if(p%S!=q%S)abort();
     v.push_back(p%S+V);v.push_back(q);continue;
   }
   if(p==q)continue;
   int a=x(q)-x(p),b=y(q)-y(p),d=(a>0?1:a<0?-1:0)+W*(b>0?1:b<0?-1:0);
   if(a&&b&&abs(a)!=abs(b)){cerr<<"err "<<i<<" "<<a<<" "<<b<<endl;abort();}
   while(v.back()!=q)v.push_back(v.back()+d);
 }
}
void test(int n,int i){
 auto&e=findedge(n,i);e.path.clear();int k=nets[n].k;
 for(auto&u:nets[n].edges){if(u.i==i)break;for(int p:u.path)own(p);}
 bool ok=search(nets[n],e,500000,true);
 cerr<<n<<" "<<i<<" "<<ok<<" "<<e.path.size()<<"\n";
 for(int p:e.path)if(p>=V)cerr<<"via "<<xx(p)<<" "<<yy(p)<<endl;
 clearown();
}
int main(int argc,char**argv){
 setup();load("more2");
 weight=12;viaFee=670;
 for(int n:{197,200,310,256})paint(nets[n],-1);
 man(197,1032,{pads[1032].p,P(74.5,108.833),P(74.5,110.4167),pads[919].p});
 man(200,1034,{pads[1034].p,P(75.4167,108.833),P(75.4167,110.333),pads[652].p});
 man(310,1033,{pads[1033].p,P(74.917,109.25),P(74.917,109.25,3),P(75,109.1667,3),pads[1596].p});
 for(int n:{197,200,310})place(nets[n]);
 test(256,2654);place(nets[256]);
 for(int n:{761,766})paint(nets[n],-1);
 if(argc>1){
   paint(nets[1],-1);
   man(1,604,{pads[604].p,P(63.75,102),P(63.833,102.0833)});
   place(nets[1]);
 }
   paint(nets[549],-1);
 for(int x0=440;x0<=490;x0++)for(int y0=395;y0<=426;y0++)occ[0][id(x0,y0)].used++;
 if(argc>2){
  auto&e=findedge(761,967);
  int a=P(65.583,101.5);pads[temp1].p=a;
  Edge s{temp1,625},r{967,temp1};
  bool ok=search(nets[761],s,40000,true);
  for(int p:s.path)if(p>=V)own(p);
  ok=ok&&search(nets[761],r,500000,true);clearown();
  cerr<<"via bottom "<<ok<<" len "<<r.path.size()<<" "<<s.path.size()<<endl;
  if(ok){r.path.pop_back();r.path.insert(r.path.end(),s.path.begin(),s.path.end());e.path=r.path;}
 }else test(761,967);
  for(int x0=440;x0<=490;x0++)for(int y0=395;y0<=426;y0++)occ[0][id(x0,y0)].used--;
 place(nets[761]);
 test(766,624);place(nets[766]);test(549,2665);place(nets[549]);
 for(int n:order)if(nets[n].n){
   auto&t=nets[n];
   for(auto&e:t.edges)for(int p:e.path){
    auto u=occ[t.k][p].fixed;
    if(u&&u!=n)cerr<<"fixed collision "<<n<<" "<<u<<" "<<xx(p)<<" "<<yy(p)<<" "<<z(p)<<endl;
   }
 }
 scan(false);dump("man");save("man");
}



