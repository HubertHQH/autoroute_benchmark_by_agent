#define main router_main
#include "powerbi.h"
#undef main
double quality(Net&r){return r.miss*1e7+r.tlen+viaCost*r.numvia+bendCost*r.bends;}
void info(){
 int cn=0,cc=0,miss=0,v=0,len=0,b=0;
 for(int n:ids){
 Net&r=routes[n];stamp(r,-1);r.bad=conflict(r,false);stamp(r,1);
 if(r.bad)cn++;
 cc+=r.bad;miss+=r.miss;v+=r.numvia;len+=r.tlen;b+=r.bends;
 }
 cerr<<" t "<<sec()<<" pop "<<popped<<" conflicts "<<cn<<" "<<cc<<" miss "<<miss<<" via "<<v<<" len "<<len/100<<" bends "<<b<<endl;
}
void legal(){
 hard=true;budget=160000;weight=132;
 for(int k=0;k<N;k++)grid[k].hist/=8;
 vector<int> order=ids;
 for(int pass=0;pass<4;pass++){
 shuffle(order.begin(),order.end(),rng);
 if(pass==1)stable_sort(order.begin(),order.end(),[](int a,int b){return nets[a].size()<nets[b].size();});
 if(pass==2){budget=380000;weight=160;}
 if(pass==3){budget=800000;weight=194;}
 for(int n:order){
 Net &r=routes[n];stamp(r,-1);
 int bad=conflict(r,false);
 if(bad||r.miss){
 Net old=r;
 solve(r);
 if(r.miss>old.miss&&(!bad||!pass))r=move(old);
 if(pass==3&&r.miss)cerr<<"missing "<<n<<" "<<names[n]<<" "<<r.miss<<endl;
 }
 stamp(r,1);
 }
 info();
 }
}
int legalmain(int argc,char**argv){
 init();string file=argv[1];restore(argv[2]);info();legal();
 checkpoint(file);output(file);
}
