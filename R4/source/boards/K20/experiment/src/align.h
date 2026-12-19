#define LIB
#include "tunelocal.h"
int hits;

int partner[600];vector<int>resetlane;
bool fixid(int i){return i==514||i==685||i==1182||i==1264||i==1271||i==1276;}
void couples(){
 for(auto [i,j]:vector<pair<int,int>>{{12,13},{19,26},{20,27},{69,74},{82,83},{92,93},{103,104},{105,106},{107,108},{109,110},{129,130},{138,152},{176,177},{191,203},{198,212},{208,221},{238,246},{289,290},{295,296},{305,306},{318,319},{320,321},{322,323},{384,385},{386,387},{388,389},{390,391},{392,393},{394,395},{396,397},{471,472},{473,474}}){
  partner[i]=j;partner[j]=i;
 }}
double metric(const Path&p){
 int q=-1;double len=0;
 for(int u:p){if(q>=0){int d=abs(u-q);
 len+=d>=S?(abs(q/S-u/S)*.24):(d==1||d==W?1:1.41421356)*g;
 }q=u;}
 return len;}
double otherlen;
int nv(const Path&p){int c=0,q=-1;for(int u:p){if(q>=0&&abs(q-u)>=S)c++;q=u;}return c;}
void laneinit(int n){
 strongly=0;
 for(int a:resetlane)lane[a]=0;
 resetlane.clear();
 if(!partner[n])return;
 strongly=iter%2?20:13;otherlen=0;
 for(int j:jobs[partner[n]]){
 auto &p=T[j].p;otherlen+=metric(p);
 for(int u:p){
 for(int y=-11;y<=11;y++)for(int x=-11;x<=11;x++){
 int r=x*x+y*y,v=u+x+y*W;
 if(r>121||v<0||v>=N)continue;
 if(!lane[v])resetlane.push_back(v);
 int d= r<=25?16:r<=40?13:r<=64?8:4;
 lane[v]=max<int>(lane[v],d);
 }
 }
 }}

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
  hfactor=10+rng()%6;turnCost=8+rng()%14;cap=1700000;
  penalty=140+rng()%280;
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
 if(!first&&(--steps<0||fixid(i)||partner[T[i].n]))return false;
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
