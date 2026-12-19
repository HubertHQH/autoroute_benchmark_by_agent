#define INCLUDE_TRIM
#include "trim.cpp"
int main(int argc,char**argv){
 init();load(argv[1]);pruneall();
 grow=.36;
 staticall(450);connectplane(1,450,true);connectplane(2,450,true);
 grow=.32;
 staticall(350);connectplane(1,350,true);connectplane(2,350,true);
 grow=.31;
 staticall(200);
 for(int i=0;i<3;i++){
 int a=connectplane(1,200,true);
 int b=connectplane(2,200,true);
 if(!a&&!b&&!hits)break;
 }
 raster(1);raster(2);
 for(auto&e:bridges)E.push_back(e);
 save(argv[2]);
}
