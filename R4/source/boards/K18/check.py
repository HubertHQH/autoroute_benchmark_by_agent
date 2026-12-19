import json,collections,subprocess,time,sys
from pathlib import Path
def drc(fn='check',pcb='lpddr4-test-board.kicad_pcb'):
 cli=r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe'
 start=time.time()
 with open(fn+'.log','w') as f:
  rc=subprocess.run([cli,'pcb','drc','--refill-zones','--format','json','-o',fn+'.json',pcb],stdout=f,stderr=subprocess.STDOUT)
 print('DRC',rc.returncode,round(time.time()-start,3))
 rc.check_returncode()
 return report(fn+'.json')
def report(path):
 d=json.load(open(path,encoding='utf8'))
 print(collections.Counter((x['severity'],x['type']) for x in d['violations']),len(d['unconnected_items']))
 errors=[x for x in d['violations'] if x['severity']=='error']
 for x in errors[:12]:print(x['description'],[(it['description'],it['pos']) for it in x['items']])
 return d
if __name__=='__main__':drc(*sys.argv[1:])
