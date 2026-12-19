#include "route.h"
mt19937 rng(68247);
int hitCount(const Link&e,int add=0){
 int h=0;
 auto bump=[&](Cell&b,int d){b.hist=short(min(16000,b.hist+d));};
 visit(e,[&](int p){
 if(T[p].occ){
 h++;if(add){
 bump(T[p],add);for(int d:st)if(d)bump(T[p+d],add/6);
 bump(V[p%S],add);
 }
 }
 },[&](int p){
 if(V[p].occ||V[p].own<0){
 h+=5;if(add){
 for(int d:sv)bump(V[p+d],d?add:4*add);
 for(int l=0;l<4;l++)bump(T[p+l*S],add);
 }
 }
 });
 return h;
}
int hits(int k,int bump){
 auto&e=E[k];mark(e,-1);removeOthers(k,1);
 int h=hitCount(e,bump);
 removeOthers(k,-1);mark(e,1);
 return h;
}
vector<int> problem(int bump){
 vector<int>v;
 for(int i=0;i<E.size();i++)if(E[i].P.empty()||hits(i,bump))v.push_back(i);
 return v;
}
void valid(string s){
 vector<pair<int,int>> v;vector<pair<int,vector<int>>>rem;
 for(int i=0;i<E.size();i++)if(!E[i].P.empty()){
 int h=hits(i,0);if(h)v.push_back({h,i});
 }
 sort(v.rbegin(),v.rend());
 for(auto [h,i]:v)if(hits(i,0)){
 auto&e=E[i];mark(e,-1);rem.push_back({i,{}});rem.back().second.swap(e.P);
 }
 stats();dump(s);
 for(auto&u:rem){auto&e=E[u.first];e.P.swap(u.second);mark(e,1);}
}
bool repair(int k,int it){
 auto&e=E[k];mark(e,-1);removeOthers(k,1);
 int old=e.P.empty()?Hard:hitCount(e);
 bool ok=true;
 if(old){
 bool rev=(!e.power()&&((it+e.tries++)%3==1));
 int hc=e.len<20?15:e.len<50?18:20;
 int lim=e.power()?1500:min(220000,25000+it*3500);
 int pc=penalty;
 // Try a route obeying all earlier copper first, then permit negotiated conflicts
 if(e.len<50||it>2){
 penalty=Hard;
 ok=search(e,e.power()?400:min(25000,lim),hc,rev);
 }else ok=false;
 penalty=pc;
 if(!ok){
 ok=search(e,lim,hc+(rng()%4),rev);
 if(!ok)ok=search(e,lim,25,!rev&&!e.power());
 }
 }
 removeOthers(k,-1);mark(e,1);
 return ok;
}
void negotiate(int iterations,string s){
 history=1;
 for(int it=0;it<iterations;it++){
 auto v=problem(18+min(25,it*2));int fail=0;
 if(v.empty())break;
 shuffle(v.begin(),v.end(),rng);
 penalty=65+min(170,it*10);
 for(int i:v)if(!repair(i,it))fail++;
 printf("it %d bad %d fail %d expanded %lld ",it,int(v.size()),fail,expanded);stats();
 if(it%3==2)valid(s+to_string(it));
 }
 valid(s);
}
