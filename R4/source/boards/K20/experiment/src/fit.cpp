#define LIB
#include "flocal.h"
void freeze(const Path &p,int n){
 each(p,[&](int u){
 if(u<N){
 for(int a:oT)mark(block[u+a],n);
 int v=u%S;
 for(int a:oV)mark(via[v+a],n);
 }else{
 for(int a:oH)via[u-N+a]=-1;
 for(int v=u-N;v<N;v+=S)for(int a:oV)mark(block[v+a],n);
 }});
}
void show(Path p){
 for(int k=0;k<p.size();k++){
 int u=p[k];
 if(!k||k+1==p.size()||p[k+1]+p[k-1]!=2*u)cerr<<X(u)<<","<<Y(u)<<"("<<u/S<<") ";
 }cerr<<endl;
}
Path lead(int i,double x,double y){
 auto &t=T[i];int n=t.n;int loc=idx(x,y);
 cerr<<i<<" "<<n<<" to "<<X(loc)<<" "<<Y(loc)<<" via "<<via[loc]<<" from "<<X(A[t.i].p)<<" ";
 if(via[loc]&&via[loc]!=n){cerr<<"illegal\n";return {};}
 int z=t.j; t.j=t.i;
 mode=1;hard=false;penalty=0;cap=10000;viaCost=200000;
 auto v=search(t,A[t.i].p+(A[t.i].m==2?5*S:0),loc+(A[t.i].m==2?5*S:0));t.j=z;
 if(!v.size()||v.size()>130){cerr<<"unreachable\n";return {};}
 v.push_back(loc+S);
 show(v);freeze(v,n);
 return v;
}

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

map<int,Path>prefix;
void force(int m,Path p){
 if(!p.size())abort();
 auto &t=T[m];put(m,{});
 auto c=t.p;p.back()=p[p.size()-2]%S+S;
 t.p=p;auto v=clashes(m);t.p={};cerr<<"clear: ";for(int i:v){cerr<<i<<"("<<T[i].n<<") ";put(i,{});}cerr<<endl;
 if(t.j<0){put(m,p);return;}
 prefix[m]=p;
 A[t.i].m=3;A[t.i].p=p.back()%S;
}
void saveall(string tag){
 vector<Job>bak=T;
 for(auto &[i,p]:prefix){
 auto &v=T[i].p;if(!v.size())continue;
 Path q=p;q.pop_back();
 if(q.back()==v.front())q.pop_back();
 q.insert(q.end(),v.begin(),v.end());v=move(q);}
 dump(tag);T=move(bak);
}
int main(int argc,char**argv){
 setup();masks();string tag=argv[1];int iters=atoi(argv[2]);readall(argv[3],true);debugf.open(tag+".trace");
 if(argc>4)rng.seed(atoi(argv[4]));
 force(514,lead(514,137.654,58.102));
 put(685,{});
 force(1271,lead(1271,139.193,58.021));
 
 int m=1264;Path p;
 auto line=[&](int n,int dx,int dy){for(int j=0;j<n;j++)p.push_back(p.back()+dx+W*dy);};
 auto finish=[&](){int n=T[m].n;for(int u:p)if(!valid(u,n))cerr<<" invalid "<<m<<" "<<X(u)<<" "<<Y(u)<<" "<<block[u]<<endl;
 if(via[p.back()]&&via[p.back()]!=n)cerr<<"via invalid"<<endl;p.push_back(p.back()+S);freeze(p,n);show(p);force(m,p);p.clear();};
 p={A[T[m].i].p};line(2,1,1);line(17,1,0);line(1,1,1);finish();
 m=1182;p={A[T[m].i].p};line(6,1,1);line(16,1,0);line(5,1,1);line(1,1,0);finish();
 m=1276;p={A[T[m].i].p};line(3,1,1);line(3,1,0);line(1,1,1);line(15,1,0);line(7,1,-1);line(7,1,0);finish();
 
 int best=1504;
 layerfee[1]=1;viaCost=295;
 for(iter=0;iter<iters;iter++){
 vector<int>list;for(int i=0;i<T.size();i++)if(!T[i].p.size())list.push_back(i);
 shuffle(list.begin(),list.end(),rng);int acc=0,sol=0,ct=0;expd=0;
 layerfee[1]=iter%3;viaCost=120+rng()%210;
 for(int i:list){
 steps=42;changes.clear();int allow=iter%6==4?2:1;
 if(iter==0){
 Path p=solvepath(i,{},true,3);if(p.size())put(i,p);
 }else if(solve(i,{},5,allow,true)){if(allow)sol++;else acc++;}
 }
 cerr<<iter<<" bump "<<acc<<" solved "<<sol<<" exp "<<expd;
 int cur=score(tag,false);debugf.flush();
 if(cur<=best){saveall(tag);best=cur;}
 cerr<<" time "<<clock()/1000.<<endl;
 if(cur==0)break;
 }
}

