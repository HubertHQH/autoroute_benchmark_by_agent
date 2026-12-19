"""Offline numerical audit for the final file; no writes to input, submit, or feedback."""
import json,math,hashlib,collections,re
from pathlib import Path
def load(p):return json.loads(Path(p).read_text(encoding='utf8'))
root=Path('submit')
boards=sorted(root.glob('*.kicad_pcb'))
original=next(Path('input').glob('*.kicad_pcb')).read_text(encoding='utf8').rstrip()[:-1].rstrip()
print('file   elapsed  missing done critical loose vias length_mm bends')
for p in boards:
 d=load('feedback/'+p.stem+'.json')
 assert d['candidate']==p.stem
 assert p.read_text(encoding='utf8').startswith(original+'\n')
 assert d['eligible'] and not d['new_errors'] and not d['track_errors']
 print(p.stem, '%9.2f'%d['elapsed'],d['missing'],d['done'],d['critical_done'],d['loose'],*d['rank'][-3:])
p=boards[-1]
assert d['missing']==d['loose']==0
print('Local file SHA256',hashlib.sha256(p.read_bytes()).hexdigest())
assert p.read_bytes()==Path('test.kicad_pcb').read_bytes()
def errors(d):
 return collections.Counter((v['type'],tuple(sorted(tuple(i['pos'].values()) for i in v['items']))) for v in d['violations'] if v['severity']=='error')
base=load('base.json');dr=load('feedback/'+p.stem+'.drc.json')
assert errors(base)==errors(dr)
print('Original errors by location',errors(dr))
print('New warning categories',collections.Counter(v['type'] for v in dr['violations'])-collections.Counter(v['type'] for v in base['violations']))
s=p.read_text(encoding='utf8')[len(original):]
stats=collections.defaultdict(collections.Counter)
for x,y,u,v,w,l,n in re.findall(r'\(segment \(start ([\d.]+) ([\d.]+)\) \(end ([\d.]+) ([\d.]+)\) \(width ([\d.]+)\) \(layer (\S+)\) \(net (\d+)\)\)',s):
 a,b=abs(float(x)-float(u)),abs(float(y)-float(v))
 assert min(a,b,abs(a-b))<1e-6 and max(a,b)>0
 stats[int(n)][float(w)]+=math.hypot(a,b)
vias=[(int(n),float(x),float(y)) for x,y,n in re.findall(r'\(via \(at ([\d.]+) ([\d.]+)\).*?\(net (\d+)\)\)',s)]
assert len(vias)==d['rank'][-3]
assert abs(sum(sum(c.values()) for c in stats.values())-d['rank'][-2])<.001
print('counts',s.count('(segment '),len(vias),s.count('(zone '))
nm=load('names.json')
for n in [1,2,3,4,191,192,130,117,118,275,276,124,125,120,121]:
 print(n,nm[str(n)],'total mm',round(sum(stats[n].values()),4),'vias',sum(v[0]==n for v in vias), 'width to length', {k:round(v,4)for k,v in stats[n].items()})
for line in open('pads'):
 n,l,x,y,w,h,r,d,angle,ref=line.split()
 if l=='15':continue
 x,y,w,h,r=map(float,[x,y,w,h,r])
 for z,u,v in vias:
  if z!=int(n):continue
  if math.hypot(max(abs(u-x)-w/2+r,0),max(abs(v-y)-h/2+r,0))<=r:print('Via in SMD pad',ref,n,u,v)
