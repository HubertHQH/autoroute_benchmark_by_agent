#define LIB
#include "flocal.h"
vector<pair<int,Path>> changes;
void commitp(int i,Path p){
 changes.emplace_back(i,T[i].p);put(i,move(p));
}
void rollback(int h){
 while(changes.size()>h){auto &e=changes.back();put(e.first,move(e.second));changes.pop_back();}
}
int lockjob[1800],steps,opp,dead,got;
ofstream debugf;
Path solvepath(int i,const Path &backup,bool strict,int big){
 auto&t=T[i];auto n=t.n;unnet(n);mine(t,-1);
 hard=strict;hfactor=12+rng()%4;turnCost=12+rng()%13;
 int base=150+rng()%230;
 penalty=base;
 Path cand;
 if(!backup.empty()&&t.j>=0){
  t.p=backup;
  for(int span:{10,24,56,100}){
   reroute(t,span,span*2+4,span*400,true);
   if(!conflicts(t))break;
  }
  if(!strict||!conflicts(t))cand=t.p;
  t.p.clear();
 }
 if(big>=3){
  flex=rng()%4!=0;
  mode=(t.j>=0&&abs(A[t.j].x-143)+abs(A[t.j].y-60)<abs(A[t.i].x-143)+abs(A[t.i].y-60))?2:1;
  hfactor=10+rng()%7;turnCost=8+rng()%14;cap=1700000;
  penalty=100+rng()%340;
  cand=search(t);if(!safe(cand))cand.clear();
  flex=false;
 }
 if(cand.empty()||(!strict&&big<3)){
  for(int k=0;k<big;k++){
    hfactor=13+rng()%6;turnCost=12+rng()%11;
    mode=(k==0?0:(k%2?1:2));
    if(k&&t.j>=0&&abs(A[t.j].x-143)+abs(A[t.j].y-60)<abs(A[t.i].x-143)+abs(A[t.i].y-60))mode=3-mode;
    cap=(big>2?(k==0?220000:130000):75000);
    penalty=big>=3?(k==0?100+rng()%135:60+rng()%90):64+rng()%90;
    Path a=search(t);
    if(a.empty()||!safe(a))continue;
    penalty=base;
    if(cand.empty()||edgecost(a)<edgecost(cand))cand=move(a);
    if(strict||big<=1||k>0)break;
  }
 }
 if(!strict&&!cand.empty()){
  t.p=move(cand);
  for(int span:{14,32,70}){
    if(!conflicts(t))break;
    penalty=280;hfactor=12;
    reroute(t,span,span*2+3,span*500,true);
  }
  cand=move(t.p);t.p.clear();
 }
 mine(t,1);renet(n);
 return cand;
}
bool solve(int i,const Path&backup,int depth,int &allow,bool first){
 if(!first&&--steps<0)return false;
 if(!first){
 Path a=solvepath(i,backup,true,depth?2:1);
 if(!a.empty()){commitp(i,move(a));return true;}
 }
 int hc=changes.size(),avail=allow;
 if(depth>0){
  auto p=solvepath(i,backup,false,first?3:2);
  if(!p.empty()){
  commitp(i,move(p));auto c=clashes(i);
  bool ok=true;
  if(first)debugf<<"# "<<i<<" "<<T[i].n<<" cnt "<<c.size();
  for(int j:c)if(lockjob[j])ok=false;
  if(!first&&c.size()>6)ok=false;
  if(ok){
   lockjob[i]=1;stamp(T[i],600);
   shuffle(c.begin(),c.end(),rng);
   vector<Path>old;
   for(int j:c){old.push_back(T[j].p);commitp(j,{});}
   for(int k=0;k<c.size();k++){
     int j=c[k];
     if(first)debugf<<" "<<j<<"("<<T[j].n<<")";
     bool a=solve(j,old[k],depth-1,allow,false);
     if(!a){ok=false;break;}
   }
   stamp(T[i],-600);lockjob[i]=0;
  }
  if(first)debugf<<" "<<(ok?"ok":"fail")<<" "<<allow<<" "<<steps<<"\n";
  if(ok)return true;
  rollback(hc);allow=avail;
  }
 }
 if(!first&&allow>0){--allow;return true;}
 return false;
}
int main(int argc,char**argv){
 setup();masks();string tag=argv[1];int iters=atoi(argv[2]);readall(argv[3],true);debugf.open(tag+".trace");
 if(argc>4)rng.seed(atoi(argv[4]));
 for(iter=0;iter<iters;iter++){
 vector<int>list;for(int i=0;i<T.size();i++)if(!T[i].p.size()&&i!=1182&&i!=1264)list.push_back(i);
 shuffle(list.begin(),list.end(),rng);int acc=0,sol=0,ct=0;expd=0;
 layerfee[1]=iter%3;viaCost=110+rng()%290;
 for(int i:list){
 steps=55;changes.clear();int allow=(iter%7==4&&list.size()<=4?2:1);
 if(solve(i,{},6,allow,true)){if(allow)sol++;else acc++;}
 }
 cerr<<iter<<" bump "<<acc<<" solved "<<sol<<" exp "<<expd;
 int cur=score(tag,false);debugf.flush();
 dump(tag+to_string(iter));dump(tag);
 cerr<<" time "<<clock()/1000.<<endl;
 if(cur<=2)break;
 }
}

