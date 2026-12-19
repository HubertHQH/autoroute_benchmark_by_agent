from pathlib import Path
s=Path('power.cpp').read_text().split('int main(')[0]
s=s.replace('Path np=solve(e,500000,false,10,true);','Path np=solve(e,500000,false,10,true);if(np.empty())np=solve(e,500000,false,10,false);')
Path('power.h').write_text(s)
Path('fix.cpp').write_text('''#include "power.h"
int main(int argc,char**argv){
 layers=3;setup();load(argv[1]);innerCost=10;
 rng.seed(argc>3?atoi(argv[3]):272);
 cleanup();
 vector<int> order;
 for(int i=0;i<edges.size();i++)order.push_back(i);
 for(iter=0;iter<240;iter++){
 pen=60+iter%60*6;
 if(iter&&iter%10==0)cleanup();
 if(iter==0||iter%6==5)repair(.25,true);
 int cnt=measure(5);
 if(!cnt){
 cleanup();if(!repair(.2,false)){save(argv[2],true);return 0;}repair(.25,true);measure(5);
 }
 shuffle(order.begin(),order.end(),rng);
 for(int i:order){
 auto &e=edges[i];if(!e.bad||e.net()==203)continue;
 partial(i,false,45+rng()%120,300000,12+rng()%3);
 }
 }
 save(argv[2],true);return 0;
}''')

