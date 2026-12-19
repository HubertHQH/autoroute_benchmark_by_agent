"""Seal only interrupted runs at last recorded event. Does not write to raw logs or replay any candidate."""
from aggregate import *
def repair(v):
 sid=v['id'];d=ROOT/'evidence'/v['token'];work=ROOT/'agents'/v['token']
 assert sid in ['K06','K15','K22','K23'] and not (d/'sealed.json').exists() and not (d/'manifest.json').exists()
 ident=read(d/'started.json')
 assert ident['id']==sid and ident['freeze']==sha(ROOT/'freeze.json')=='d39156be791146d374925b5f721a8ef1611f29d08c48e474cd0748471c258908'
 events=readlog(d/'events.jsonl');exit_event,=[x for x in events if x['type']=='agent_exit']
 assert exit_event['rc']==1073807364 and exit_event['when'].startswith('2026-12-13T01:29:12')
 assert not any(e['type']=='seal' for e in events)
 verified=[e for e in events if e['type']=='verdict' and e['eligible'] and e['elapsed']<=3600]
 keys=[e['candidate'] for e in events if e['type']=='entry']
 assert keys==[e['candidate'] for e in events if e['type']=='verdict']
 for e in events:
  if e['type']=='entry':assert sha(d/'submissions'/e['candidate']/'entry.kicad_pcb')==e['sha']
  if e['type']=='verdict':
   q=d/'submissions'/e['candidate']
   if (q/'result.json').exists():assert read(q/'result.json')==e
   if e['eligible']:assert sha(pcb(q/'pcb'))==e['sha']
 stream=readlog(d/'stdout.jsonl')
 thread,=[e['thread_id'] for e in stream if e['type']=='thread.started']
 assert not any(e['type']=='turn.completed' for e in stream)
 calls=collections.Counter(x['item']['type'] for x in stream if x['type']=='item.completed')
 elapsed=events[-1]['elapsed'];base=d/'base'
 original=read(base/'baseline.json')
 pts={}
 for m in [5,15,30,60]:
  choices=[x for x in verified if x['elapsed']<=60*m and x['missing']<original['missing']]
  win=min(choices,key=lambda x:x['rank']) if choices else None
  pts[str(m)]=dict(candidate=win['candidate'] if win else 'input',verified_s=win['elapsed'] if win else 0,missing=win['missing'] if win else original['missing'],done=win['done'] if win else 0,critical_done=win['critical_done'] if win else 0,errors=win['errors'] if win else original['errors'],board=win['sha'] if win else sha(pcb(base/'input')),carried=elapsed<60*m)
 protected=all((work/'input'/k).exists() and sha(work/'input'/k)==h for k,h in v['files'].items())
 result=dict(**ident,closed=events[-1]['when'],state='interrupted',elapsed=elapsed,agent_elapsed=exit_event['elapsed'],thread=thread,turns=0,usage=None,items=calls,exit=exit_event['rc'],initial_intact=protected,submissions=len(keys),eligible=len(verified),points=pts,recovered=stamp(),recovery_script=sha(ROOT/'recover.py'))
 manifest={f.relative_to(d).as_posix():sha(f) for f in d.rglob('*') if f.is_file() and f.suffix!='.kicad_prl'}
 print(sid,elapsed,len(keys),len(verified),protected,flush=True)
 return d,result,manifest
if __name__=='__main__':
 assert frozen()==read(ROOT/'freeze.json')['files']
 rows=[repair(v) for v in read(ROOT/'index.json') if v['id'] in ['K06','K15','K22','K23']]
 assert len(rows)==4
 if 'seal' in sys.argv:
  log=[]
  for d,result,manifest in rows:
   put(d/'manifest.json',manifest);result['manifest']=sha(d/'manifest.json')
   put(d/'sealed.json',result)
   log.append({k:v for k,v in result.items() if k in ['id','start','closed','elapsed','agent_elapsed','recovered','recovery_script','exit','initial_intact','manifest','state']})
  put(ROOT/'recovery.json',log)
