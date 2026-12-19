from collections import defaultdict
from math import *
import sys
def sharp(fn):
 ends=defaultdict(list);lines=[]
 for s in open(fn):
  n,z,x,y,a,b,*w=map(float,s.split())
  if z==3:continue
  lines.append((int(n),int(z),x,y,a,b))
  ends[int(n),int(z),x,y].append((a-x,b-y))
  ends[int(n),int(z),a,b].append((x-a,y-b))
 for (n,z,x,y),L in ends.items():
  if len(L)!=2:continue
  a,b=L[0];c,d=L[1]
  if a*c+b*d>=-0.000001: print(n,z,x,y,[(round(u,2),round(v,2))for u,v in L])
if __name__=='__main__':sharp(sys.argv[1])
