from extract import *
from collections import defaultdict
import sys
def stats(file):
 data=defaultdict(lambda:[0,0,0])
 for row in open(file):
  n,z,a,b,c,d,w=map(float,row.split())
  n=int(n)
  data[n][0]+=math.hypot(a-c,b-d)
  data[n][1]+=z==2
  data[n][2]+=z<2
 totals=[0,0,0,0]
 rows=[]
 for n,(dist,vias,segs) in data.items():
  p=nets[n][:]
  tree=[p.pop(0)]
  cost=0
  while p:
   delta,b=min((math.dist(pads[i][1:3],pads[j][1:3]),j) for i in tree for j in p)
   cost+=delta;tree.append(b);p.remove(b)
  rows.append((dist-cost,n,names[n],round(dist,1),round(cost,1),vias,segs))
  totals=[x+y for x,y in zip(totals,[cost,dist,vias,segs])]
 print(file, totals)
 return sorted(rows,reverse=True)
if __name__=='__main__':
 for file in sys.argv[1:]:
  rows=stats(file)
  for a,*r in rows[:25]:print(round(a,1),*r)
