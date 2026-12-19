#define main altMain
#include "opt.cpp"
#undef main
int main(int argc,char**argv){
 string prefix=argv[1],src=argv[2];
 init();accessInit();readsol(src+".sol");
 rng.seed(atoi(argv[3]));
 nlayers=2;heur=123;pcost=183;
 for(iter=0;iter<160;iter++){
  vector<int> bad;
  int cnt=0;for(int n=1;n<200;n++){
   int q=conflicts(n,true);cnt+=q;
   if(q||sol[n].fail||Quality(sol[n]).inner)bad.push_back(n);
  }
  if(!bad.size()){dump(prefix+".txt");save(prefix+".sol");break;}
  penalty=min(195,77+iter*2);
  shuffle(bad.begin(),bad.end(),rng);
  vprice=iter%5==2?365:550;
  for(int n:bad){
   if(!conflicts(n,false)&&!sol[n].fail&&!Quality(sol[n]).inner)continue;
   cerr<<n<<" ";paint(n,-1);routeNet(n);paint(n,1);
  }
  cerr<<"iter "<<iter<<" cnt="<<cnt<<" "<<clock()*.001<<endl;
 }
}
