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
 setup();load("start1");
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

int main(int argc,char**argv){
 initgrid();
 ifstream f("se.raw");
 for(int n:order){
  Net&t=nets[n];paint(t,-1);
  for(auto&e:t.edges){
    if(e.i<0)continue; string l;getline(f,l);stringstream a(l);int q,i,j,p;a>>q>>i>>j;
    if(q!=n)abort();
    e.path.clear();while(a>>p)e.path.push_back(p);
  }
  place(t);
 }
 for(int a:{624,989}){
 int n=766;
 Net&t=nets[n];paint(t,-1);
 vector<int> q{pads[a].p},vv;vis[q.front()].g=1;
 for(int b=0;b<q.size();b++){
   int p=q[b];
   auto [u,num]=occ[0][p+V];if(!u||u==n)vv.push_back(p+V);
   for(int d:dirs)if(!vis[p+d].g&&room(t.k,n,p+d))q.push_back(p+d),vis[p+d].g=1;
 }
 cerr<<a<<" reachable "<<q.size()<<" potential vias "<<vv.size()<<endl;
 vector<vector<int>> enemies(vv.size());vector<int> diff;
 for(int m:order)if(m!=766){
   diff.clear();for(int p:vv)diff.push_back(occ[0][p].used);
   paint(nets[m],-1);
   for(int i=0;i<vv.size();i++)if(diff[i]!=occ[0][vv[i]].used)enemies[i].push_back(m);
   paint(nets[m],1);
 }
 map<vector<int>,vector<int>> sets;
 for(int j=0;j<vv.size();j++)sets[enemies[j]].push_back(vv[j]);
 for(auto&[s,v]:sets)if(s.size()<=4){
   cerr<<xx(v.front())<<","<<yy(v.front())<<" ... "<<xx(v.back())<<","<<yy(v.back())<<" blocked by ";
   for(int m:s)cerr<<m<<" ";
   cerr<<endl;
 }
 for(int p:q)vis[p].g=0;
 paint(t,1);
 }
}

