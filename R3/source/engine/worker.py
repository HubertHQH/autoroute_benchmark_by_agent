import sys,os,time,subprocess,traceback,math,collections
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
from prepare import *
from emit import write
from collections import Counter
D=Path.cwd()
kit=Path(r'C:\Program Files\KiCad\10.0dsh\bin')
py=kit/'python.exe';cli=kit/'kicad-cli.exe'
clock=time.monotonic
start=clock()
def age():return clock()-start
def event(kind,**info):
 a=dict(type=kind,elapsed=round(age(),6),when=now(),**info)
 with (D/'events.jsonl').open('a',encoding='utf8') as f:
  f.write(json.dumps(a,ensure_ascii=False)+'\n');f.flush();os.fsync(f.fileno())
 return a
def execute(r,stage,cmd,limit=300,stdin=None):
 t=age();limit=min(limit,3598-t)
 if limit<=0:raise TimeoutError()
 with (r/(stage+'.log')).open('wb') as o:
  try:subprocess.run(cmd,cwd=r,timeout=limit,check=True,stdout=o,stderr=o,stdin=stdin,creationflags=subprocess.CREATE_NO_WINDOW)
  finally:event('stage',directory=r.name,stage=stage,seconds=round(age()-t,5))
def api(d,op):execute(d,op,[py,'-IB','-u',root/'io_board.py',op])
def drc(r,part,save,i):
 p=board(r/part)
 args=[cli,'pcb','drc','--refill-zones','--all-track-errors','--format','json','-o',r/f'drc{i}.json']
 if save:args+=['--save-board']
 assert sha(p.with_suffix('.kicad_pro'))==rules['project']
 execute(r,'drc'+str(i),args+[p])
 if sha(p.with_suffix('.kicad_pro'))!=rules['project']:
  shutil.copyfile(board(D/'base').with_suffix('.kicad_pro'),p.with_suffix('.kicad_pro'))
 raw=load(r/f'drc{i}.json')
 return raw,Counter(v['type'] for v in raw['violations'] if v['severity']=='error')
def config(r,mode,step,obstacles):
 mins=rules['minima'];L=len(geo['layers']);table={}
 for n,x in rules['nets'].items():
  w,c,v,h=[x[k] for k in ('w','c','via','drill')]
  if mode!='default':
   w=min(w,max(mins['w'],.075 if mode=='fine' else .10 if L>2 else .16))
   h=min(h,max(.2,mins['drill']))
   v=min(v,max(mins['via'],h+2*max(.075,mins['ann'])))
  table[n]=[round(k,6) for k in (w,c,v,h)]
 profiles=sorted(set(tuple(x) for x in table.values()))
 sx,sy=shape['size'];hubs=shape['array'];ax=ay=0
 # Bound simultaneous memory use, based on the board area, layer count and netclasses.
 floor=math.sqrt(sx*sy*L*(16+8*len(profiles))/560000000)
 if step=='base':step=geo['grid']
 if step=='array':
  step=hubs[1]/10 if hubs else .08
 if step=='metric':step=.16 if geo['width']>=.2 else .1
 if hubs and step<=.101:ax,ay=hubs[2:]
 step=round(max(floor,step),6)
 rows=(D/'geometry.txt').read_text().splitlines()
 v=rows[0].split();v[1]=str(step);v[6]=str(mins['edge'])
 hdr=[' '.join(v),f'{len(profiles)} {ax} {ay}']+[' '.join(map(str,p)) for p in profiles]
 for i,row in enumerate(rows):
  if row.startswith('N '):
   _,n,c,crit=row.split();rows[i]=f'N {n} {table[n][1]} {crit} {profiles.index(tuple(table[n]))}'
  if row.startswith('P '):
   p=row.split()
   if p[1]=='0' and float(p[9])>0:p[2]=str((1<<L)-1);rows[i]=' '.join(p)
 if obstacles:rows+=(D/'obstacles.txt').read_text().splitlines()
 (r/'geometry.txt').write_text('\n'.join(hdr+rows[1:])+'\n')
 dump(r/'profile.json',dict(table=table,step=step,origin=[ax,ay],mode=mode,obstacles=obstacles))
 return step
# Engine, size policy, grid, independent seed, soft search budget, extra obstacles, optional bottom fill.
trials=[
 ('fast','adaptive','base',0,65,1,0),
 ('negotiate','adaptive','metric',62,78,1,0),
 ('deep','adaptive','array',42,100,1,0),
 ('extended','adaptive',.16,62,110,1,0),
 ('negotiate','default',.127,41,105,1,1),
 ('deep','fine',.05,61,125,1,0),
 ('negotiate','adaptive',.0625,44,150,0,1),
 ('deep','adaptive',.125,73,160,1,0),
 ('negotiate','fine',.08,89,180,1,1),
 ('extended','adaptive','base',101,190,1,0),
 ('deep','fine',.075,113,190,0,1),
 ('negotiate','adaptive',.1,127,220,1,0)]
def trial(r,engine,mode,step,seed,ttl,obs,ground):
 global best
 r.mkdir();step=config(r,mode,step,obs)
 event('plan',trial=r.name,engine=engine,mode=mode,step=step,seed=seed,ttl=ttl,obstacles=obs,ground=ground)
 with (r/'geometry.txt').open('rb') as src:execute(r,'search',[root/(engine+'.exe'),str(ttl),str(seed)],ttl+65,src)
 skip=set();drops=set()
 for i in range(4):
  t=age();ids=write(r,skip);p=board(r/'pcb')
  if drops:
   bb=p.read_bytes()
   bb=b'\n'.join(line for line in bb.split(b'\n') if not any(token in line for token in drops))
   p.write_bytes(bb)
  event('stage',directory=r.name,stage='write',seconds=round(age()-t,6))
  if ground:api(r,'ground')
  raw,err=drc(r,'pcb',True,i)
  new=err-baseline;bad=set();loose=set()
  for v in raw['violations']:
   links=[x['uuid'] for x in v['items'] if x['uuid'] in ids]
   if links and v['severity']=='error':bad.add(max([ids[x] for x in links],key=int))
   elif v['type'] in ('track_dangling','via_dangling'):loose.update(links)
  event('check',trial=r.name,iteration=i,errors=err,delta=new,bad=sorted(bad),dangling=len(loose),cli_missing=len(raw['unconnected_items']))
  if (bad or loose) and i<3:
   skip.update(bad);drops.update( ('(uuid "'+v+'")').encode() for v in loose);continue
  if new or bad:return
  api(r,'score')
  st=load(r/'pcb.stats.json')
  assert st['pinmap']==init['pinmap'] and st['placement']==init['placement'] and st['layers']==init['layers']
  assert min(499,st['missing'])==min(499,len(raw['unconnected_items'])),(st['missing'],len(raw['unconnected_items']))
  ns=load(r/'pcb.nets.json')
  done=sum(ns[n]['pads']==initial[n]['pads'] and ns[n]['open']==0 for n in target)
  ck=sum(ns[n]['pads']==initial[n]['pads'] and ns[n]['open']==0 for n in critical)
  rank=[st['missing'],-done,-ck,len(loose),int(mode!='default'),st['vias'],st['length'],st['bends']]
  if age()>=3600:return
  a=event('verified',trial=r.name,rank=rank,done=done,critical_done=ck,errors=err,warnings=sum(x['severity']=='warning' for x in raw['violations']),drc=i,sha=st['board'])
  if rank<best and a['elapsed']<=3600:best=rank
  return
def main():
 global rules,geo,shape,init,initial,target,critical,baseline,best
 assert not (D/'events.jsonl').exists()
 event('start',source={p.name:sha(p) for p in (D/'source').iterdir()})
 api(D,'init')
 rules=load(D/'rules.json');geo=load(D/'geometry.json');shape=load(D/'shape.json')
 init=load(D/'input.stats.json');initial=load(D/'input.nets.json')
 target=[n for n in initial if initial[n]['open']];critical=[n for n in target if initial[n]['critical']]
 raw,baseline=drc(D,'input',False,0)
 best=[init['missing'],0,0,0,0,0,0,0]
 event('baseline',missing=best[0],targets=len(target),critical=len(critical),errors=baseline,project=rules['project'])
 stall=0;reason='schedule'
 for j,x in enumerate(trials):
  if age()>=3595:reason='deadline';break
  before=best[0]
  try:trial(D/('t%02d'%(j+1)),*x)
  except Exception:event('failed',trial='t%02d'%(j+1),details=traceback.format_exc())
  if best[0]==0:reason='connected';break
  stall=0 if best[0]<before else stall+1
  if j>=5 and stall>=4 and best[0]<init['missing']:reason='plateau';break
 event('stop',reason=reason,rank=best)
if __name__=='__main__':
 try:main()
 except Exception:
  event('fatal',details=traceback.format_exc());raise
