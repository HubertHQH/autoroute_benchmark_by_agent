from round2 import *
def trim(d,kind):
 src=d/kind;r=d/(kind+'trim');r.mkdir(exist_ok=True)
 for f in ['profile.json','geometry.txt','attempts.tsv','search.log','paths.txt']:shutil.copyfile(src/f,r/f)
 dump(r/'route.json',dict(parent=kind,seconds=0,exe='trim.py',start=now(),end=now(),stages=load(src/'route.json')['stages']))
 stamp=now();t=time.perf_counter()
 ids=write(r,set());raw=board(r/'pcb').read_bytes();log=[];best=None
 for i in range(6):
  a=drc(r,'pcb');ts=load(r/'pcb.time.json')
  bad=set();warnings=set()
  for v in a['violations']:
   links=[x['uuid'] for x in v['items'] if x['uuid'] in ids]
   if v['severity']=='error' and links:bad.add(max([ids[x] for x in links],key=int))
   elif v['type'] in ('track_dangling','via_dangling'):warnings.update(links)
  score=(len(bad),ts['unconnected'],len(warnings))
  log.append(dict(**ts,removed_warnings=list(warnings),errors_on_paths=list(bad)))
  if best is None or score<best[0]:best=(score,raw,a,ts)
  else:break
  if not warnings and not bad:break
  drop=[x.encode() for x in ids if ids[x] in bad or x in warnings]
  raw=b'\n'.join(l for l in raw.split(b'\n') if not (b'(uuid "' in l and any(x in l for x in drop)))
  board(r/'pcb').write_bytes(raw)
 board(r/'pcb').write_bytes(best[1]);dump(r/'pcb.json',best[2]);dump(r/'pcb.time.json',best[3])
 dump(r/'finish.json',dict(start=stamp,seconds=time.perf_counter()-t,done=now(),passes=log,score=best[0],board=sha(board(r/'pcb'))))
 print('TRIM',r,best[0])
if __name__=='__main__':trim(root/'K11','polish44')
