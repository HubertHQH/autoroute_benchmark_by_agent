from parse import *
import sys
from collections import defaultdict
def compact(src,dest):
 lines=[]
 vias=set()
 neighbors=defaultdict(set)
 seen=set()
 for line in Path(src+'.tr').read_text().splitlines():
  n,l,x,y,u,v,*w=line.split()
  x,y,u,v=(round((float(t)-o)*7.5) for t,o in zip((x,y,u,v),(138.48,87.8)*2))
  if l=='-1':
   if (x,y) not in vias:lines.append(line)
   vias.add((x,y));continue
  h=max(abs(u-x),abs(v-y))
  dx=(u-x)//h;dy=(v-y)//h
  for j in range(h):
   a=(n,l,x,y);b=(n,l,x+dx,y+dy)
   neighbors[a].add(b);neighbors[b].add(a)
   x+=dx;y+=dy
  assert (x,y)==(u,v)
 def stop(a):
  if a[2:] in vias or len(neighbors[a])!=2:return True
  b,c=neighbors[a]
  return b[2]+c[2]!=2*a[2] or b[3]+c[3]!=2*a[3]
 for a in neighbors:
  if not stop(a):continue
  for b in sorted(neighbors[a]):
   if (a,b) in seen: continue
   x,y=a,b
   while True:
    seen.add((x,y));seen.add((y,x))
    if stop(y):break
    x,y=y,next(iter(neighbors[y]-{x}))
   n,l,u,v=a
   lines.append(f'{n} {l} {138.48+u/7.5:.6f} {87.8+v/7.5:.6f} {138.48+y[2]/7.5:.6f} {87.8+y[3]/7.5:.6f}')
 assert len(seen)==sum(map(len,neighbors.values()))
 Path(dest+'.tr').write_text('\n'.join(lines)+'\n')
if __name__=='__main__':compact(*sys.argv[1:])
