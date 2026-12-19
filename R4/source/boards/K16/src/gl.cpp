#include "gl.h"
int main(int argc,char**argv){
 loadpath(argv[3]);
 mt19937 rng(135);vector<int>L;
 for(int i=0;i<T.size();i++){
 auto&t=T[i];int n=t.n;
 t.bad=t.j>=0&&(vias(t.path)||t.path.size()>120);
 L.push_back(i);
 }
 for(int it=0;it<atoi(argv[1]);it++){
 shuffle(L.begin(),L.end(),rng);
 int count=0,fail=0;
 for(int i:L){
 auto&t=T[i];int n=t.n;
 if(!t.bad)continue;
 count++;
 for(int j:bynet[n])apply(T[j],-1,j==i);
 paint(n,i,true);
 int a=t.i,b=t.j;
 if(b>=0&&(it%2))swap(a,b);
 bool premium=rf(n)||(n>=11&&n<=32)||n==201;
 toll=min(50+it*13,480);
 viaCost=(premium?1950:it<8?950:it<15?790:600);
 if(premium)toll=toll*7/10;
 bend=it<8?34:25;inPlane=it<12?18:13;
 heur=it==0?13:it<8?14:15;
 rate=toll;
 auto path=b<0?route(a,b,it):hard(a,b,999999,160000);
 if(path.empty()&&it>0&&b>=0)path=hard(b,a,999999,260000);
 if(path.empty())fail++;
 else t.path=move(path);
 paint(n,i,false);
 for(int j:bynet[n])apply(T[j],1,j==i);
 }
 int hits=0,bad=0;set<int>viaSet;
 for(auto&L:bynet){
 for(int i:L)apply(T[i],-1);
 for(int i:L){
 auto&t=T[i];
 int c=conflict(t,true);t.bad=c>0;bad+=t.bad;hits+=c;
 int prev=-1;for(int p:t.path){if(prev==p%S)viaSet.insert(prev);prev=p%S;}
 }
 for(int i:L)apply(T[i],1);
 }
 cout<<"iter "<<it<<" tick "<<clock()<<" rerouted "<<count<<" fail "<<fail<<" bad "<<bad<<" hits "<<hits<<" via "<<viaSet.size()<<endl;
 if(!bad||it%10==0||it==atoi(argv[1])-1)writeall(string(argv[2])+to_string(it));
 if(!bad)break;
 }
}
