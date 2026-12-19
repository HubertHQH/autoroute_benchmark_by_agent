"""Supplementary audit of pre-refill PCB submissions against input. Does not change scores."""
from aggregate import *
from hashlib import sha256
pattern=re.compile(rb'"(?:[^"\\]|\\.)*"|\(([a-zA-Z_][a-zA-Z0-9_]*)?|\)')
def objects(b):
 depth=0;counts=collections.Counter();end=0
 for m in pattern.finditer(b):
  if m[0].startswith(b'('):
   if not depth:
    assert not b[end:m.start()].strip()
    counts[m[1].decode()]+=1
   depth+=1
  elif m[0]==b')':
   depth-=1;assert depth>=0
   if depth==0:end=m.end()
 assert depth==0 and not b[end:].strip()
 assert set(counts)<={'segment','via','arc','zone'},counts
 return dict(counts)
def audit(v):
 d=ROOT/'evidence'/v['token'];s=read(d/'sealed.json')
 original=pcb(d/'base/input').read_bytes().replace(b'\r',b'').rstrip()[:-1].rstrip()
 cache={};out=[]
 for k,p in s['points'].items():
  key=p['candidate']
  if key=='input':
   out.append(dict(board=v['id'],minutes=k,candidate=key,preserved=True,objects='{}',entry_sha=None));continue
  if key not in cache:
   f=d/'submissions'/key/'entry.kicad_pcb';b=f.read_bytes().replace(b'\r',b'').rstrip()[:-1].rstrip()
   if b.startswith(original):extra=b[len(original):]
   else:
    pos=next(i for i,(x,y) in enumerate(zip(original,b)) if x!=y)
    a=original.rfind(b'(',0,pos+1)
    suffix=original[a:]
    q=b.rfind(suffix)
    assert q>=a and b.startswith(original[:a]),(v['id'],k,a,q)
    extra=b[a:q]+b[q+len(suffix):]
   cache[key]=dict(preserved=True,objects=json.dumps(objects(extra)),entry_sha=sha(f))
  out.append(dict(board=v['id'],minutes=k,candidate=key,**cache[key]))
 return out
if __name__=='__main__':
 rows=[]
 for v in sorted(read(ROOT/'index.json'),key=lambda x:x['id']):rows.extend(audit(v))
 assert len(rows)==120
 csvout(pub/'structure.csv',rows)
 print('Structural check OK',len(rows),'rows',len(set(r['entry_sha'] for r in rows if r['entry_sha'])),'unique submissions')
