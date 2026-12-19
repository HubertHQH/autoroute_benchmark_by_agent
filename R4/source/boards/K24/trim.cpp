#include "powerlib.h"
int main(int argc,char**argv){
 init();string file=argv[1];restore(argv[2]);info();
 auto&r=routes[15];
 stamp(r,-1);
 // The feed, FPGA decoupling and U45 are now supported by the 1V2 region.
 auto&branch=r.paths[20];
 auto t=find(branch.begin(),branch.end(),ix({95.1,90.3})+S);
 if(t==branch.end()||r.paths[32].back()!=ix({119.2,71.8})+S)return 2;
 branch.erase(branch.begin(),t);
 r.paths.erase(r.paths.begin()+32);
 stamp(r,1);stats(r);info();
 checkpoint(file);output(file);
 return 0;
}
