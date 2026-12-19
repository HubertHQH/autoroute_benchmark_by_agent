from supervisor import *
from collections import Counter
from shutil import copyfile
kit=Path(r'C:\Program Files\KiCad\10.0dsh\bin')
cli=kit/'kicad-cli.exe';py=kit/'python.exe'
def board(d):
 p,=d.glob('*.kicad_pcb')
 return p
def check():
 a=load(R/'CLOSED.json')
 assert a['freeze']==sha(R/'freeze.json')=='bae0bad88638c753aa3f195be94eb41f8a91059a49ef077a1e5a194c737f9ecd'
 assert frozen()==load(R/'freeze.json')['files']
 for v in load(R/'index.json'):
  c=v['case'];l=R/'ledger'/c;d=R/'cases'/c
  assert sha(l/'sealed.json')==a['seals'][c]
  assert sha(l/'manifest.json')==load(l/'sealed.json')['manifest']
  assert all(sha(d/k)==h for k,h in load(l/'manifest.json').items()),v['id']
  for k,h in v['hashes'].items():
   assert sha(R.parent/v['project']/('unrouted' if k.endswith('.kicad_pcb') else 'original')/k)==h
 print('sealed inputs and outputs verified',now(),flush=True)
def human(v):
 case=R/'cases'/v['case']
 d=R/'comparison'/v['id']
 if (d/'summary.json').exists():return
 dst=d/'pcb';dst.mkdir(exist_ok=True,parents=True)
 start=time.monotonic();s=now()
 src=board(R.parent/v['project']/'original');p=dst/src.name
 assert p.name==board(case/'base').name
 copyfile(src,p);original=sha(src);assert sha(p)==original
 for f in (case/'base').iterdir():
  if f.suffix in ('.kicad_pro','.kicad_dru'):copyfile(f,dst/f.name)
 proj=p.with_suffix('.kicad_pro');rule=sha(proj)
 assert rule==load(case/'rules.json')['project']
 mode='refill';why=''
 cmd=[cli,'pcb','drc','--format','json','--all-track-errors','-o',d/'drc.json']
 with (d/'drc.log').open('wb') as f:
  try:subprocess.run(cmd+['--refill-zones','--save-board',p],stdout=f,stderr=f,check=True,timeout=180)
  except (subprocess.TimeoutExpired,subprocess.CalledProcessError) as ex:
   mode='as-saved';why=type(ex).__name__
   copyfile(src,p);copyfile(board(case/'base').with_suffix('.kicad_pro'),proj)
   subprocess.run(cmd+[p],stdout=f,stderr=f,check=True,timeout=240)
 drct=time.monotonic()-start
 if sha(proj)!=rule:copyfile(board(case/'base').with_suffix('.kicad_pro'),proj)
 with (d/'measure.log').open('wb') as f:
  subprocess.run([py,'-IB','-u',R/'engine/io_board.py','score'],cwd=d,stdout=f,stderr=f,timeout=240,check=True)
 t=load(d/'pcb.stats.json');a=load(d/'drc.json');b=load(case/'input.stats.json')
 errs=Counter(x['type'] for x in a['violations'] if x['severity']=='error')
 assert sha(src)==original
 out=dict(start=s,done=now(),mode=mode,fallback=why,seconds=round(time.monotonic()-start,3),drc_seconds=round(drct,3),raw=original,project=rule,errors=errs,warnings=sum(x['severity']=='warning' for x in a['violations']),placement_match=all(b[x]==t[x] for x in ['placement','pinmap','layers']),cli_missing=len(a['unconnected_items']),missing=t['missing'],board=sha(p))
 commit(d/'summary.json',out)
 print(v['id'],out['mode'],out['placement_match'],out['missing'],out['seconds'],flush=True)
if __name__=='__main__':
 while not (R/'CLOSED.json').exists():time.sleep(10)
 check()
 with concurrent.futures.ThreadPoolExecutor(max_workers=2) as pool:
  jobs=[pool.submit(human,x) for x in sorted(load(R/'index.json'),key=lambda x:-board(R/'cases'/x['case']/'source').stat().st_size)]
  for job in concurrent.futures.as_completed(jobs):
   try:job.result()
   except Exception:traceback.print_exc()
 print('human verification ended',now(),flush=True)
