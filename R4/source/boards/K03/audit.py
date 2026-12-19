from pcb import *
import hashlib
def readjson(p):return json.loads(p.read_text(encoding='utf8'))
def report(log,s):
 print(s);print(s,file=log)
def issues(j):
 return collections.Counter((v['severity'],v['type']) for v in j['violations'])
with open('audit.log','w',encoding='utf8') as log:
 base=readjson(Path('base.json'))
 report(log,f"base: {len(base['unconnected_items'])} open, {issues(base)}")
 for p in sorted(Path('submit').glob('*.kicad_pcb')):
  board=p.read_text(encoding='utf8')
  assert board.startswith(data.rstrip()[:-1])
  suffix=board[len(data.rstrip()[:-1]):]
  n=suffix.count('(segment ')
  assert not suffix.count('(via ') and suffix.count('(zone')==2
  j=readjson(Path('feedback',p.stem+'.json'))
  assert j['eligible'] and j['missing']==0 and not j['errors'] and j['loose']==0
  digest=hashlib.sha256(p.read_bytes()).hexdigest()
  dr=readjson(Path('feedback',p.stem+'.drc.json'))
  assert issues(dr)==issues(base) and not dr['unconnected_items']
  tracks=re.findall(r'\(segment \(start (\S+) ([^ )]+)\) \(end (\S+) ([^ )]+)\) \(width ([^ )]+)\) \(layer "(\w).Cu"\) \(net "([^"]+)"\)',suffix)
  assert len(tracks)==n
  widths=collections.Counter();bad=0;length=0
  for x,y,u,v,w,l,name in tracks:
   dx,dy=abs(float(x)-float(u)),abs(float(y)-float(v))
   length+=math.hypot(dx,dy)
   if min(dx,dy,abs(dx-dy))>1e-6:bad+=1
   widths[float(w)]+=math.hypot(dx,dy)
   if name=='VCC':assert float(w)==.8
  assert abs(length-j['rank'][-2])<.001
  report(log,f"{p.stem}: {j['elapsed']:.2f}s, {j['done']}/{j['targets']} nets, {j['critical_done']}/{j['critical']} critical, no new DRC issues, 0 vias, 0 loose, {length:.4f} mm, {n} segments, {j['rank'][-1]} bends, {bad} non-45-degree segments, SHA-256 {digest}")
  report(log,str({w:round(widths[w],2) for w in sorted(widths)}))
 assert bad==0
