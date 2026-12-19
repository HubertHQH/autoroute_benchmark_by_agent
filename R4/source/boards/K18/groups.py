from collections import defaultdict,Counter
from math import hypot
import heapq,sys
def summary(file,detail=False):
 lines=[a.split() for a in open(file)]
 for n in (5,459,66,224,273,460,461,463,465,602,641):
  dist={};h=[];adj=defaultdict(list);pads={};vias=[]
  def at(x,y,l):return (round((float(x)-.036328)*10),round((float(y)+.002843)*10),int(l))
  def put(p,d,q):
   if p not in dist or dist[p][0]>d:dist[p]=d,q;heapq.heappush(h,(d,p,q))
  for t in lines:
   if int(t[0])!=n:continue
   x,y=t[2:4];l=int(t[1]);a=at(x,y,l)
   if l<0:
    for j in range(2):put(at(x,y,j),0,a)
    vias.append(a)
   else:
    b=at(*t[4:6],l);d=hypot(a[0]-b[0],a[1]-b[1])/10
    adj[a].append((b,d));adj[b].append((a,d))
  for s in open('pads.txt'):
   t=s.split()
   if int(t[0])!=n:continue
   a=at(*t[3:5],int(t[11])//2);pads[a]=t[1]+'-'+t[2]
   if float(t[9]):
    for l in range(2):put(at(*t[3:5],l),0,a)
  while h:
   d,p,q=heapq.heappop(h)
   for r,v in adj[p]:put(r,d+v,q)
  vals=sorted((dist[p][0],ref,dist[p][1]) for p,ref in pads.items() if p in dist)
  groups=Counter(q for d,r,q in vals)
  print(n,'vias',len(vias),'avg',round(sum(d for d,r,q in vals)/len(vals),2),'max',round(vals[-1][0],2),'over 5mm',sum(d>5 for d,r,q in vals),'max group',max(groups.values()),'missing',len(pads)-len(vals))
  if detail:print(' '.join(f'{r}:{d:.1f}' for d,r,q in vals if d>5))
if __name__=='__main__':summary(sys.argv[1],len(sys.argv)>2)
