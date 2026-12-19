#define INCLUDE_RIP
#include "grip.cpp"
int main(int argc,char**argv){
 init();fixed();vector<int> ids;
 for(int i=first;i<E.size();++i)ids.push_back(i);
 auto key=[](int i){
 auto&e=E[i];auto&a=P[e.a];auto&b=P[e.b];
 if(clk(e.n))return -50000+e.d;
 if(e.d<2400)return e.d;
 int smd=(a.m<15)+(b.m<15);
 return 70000-2500*smd-e.d;
 };
 stable_sort(ids.begin(),ids.end(),[&](int i,int j){return key(i)<key(j);});
 int k=0;
 for(int i:ids){
 Edge&e=E[i];int len=e.d;
 Settings s={85000,18,42,870,0,6,6,100,false};
 if(clk(e.n))s={350000,15,45,1250,0,1,12,100,false};
 else if(len>2400)s.weight=22;
 if(P[e.a].m==15&&P[e.b].m<15)s.rev=true;
 e.r=attempt(i,s);paint(e,1);
 if(++k%300==0)fprintf(stderr,"start %d miss %d %.1f\n",k,bad()-(int)ids.size()+k,sec());
 }
 string name=argv[1];save(name+"a");
 fillin(180000,24,true);save(name+"b");
 fillin(600000,26,false);save(name+"c");
 rip(24,name+"d");
}
