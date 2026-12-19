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
 int seq[]={299,708,639};weight=13;viaFee=425;
 int best=1e9;
 for(int id=0;id<24;id++){
  vector<Net> bak;
  for(int n:seq){bak.push_back(nets[n]);paint(nets[n],-1);}
  int count=0,score=0;
  for(int n:seq){
   auto&t=nets[n];
   int i=t.edges.back().i;
   if(n==639)i=2638;
   bool ok=single(n,i,false);
   cerr<<n<<" "<<i<<" "<<ok<<" ";
   if(ok)count++;
   score+=scorepath(findedge(n,i).path);
   paint(t,1);
  }
  cerr<<"score "<<score<<endl;
  if(count==3&&score<best){best=score;dump("finishall");}
  for(auto&t:bak){int n=t.n;paint(nets[n],-1);nets[n]=move(t);paint(nets[n],1);}
  shuffle(seq,seq+3,rng); weight=10+rng()%9;
 }
}
