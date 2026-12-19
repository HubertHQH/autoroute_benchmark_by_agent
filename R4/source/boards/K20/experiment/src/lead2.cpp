#include "fast.h"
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
 mode=1;hard=true;cap=10000;viaCost=200000;
 auto v=search(t,A[t.i].p+(A[t.i].m==2?5*S:0),loc+(A[t.i].m==2?5*S:0));t.j=z;
 if(!v.size()||v.size()>130){cerr<<"unreachable\n";return {};}
 v.push_back(loc+S);
 show(v);freeze(v,n);
 return v;
}
int main(){
 setup();masks();
 lead(514,137.654,58.102);
 lead(1271,139.274,58.102);
 lead(1264,138.788,59.074);
 lead(1182,139.436,59.074);
 T[1276].j=-1;show(search(T[1276]));
}

