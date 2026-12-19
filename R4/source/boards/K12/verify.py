from test import *
from hashlib import sha256
from collections import Counter
import heapq
def inspect():
 files=sorted(Path("submit").glob("*.kicad_pcb"))
 keys='c d n2 n3 n4 n5 n6 n9 n10 n13 t2 p8 w1 m3'.split()
 assert len(files)==len(keys)
 base=Counter(x['type'] for x in json.loads(Path('work/base.json').read_text(encoding='utf8'))['violations'] if x['severity']=='error')
 print('Board baseline errors',dict(base))
 results=[]
 for f,key in zip(files,keys):
  r=json.loads(Path('feedback',f.stem+'.json').read_text(encoding='utf8'))
  assert r['eligible'] and not r['new_errors'] and not r['track_errors']
  assert all(v<=base[k] for k,v in r['errors'].items())
  digest=sha256(f.read_bytes()).hexdigest()
  assert f.read_text(encoding='utf8').startswith(s.rstrip()[:-1])
  assert f.read_bytes()==Path('work',key+'.kicad_pcb').read_bytes()
  print(f.stem,key,r['elapsed'],r['rank'])
  results.append(r)
 for t in [300,900,1800,3600]:
  print(t,min((r for r in results if r['elapsed']<=t),key=lambda r:r['rank'])['candidate'])
 assert files[-1].read_text(encoding='utf8')==make('m3.tr')
 print('Local raw SHA256',digest,'Feedback sha field',r['sha'])
 tracks=collections.defaultdict(list);widened=0;length=0;vias=0
 for row in Path('m3.tr').read_text().splitlines():
  n,z,x,y,u,v,*w=map(float,row.split())
  if z<0:vias+=1
  else:
   length+=math.hypot(x-u,y-v)
   if w[0]>.127:widened+=math.hypot(x-u,y-v)
  tracks[int(n)].append((int(z),x,y,u,v))
 print('Vias',vias,'Total length',length,'Widened length',widened)
 def route(n,p1,p2):
  adj=collections.defaultdict(list)
  for z,x,y,u,v in tracks[n]:
   if z<0:
    for i in range(4):
     for j in range(4):adj[(i,x,y)].append(((j,x,y),0))
   else:
    a=(z,x,y);b=(z,u,v);d=math.dist(a,b)
    adj[a].append((b,d));adj[b].append((a,d))
  def closest(name):
   p=next(p for p in pads if p[0]==n and p[-1]==name)
   a=min((a for a in adj if (p[6]>>a[0])&1),key=lambda i:math.dist(i[1:],p[1:3]))
   assert math.dist(a[1:],p[1:3])<.1,(n,name,p,a)
   return a
  start=closest(p1);end=closest(p2);q=[(0,start)];seen=set()
  while q:
   d,a=heapq.heappop(q)
   if a==end:return d
   if a in seen:continue
   seen.add(a)
   for b,c in adj[a]:heapq.heappush(q,(d+c,b))
  raise ValueError((n,p1,p2))
 def log(name,a,b):
  print(name,round(a,6),round(b,6),'abs delta',round(abs(a-b),6))
 log('FTDI USB',route(98,'U6.8','R50.1')+route(139,'R50.2','US1.3'),route(99,'U6.9','R49.1')+route(138,'R49.2','US1.2'))
 for a,b in [('U1.D15','U1.E15'),('U1.E16','U1.F16')]:
  log('FPGA USB '+a+'/'+b,route(128,a,'R53.1')+route(148,'R53.2','US2.3'),route(147,b,'R52.1')+route(149,'R52.2','US2.2'))
 def span(n):
  p=[p[-1] for p in pads if p[0]==n];return route(n,*p)
 for i,name in enumerate(('D2','D1','D0','CLK')):
  k=i*2
  log('GPDI '+name,span(240+k)+span(241+k),span(232+k)+span(233+k))
if __name__=='__main__':
 import contextlib
 with open('verification.log','w') as f,contextlib.redirect_stdout(f):inspect()
 print(Path('verification.log').read_text())


