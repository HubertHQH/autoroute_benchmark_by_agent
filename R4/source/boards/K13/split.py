from collections import defaultdict
from pathlib import Path
import sys,math
src=Path('routes'+sys.argv[1]+'.txt')
points=defaultdict(set);parts=[]
for line in src.read_text().splitlines():
 n,z,x,y,u,v,w=line.split()
 x,y,u,v=[round(float(a)*20) for a in (x,y,u,v)]
 parts.append((n,z,x,y,u,v,w))
 for l in ('0','1','2','3') if z=='-1' else (z,):
  points[n,l].add((x,y));points[n,l].add((u,v))
def co(x):return ('%.2f'%(x*.05)).rstrip('0').rstrip('.')
unique={}
for n,z,x,y,u,v,w in parts:
 dp=[(x,y)];dx=u-x;dy=v-y
 if dx or dy:
  for a,b in points[n,z]:
   if (a-x)*dy==(b-y)*dx and 0<(a-x)*dx+(b-y)*dy<dx*dx+dy*dy:dp.append((a,b))
  dp.sort(key=lambda ab:abs(x-ab[0])+abs(y-ab[1]))
 dp.append((u,v))
 for a,b in zip(dp,dp[1:]):
  key=(n,z,min(a,b),max(a,b))
  if key in unique and float(unique[key][-1])>=float(w):continue
  unique[key]=(n,z,*map(co,(*a,*b)),w)
s=''.join(' '.join(row)+'\n' for row in unique.values())
Path('routes'+sys.argv[2]+'.txt').write_text(s)
Path('routes.txt').write_text(s)
print('segments and vias',len(parts),'to',len(unique))
