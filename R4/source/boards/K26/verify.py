"""Collect experiment results, check that original board prefix is unmodified, tabulate lengths."""
from pathlib import Path
from collections import defaultdict,Counter
from math import hypot
import re,json,hashlib,csv,statistics
def getdata(p, original):
 buf=p.read_bytes()
 assert buf.startswith(original)
 nets={int(i):s for i,s in re.findall(r'^  \(net (\d+) "(.*)"\)',original[:150000].decode('utf-8',errors='ignore'),flags=re.M)}
 data=defaultdict(lambda:[0.,0,0,0,99.,0.])
 via=Counter()
 for line in buf[len(original):].decode().splitlines():
  if line.startswith('  (segment '):
   n=int(line.split('(net ')[1].split(')')[0])
   x,y,X,Y,w=map(float,re.findall(r'-?[0-9]+(?:\.[0-9]+)?',line)[:5])
   d=data[n];d[0]+=hypot(X-x,Y-y);d[1]+=1;d[4]=min(d[4],w);d[5]=max(d[5],w)
  elif line.startswith('  (via '):
   n=int(line.split('(net ')[1].split(')')[0]);blind='via blind' in line
   data[n][2+int(blind)]+=1;via[blind]+=1
 total=sum(x[0] for x in data.values())
 print(p.name,'through',via[False],'blind',via[True],'length',round(total,3))
 return data,nets,via,total,hashlib.sha256(buf).hexdigest()
def writepairs(tag,data,nets):
 byname={nets[i]:d for i,d in data.items()}
 with open(tag+'-nets.csv','w',encoding='utf-8-sig',newline='') as f:
  w=csv.writer(f);w.writerow(['Net','XY_mm','Segments','Through','Blind','MinWidth_mm','MaxWidth_mm'])
  for n,d in sorted(data.items()):
   w.writerow([nets[n],round(d[0],4),*d[1:4],d[4] if d[1] else '',d[5] if d[1] else ''])
 with open(tag+'-pairs.csv','w',encoding='utf-8-sig',newline='') as f:
  w=csv.writer(f);w.writerow(['Pair','P_XY_mm','N_XY_mm','AbsDifference_mm','P_Vias','N_Vias'])
  deltas=[]
  for n,a in sorted(byname.items()):
   if n.endswith('_P') and n[:-1]+'N' in byname:
    b=byname[n[:-1]+'N']
    vals=[a[0],b[0],abs(a[0]-b[0])]
    w.writerow([n[:-2],*[round(x,4) for x in vals],sum(a[2:4]),sum(b[2:4])])
    deltas.append((vals[-1],n))
  print('pair count',len(deltas),'largest',sorted(deltas,reverse=True)[:3])
def main():
 original=next(Path('input').glob('*pcb')).read_bytes().rstrip()[:-1]
 verdicts=[]
 with open('results.csv','w',encoding='utf-8-sig',newline='') as f:
  wr=csv.writer(f);wr.writerow(['ID','verified_s','eligible','missing','nets','critical','loose','through','blind','XY_mm','new_errors','local_sha256','verdict_sha'])
  for p in sorted(Path('submit').glob('*.kicad_pcb')):
   result=Path('feedback',p.stem+'.json')
   data,nets,via,total,h=getdata(p,original)
   if not result.exists():continue
   r=json.loads(result.read_bytes())
   # Record local file hash separately from the verdict identifier.
   assert sum(via.values())==r['rank'][5] and abs(total-r['rank'][6])<0.001
   wr.writerow([p.stem,round(r['elapsed'],3),r['eligible'],r['missing'],r['done'],r['critical_done'],r['loose'],via[False],via[True],round(total,4),r['new_errors'],h,r['sha']])
   if r['eligible']:
    verdicts.append(r)
    if not r['missing']:writepairs(p.stem,data,nets)
 for limit in [300,900,1800,3600]:
  q=min((r for r in verdicts if r['elapsed']<=limit),key=lambda v:v['rank'])
  print(limit,q['candidate'],q['rank'])
if __name__=='__main__':main()

