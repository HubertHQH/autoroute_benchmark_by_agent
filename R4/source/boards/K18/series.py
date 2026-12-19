import subprocess,sys,time
from pathlib import Path
from metrics import analyze
for name,via,pc,seed in [('y1',785,310,135),('y2',880,275,751),('y3',695,295,563),('y4',655,265,127)]:
 with open(name+'.run','w') as log:
  def call(*args):subprocess.run([str(k) for k in args],stdout=log,stderr=subprocess.STDOUT,check=True,timeout=110)
  call('alt.exe',name,via,pc,seed)
  if not Path(name+'opt2.txt').exists():continue
  call('merge.exe',name+'opt2.txt',name+'p',1920)
  d=analyze(name+'pdone.txt')
  with open('results.log','a') as out:print(name,sum(v[0] for v in d.values()),round(sum(v[1] for v in d.values()),1),sum(v[2] for v in d.values()),file=out)
