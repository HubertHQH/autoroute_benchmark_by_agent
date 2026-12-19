#define main bucketmain
#include "bucket.cpp"
#undef main
int main(int argc,char**argv){
 setup();load(argv[1]);scan(false);
 weight=20;viaFee=355;
 for(int n:work){
  Net&t=nets[n];paint(t,-1);favor(t,true);
  for(auto&e:t.edges){
    if(e.path.empty()){
      visits=0;
      bool ok=search(t,e,3000000,true);
      cerr<<n<<" "<<t.name<<" "<<ok<<" "<<visits<<" "<<e.path.size()<<" ms "<<clock()<<endl;
      if(ok)t.fail--;
    }
    for(int p:e.path)own(p);
  }
  clearown();favor(t,false);place(t);
 }
 scan(false);dump(argv[2]);save(argv[2]);
}
