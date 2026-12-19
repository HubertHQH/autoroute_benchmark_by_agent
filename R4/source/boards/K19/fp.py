from pathlib import Path
s=Path('fix.cpp').read_text().replace('#include "power.h"','#include "power.h"\n#include "finger.h"').replace(' cleanup();\n vector',' pci_setup();invalidate();\n vector').replace('if(iter==0||iter%6==5)repair(.25,true);','if(iter%12==11)repair(.25,true);').replace('||e.net()==203','||trunk(i)').replace('save(argv[2],true);','save(argv[2],true);pci_output(argv[2]);').replace('innerCost=10;','innerCost=18;viaCost=580;').replace('if(!cnt){','if(!cnt){')
Path('fp.cpp').write_text(s)
s=Path('opt.cpp').read_text().replace('#include "power.h"','#include "power.h"\n#include "finger.h"').replace('load(argv[1]);','load(argv[1]);pci_setup();').replace('if(edges[i].j>=0)','if(edges[i].j>=0&&!trunk(i))').replace('save(argv[2],true);','save(argv[2],true);pci_output(argv[2]);')
Path('optpci.cpp').write_text(s)

