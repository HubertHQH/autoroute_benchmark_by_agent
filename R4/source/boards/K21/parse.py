from pathlib import Path
from collections import Counter,defaultdict
import math,re,json
src=Path('input/main_board.kicad_pcb').read_text(encoding='utf8')
nets={int(n):s.strip('"') for n,s in re.findall(r'^  \(net (\d+) (.*)\)',src,re.M)}
layers="1_top 2_gnd 3_inner 4_gnd 5_pwr 6_inner 7_gnd 8_bot".split()
pads=[]
for m in src.split('\n  (module ')[1:]:
 ref=re.search(r'fp_text reference (\S+)',m)[1]
 def at(m):
  x,y,a,*_=list(map(float,re.search(r'\(at ([^)]+)',m)[1].split()))+[0]
  assert a%90==0,a
  return x,y,a
 x,y,a=at(m)
 for p in m.split('\n    (pad ')[1:]:
  p=p.split('\n    (')[0].split('\n  )')[0]
  num,typ,shape=p.split()[:3]
  u,v,b=at(p)
  w,h=map(float,re.search(r'\(size ([^)]+)',p)[1].split())
  if b%180:w,h=h,w
  t=math.radians(a)
  X=round(x+u*math.cos(t)+v*math.sin(t),6)
  Y=round(y+v*math.cos(t)-u*math.sin(t),6)
  n=int((re.search(r'\(net (\d+)',p) or ['',0])[1])
  dr=float((re.search(r'\(drill ([\d.]+)',p) or ['',0])[1])
  l=8 if 'thru' in typ else 0 if '1_top' in p else 7
  c=float((re.search(r'\(clearance ([\d.]+)',p) or ['',.127])[1])
  r=min(w,h)/2 if shape!='rect' else 0
  pads.append((n,X,Y,l,w/2-r,h/2-r,r,dr/2,c,ref+'.'+num))
by=defaultdict(list)
for i,p in enumerate(pads):by[p[0]].append(i)
if __name__=='__main__':
 print(len(pads),len(by))
 for n,ids in sorted(by.items(),key=lambda p:-len(p[1]))[:40]:
  print(n,nets[n],len(ids),Counter(pads[i][3] for i in ids))
 print(Counter((p[4:7]) for p in pads).most_common(22))
 print(Counter(p[-1].split('.')[0] for p in pads).most_common(24))
 with open('pads.txt','w') as f:
  for p in pads:print(*p,file=f)
 with open('nets.txt','w') as f:
  for n in by:print(n,nets[n],len(by[n]),*(pads[i][-1] for i in by[n]),file=f)
