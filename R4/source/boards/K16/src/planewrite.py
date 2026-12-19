from pathlib import Path
s=Path('check.py').read_text()
s=s.replace(" return s+')",''' if Path(fn+'.plane').exists():
  from power import vaa,vcc
  s+=zone(218,'In2.Cu',vaa)+zone(219,'In2.Cu',vcc)
 return s+')''')
Path('check.py').write_text(s)
