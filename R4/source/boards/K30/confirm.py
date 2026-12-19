from pathlib import Path
import sys,json,subprocess,re,os
from audit import audit
i,name=sys.argv[1:3]
v=audit(i);assert v['eligible']
subprocess.run([sys.executable,'mk.py',name],check=True)
a=Path('submit')/(i+'.kicad_pcb')
b=Path('gen.kicad_pcb')
def strip_ids(p):
 s=p.read_text(encoding='utf8')
 return re.sub(r'\(uuid "[0-9a-f-]{36}"\)',r'(uuid)',s)
assert strip_ids(a)==strip_ids(b)
print('Re-export matches all PCB data after UUID normalization',i,name)
b.unlink()
subprocess.run([sys.executable,'verify.py',i],check=True)
print('Base DRC counts preserved',v['errors'],'additional routed errors',v['track_errors'])

