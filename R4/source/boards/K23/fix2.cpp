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

bool single(int n,int i,bool keep=true){
 auto&t=nets[n];auto&e=findedge(n,i);
 auto old=e.path;e.path.clear();
 bool ok=search(t,e,400000,true);
 if(!ok){if(keep)e.path=old;return false;}
 tighten(t,e.path);mergevias(t,e.path);
 return true;
}
void initgrid(){
 setup();load("pick");
 for(string file:{"br.bridge","extra.bridge"}){
   ifstream f(file);string line;
   while(getline(f,line)){
     int n,i,j,p;stringstream st(line);
     if(!(st>>n>>i>>j))continue;
     Edge e{i,j};
     while(st>>p)e.path.push_back(p);
     paint(nets[n],-1);nets[n].edges.push_back(e);place(nets[n]);
   }
 }
}
void output(string name){
 for(int n:{87,99}){
   auto&v=nets[n].edges;while(v.back().i==-1)v.pop_back();
 }
 dump(name);
}

void span(double x1,double y1,double x2,double y2,int delta){
 for(int i=P(x1,y1);i<=P(x1,y2);i+=W)for(int p=i;p<=i+x(P(x2,y1))-x(P(x1,y1));p++)occ[0][p].used+=delta;
}


int main(){
 initgrid();
 for(int n:{299,639})paint(nets[n],-1);
 man(299,2639,{pads[2639].p,P(62.25,102.917,3),P(62,103.167,3),P(60.75,103.167,3),P(60.5,103.417,3),pads[2590].p});
 place(nets[299]);
 bool ok=single(639,2638,false);cerr<<"success "<<ok<<endl;
 if(!ok)man(639,2638,{pads[2638].p,P(62.333,103.333,3),P(62.25,103.417,3),P(61.667,103.417,3),P(61.25,103.833,3),P(61.25,103.833,2),P(61,103.583,2),P(60.25,103.583,2),P(59.75,104.083,2),P(59.75,104.083,3),pads[2110].p});
  place(nets[639]);
 auto&t0=nets[276];paint(t0,-1);
 auto&v0=findedge(276,2643).path;int lo=find(v0.begin(),v0.end(),P(61,102.333,5))-v0.begin(),hi=find(v0.begin(),v0.end(),P(61,105.917,5))-v0.begin();
 pads[temp1].p=v0[lo];pads[temp2].p=v0[hi];Edge e0{temp1,temp2};if(search(t0,e0,30000,true)){
   v0.erase(v0.begin()+lo,v0.begin()+hi+1);v0.insert(v0.begin()+lo,e0.path.begin(),e0.path.end());
 }else single(276,2643);
 place(t0);
 for(int n:order){
   auto&t=nets[n];paint(t,-1);
   for(auto&e:t.edges)for(int p:e.path){
    auto [u,num]=occ[t.k][p];
    if((u&&u!=n)||num)cerr<<"collision "<<n<<" "<<u<<" "<<num<<" "<<xx(p)<<" "<<yy(p)<<" "<<z(p)<<endl;
   }
   paint(t,1);
 }
 output("fixed");
}

