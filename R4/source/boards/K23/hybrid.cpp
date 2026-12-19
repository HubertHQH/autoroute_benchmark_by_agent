#include "hybrid.h"
int missing(){
 int res=0;work.clear();
 for(int n:order){
  auto&t=nets[n];t.fail=0;
  for(auto&e:t.edges)if(e.path.empty())t.fail++;
  if(t.fail)work.push_back(n);
  res+=t.fail;
 }
 return res;
}
vector<int> clashes(bool bump){
 vector<int> res;
 for(int n:order){
  auto&t=nets[n];
  bool f=false;
  for(auto&e:t.edges){
   for(int i=0;i<e.path.size();i++){
    int p=e.path[i];
    if(occ[t.k][p].used>e.self[i]){
      if(bump)history(p,p>=V?320:39);
      f=true;
      if(!bump)break;
    }
   }
   if(f&&!bump)break;
  }
  if(f)res.push_back(n);
 }
 return res;
}
void replace(Net&t){
 int n=t.n;
 paint(nets[n],-1);nets[n]=move(t);paint(nets[n],1);
}
int best=100000;
string prefix;
void savebest(int miss){
 if(miss<best){
  best=miss;
  if(clashes(false).size()){cerr<<"overlap"<<endl;abort();}
  for(int n:order)for(auto&e:nets[n].edges)e.bad=0;
  dump(prefix+to_string(best));save(prefix+to_string(best));
 }
}
bool repair(int n,bool equal,int depth){
 int init=missing();
 vector<Net> backup;
 set<int> changed;
 auto rip=[&](int k){
   if(!changed.count(k))backup.push_back(nets[k]),changed.insert(k);
   paint(nets[k],-1);
 };
 rip(n);
 Net&t=nets[n];
 weight=17+rng()%9;viaFee=300+rng()%170;
 tcost=300+rng()%550;vcost=tcost*4;
 fix(t,false);place(t);
 vector<int> dirty=clashes(true);
 for(int pass=0;pass<depth&&dirty.size();pass++){
   shuffle(dirty.begin(),dirty.end(),rng);
   for(int m:dirty)if(m!=n){
     auto &u=nets[m];rip(m);
     if(check(u,false))fix(u,false);
     place(u);
   }
   dirty=clashes(true);
   if(dirty.size()>14)break;
 }
 shuffle(dirty.begin(),dirty.end(),rng);
 int added=0;
 for(int m:dirty)if(m!=n){
   auto&u=nets[m];rip(m);
   if(check(u,false)){
     int pre=u.fail;fix(u,true);added+=u.fail-pre;
   }
   place(u);
   if(added>t.edges.size()+1)break;
 }
 int end=missing();
 bool keep=(end<init||end==init&&equal&&t.fail==0)&&clashes(false).empty();
 if(!keep)for(auto&u:backup)replace(u);
 else savebest(end);
 return keep;
}
int main(int argc,char**argv){
 setup();load(argv[1]);prefix=argv[2];int rounds=atoi(argv[3]);
 int rem=missing();
 cerr<<"loaded "<<rem<<endl;best=rem;
 for(int step=0;step<rounds&&rem;step++){
  visits=0;changes=0;localchanges=0;
  int good=0;
  auto w=work;
  shuffle(w.begin(),w.end(),rng);
  for(int n:w)if(nets[n].fail){
    if(repair(n,(rng()%4)!=0,step<2?0:rng()%3))good++;
    rem=missing();if(!rem)break;
  }
  cerr<<"step "<<step<<" remain "<<rem<<" moves "<<good<<" visits "<<visits<<" changes "<<changes<<" local "<<localchanges<<" ms "<<clock()<<endl;
  if(step%10==9)dump(prefix+"at"+to_string(step));
 }
}
