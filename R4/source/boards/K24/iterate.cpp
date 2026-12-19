
#include "legallib.h"
#undef main
int evaluate(Net&r,int k){
 int penalty=0;
 for(auto&p:r.paths)for(int x:p)if(grid[x].occ)penalty+=(x>=VL?5:1);
 return r.miss*100000000+penalty*k+int(quality(r)-r.miss*1e7);
}
void improve(Net&r){
 int n=r.n;
 stamp(r,-1);
 if(!r.miss&&!conflict(r,false)){stamp(r,1);return;}
 Net best=r;
 for(int i=0;i<3;i++){
 hard=!i;budget=i==0?85000:(i==1?120000:300000);
 weight=i==0?153:i==1?134:120;
 usebi=i!=2;
 solve(r);
 if(evaluate(r,1500)<evaluate(best,1500))best=r;
 if(!best.miss&&(!conflict(best,false)||(i==1&&conflict(best,false)<3)))break;
 }
 r=move(best);
 stamp(r,1);
}
int main(int argc,char**argv){
 init();string file=argv[1];restore(argv[2]);info();
 vector<int> order=ids;int rounds=atoi(argv[3]);
 for(int k=0;k<N;k++)grid[k].hist=0;
 for(iter=0;iter<rounds;iter++){
 pen=95+iter*8;
 popped=0;shuffle(order.begin(),order.end(),rng);
 for(int n:order)improve(routes[n]);
 int sum=0;vector<int> failures;
 for(int n:ids){
 Net&r=routes[n];stamp(r,-1);int c=conflict(r,true);stamp(r,1);sum+=r.miss+c;
 if(r.miss)failures.push_back(n);
 }
 cerr<<iter<<" ";info();if(failures.size()){cerr<<"stuck ";for(int n:failures)cerr<<n<<" ";cerr<<endl;}
 if(iter%4==0)checkpoint(file+to_string(iter));
 if(sum==0)break;
 }
 checkpoint(file+"end");usebi=true;legal();checkpoint(file);output(file);
 return 0;
}
