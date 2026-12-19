s=open('wide.cpp').read()
s=s[:s.index('int main(')]
s=s.replace('#include "base.h"','#define OPT\n#include "opt.cpp"').replace('constexpr int V=S*L;','').replace('ofstream out;', 'ofstream out;')
open('wlib.h','w').write(s)
