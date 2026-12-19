from collections import Counter,defaultdict
import math,sys
def bends(src):
 links=defaultdict(list)
 vias=set()
 for line in open(src):
  a=line.split()
  if a[1]=='-1':vias.add(tuple(a[2:4]));continue
  u,v=tuple(a[2:4]),tuple(a[4:6])
  links[a[0],a[1],u].append(v)
  links[a[0],a[1],v].append(u)
 stats=Counter()
 short=[]
 for (n,l,p),neighbors in links.items():
  if len(neighbors)!=2 or p in vias:continue
  a,b=neighbors
  dx,dy=float(a[0])-float(p[0]),float(a[1])-float(p[1])
  ux,uy=float(b[0])-float(p[0]),float(b[1])-float(p[1])
  angle=round(math.degrees(math.atan2(abs(dx*uy-ux*dy),dx*ux+dy*uy)))
  stats[angle]+=1
  if angle<=90:short.append((int(n),p,angle))
 print(stats)
 print(Counter(n for n,p,k in short).most_common(20))
if __name__=='__main__':bends(sys.argv[1])
