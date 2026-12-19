from evaluate import *
from collections import Counter
def choose(d):
 if (d/'selection.json').exists():return
 start=now();ts=time.perf_counter()
 base=Counter(load(d/('initial.time.json' if (d/'initial.time.json').exists() else 'input.time.json'))['errors'])
 candidates=[]
 for p in sorted(d.glob('*/finish.json')):
  r=p.parent;a=load(p);sc=a['passes'][-1];extra=Counter(sc['errors'])-base;missing=sc['unconnected']
  if missing>=499:
   from geometry import k
   b=k.LoadBoard(str(board(r/'pcb')))
   assert k.ZONE_FILLER(b).Fill(b.Zones());b.BuildConnectivity()
   missing=b.GetConnectivity().GetUnconnectedCount(False)
  score=[sum(v for t,v in extra.items() if t!='solder_mask_bridge'),missing,sum(extra.values()),int(not r.name.startswith('standard')),r.name]
  candidates.append(dict(name=r.name,missing=missing,added=extra,score=score,end=a['done']))
 sel=dict(candidates=candidates,stamp=start)
 for part in ['strict','result']:
  chosen=min([a for a in candidates if part=='result' or a['name'].startswith('standard')],key=lambda a:a['score'])
  p=d/chosen['name']
  assert sha(board(p/'pcb'))==load(p/'finish.json')['board']
  copy(p/'pcb',d/part)
  sel[part]=chosen['name']
 sel['seconds']=time.perf_counter()-ts
 dump(d/'selection.json',sel)
 print(d.name,sel['strict'],sel['result'],flush=True)
def run(d):
 choose(d)
 process(d,['strict'])
 assert not load(d/'strict.stats.json')['nondefault']
 if (d/'result.stats.json').exists():return
 a=load(d/'selection.json')
 if a['strict']==a['result']:
  copy(d/'strict',d/'result')
  for tag in ['stats','nets']:shutil.copyfile(d/f'strict.{tag}.json',d/f'result.{tag}.json')
 else:process(d,['result'])
if __name__=='__main__':
 ids=[int(x) for x in sys.argv[1:]]
 for i in range(0,len(ids),3):
  subprocess.run([py,'-u','-c',f"""from finalize import *
import os
for n in {ids[i:i+3]!r}:run(root/('K%02d'%n))
os._exit(0)"""],check=True,timeout=600)
