from pairs import *
from hashlib import sha256
import csv,io
def digest(x):return sha256(x).hexdigest()
def get(p):return json.loads(Path(p).read_text(encoding='utf8'))
def err(d):return sorted((v['type'],sorted(i['uuid'] for i in v['items'])) for v in d['violations'] if v['severity']=='error')
def report():
 base=get('base.json')
 src=Path('input/glasgow.kicad_pcb').read_bytes()
 ix=src.rfind(b'(embedded_fonts')
 print('Input SHA256',digest(src))
 print('Baseline errors',err(base))
 print('id seconds missing done critical loose vias length bends')
 data=[]
 for p in sorted(Path('submit').glob('*.kicad_pcb')):
  s=p.read_bytes()
  assert s.startswith(src[:ix]) and s.endswith(src[ix:])
  parts=s[ix:len(s)-len(src)+ix].splitlines()
  assert all(x.startswith((b'(segment ',b'(via ',b'(zone ')) for x in parts)
  d=get('feedback/'+p.stem+'.json')
  assert d['candidate']==p.stem
  assert sum(x.startswith(b'(via ') for x in parts)==d['rank'][5]
  assert d['eligible'] and d['new_errors']=={} and not d['track_errors']
  if p.stem=='018':
   drc=get('feedback/018.drc.json')
   assert not drc['unconnected_items'] and err(drc)==err(base)
   assert sum(x.startswith(b'(zone ') for x in parts)==2
   print('Tracks',sum(x.startswith(b'(segment ') for x in parts))
  data.append(d)
  print(p.stem,round(d['elapsed'],1),d['missing'],d['done'],d['critical_done'],d['loose'],*d['rank'][5:])
 for t in [300,900,1800,3600]:
  print(t,min((d for d in data if d['elapsed']<=t),key=lambda d:d['rank'])['candidate'])
 out=Path('submit/018.kicad_pcb')
 print('Final SHA256',digest(out.read_bytes()))
 print('Final error objects',err(drc))
 print('Final warnings',collections.Counter(v['type'] for v in drc['violations'] if v['severity']=='warning'))
 board('tun4w')
 assert Path('glasgow.kicad_pcb').read_bytes()==out.read_bytes()
 print('Rebuild matches.')
 a=list(read('tun4'))
 bynet={n:ps for n,ps,hs in a}
 with open('pair_lengths.csv','w',encoding='utf8',newline='') as f:
  w=csv.writer(f);w.writerow(['negative','positive','negative_mm','positive_mm','absolute_skew_mm'])
  for n in [*range(105,137,2),422]:
   l,r=[metric(bynet[j])[0]for j in (n,n+1)]
   print(N[n],round(l,4),round(r,4),round(abs(l-r),4))
   w.writerow([N[n],N[n+1],round(l,5),round(r,5),round(abs(l-r),5)])
if __name__=='__main__':report()
