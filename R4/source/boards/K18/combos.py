import subprocess,time,random
from metrics import analyze
from pathlib import Path
p=['ck3.txt','y1opt2.txt','y2opt2.txt','y3opt2.txt','y4opt2.txt','mopt1.txt','y1opt1.txt','y2opt1.txt','y3opt1.txt','y4opt1.txt','mfull.txt','y1full.txt','y2full.txt','y3full.txt','y4full.txt']
random.seed(74)
for i in range(8):
 random.shuffle(p)
 name='mix'+str(i+2)
 with open(name+'.run','w') as log:
  rc=subprocess.run(['combo.exe',name,str([890,1060,2000,1570][i%4]),str([29,40,26,21][i%4]),*p],stdout=log,stderr=subprocess.STDOUT)
 if rc.returncode!=0:continue
 d=analyze(name+'ok.txt')
 with open('combinations.log','a') as f:print(name,sum(v[0] for v in d.values()),round(sum(v[1] for v in d.values()),2),sum(v[2] for v in d.values()),d[5][0],d[459][0],file=f)
