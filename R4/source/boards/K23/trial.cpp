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
int main(int argc,char**argv){
 initgrid();
 vector<int> targets={761,766,549};
 for(int n:targets)paint(nets[n],-1);
 paint(nets[1],-1);
 findedge(1,604).path.clear();findedge(1,439).path.clear();place(nets[1]);
 int best=10000000;
 for(int tryid=0;tryid<90;tryid++){
  int seq[]={0,1,2};
  if(tryid)shuffle(seq,seq+3,rng);
  int score=0;
  int fail=0;
  for(int i:seq){
   int n=targets[i],pin=i==0?967:i==1?624:2665;
   int xcut=435+rng()%15,ycut=405+rng()%18;
   int mode=rng()%4;
   auto barrier=[&](int add){
    if(mode==0)return;
    for(int x0=mode==3?400:xcut;x0<=495;x0++)for(int y0=mode==2?421:396;y0<=ycut+5;y0++)occ[0][id(x0,y0)].used+=add;
   };
   weight=11+rng()%7;viaFee=380+rng()%400;
   if(i==0)barrier(1);
   bool ok=single(n,pin,false);
   if(i==0)barrier(-1);
   if(!ok)fail|=(1<<i);
   score+=scorepath(findedge(n,pin).path);
   paint(nets[n],1);
  }
  if(tryid<20||!fail)cerr<<"trial "<<tryid<<" failed "<<fail<<" score "<<score<<" ms "<<clock()<<endl;
  if(!fail&&score<best){
    best=score;
    for(int n:{87,99}){
      auto&v=nets[n].edges;
      for(auto&e:v)if(e.i==-1)e.i=-2;
    }
    dump("res");
    for(int n:{87,99})for(auto&e:nets[n].edges)if(e.i==-2)e.i=-1;
  }
  if(tryid<10)dump("t"+to_string(tryid));
  for(int n:targets)paint(nets[n],-1);
 }
}
