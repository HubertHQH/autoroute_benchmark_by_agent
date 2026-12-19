#include "core.h"
int scratch[N+S];
vector<int> clashes(int i){
 vector<int>c;
 auto&t=T[i];
 each(t.p,[](int u){
 if(u<N){
 for(int a:oT)scratch[u+a]=1;
 int v=N+u%S;
 for(int a:oV)scratch[v+a]=1;
 }else{
 for(int a:oH)scratch[u+a]=1;
 for(int v=u-N;v<N;v+=S)for(int a:oV)scratch[v+a]=1;
 }});
 for(int j=0;j<T.size();j++){
 auto &tt=T[j];if(tt.n==t.n)continue;
 int prev=-1;
 for(int u:tt.p){
 if(scratch[u]||(prev>=0&&abs(prev-u)>=S&&scratch[N+u%S])){c.push_back(j);break;}
 prev=u;}
 }
 each(t.p,[](int u){
 if(u<N){
 for(int a:oT)scratch[u+a]=0;
 int v=N+u%S;
 for(int a:oV)scratch[v+a]=0;
 }else{
 for(int a:oH)scratch[u+a]=0;
 for(int v=u-N;v<N;v+=S)for(int a:oV)scratch[v+a]=0;
 }});
 return c;
}
Path attempt(int i,int rep){
 auto&t=T[i];
 unnet(t.n);mine(t,-1);
 Path p;
 for(int r=0;r<rep&&p.empty();r++){
 hfactor=15+rng()%5;
 mode=r==0?0:r==1?1:2;
 if(r==1&&t.j>=0&&abs(A[t.j].x-143)+abs(A[t.j].y-60)<abs(A[t.i].x-143)+abs(A[t.i].y-60))mode=2;
 if(r==2&&t.j>=0&&abs(A[t.j].x-143)+abs(A[t.j].y-60)<abs(A[t.i].x-143)+abs(A[t.i].y-60))mode=1;
 p=search(t);
 }
 mine(t,1);renet(t.n);return p;
}
void put(int i,Path p){
 stamp(T[i],-1);T[i].p=move(p);stamp(T[i],1);
}
int main(int argc,char**argv){
 setup();masks();string tag=argv[1];int iters=atoi(argv[2]);load(argv[3]);
 for(int i=0;i<T.size();i++)if(T[i].drop)put(i,{});
 for(iter=0;iter<iters;iter++){
 vector<int>list;for(int i=0;i<T.size();i++)if(!T[i].p.size())list.push_back(i);
 shuffle(list.begin(),list.end(),rng);
 int acc=0,sol=0,ct=0;
 for(int i:list){
 cap=iter==0?115000:16000;
 layerfee[1]=iter==0?999:iter%2?7:3;
 hard=true;
 auto p=attempt(i,iter==0?3:1);
 if(p.size()){put(i,p);sol++;continue;}
 if(iter==0)continue;
 hard=false;cap=145000;penalty=54+rng()%112;
 p=attempt(i,3);if(!p.size())continue;
 put(i,p);auto c=clashes(i);ct++;
 vector<Path>backup;
 for(int j:c){backup.push_back(T[j].p);put(j,{});}
 hard=true;cap=48000;
 int left=0;
 for(int j:c){
 auto a=attempt(j,3);
 if(a.empty()){left++;if(left>1)break;}
 else put(j,move(a));
 }
 if(left>1){
 put(i,{});for(int k=0;k<c.size();k++)put(c[k],move(backup[k]));
 }else if(left==1)acc++;else sol++;
 }
 cerr<<iter<<" tried "<<ct<<" bump "<<acc<<" solved "<<sol;
 int cur=score(tag,false);
 dump(tag+to_string(iter));dump(tag);
 cerr<<" time "<<clock()/1000.<<endl;
 if(!cur)break;
 }
}
