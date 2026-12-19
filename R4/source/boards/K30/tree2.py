from export2 import *
from heapq import heappush,heappop
geo=[list(map(float,s.split())) for s in open('geo.txt')]
plated={(int(n),grid(gx/5,gy/5)) for n,x,y,w,h,s,d,l,b,c,t,k,gx,gy,u,v in geo if d and n>2}
def tree(n,es):
 adj=collections.defaultdict(dict)
 terms=set()
 for a,b,pp in es:
  assert pp
  for i,r in ((a,pp[0]),(b,pp[-1])):
   p=r%S
   if geo[i][6]:
    for j in range(1,4):
     adj[p][p+S*j]=adj[p+S*j][p]=0
   else:assert r<S
   terms.add(p)
  for p,q in zip(pp,pp[1:]):
   if p//S!=q//S:
    r=p%S
    for j in range(1,4):
     adj[r][r+S*j]=adj[r+S*j][r]=0 if (n,r) in plated else 260
   else:adj[p][q]=adj[q][p]=10 if abs(p-q) in (1,W) else 14
 if len(terms)<2:return []
 start=min(terms)
 done=set([start]);todo=terms-done;result=[]
 while todo:
  heap=[(0,p,-1) for p in sorted(done)]
  prev={}
  while heap:
   d,p,u=heappop(heap)
   if p in prev:continue
   prev[p]=u
   if p in todo:break
   for q,w in adj[p].items():
    if q not in prev:heappush(heap,(d+w,q,p))
  assert p in todo
  todo.remove(p)
  while prev[p]>=0:
   q=prev[p]
   if adj[p][q]:result.append((p,q))
   done.add(p);p=q
 return result
def run(name):
 data=collections.defaultdict(list)
 for n,a,b,p in readpaths(name):data[n].append((a,b,p))
 lines=[]
 for n,es in data.items():
  vias=set();adj=collections.defaultdict(set);pins={};ts=set()
  for a,b,pp in es:
   if a<0:continue
   for i,r in ((a,pp[0]),(b,pp[-1])):
    if r>=0 and geo[i][11]==2:pins[r]=i
    ts.add(r)
  if n>2:routes=tree(n,es)
  else:routes=[(p,q) for a,b,pp in es for p,q in zip(pp,pp[1:])]
  for p,q in routes:
   if p//S!=q//S:vias.add(p%S)
   else:adj[p].add(q);adj[q].add(p)
  for r in sorted(vias):lines.append((n,-1,*xy(r),*xy(r)))
  ends=set()
  for r,i in pins.items():
   assert r in adj,(r,i,n)
   x,y=xy(r);u,v=geo[i][14:16]
   if i in (1216,2211):
    yy=round(y-abs(u-x),6)
    lines.append((n,0,u,v,u,yy));lines.append((n,0,u,yy,x,y));ends.add(r)
   elif math.dist((x,y),geo[i][1:3])>=.098:
    lines.append((n,0,x,y,u,v));ends.add(r)
  def endpoint(p,inc):
   return p in ends or p%S in vias or len(adj[p])!=2 or p+inc not in adj[p]
  for p,qs in adj.items():
   for q in qs:
    if p>=q or not endpoint(p,p-q):continue
    inc=q-p
    while not endpoint(q,inc):q+=inc
    lines.append((n,p//S,*xy(p),*xy(q)))
 with open(name+'.tree','w') as f:
  for t in lines:print(*t,file=f)
 print(len(lines),'vias',sum(t[1]<0 for t in lines),'length',round(sum(math.dist(t[2:4],t[4:6]) for t in lines),2))
if __name__=='__main__':run(sys.argv[1])
