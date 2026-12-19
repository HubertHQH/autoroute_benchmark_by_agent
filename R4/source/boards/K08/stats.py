from board import *
import math
names={p[0]:p[1] for p in P}
stats=collections.defaultdict(lambda:[0,0,0,0])
for line in open(sys.argv[1]+'.txt'):
 n,l,x,y,u,v,w,*_=line.split()
 d=math.dist((float(x),float(y)),(float(u),float(v)))
 for k in [int(n),0]:
  stats[k][0]+=l=='v'
  stats[k][1]+=d
  stats[k][2]+=l!='v'
  if l=='In2':stats[k][3]+=d
for n,r in sorted(stats.items(),key=lambda d:-d[1][0]):
 if n and r[0]<1 and r[1]<40:continue
 print(n,names[n],*(round(q,1) for q in r))
