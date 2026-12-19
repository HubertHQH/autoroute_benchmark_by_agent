from pathlib import Path
s=Path('route.cpp').read_text().split('struct Q{')[0]
s=s.replace('struct Node {int g,prev;short obs;};','''#include <random>
#include <string>
#include <cassert>
#include <cstring>
const int V=3*L;
struct Node {int g,prev;short obs,cnt,hist,own;};''').replace('cell[2*L]; short vi[L];','cell[4*L];').replace('vi[k]','cell[k+V].obs')
s=s.replace('cell[k].obs=cell[k+L].obs=','cell[k].obs=cell[k+L].obs=cell[k+2*L].obs=')
s=s.replace('if(l&1)mark','if(l==3)mark(cell[k+2*L].obs,n);if(l&1)mark')
s=s.replace('int i,j,d;','''int i,j,d;
 vector<int> path;
 int bad=0,fail=0,conf=0;
 int net(){return pads[i].n;}''')
s=s.replace('d<.3043','d<.305').replace('d<.50','d<.51')
Path('base.h').write_text(s)

