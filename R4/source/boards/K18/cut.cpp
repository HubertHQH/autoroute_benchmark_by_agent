#include "work.h"
vi sig;
int merit(const Wire&w,int n){
 int k=0,turn=0;
 for(const vi&v:w.paths){
  int dir=0;
  for(int j=1;j<v.size();j++){
   if(v[j]/M!=v[j-1]/M){dir=0;continue;}
   if(dir!=v[j]-v[j-1])k++;
   dir=v[j]-v[j-1];
  }
 }
 return 1000*int(w.vias.size())+w.len+(critical(n)?36:28)*k;
}
bool accept(const Wire&w,const Wire&b,int n){
 if(b.fails||b.vias.size()>w.vias.size())return false;
 if((n>=22&&n<=38||n>=192&&n<=197||critical(n)||n>=15&&n<=18||n==212||n==213)&&b.len>w.len*1.09+95)return false;
 return b.len<w.len*1.19+300;
}
vi blockers(Wire &candidate,int n){
 candidate.pin(1);
 vi res;
 for(int k:sig)if(k!=n){
  auto &u=wires[k]; bool hits=false;
  for(int c:u.vias)if(rock[V+c])hits=true;
  for(int a:u.pts)if(rock[a]){hits=true;break;}
  if(hits)res.push_back(k);
 }
 candidate.pin(-1);
 return res;
}
void trial(int n,int k){
 auto &old=wires[n];
 if(old.vias.size()<1)return;
 bool f=false,b=false;
 for(auto &p:pads[n])if(!p.drill)(p.l==0?f:b)=true;
 if(f&&b&&old.vias.size()==1)return;
 old.block(-1);
 vi pinned;
 for(int tries=0;tries<5;tries++){
  hard=false;stay=!(f&&b);penalty=70+tries*31;
  viaCost=950;
  bend=k%2?23:32;
  hs=k%3==0?11:10;hh=4;limit=72000;
  Wire v=route(n,(k+tries)%2);
  hard=true;stay=false;
  if(!accept(old,v,n)||v.vias.size()>=old.vias.size())break;
  auto hit=blockers(v,n);
  if(hit.size()>9)break;
  map<int,Wire> updates;
  int debt=merit(v,n)-merit(old,n);
  int delta=v.len-old.len;
  v.block(1);
  int err=-1;
  for(int m:hit){
   auto &u=wires[m];
   u.block(-1);
   stay=u.vias.empty();
   limit=85000;hs=11;
   Wire q=route(m,k%2);
   if(!accept(u,q,m)||merit(q,m)>merit(u,m)+460){
    Wire alt=route(m,1-k%2);
    if(accept(u,alt,m)&&(!accept(u,q,m)||merit(q,m)>merit(alt,m)))q=move(alt);
   }
   stay=false;
   if(!accept(u,q,m)||merit(q,m)>merit(u,m)+570){err=m;u.block(1);break;}
   debt+=merit(q,m)-merit(u,m);
   delta+=q.len-u.len;
   q.block(1);updates[m]=move(q);
  }
  if(err==-1&&debt<0&&delta<1050){
   diary<<"reduce "<<n<<" "<<old.vias.size()<<" -> "<<v.vias.size()<<" displaced "<<hit.size()<<" length delta "<<delta<<endl;
   for(int m:pinned)wires[m].pin(-1);
   for(auto &p:updates)wires[p.first]=move(p.second);
   old=move(v);return;
  }
  for(auto &p:updates){p.second.block(-1);wires[p.first].block(1);}
  v.block(-1);
  if(err==-1)break;
  wires[err].pin(1);pinned.push_back(err);
 }
 old.block(1);
 for(int m:pinned)wires[m].pin(-1);
}
void polish(int k){
 hard=true;hs=10;hh=4;bend=k%2?32:22;viaCost=720;
 limit=120000;
 for(int n:sig){
  Wire &old=wires[n];old.block(-1);
  stay=old.vias.empty();
  Wire v=route(n,k<2?k:(pads[n].size()==2?k%2:2));
  stay=false;
  if(accept(old,v,n)&&merit(v,n)<merit(old,n))old=move(v);
  old.block(1);
 }
}
int main(int argc,char**argv){
 prefix=argv[2];diary.open(prefix+".log");iter=100;
 init();addfixed();wires.clear();importFile(argv[1]);
 for(auto &[n,w]:wires)if(!locked.count(n)){
  if(planes[n])w.pin(1);
  else{sig.push_back(n);w.block(1);}
 }
 stats("input");
 for(int k=0;k<4;k++){
  shuffle(sig.begin(),sig.end(),rng);
  for(int n:sig)trial(n,k);
  polish(k);stats("pass"+to_string(k));save(to_string(k));
 }
}
