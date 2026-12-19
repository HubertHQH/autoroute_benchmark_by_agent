from pathlib import Path
a=Path('first.cpp').read_text()
a=a[:a.index('ofstream out')].replace('S=10','S=20').replace('L=3','L=4').replace('+.012','+.0035').replace('?.008','?.002').replace('p.w*.5+2.1','p.w*.5+pad').replace('p.w*.5-2.1','p.w*.5-pad').replace('p.h*.5+2.1','p.h*.5+pad').replace('p.h*.5-2.1','p.h*.5-pad').replace('int n=p.n?p.n:-1;', 'int n=p.n?p.n:-1;double pad=p.c>.3?2.1:.45;')
Path('opt.cpp').write_text(a)
