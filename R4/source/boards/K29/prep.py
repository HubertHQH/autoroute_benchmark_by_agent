import re,math,json,collections
from pathlib import Path
src=Path("input/amiga2000.kicad_pcb").read_text(encoding='utf8')
names=dict((int(n),name) for n,name in re.findall(r'^  \(net (\d+) "(.*)"\)',src,re.M))
power=[n['pattern'] for n in json.load(open('input/amiga2000.kicad_pro'))['net_settings']['netclass_patterns'] if n['netclass']!='Default']
p=[]
for fp in src.split('\n  (footprint ')[1:]:
 x,y,*r=map(float,re.search(r'\n    \(at ([^)]+)',fp)[1].split())
 a=math.radians(-(r or [0])[0])
 ref=re.search(r'fp_text reference "([^"]+)',fp)[1]
 for pad in fp.split('\n    (pad ')[1:]:
  pad=pad.split('\n    (')[0].split('\n  )')[0]
  dx,dy,*r=map(float,re.search(r'\(at ([^)]+)',pad)[1].split())
  X=x+dx*math.cos(a)-dy*math.sin(a)
  Y=y+dy*math.cos(a)+dx*math.sin(a)
  w,h=map(float,re.search(r'\(size ([^)]+)',pad)[1].split())
  if (r or [0])[0]%180: w,h=h,w
  t=pad.split()[2]
  if t=='custom': h=1.5
  n=int((re.search(r'\(net (\d+)',pad) or [0,0])[1])
  p.append((n,round(X,6),round(Y,6),w,h,int(t not in ('circle','oval')),int(t=='custom'),int(names[n] in power),ref,pad.split()[0]))
with open('pads','w') as f:
 for row in p: print(*row,file=f)
print(len(p),collections.Counter(t[0] for t in p).most_common(30),sum(max(v-1,0) for n,v in collections.Counter(t[0] for t in p).items() if n))

