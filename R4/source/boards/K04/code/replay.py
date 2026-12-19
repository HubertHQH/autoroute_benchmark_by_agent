"""From the project working directory, replay the selected run inside a new local folder.
Usage: python code/replay.py [--build]
The standard invocation uses local binaries from runs. --build invokes MSVC.
This only runs local tests and never submits a candidate.
"""
from pathlib import Path
import os,sys,shutil,subprocess,time
root=Path.cwd()
trial=root/'replay'
serial=1
while trial.exists():
 serial+=1
 trial=root/('replay'+str(serial))
assert trial.resolve().parent==root and not trial.exists()
trial.mkdir()
for f in (root/'code').iterdir():
 if f.suffix in ['.py','.bat','.cpp']:shutil.copy(f,trial/f.name)
(trial/'input').mkdir()
for ext in ('pcb','pro'):
 f=Path('input')/('interf_u.kicad_'+ext)
 shutil.copy(f,trial/f)
binaries=['guided','improve','focus','relax','manual','alt','smooth','tap','ground']
start=time.monotonic()
def call(cmd,env=None):
 with open(trial/'run.log','a',encoding='utf8') as f:
  print(round(time.monotonic()-start,2),cmd,file=f,flush=True)
  subprocess.run(cmd,cwd=trial,stdout=f,stderr=f,env=env,check=True)
def run(name,*args,extra=None):
 call([str(trial/(name+'.exe')),*map(str,args)],env=None if extra is None else dict(os.environ,**extra))
if '--build' in sys.argv:
 for b in binaries:call(['cmd.exe','/c','build.bat',b+'.cpp'])
else:
 for b in binaries:shutil.copy(root/'runs'/(b+'.exe'),trial/(b+'.exe'))
call([sys.executable,'extract.py'])
run('guided','h1_',990,10,27,14)
run('improve','h1_2','h1_g',27,5,18)
run('focus','h1_g4','ft0',87,20,50,0,0)
run('relax','ft0','k_',132,5,24,0)
run('manual','k_4','man3',3121,6180,2195,2198,1199)
run('alt','man3','m1',2139,1159,1083,1162,1140,3091,1170,extra={'ALT15':'yes'})
call([sys.executable,'edit2.py'])
run('smooth','got','sm0',65,5,27,0)
call([sys.executable,'-c',"from reconnect import reconnect; reconnect('sm0','tmpA',{125:(233,219)})"])
run('alt','tmpA','v233_186_3',3067,125,186)
run('tap','v233_186_3','tap1',25)
call([sys.executable,'finish.py','tap1','checked1'])
call([sys.executable,'finalboard.py','checked1','release'])
import json
report=json.loads((trial/'release.json').read_text(encoding='utf8'))
assert not report['unconnected_items'] and not any(v['severity']=='error' for v in report['violations'])
assert (trial/'release').read_bytes()==(root/'release').read_bytes()
print('Identical route geometry; regenerated UUIDs. Seconds',round(time.monotonic()-start,2))
