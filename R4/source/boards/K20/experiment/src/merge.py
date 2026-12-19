from exact import *
from collections import defaultdict
from math import gcd,hypot
def combine(source,dest):
 d=defaultdict(list)
 centres=defaultdict(set)
 ends=defaultdict(set)
 output=[]
 def units(pt):return ' '.join(f'{z*1e-6:.6f}'.rstrip('0').rstrip('.') for z in pt)
 def point(s):return round(float(s)*1e6)
 size=0
 for l in Path(source).read_text().splitlines():
  n,x,y,a,u,v,b,w=l.split()
  p=point(x),point(y)
  if a!=b:
   centres[n].add(p)
   output.append(l)
   continue
  q=point(u),point(v)
  dx,dy=q[0]-p[0],q[1]-p[1]
  g=gcd(dx,dy)
  if not g:continue
  if dx<0 or dx==0 and dy<0:p,q=q,p;dx,dy=-dx,-dy
  dx//=g;dy//=g
  d[n,a,dx,dy,dy*p[0]-dx*p[1]].append((p,q,w))
  ends[n,a,p].add((dx,dy))
  ends[n,a,q].add((dx,dy))
  size+=hypot(dx,dy)*g
 total=0
 for (n,a,dx,dy,c),seq in d.items():
  nodes=set(p for s in seq for p in s[:2])
  nodes.update(p for p in centres[n] if dy*p[0]-dx*p[1]==c)
  nodes=sorted(nodes)
  parts=[]
  for p,q in zip(nodes,nodes[1:]):
   w=max((w for start,end,w in seq if start<=p and end>=q),default=None)
   if w is None:continue
   if parts and p==parts[-1][1] and parts[-1][2]==w and p not in centres[n] and len(ends[n,a,p])<=1:parts[-1][1]=q
   else:parts.append([p,q,w])
  for p,q,w in parts:
   output.append(f'{n} {units(p)} {a} {units(q)} {a} {w}')
   total+=hypot(q[0]-p[0],q[1]-p[1])
 Path(dest).write_text('\n'.join(output)+'\n')
 print('merged',round((size-total)/1e6,4),'mm, total',round(total/1e6,4),'objects',len(output))
if __name__=='__main__':
 source=sys.argv[1]
 combine(source+'.txt','merged.txt')
 validate('merged',sys.argv[2] if len(sys.argv)>2 else None)
