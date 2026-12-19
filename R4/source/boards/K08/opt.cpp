#include "opt.h"
struct Quality{
 int vias=0,bends=0,inner=0,len=0;
 Quality(const Net&s){
  for(auto &r:s.paths){
   vias+=r.vs.size();int dir=0;
   for(int i=1;i<r.pts.size();i++){
    int d=r.pts[i]-r.pts[i-1];
    if(abs(d)>=S){dir=0;continue;}
    if(dir&&dir!=d)bends++;
    int w=(abs(d)==W||abs(d)==1)?10:14;
    len+=w;if(r.pts[i]>=2*S)inner+=w;
    dir=d;
   }
  }
 }
 int score(int n){return vias*((n==1||n==10)?245:1500)+len+inner*2+42*bends;}
};
bool improve(int n){
 auto &s=sol[n];
 Quality q(s);
 paint(n,-1);
 Net orig=move(s);
 routeNet(n);
 Quality r(s);
 bool better=!s.fail&&r.vias<=q.vias&&r.inner<=q.inner&&r.score(n)<q.score(n);
 if(!better)s=move(orig);
 else cerr<<"replace "<<n<<": "<<r.vias-q.vias<<" v "<<r.len-q.len<<" len "<<r.bends-q.bends<<" bend\n";
 paint(n,1);return better;
}
int main(int argc,char**argv){
 string prefix=argv[1],src=argv[2];int passes=atoi(argv[3]);
 init();accessInit();readsol(src+".sol");hard=1;nlayers=2;inner=22;
 vector<int> order;
 for(int n=1;n<200;n++)if(sol[n].paths.size())order.push_back(n);
 for(int k=0;k<passes;k++){
  shuffle(order.begin(),order.end(),rng);
  expansions=0;
  int total=0;
  for(int n:order){
   int count=nets[n].size();
   if((n==1||n==10)&&k>3)continue;
   root=k==0?-1:k>count?rng()%count:k-1;
   heur=k%3==0?108:k%3==1?100:117;
   bend=k%2?46:29;
   vprice=k%3==0?850:k%3==1?500:1350;
   pcost=185;
   total+=improve(n);
  }
  cerr<<"pass "<<k<<" "<<clock()*.001<<" exp "<<expansions<<" changed "<<total<<endl;
  save(prefix+".sol");dump(prefix+".txt");
 }
}
