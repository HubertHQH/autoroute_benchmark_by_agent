from rails import *
from collections import defaultdict
def sqdist(x,y,t):
 n,l,a,b,u,v,w=t
 dx=u-a;dy=v-b
 f=max(0,min(1,((x-a)*dx+(y-b)*dy)/(dx*dx+dy*dy+1e-16)))
 return hypot(x-a-f*dx,y-b-f*dy)
def clean(routes):
 kept=defaultdict(list)
 total=0
 for t in sorted(routes,key=lambda t:(t[-1],hypot(t[2]-t[4],t[3]-t[5])),reverse=True):
  n,l,x,y,u,v,w=t
  if l>=0 and any(max(sqdist(x,y,q),sqdist(u,v,q))<=(q[-1]-w)/2+.000002 for q in kept[n,l]):
   total+=1
   continue
  kept[n,l].append(t)
 print('removed',total)
 return [r for arr in kept.values() for r in arr]
if __name__=='__main__':
 routes=clean(json.load(open('finaltestrt.json')))
 writeboard('final',routes,range(len(routes)),power())
