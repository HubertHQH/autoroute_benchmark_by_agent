from pathlib import Path
s=Path('finish.cpp').read_text().replace('#include "tools.h"','#include "tools.h"\n#include "planes.h"').replace(' if(atoi(argv[2]))check',' if(atoi(argv[2])==-1)joinplanes();\n else if(atoi(argv[2]))check')
Path('power.cpp').write_text(s)
