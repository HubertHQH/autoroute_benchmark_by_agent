from emit import *
from heapq import heappop,heappush
def measure(a):
 for n in [1,2]:
  edges=collections.defaultdict(list)
  via=[]
  for m,x,y,X,Y,w,l in a:
   if m!=n:continue
   if l=='V':via+=[(x,y,k)for k in ['F.Cu','B.Cu']]
   else:
    d=math.hypot(x-X,y-Y)
    steps=round(max(abs(X-x),abs(Y-y))*10)
    p=(x,y,l)
    for i in range(1,steps+1):
     q=(round(x+(X-x)*i/steps,1),round(y+(Y-y)*i/steps,1),l)
     edges[p].append((d/steps,q))
     edges[q].append((d/steps,p))
     p=q
  for p in P:
   if p[0]==n and p[5]!='*.Cu':
    g=round(p[1],1),round(p[2],1),p[5]
    for u in list(edges):
     if u[2]==p[5] and abs(u[0]-p[1])<=p[3]/2+.05 and abs(u[1]-p[2])<=p[4]/2+.05:
      edges[u].append((math.dist(u[:2],g[:2]),g))
      edges[g].append((math.dist(u[:2],g[:2]),u))
   if p[0]==n and p[5]=='*.Cu':
    for l in ['F.Cu','B.Cu']:via.append((round(p[1],1),round(p[2],1),l))
  h=[];dist={}
  for p in via:heappush(h,(0,p))
  while h:
   d,p=heappop(h)
   if p in dist:continue
   dist[p]=d
   for w,q in edges[p]:heappush(h,(w+d,q))
  lengths=[]
  for p in P:
   if p[0]!=n or p[5]=='*.Cu':continue
   g=(round(p[1],1),round(p[2],1),p[5])
   z=min([d+math.dist(g[:2],q[:2])for q,d in dist.items() if q[-1]==g[-1] and abs(q[0]-p[1])<=p[3]/2 and abs(q[1]-p[2])<=p[4]/2]+[999])
   lengths.append((round(z,2),p[8],g))
  print(n,'vias',sum(j[0]==n and j[6]=='V' for j in a),'approx route from pad center to plane via max',sorted(lengths,reverse=True)[:7])
if __name__=='__main__':measure(read(sys.argv[1]+'.txt'))
