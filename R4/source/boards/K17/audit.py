from pathlib import Path
import json,hashlib,csv,math
from length import *
root=Path('.')
def verify():
 src=Path('input/ButterStick.kicad_pcb').read_text(encoding='utf8').rstrip()[:-1]
 best=None
 with open('submission_log.csv','w',encoding='utf-8',newline='') as f:
  writer=csv.writer(f);writer.writerow(['id','validated_s','eligible','missing','done','critical_done','loose','vias','mm','bends','new_errors','file_sha256','prefix_ok'])
  for p in sorted(Path('submit').glob('*.kicad_pcb')):
   match=Path('feedback',p.stem+'.json')
   if not match.exists(): print('pending',p);continue
   r=json.loads(match.read_text(encoding='utf-8'))
   sha=hashlib.sha256(p.read_bytes()).hexdigest()
   prefix=p.read_text(encoding='utf8').startswith(src)
   assert prefix
   lens=0; nv=0
   for line in open('paths'+p.stem):
    n,i,j,z,*w=map(int,line.split());lens+=dist(i,j);nv+=z<0
   assert nv==r['rank'][-3] and abs(lens-r['rank'][-2])<.001,(p,nv,lens)
   row=[p.stem,round(r['elapsed'],2),r['eligible'],r['missing'],r['done'],r['critical_done'],r['loose'],*r['rank'][-3:],r['new_errors'],sha,prefix]
   writer.writerow(row)
   if r['eligible'] and (best is None or best['rank']>r['rank']):best=r
 print('best',best['candidate'],best['rank'])
def diff():
 levels=[0,1.545,.275,1.27,.6066667]
 S=1601*981
 actual=Counter();via=Counter()
 for l in open('paths012'):
  n,i,j,z,w=map(int,l.split())
  if z<0:via[n]+=1
  else:actual[n]+=dist(i,j)
 heights=Counter();k=Counter()
 for line in open('pair.snap'):
  n,a,b,h,w,*p=map(int,line.split())
  k[n]+=1
  for idx,i in enumerate(p):
   if i>=5*S and idx>0 and idx<len(p)-1:
    heights[n]+=abs(levels[p[idx-1]//S]-levels[p[idx+1]//S])
 rows=[]
 for a,s in names.items():
  if not s.endswith('_P'):continue
  b=next((n for n in names if names[n]==s[:-2]+'_N'),None)
  if not b or k[a]!=1 or k[b]!=1:continue
  x,y=actual[a]+heights[a],actual[b]+heights[b]
  rows.append((s[:-2],via[a],via[b],round(x,4),round(y,4),round(abs(x-y),4)))
 with open('pair_lengths.csv','w',encoding='utf-8',newline='') as f:
  w=csv.writer(f);w.writerow(['pair','vias_P','vias_N','path_P_mm','path_N_mm','difference_mm']);w.writerows(rows)
 print(len(rows),sum(row[-1] for row in rows)/len(rows),max(rows,key=lambda row:row[-1]))
verify();diff()
