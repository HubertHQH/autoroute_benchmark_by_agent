#pragma once
#include "grid.h"
struct Qnode{int p,c;};
struct Open{
 static const int M=250000;
 int head[M]={},m=M;
 struct Ent{int p,c,next;};
 vector<int> touched;vector<Ent> pool;
 void clear(){for(int k:touched)head[k]=0;touched.clear();pool.clear();m=M;}
 void push(int f,int p,int c){
 int k=min(M-1,f>>2);
 if(!head[k])touched.push_back(k);
 pool.push_back({p,c,head[k]});head[k]=int(pool.size());if(k<m)m=k;
 }
 Qnode pop(){
 while(m<M&&!head[m])m++;
 if(m==M)return {-1,0};
 auto&u=pool[head[m]-1];head[m]=u.next;return {u.p,u.c};
 }
}Q;
struct Node{int gen,c,pre;};
Node node[N];
int stamp;long long expanded;
int lay[4]={0,0,9,4},direction=3,bend=21,viaCost=220;
int history=0;
const int Hard=1000000;
int penalty=Hard;
bool legalvias(vector<int>&P){
 vector<int>v;int prev=-1;
 for(int p:P){
 if(p<0||(prev>=0&&p/S!=prev/S)){
 int r=prev%S;
 for(int q:v)if(pow(X(q)-X(r),2)+pow(Y(q)-Y(r),2)<8)return false;
 v.push_back(r);
 }
 prev=p;
 }return true;
}
bool search(Link&e,int lim,int hcost,bool rev=false){
 int n=e.n;bool power=e.power();
 auto&a=A[rev?e.b:e.a];auto&b=A[rev?e.a:e.b];
 int tx=b.gx,ty=b.gy;
 Q.clear();++stamp;
 int hv=(viaCost*85)/100;
 auto push=[&](int p,int c,int par){
 auto&z=node[p];
 if(z.gen==stamp&&z.c<=c)return;
 z={stamp,c,par};
 int x=abs(X(p)-tx),y=abs(Y(p)-ty);
 int h=power?0:((max(x,y)*hcost+min(x,y)*hcost*4/10)+((b.l>>(p/S)&1)?0:hv));
 Q.push(c+h,p,c);
 };
 for(int l=0;l<4;l++)if((a.l>>l&1)&&pass(T[a.p+l*S],n)){
 int q=a.p+l*S;if(penalty>=Hard&&T[q].occ)continue;
 push(q,T[q].occ?penalty:0,-1);
 }
 int best=Hard*100,goal=-1;
 while(lim>0){
 auto top=Q.pop();int p=top.p;if(p<0)break;
 auto&u=node[p];if(u.gen!=stamp||u.c!=top.c)continue;
 u.gen=-stamp;lim--;expanded++;
 int l=p/S,r=p%S,c=u.c,par=u.pre;
 auto&v=V[r];
 bool ok=pass(v,n)&&v.own>=0&&(!v.occ||penalty<Hard)&&abs(X(p))<=603&&abs(Y(p))<=860;
 if(power){
 if(c>=best)break;
 if(ok){
 int t=c+(v.occ?penalty*4:0)+(history?v.hist:0);
 if(t<best)goal=p,best=t;
 }
 }else if(r==b.p&&(b.l>>l&1)){goal=p;break;}
 if(ok&&!power&&(par<0||par/S==l)){
 int vc=v.own?2:viaCost+(v.occ?penalty*4:0)+(history?v.hist:0);
 for(int i=0;i<4;i++)if(i!=l){
 int q=r+i*S;if(node[q].gen!=-stamp)push(q,c+vc,p);
 }
 }
 int old=p-par;
 for(int i=0;i<8;i++){
 int q=p+inc[i];
 if(node[q].gen==-stamp||abs(X(q))>604||abs(Y(q))>861)continue;
 auto&t=T[q];if(!pass(t,n)||(t.occ&&penalty>=Hard))continue;
 int d=(i%2?14:10)+lay[l]+((i&1)?direction/2:((i/2+l)%2?direction:0));
 if(t.own)d=2;
 if(par>=0&&old!=inc[i]&&par/S==l)d+=bend;
 if(t.occ)d+=penalty;
 if(history)d+=t.hist;
 push(q,c+d,p);
 }
 }
 if(goal<0)return false;
 vector<int>P;if(power)P.push_back(-1);
 for(int p=goal;p>=0;p=node[p].pre)P.push_back(p);
 reverse(P.begin(),P.end());
 if(rev)reverse(P.begin(),P.end());
 if(!legalvias(P))return false;
 e.P.swap(P);return true;
}
bool attempt(int k,int lim,int hc,bool rev=false){
 auto&e=E[k];mark(e,-1);removeOthers(k,1);
 bool ok=search(e,lim,hc,rev);
 removeOthers(k,-1);mark(e,1);return ok;
}
void initial(){
 int i=0,bad=0;
 for(int k=0;k<E.size();k++){
 auto&e=E[k];
 if(!attempt(k,e.power()?500:25000,e.len<20?14:e.len<45?17:21)){
 if(e.power()||!attempt(k,42000,24,true))bad++;
 }
 if(++i%250==0){printf("%d len %.1f miss %d expanded %lld time %.1f\n",i,e.len,bad,expanded,secNow());fflush(stdout);}
 }
 stats();
}

