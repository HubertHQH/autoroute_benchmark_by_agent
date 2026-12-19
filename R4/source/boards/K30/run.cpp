#include "neg.h"
int main(int argc,char**argv){
 init();masks();links();
 if(argc<4){initial();dump(string(argv[1])+"start");}
 else restore(argv[3]);
 negotiate(atoi(argv[2]),argv[1]);
}
