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
 lead(1271,139.193,58.021);
 int m=1264;Path p;
 auto line=[&](int n,int dx,int dy){for(int j=0;j<n;j++)p.push_back(p.back()+dx+W*dy);};
 auto finish=[&](){int n=T[m].n;for(int u:p)if(!valid(u,n))cerr<<" invalid "<<m<<" "<<X(u)<<" "<<Y(u)<<" "<<block[u]<<endl;
 if(via[p.back()]&&via[p.back()]!=n)cerr<<"via invalid"<<endl;p.push_back(p.back()+S);freeze(p,n);show(p);p.clear();};
 p={A[T[m].i].p};line(2,1,1);line(17,1,0);line(1,1,1);finish();
 
 m=1182;p={A[T[m].i].p};line(6,1,1);line(17,1,0);line(5,1,1);finish();
 T[1276].j=-1;show(search(T[1276],idx(139.355,58.507)));for(double y=58.18;y<59.07;y+=g){cerr<<Y(idx(139,y))<<" ";for(double x=138.4;x<139.8;x+=g)cerr<<(valid(idx(x,y),242)?".":"#");cerr<<endl;}
}



