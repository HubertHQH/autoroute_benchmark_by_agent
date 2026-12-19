#include "power.h"
#include "finger.h"
int main(int argc,char**argv){
 layers=3;setup();load(argv[1]);innerCost=18;viaCost=580;
 rng.seed(argc>3?atoi(argv[3]):272);
 pci_setup();invalidate();
 vector<int> order;
 for(int i=0;i<edges.size();i++)order.push_back(i);
 for(iter=0;iter<240;iter++){
 pen=60+iter%60*6;
 if(iter&&iter%10==0)cleanup();
 if(iter%12==11)repair(.25,true);
 int cnt=measure(5);
 if(!cnt){
 cleanup();if(!repair(.2,false)){save(argv[2],true);pci_output(argv[2]);return 0;}repair(.25,true);measure(5);
 }
 shuffle(order.begin(),order.end(),rng);
 for(int i:order){
 auto &e=edges[i];if(!e.bad||trunk(i))continue;
 partial(i,false,45+rng()%120,300000,12+rng()%3);
 }
 }
 save(argv[2],true);pci_output(argv[2]);return 0;
}