from parse import *
import sys
for nm in sys.argv[1:]:
 data=defaultdict(list)
 for line in Path(nm+'.txt').read_text().splitlines():
  if not line or line[0]=='#':continue
  n,x,y,l,u,v,z,w=map(float,line.split())
  data[int(n)].append((x,y,int(l),u,v,int(z)))
 def report(n):
  a=data[n]
  L=sum(math.hypot(x-u,y-v) for x,y,l,u,v,z in a)
  vias=sum(l!=z for x,y,l,u,v,z in a)
  print(n,nets[n],round(L,2),vias,Counter(l for x,y,l,u,v,z in a if z==l))
 for n in [4,5,6,7,151,152,153,154,405,408,409,410,411,412,413,366,423,424,425,426,429,432,397,310,368]+[i for i in by if i not in range(408,414) and (nets[i].endswith(('DM','DP','_P','_M')) or 'D_P' in nets[i])]:report(n)
 for n in [408,409,410,411,412,413]:
  print(n,[(pads[i][-1],pads[i][1:4]) for i in by[n]])
  print(*data[n])
