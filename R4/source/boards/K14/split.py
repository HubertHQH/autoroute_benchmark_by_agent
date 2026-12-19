from pathlib import Path
s=Path('third.cpp').read_text()
p=s[:s.index('struct Task')].replace('dist<.26','dist<.33').replace('?.39:.338','?.39:.3382')
p=p.replace('double S=.1;', 'double S=.1;')
q=s[s.index(' ifstream in("pads")'):s.index(' for(auto t:tasks)')]
Path('common.h').write_text(p)
Path('init.h').write_text(q)
