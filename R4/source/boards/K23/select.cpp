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
 setup();load("rep");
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
 vector<pair<int,int>> optA={{639,2638},{553,2666},{295,0},{299,2639},{273,2641},{708,2640},{297,2641}};
 vector<pair<int,int>> optB={{300,2659},{253,2656},{254,2655},{256,2654},{117,1745},{255,2653},{98,1769}};
 int best=9999999;
 for(int step=0;step<180;step++){
   vector<pair<int,int>> ops;
   if(step%3!=0)ops.push_back(optA[0]);
   if(step%3!=1)ops.push_back(optA[1]);
   if(step%3==0&&step>5)ops.push_back(optA[2]);
   if(step>15&&rng()%2)ops.push_back(optA[3]);
   if(step>35&&rng()%2)ops.push_back(optA[4]);
   int mask=step/3%5==0?3:step/3%5==1?31:rng()%128;
   for(int i=0;i<optB.size();i++)if(mask>>i&1)ops.push_back(optB[i]);
   for(auto&[n,i]:ops)if(!i){
     for(auto&e:nets[n].edges)for(int p:e.path)if(xx(p)>68&&xx(p)<72&&yy(p)>102&&yy(p)<105)i=e.i;
     if(!i)i=nets[n].edges[0].i;
   }
   shuffle(ops.begin(),ops.end(),rng);
   ops.insert(ops.begin(),{766,624});
   vector<Net> old;
   for(auto [n,i]:ops){
     old.push_back(nets[n]);paint(nets[n],-1);
     findedge(n,i).path.clear();paint(nets[n],1);
   }
   int score=0;vector<int> fails;
   for(auto [n,i]:ops){
     weight=11+rng()%9;viaFee=425+rng()%250;
     auto&t=nets[n];paint(t,-1);
     for(auto&e:t.edges)for(int p:e.path)if(p>=V)own(p);
     bool ok=single(n,i,false);
     clearown();paint(t,1);
     if(!ok)fails.push_back(n);
     if(!ok&&n==766)break;
     score+=scorepath(findedge(n,i).path);
   }
   if(fails.empty()||fails[0]!=766){
     int cost=fails.size()*100000+score;
     if(cost<best){
       best=cost;
       cerr<<"step "<<step<<" best "<<cost<<" time "<<clock()<<" failed ";
       for(int n:fails)cerr<<n<<" ";cerr<<endl;
       dump("bestselect"+to_string(step));
     }
   }
   for(auto&t:old){int n=t.n;paint(nets[n],-1);nets[n]=move(t);paint(nets[n],1);}
   if(step%10==9)cerr<<"at "<<step<<" ms "<<clock()<<endl;
   if(best<100000)break;
 }
}
