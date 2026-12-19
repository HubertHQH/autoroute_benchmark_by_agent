from pathlib import Path
p=Path('final4.cpp').read_text().replace('#include "v4.cpp"','#include "v5.cpp"')
p=p[:p.index('int main(int argc')]+'''#include "chain.h"
int main(int argc,char**argv){
 freopen("chain.log","w",stderr);
 setup();finishPower();stencils();tasks();
 loadpaths(argv[1]);
 if(atoi(argv[2])==0)selectjobs();else for(auto &j:jobs)update(j.p,1);
 extra();
 repair(atoi(argv[3]));
 exportjobs(argv[4]);save(2001);
}
'''
Path('chain.cpp').write_text(p)
p=Path('v4.cpp').read_text().replace('bi4.h','bi5.h').replace('"pathsc"','"pathsd"')
Path('v5.cpp').write_text(p)
p=Path('bi4.h').read_text().replace('struct State', 'short guard[N*L],vg[N];\nstruct State').replace('if(!pen&&c.occ)','if(guard[i]||(!pen&&c.occ))').replace('if((!via[at]','if(!vg[at]&&(!via[at]')
p=p.replace('for(int side=0;side<2;side++)for(int j=0;j<L;j++)if(lay[side]&layers[j])push(side,-1,pins[side]+j*N,0);','''for(int side=0;side<2;side++)for(int j=0;j<L;j++)if(lay[side]&layers[j]){
 int i=pins[side]+j*N;push(side,-1,i,0);
 if(block[i]&&block[i]!=n){
 for(int d:dirs)if(ends[side].intersect(pos(i+d),.021))push(side,-1,i+d,2);
 }
 }''')
Path('bi5.h').write_text(p)
