from pathlib import Path
from collections import Counter,defaultdict
import json,math,hashlib,re
from board import txt
def report(name):
 return json.loads(Path(name).read_text(encoding='utf-8'))
def warnings(rep):
 return Counter((v['type'],v['severity'],v['description'],tuple(i['uuid'] for i in v['items'])) for v in rep['violations'])
base=report('baseline/drc.json')
print('Original:',len(base['unconnected_items']),'unconnected;',len(base['violations']),'violations')
for f in sorted(Path('submit').glob('*.kicad_pcb')):
 verdict=report('feedback/'+f.stem+'.json')
 drc=report('feedback/'+f.stem+'.drc.json')
 src=['test1','test2_30','test3','test4d0.55'][int(f.stem)-1]
 assert f.read_bytes()==(Path(src)/'complex_hierarchy.kicad_pcb').read_bytes()
 print('local sha256',hashlib.sha256(f.read_bytes()).hexdigest())
 assert verdict['eligible'] and not verdict['missing'] and not verdict['errors']
 assert warnings(drc)==warnings(base)
 assert not drc['unconnected_items']
 board=f.read_text(encoding='utf8')
 assert board.startswith(txt.rsplit('(embedded_fonts no)',1)[0])
 assert board.count('(zone ')==2 and '(via ' not in board
 print(f.name,verdict['rank'],'local copy, input prefix, DRC, warning identity verified')
tracks=[]
for a,b,w,l,n in re.findall(r'\(segment \(start ([^()]+)\) \(end ([^()]+)\) \(width ([^()]+)\) \(layer "([FB]).Cu"\) \(net (\d+)\)',board):
 tracks.append((int(n),l,float(w),complex(*map(float,a.split())),complex(*map(float,b.split()))))
assert len(tracks)==127
pads=[]
for line in Path('pads.txt').read_text().splitlines():
 n,ref,x,y,w,h,r,u,v,d,*_=line.split()
 pads.append((int(n),ref,complex(float(x),float(y)),float(w)/2-float(r),float(h)/2-float(r),float(r),complex(float(u),float(v)),float(d)/2))
def dp(p,a,b):
 return abs(p-a-(b-a)*max(0,min(1,((p-a)/(b-a)).real))) if b!=a else abs(p-a)
def ds(a,b,c,d):
 if a!=b and c!=d and ((c-a)/(b-a)).imag*((d-a)/(b-a)).imag<0 and ((a-c)/(d-c)).imag*((b-c)/(d-c)).imag<0:return 0
 return min(dp(a,c,d),dp(b,c,d),dp(c,a,b),dp(d,a,b))
def rect(a,b,p,x,y,r):
 def end(v):
  return math.hypot(max(0,abs((p-v).real)-x),max(0,abs((p-v).imag)-y))
 t=[p+complex(u*x,v*y) for u,v in ((1,1),(1,-1),(-1,-1),(-1,1),(1,1))]
 return min(end(a),end(b),*(ds(a,b,c,d) for c,d in zip(t,t[1:])))-r
points=Counter()
clear=defaultdict(list)
for j,(n,l,w,a,b) in enumerate(tracks):
 points.update(((n,l,a),(n,l,b)))
 for m,ref,c,x,y,r,u,dr in pads:
  if m!=n:
   gap=rect(a,b,c,x,y,r)-w/2
   clear['HT to pad' if 12 in (m,n) else 'other to pad'].append((gap,j,n,ref))
 for k,(m,z,v,c,d) in enumerate(tracks[:j]):
  if m!=n and z==l:
   gap=ds(a,b,c,d)-(w+v)/2
   clear['HT to track' if 12 in (m,n) else 'other to track'].append((gap,j,n,k,m))
overlap=[]
for (n,l,v),count in points.items():
 if count==1:
  overlap.append(max((dr-abs(u-v),ref) for m,ref,c,x,y,r,u,dr in pads if n==m))
print('Endpoint degree counts',Counter(points.values()),'min drill overlap',min(overlap))
assert min(overlap)[0]>=.06999
for key,val in clear.items():
 print(key,min(val))
 assert min(val)[0]>=.30
print('Widths and layers',Counter((w,l) for n,l,w,a,b in tracks))
print('Length',sum(abs(a-b) for n,l,w,a,b in tracks))
