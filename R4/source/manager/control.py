from judge import *
import concurrent.futures as cf,threading,traceback,re,ctypes,queue
from ctypes import wintypes as wt
def frozen():
 files=[ROOT/'index.json',ROOT/'PROMPT.txt',ROOT/'PROTOCOL.md']+sorted((ROOT/'manager').glob('*.py'))
 return {p.relative_to(ROOT).as_posix():sha(p) for p in files}
def verify(v):
 a=read(ROOT/'freeze.json')
 assert a['files']==frozen() and a['argv']==args()
 token=v['token'];d=ROOT/'evidence'/token;base=d/'base';work=ROOT/'agents'/token
 assert all(sha(base/k)==h for k,h in v['base'].items())
 assert all(sha(base/'input'/k)==sha(work/'input'/k)==h for k,h in v['files'].items())
 assert set(p.name for p in work.iterdir())=={'input','feedback','submit'}
 assert not list((work/'submit').iterdir()) and not list((work/'feedback').iterdir())
 return d,work
def freeze():
 assert not (ROOT/'freeze.json').exists()
 cmd=args()
 data=dict(when=stamp(),argv=cmd,files=frozen(),cli=subprocess.check_output([cmd[0],'--version'],text=True).strip(),kicad=subprocess.check_output([BIN/'kicad-cli.exe','version'],text=True).strip(),model='gpt-6.3-astra',reasoning='high',binaries={str(p):sha(Path(p)) for p in [cmd[0],BIN/'kicad-cli.exe',BIN/'python.exe',sys.executable]})
 assert len(read(ROOT/'index.json'))==30
 put(ROOT/'freeze.json',data)
 for v in read(ROOT/'index.json'):verify(v)
 print(sha(ROOT/'freeze.json'),flush=True)
def log(env,name,**kw):
 r=dict(type=name,elapsed=env['age'](),when=stamp(),**kw)
 with (env['d']/'events.jsonl').open('a',encoding='utf8') as f:
  f.write(json.dumps(r,ensure_ascii=False)+'\n');f.flush();os.fsync(f.fileno())
 return r
def post(p,data):
 for i in range(8):
  try:
   if p.is_symlink() or p.parent.is_symlink() or p.parent.is_junction():return
   put(p,data);return
  except PermissionError:time.sleep(.08)
def grade(base,sub,remain):
 try:return judge(base,sub,remain)
 except Exception as e:
  (sub/'issue.txt').write_text(traceback.format_exc(),encoding='utf8')
  return dict(eligible=False,reasons=[type(e).__name__+': check file, format, connectivity or time budget'])
def fresh(folder):
 return sorted([p for p in folder.glob('*.kicad_pcb') if re.fullmatch('[0-9]{3}',p.stem) and p.is_file() and not p.is_symlink()],key=lambda p:(p.stat().st_mtime_ns,p.name))
def launch(v):
 d,work=verify(v);base=d/'base';token=v['token'];feedback=work/'feedback'
 assert not (d/'started.json').exists()
 (d/'submissions').mkdir()
 src=work/'submit';start=time.monotonic()
 def age():return round(time.monotonic()-start,5)
 def remaining():return 3600-age()
 rec=dict(d=d,age=age)
 ident=dict(start=stamp(),id=v['id'],prompt=sha(ROOT/'PROMPT.txt'),freeze=sha(ROOT/'freeze.json'))
 put(d/'started.json',ident)
 log(rec,'start',**ident)
 print(ident['start'],v['id'],'started',flush=True)
 seen=set();pending=[];stable={};verified=[];running=None;nextclock=0;rc=None;ended=None
 post(feedback/'clock.json',dict(elapsed=0,remaining=3600,checkpoints=[300,900,1800,3600]))
 with (d/'stdout.jsonl').open('wb') as out,(d/'stderr.txt').open('wb') as err,cf.ThreadPoolExecutor(max_workers=1) as pool:
  p=subprocess.Popen(args(),cwd=work,stdin=subprocess.PIPE,stdout=out,stderr=err,env=env(),creationflags=subprocess.CREATE_NO_WINDOW)
  put(d/'pid.json',dict(pid=p.pid,when=stamp()))
  p.stdin.write((ROOT/'PROMPT.txt').read_bytes());p.stdin.close()
  try:
   while True:
    left=remaining()
    if left<=0:
     log(rec,'deadline');break
    if ended is None and p.poll() is not None:
     ended=age();rc=p.returncode;log(rec,'agent_exit',rc=rc)
    if age()>=nextclock:
     post(feedback/'clock.json',dict(elapsed=age(),remaining=round(left,2),checkpoints=[300,900,1800,3600],pending=len(pending)+int(running is not None)))
     nextclock=age()+2
    if not src.is_symlink() and not src.is_junction():
     try:entries=fresh(src)
     except OSError:entries=[]
     for entry in entries:
      key=entry.stem
      if key in seen:continue
      try:
       st=entry.stat();sig=(st.st_size,st.st_mtime_ns)
       if stable.get(key)!=sig:stable[key]=sig;continue
       sub=d/'submissions'/key;sub.mkdir(exist_ok=True)
       if not st.st_size or st.st_size>220*1024**2:
        seen.add(key);log(rec,'invalid_file',candidate=key);continue
       shutil.copyfile(entry,sub/'entry.kicad_pcb')
       if entry.stat().st_mtime_ns!=sig[1]:continue
       seen.add(key);pending.append(sub);log(rec,'entry',candidate=key,sha=sha(sub/'entry.kicad_pcb'))
      except OSError:continue
    if running is not None and running.done():
     result=running.result()
     result['eligible']=result['eligible'] and remaining()>=0
     record=log(rec,'verdict',candidate=current.name,**result)
     put(current/'result.json',record)
     if result['eligible'] and record['elapsed']<=3600:verified.append(record)
     if ended is None:
      try:
       if (current/'drc.json').is_file() and not feedback.is_symlink() and not feedback.is_junction():
        dest=feedback/(current.name+'.drc.json')
        if not dest.exists() and not dest.is_symlink():shutil.copyfile(current/'drc.json',dest)
       post(feedback/(current.name+'.json'),record)
      except OSError:pass
     running=None
    if pending and running is None and remaining()>0:
     current=pending.pop(0);running=pool.submit(grade,base,current,remaining)
    if ended is not None and age()-ended>=1.6 and not pending and running is None:break
    time.sleep(.4)
  finally:
   if p.poll() is None:
    subprocess.run(['taskkill.exe','/PID',str(p.pid),'/T','/F'],capture_output=True,creationflags=subprocess.CREATE_NO_WINDOW,timeout=20)
    if p.poll() is None:p.kill()
   rc=p.wait()
 elapsed=min(age(),3600)
 stream=[]
 for l in (d/'stdout.jsonl').read_text(encoding='utf8',errors='replace').splitlines():
  try:stream.append(json.loads(l))
  except ValueError:pass
 thread=next((e['thread_id'] for e in stream if e['type']=='thread.started'),None)
 usage=[x['usage'] for x in stream if x['type']=='turn.completed' and 'usage' in x]
 calls=Counter(x['item']['type'] for x in stream if x['type']=='item.completed')
 alerts=[str(x.get('message',x.get('error',''))) for x in stream if x['type'] in ('error','turn.failed')]
 state='timeout' if ended is None else ('completed' if rc==0 and usage else 'interrupted')
 original=read(base/'baseline.json')
 pts={}
 for m in [5,15,30,60]:
  choices=[x for x in verified if x['elapsed']<=60*m and x['missing']<original['missing']]
  win=min(choices,key=lambda x:x['rank']) if choices else None
  pts[str(m)]=dict(candidate=win['candidate'] if win else 'input',verified_s=win['elapsed'] if win else 0,missing=win['missing'] if win else original['missing'],done=win['done'] if win else 0,critical_done=win['critical_done'] if win else 0,errors=win['errors'] if win else original['errors'],board=win['sha'] if win else sha(pcb(base/'input')),carried=elapsed<60*m)
 protected=all((work/'input'/k).exists() and sha(work/'input'/k)==h for k,h in v['files'].items())
 result=dict(**ident,closed=stamp(),state=state,elapsed=elapsed,agent_elapsed=ended if ended else 3600,thread=thread,turns=len(usage),usage=usage[-1] if usage else None,items=calls,exit=rc,initial_intact=protected,submissions=len(seen),eligible=len(verified),points=pts)
 log(rec,'seal',state=state)
 manifest={f.relative_to(d).as_posix():sha(f) for f in d.rglob('*') if f.is_file() and f.suffix!='.kicad_prl'}
 put(d/'manifest.json',manifest);result['manifest']=sha(d/'manifest.json')
 put(d/'sealed.json',result)
 print(stamp(),v['id'],state,round(elapsed),len(seen),flush=True)
 if state=='interrupted' and (not calls['command_execution'] or re.search('usage limit|quota|rate.limit|too many requests|insufficient|limit reached',str(alerts),re.I)):
  put(ROOT/('HOLD_'+token+'.json'),dict(board=v['id'],message=str(alerts)[-450:]))
def main():
 items=read(ROOT/'index.json')
 assert frozen()==read(ROOT/'freeze.json')['files']
 assert all(sha(Path(p))==h for p,h in read(ROOT/'freeze.json')['binaries'].items())
 tasks=queue.Queue()
 for v in items:
  d=ROOT/'evidence'/v['token']
  if not (d/'started.json').exists():tasks.put(v)
 def lane():
  while not list(ROOT.glob('HOLD_*.json')):
   try:v=tasks.get_nowait()
   except queue.Empty:return
   try:launch(v)
   except Exception:
    traceback.print_exc();put(ROOT/('HOLD_'+v['token']+'.json'),dict(board=v['id'],message='controller error'));return
 with cf.ThreadPoolExecutor(max_workers=4) as pool:
  jobs=[pool.submit(lane) for _ in range(4)]
  for f in jobs:f.result()
 if any(not (ROOT/'evidence'/v['token']/'sealed.json').exists() for v in items):return
 assert frozen()==read(ROOT/'freeze.json')['files']
 assert not (ROOT/'CLOSED.json').exists()
 put(ROOT/'CLOSED.json',dict(time=stamp(),freeze=sha(ROOT/'freeze.json'),seals={v['id']:sha(ROOT/'evidence'/v['token']/'sealed.json') for v in items}))
 print('CLOSED',stamp(),flush=True)
if __name__=='__main__':
 if sys.argv[1]=='freeze':freeze()
 elif sys.argv[1]=='run':main()
