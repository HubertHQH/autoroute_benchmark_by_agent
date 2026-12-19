from pathlib import Path
s=Path('v3.cpp').read_text()
a=s[:s.index('ofstream out')].replace('#include <tuple>','#include <tuple>\n#include <random>\n#include <map>\n#include <ctime>\n#include <cassert>\n#include <sstream>\n#include <iomanip>').replace('short block[2*A],via[A],endpt[2*A];','short block[3*A],*via=block+2*A;').replace('R+.003','R+.0029').replace('V+.008','V+.001')
b=s[s.index(' ifstream f'):s.index(' vector<tuple<double,int,int>> jobs;')]
b=b[:b.index('  if(p.n&&')] + b[b.index(' }\n for(int i=0;i<A;i++)'):]
Path('router.h').write_text(a+'void init(){\n'+b+'}\n')
