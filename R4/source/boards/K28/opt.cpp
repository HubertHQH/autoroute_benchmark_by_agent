#define INCLUDE_RIP
#include "rescue.cpp"
int cost(const Path&r){
 int c=0,prev=-1,d=0;
 for(int p:r){
 if(prev!=-1){
 if(z(p)!=z(prev)){c+=1200;d=0;}
 else{
 int l=z(p);int u=p-prev;
 c+=(abs(u)==1||abs(u)==W?10:14)+(l==3?13:l==2?8:0)+(d&&u!=d?55:0);d=u;
 }
 }
 prev=p;
 }
 return c;
}
void tune(int rounds){
 vector<int> ids;
 for(int i=first;i<E.size();i++)ids.push_back(i);
 for(int round=0;round<rounds;round++){
 shuffle(ids.begin(),ids.end(),rng);
 int k=0;
 for(int i:ids){
 Edge&e=E[i];if(e.r.empty())continue;
 int c=cost(e.r);
 if(c<=e.d+60)continue;
 paint(e,-1);Path old;old.swap(e.r);
 Settings s={int(min(140000,5000+e.d*13)),round%2?18:15,53,1000,0,1,7,11,bool((round+i)%2)};
 auto r=attempt(i,s);
 if(!r.empty()&&cost(r)<c){e.r=move(r);++k;}
 else e.r=move(old);
 paint(e,1);
 }
 fprintf(stderr,"tune round %d improved %d %.2f\n",round,k,sec());
 }
}
#ifndef INCLUDE_OPT
int main(int argc,char**argv){
 init();load(argv[1]);
 tune(atoi(argv[3]));save(argv[2]);
}
#endif
