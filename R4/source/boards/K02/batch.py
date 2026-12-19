import subprocess,sys,time,re
from pathlib import Path
t=time.monotonic()
p=Path(sys.argv[1])
p.mkdir(exist_ok=True)
with (p/'stats.log').open('w') as f:
 for seed in range(int(sys.argv[2])):
  bend=[470,700,940,1100][seed%4]
  with (p/f'{seed}.log').open('w') as log:
   res=subprocess.run(['router.exe',str(seed),str(bend)],stdout=log,stderr=subprocess.PIPE)
   err=res.stderr.decode()
   log.write(err)
  m=re.search(r'failed (\d+) length (\S+) segments (\d+)',err)
  if not m:print(err);break
  fail,length,segs=m.groups()
  Path('tracks.txt').replace(p/f'{seed}.txt')
  print(float(length)+.36*int(segs)+1000*int(fail),seed,bend,length,segs,round(time.monotonic()-t,2),file=f,flush=True)
