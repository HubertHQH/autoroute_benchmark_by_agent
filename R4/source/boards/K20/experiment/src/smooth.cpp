#define LIB
#include "costlocal.h"
int hits;
bool improve(Job&t,int l,int r){
 auto&p=t.p;int m=p.size();
 if(m<=1||r<=l||m<=r)return false;
 if(t.j<0&&(l||r!=m-1))return false;
 while(l>0&&abs(p[l]-p[l-1])>=S)l--;
 while(r+1<m&&abs(p[r+1]-p[r])>=S)r++;
 Path a=search(t,l==0?-1:p[l],r==m-1?-1:p[r]);
 if(a.empty())return false;
 Path b(p.begin(),p.begin()+l);
 b.insert(b.end(),a.begin(),a.end());b.insert(b.end(),p.begin()+r+1,p.end());
 if(safe(b)&&edgecost(b)<edgecost(p)){p=move(b);hits++;return true;}
 return false;
}
void estimate(){
 double tot=0;int vs=0,turns=0,free=0;
 for(auto&t:T){
 int pr=-1,dir=0;
 for(int u:t.p){
 if(pr>=0){
 int d=u-pr;
 if(abs(d)>=S)vs++;
 else tot+=g*(abs(d)==1||abs(d)==W?1:1.41421);
 turns+=dir!=d;dir=d;
 }
 pr=u;
 }
 }
 cerr<<" length "<<tot<<" vias "<<vs<<" seg "<<turns<<" time "<<clock()/1000.<<endl;
}
void fee(int u,int r,int w){
 int a=u%S;
 for(int y=-r;y<=r;y++)for(int x=-r;x<=r;x++){
 double d=hypot(x,y);if(d>r)continue;
 int p=a+x+y*W;if(p<0||p>=S)continue;
 int c=w*(1.-d/(r+1));
 for(int k=p;k<N+S;k+=S)occ[k].hist=max<int>(occ[k].hist,c);
 }}
int main(int argc,char**argv){
 setup();masks();string tag=argv[1];int iters=atoi(argv[2]);readall(argv[3],true);hard=true;
 for(auto&t:T){stamp(t,-1);clean(t);stamp(t,1);}
 estimate();
 int pressure=atoi(argv[4]);
 if(pressure){
 for(int y=idx(143,50)/W;y<idx(143,71)/W;y++)for(int x=idx(133,60)%W;x<idx(153,60)%W;x++){
 int p=x+y*W;double r=max(abs(X(p)-143),abs(Y(p)-60.775));
 int c=max(0.,min(18.,(10.0-r)*5));
 for(int k=p;k<N+S;k+=S)occ[k].hist=c;
 }
 for(auto&t:T)if(t.p.empty()){
 for(int i:{t.i,t.j})if(i>=0){
 fee(A[i].p,29,62*pressure);
 fee(A[i].p,11,170*pressure);
 }}
 }
 viaCost=448;turnCost=29;layerfee[1]=3;
 for(iter=0;iter<iters;iter++){
 shuffle(order.begin(),order.end(),rng);expd=0;hits=0;
 for(int n:order){
 unnet(n);
 for(int i:jobs[n]){
 auto &t=T[i];mine(t,-1);
 if(t.p.empty()){
 hfactor=14;mode=0;cap=30000;
 Path a=search(t);if(safe(a))t.p=move(a);
 }else{
 mode=(iter+1)%3;cap=iter==0?58000:36000;hfactor=11+(rng()%3);
 if(t.j>=0||pressure>0)improve(t,0,t.p.size()-1);
 int r=t.p.size()-1;
 while(r>=15){
 int l=max(0,r-60-int(rng()%74));mode=1+rng()%2;cap=9000;hfactor=11;
 improve(t,l,r);
 if(l==0)break;
 r=min(int(t.p.size())-1,l+int(rng()%28));
 }
 clean(t);
 }
 mine(t,1);
 }
 renet(n);
 }
 cerr<<iter<<" exp "<<expd<<" better "<<hits;
 score(tag,false);estimate();dump(tag);
 }
}
