from pathlib import Path
s=Path('solve.cpp').read_text().replace('void init(){','''#include "areas.h"
void init(){''').replace('readpads();','readpads();loadplanes();').replace('bool plane=n==5||n==459;','bool plane=planes[n];').replace('if(cost<best)','if(cost<best&&planeHere(n,c))').replace('40000:limit','160000:limit').replace('iter<80','iter<130')
s=s.replace('int cost=e.g+planeCost+extra;', '''int pc=planeCost;
    if(n==5&&t.r=="J9"&&t.x>155&&t.x<173)pc=110;
    if(t.r[0]=='R'&&n==459)pc+=150;
    int cost=e.g+pc+extra;''')
s=s.replace('if(!hard)g+=occ[b].hist;', 'if(!hard)g+=occ[b].hist;')
s=s.replace('min(180,15+iter*4)','min(560,22+iter*7)').replace('10+iter/3','14+iter/2')
s=s.replace('w.conf&&w.conflicts(0)==0','w.conf&&w.conflicts(0)==0')
s=s.replace('if(iter%10==9)','if(iter%30==29)')
s=s.replace('diary.open(prefix+".log");init();','''if(argc>4)rng.seed(atoi(argv[4]));
 diary.open(prefix+".log");init();''')
s=s.replace('if(iter)shuffle(todo','if(iter||argc>4)shuffle(todo')
Path('power.cpp').write_text(s)
