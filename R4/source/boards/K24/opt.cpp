#include "legallib.h"
void optimize(int rounds){
 hard=true;
 vector<int> order=ids;
 for(int k=0;k<N;k++)grid[k].hist=0;
 for(int pass=0;pass<rounds;pass++){
 budget=pass?55000:30000;viaCost=pass?485:410;bendCost=pass?32:25;
 weight=pass?115:120;
 usebi=false;
 popped=0;
 shuffle(order.begin(),order.end(),rng);
 for(int n:order){
 Net&r=routes[n];
 stamp(r,-1);
 Net old=r;
 solve(r);
 if(quality(r)>quality(old))r=move(old);
 stamp(r,1);
 }
 info();
 }
 hard=true;usebi=true;weight=145;budget=550000;
 for(int n:ids)if(routes[n].miss){
 Net&r=routes[n];stamp(r,-1);
 Net old=r;
 solve(r);
 if(quality(r)>quality(old))r=move(old);
 stamp(r,1);
 }
 info();
}
int main(int argc,char**argv){
 init();string file=argv[1];restore(argv[2]);info();optimize(atoi(argv[3]));
 checkpoint(file);output(file);
 return 0;
}
