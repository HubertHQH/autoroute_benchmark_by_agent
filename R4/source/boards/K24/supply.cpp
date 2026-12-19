#include "powerlib.h"
int main(int argc,char**argv){
 init();string file=argv[1];restore(argv[2]);info();hard=true;
 for(int k=0;k<N;k++)grid[k].hist=0;
 for(int n:{6,15,23,51,1,3,13,8,16}){
 auto&r=routes[n];
 stamp(r,-1);
 auto old=r;
 r.plane=true;
 Net best; double bestscore=1e20;
 for(int t=0;t<6;t++){
 if(t>=1)shuffle(r.order.begin(),r.order.end(),rng);
 solve(r);
 double c=r.miss*1e7+r.tlen+170*r.numvia+22*r.bends;
 cerr<<n<<" "<<r.miss<<" v"<<r.numvia<<" len "<<r.tlen/100<<" b"<<r.bends<<endl;
 if(c<bestscore)bestscore=c,best=r;
 }
 if(best.miss){cerr<<"retain "<<n<<endl;r=old;}
 else r=best;
 stamp(r,1);
 }
 info();checkpoint(file);output(file);
 return 0;
}
