import sys,subprocess,json,pathlib,hashlib
from contextlib import redirect_stdout
from audit import audit
from pathlib import Path
import collections
with open('verification.txt','w',encoding='utf-8') as f,redirect_stdout(f):
 audit()
 for fn in ['original','stress32','stress36','confirmed']:
  r=json.loads(Path(fn+'.json').read_text(encoding='utf-8'))
  print(fn,len(r['unconnected_items']),collections.Counter((v['severity'],v['type']) for v in r['violations']))
 assert Path('interf_u.kicad_pcb').read_bytes()==Path('submit/010.kicad_pcb').read_bytes()
 print('Checked the exact submission file locally after copying into the local project.')
with open('results.csv','w',encoding='utf-8') as f:
 print('candidate,eligible,elapsed_s,missing,done,critical_done,loose,errors,warnings,vias,mm,bends',file=f)
 for p in sorted(Path('submit').glob('*.kicad_pcb')):
  v=json.load(open('feedback/'+p.stem+'.json'))
  print(p.stem,v['eligible'],round(v['elapsed'],2),v['missing'],v['done'],v['critical_done'],v['loose'],sum(v['errors'].values()),v['warnings'],*v['rank'][5:],sep=',',file=f)
