#include "neg.h"
int plated[S];
int angular(int d,int q){
 if(!d||!q||d==q)return 0;
 auto dy=[](int d){return d>2?1:d<-2?-1:0;};
 int i=dy(d),j=dy(q);
 int k=i*j+(d-i*W)*(q-j*W);
 if(k<0)return bend*4;
 if(k==0)return 2*bend+6;
 return bend;
}
int value(const Link&e){
 int prev=-1,last=0,d=0;
 for(int p:e.P){
 if(p<0||(prev>=0&&prev/S!=p/S)){d+=(V[prev%S].own>0||plated[prev%S]==e.n)?1:viaCost;last=0;}
 else if(prev>=0){
 int dir=p-prev;
 int l=p/S;
 int len=(abs(dir)==1||abs(dir)==W?10:14)+lay[l];
 if(T[p].own&&T[prev].own){len=0;last=0;dir=0;}
 d+=len+angular(last,dir);
 last=dir;
 }
 prev=p;
 }
 return d;
}
void optimize(int lim,int h,int via,int b,int L2,int L3,int phase){
 lay[2]=L2;lay[3]=L3;viaCost=via;bend=b;
 direction=0;penalty=Hard;history=0;
 vector<int>order(E.size());iota(order.begin(),order.end(),0);
 shuffle(order.begin(),order.end(),rng);
 int wins=0;
 for(int k:order){
 auto&e=E[k];if(e.power())continue;
 mark(e,-1);removeOthers(k,1);
 int old=e.P.empty()?Hard:value(e);
 auto P=e.P;
 if(search(e,lim,h,(phase+k)%2)){
 if(value(e)>=old)e.P.swap(P);else wins++;
 }
 removeOthers(k,-1);mark(e,1);
 }
 printf("opt %d wins %d expanded %lld ",phase,wins,expanded);stats();
}
