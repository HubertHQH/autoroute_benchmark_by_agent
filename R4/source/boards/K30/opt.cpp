#include "opt.h"
int main(int argc,char**argv){
 init();masks();links();restore(argv[1]);
 optimize(32000,16,335,30,6,4,0);
 dump(string(argv[2])+"a");
 optimize(55000,14,350,30,6,4,1);
 dump(argv[2]);
}
