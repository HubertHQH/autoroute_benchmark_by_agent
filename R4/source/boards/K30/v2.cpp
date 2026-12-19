#include "opt.h"
int main(int argc,char**argv){
 init();masks();links();
 string s=argv[1];int iters=atoi(argv[2]);
 lay[2]=atoi(argv[3]);lay[3]=atoi(argv[4]);viaCost=atoi(argv[5]);direction=atoi(argv[6]);bend=22;
 if(argc>=8)restore(argv[7]);
 else {
 int miss=0,i=0;
 vector<int>ord;
 for(int k=0;k<E.size();k++)if(E[k].power()||E[k].len<8)ord.push_back(k);
 for(int k=int(E.size())-1;k>=0;k--)if(E[k].len>=8)ord.push_back(k);
 for(int k:ord){
 auto&e=E[k];int h=e.len<20?14:e.len<40?16:18;
 if(!attempt(k,42000,h)){
 if(!e.power()){
 penalty=100;
 if(!attempt(k,45000,21,true))miss++;
 penalty=Hard;
 }else miss++;
 }
 if(++i%400==0){printf("init %d len %.1f miss %d time %.2f\n",i,e.len,miss,secNow());fflush(stdout);}
 }
 stats();dump(s+"init");
 }
 negotiate(iters,s);
}
