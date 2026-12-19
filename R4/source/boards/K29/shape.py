from collections import Counter
import sys
for file in sys.argv[1:]:
 p=[s.split() for s in open('pads')]
 def grid(x,y):
  return round((float(x)-44.7228)/(2.54/12)+50)+2016*round((float(y)-370.1184)/(2.54/12)+1650)
 pads={grid(row[1],row[2]) for row in p}
 turn=Counter()
 deg=Counter()
 for l in open(file):
  a,b,t,*pts=map(int,l.split())
  if not pts:continue
  deg[pts[0]]+=1;deg[pts[-1]]+=1
  last=-1
  for u,v in zip(pts,pts[1:]):
   deg[u]+=0
   if abs(v-u)>2017:last=-1;continue
   d=[1,2017,2016,2015,-1,-2017,-2016,-2015].index(v-u)
   if last!=-1 and last!=d:turn[min(abs(d-last),8-abs(d-last))]+=1
   last=d
  for u in pts[1:-1]:deg[u]+=2
 print(file,turn,'loose grid',sum(d==1 and u%(2016*1710) not in pads for u,d in deg.items()))

