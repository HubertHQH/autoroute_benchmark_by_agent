from parse import *
import sys
for name in sys.argv[1:]:
 vip=[];count=0;L=0;V=0;length=Counter()
 for line in Path(name+'.txt').read_text().splitlines():
  if line.startswith('#'):continue
  n,x,y,l,u,v,z,w=map(float,line.split())
  if z!=l:
   V+=1
   for i in by[n]:
    p=pads[i]
    if math.hypot(max(abs(x-p[1])-p[4],0),max(abs(y-p[2])-p[5],0))-p[6]<.2:vip.append(p[-1])
  else:
   count+=1;L+=math.hypot(u-x,v-y);length[int(n)]+=math.hypot(u-x,v-y)
 print(name,count,V,round(L),vip)
