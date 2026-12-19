#define main engineMain
#include "n2.cpp"
#undef main
int main(int argc,char**argv){
 string prefix=argv[1],src=argv[2];
 init();accessInit();readsol(src+".sol");
 inner=argc>3?atoi(argv[3]):16;nlayers=3;heur=119;
 for(iter=0;iter<80;iter++){
  vector<int> bad;
  for(int n=1;n<200;n++)if(conflicts(n,true)||sol[n].fail)bad.push_back(n);
  if(!bad.size()){dump(prefix+".txt");save(prefix+".sol");break;}
  penalty=250+iter*14;
  shuffle(bad.begin(),bad.end(),rng);
  for(int n:bad){
   if(!conflicts(n,false)&&!sol[n].fail)continue;
   cerr<<n<<" ";paint(n,-1);routeNet(n);paint(n,1);
  }
  cerr<<"iter "<<iter<<endl;
 }
}
