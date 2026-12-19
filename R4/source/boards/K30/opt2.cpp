#include "opt.h"
int main(int argc,char**argv){
 init();masks();links();restore(argv[1]);
 optimize(46000,15,370,25,12,2,0);
 dump(string(argv[2])+"a");
 optimize(95000,13,400,25,12,2,1);
 dump(argv[2]);
}
