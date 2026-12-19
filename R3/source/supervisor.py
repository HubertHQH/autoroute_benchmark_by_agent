import subprocess,sys,os,concurrent.futures,platform,json,time,traceback,datetime,hashlib
from pathlib import Path
R=Path(__file__).resolve().parent
def load(p):return json.loads(p.read_text(encoding='utf8'))
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def now():return datetime.datetime.now().astimezone().isoformat()
def commit(p,obj):
 tmp=p.with_suffix('.pending')
 tmp.write_text(json.dumps(obj,ensure_ascii=False,indent=1),encoding='utf8')
 assert not p.exists()
 tmp.replace(p)
def frozen():
 return {p.relative_to(R).as_posix():sha(p) for p in sorted([p for p in (R/'engine').iterdir() if p.is_file() and p.suffix!='.obj']+[R/'index.json',R/'supervisor.py',R/'prep_cases.py',R/'PROTOCOL.md'])}
def case(x):
 d=R/'cases'/x['case'];ledger=R/'ledger'/x['case'];ledger.mkdir(exist_ok=True)
 if (ledger/'sealed.json').exists():return
 assert load(R/'freeze.json')['files']==frozen()
 assert {p.name:sha(p) for p in (d/'source').iterdir()}==x['hashes']
 if not (ledger/'launch.json').exists():
  started=now()
  with (d/'process.log').open('wb') as f:
   child=subprocess.Popen([sys.executable,'-IB','-u',R/'engine/worker.py'],cwd=d,stdout=f,stderr=f,creationflags=subprocess.CREATE_NO_WINDOW)
   commit(ledger/'launch.json',dict(started=started,pid=child.pid,source=x['hashes'],protocol=sha(R/'freeze.json')))
   try:rc=child.wait(timeout=3620)
   except subprocess.TimeoutExpired:
    child.kill();child.wait();rc=-1
  commit(ledger/'exit.json',dict(when=now(),code=rc))
 elif not (ledger/'exit.json').exists():raise RuntimeError('worker status unknown; never rerun a started case')
 rows=[json.loads(l) for l in (d/'events.jsonl').read_text(encoding='utf8').splitlines()]
 assert rows[0]['type']=='start' and rows[0]['source']==x['hashes']
 assert all(u['elapsed']<=v['elapsed'] for u,v in zip(rows,rows[1:]))
 baseline=next((u for u in rows if u['type']=='baseline'),None)
 terminal=rows[-1]
 candidates=[u for u in rows if u['type']=='verified' and u['elapsed']<=3600]
 for u in candidates:
  p,=(d/u['trial']/'pcb').glob('*.kicad_pcb')
  assert sha(p)==u['sha'] and sha(p.with_suffix('.kicad_pro'))==baseline['project']
  for q in (d/'source').glob('*.kicad_dru'):assert sha(p.parent/q.name)==sha(q)
 points={}
 for minute in (5,15,30,60):
  t=minute*60
  choices=[u for u in candidates if u['elapsed']<=t and u['rank'][0]<baseline['missing']]
  win=min(choices,key=lambda u:u['rank']) if choices else None
  m=baseline['missing'] if baseline else None
  missing=win['rank'][0] if win else m
  points[str(minute)]=dict(trial=win['trial'] if win else 'input',elapsed=win['elapsed'] if win else 0,carried=terminal['elapsed']<t,missing=missing,done=win['done'] if win else 0,critical_done=win['critical_done'] if win else 0,cc=1-missing/m if m else 0,nc=win['done']/baseline['targets'] if win and baseline['targets'] else 0,full=missing==0,clean=bool(win and not missing and not win['errors']),sha=win['sha'] if win else x['hashes'][next(k for k in x['hashes'] if k.endswith('.kicad_pcb'))])
 manifest={p.relative_to(d).as_posix():sha(p) for p in sorted(d.rglob('*')) if p.is_file() and p.suffix not in ['.lck','.kicad_prl']}
 commit(ledger/'manifest.json',manifest)
 commit(ledger/'sealed.json',dict(completed=now(),manifest=sha(ledger/'manifest.json'),transcript=sha(d/'events.jsonl'),status=terminal.get('reason',terminal['type']),elapsed=terminal['elapsed'],baseline=baseline,verified=len(candidates),failed=sum(u['type']=='failed' for u in rows),checkpoints=points))
 print(now(),'sealed',x['case'],terminal['type'],round(terminal['elapsed'],1),flush=True)
def main():
 if sys.argv[1]=='freeze':
  assert not list((R/'cases').glob('*/events.jsonl'))
  kit=Path(r'C:\Program Files\KiCad\10.0dsh\bin')
  commit(R/'freeze.json',dict(time=now(),model='gpt-6.3-astra',effort='high',python=sys.version,os=platform.platform(),cpu='Intel Core i5-13500H',logical_cores=os.cpu_count(),ram_bytes=16876888064,kicad=subprocess.check_output([kit/'kicad-cli.exe','version'],text=True).strip(),binaries={str(p):sha(p) for p in [Path(sys.executable),kit/'python.exe',kit/'kicad-cli.exe']},files=frozen()))
  print(sha(R/'freeze.json'));return
 assert sys.argv[1]=='run' and load(R/'freeze.json')['files']==frozen()
 items=load(R/'index.json')
 with concurrent.futures.ThreadPoolExecutor(4) as pool:
  futures=[pool.submit(case,x) for x in items]
  for f in concurrent.futures.as_completed(futures):
   try:f.result()
   except Exception:traceback.print_exc()
 assert load(R/'freeze.json')['files']==frozen()
 records={x['case']:sha(R/'ledger'/x['case']/'sealed.json') for x in items}
 commit(R/'CLOSED.json',dict(when=now(),freeze=sha(R/'freeze.json'),seals=records))
 print('CLOSED',now(),flush=True)
if __name__=='__main__':main()
