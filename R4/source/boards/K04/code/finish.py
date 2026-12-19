from plane import *
from statr import stats
def grid(i):
 return 76327+(i%480)*254,30480+((i//480)%420)*254,i//201600
def readpaths(src):
 for row in open(src+'.paths'):
  i,n,a,b,l,*p=map(int,row.split())
  yield i,n,a,b,[grid(j) for j in p]
def segments(src,keep=None):
 graph=collections.defaultdict(set)
 fixed=set()
 for i,n,a,b,p in readpaths(src):
  if n==100 and keep is not None and i not in keep:continue
  for q in (p[0],p[-1]):
   if q[1]==132842 and any(pads[j][2]>134 and abs(pads[j][1]*1000-q[0])<2 for j in [a,b]):
    t=(q[0],135150,q[2]);graph[n,q].add(t);graph[n,t].add(q)
   else:fixed.add((n,q))
  for q,t in zip(p,p[1:]):graph[n,q].add(t);graph[n,t].add(q)
 def corner(n,q):
  g=graph[n,q]
  if len(g)!=2 or (n,q) in fixed:return True
  a,b=g
  return any(i+j!=2*k for i,j,k in zip(a,b,q))
 result=[]
 for n,q in graph:
  if not corner(n,q):continue
  for t in graph[n,q]:
   prev=q;u=t
   while not corner(n,u):
    prev,u=u,next(x for x in graph[n,u] if x!=prev)
   if u<=q:continue
   z=q[2] if q[2]==u[2] else 2
   result.append([n,z,q[0]/1000,q[1]/1000,u[0]/1000,u[1]/1000,.35 if n in (100,101) else .2])
 return result
def distance(x,y,a,b,c,d):
 u=c-a;v=d-b
 t=max(0,min(1,((x-a)*u+(y-b)*v)/(u*u+v*v))) if u or v else 0
 return math.hypot(x-a-u*t,y-b-v*t)
def widen(lines):
 for line in lines:
  n,z,a,b,c,d,w=line
  if n not in (100,101) or z==2:continue
  limit=.7 if max(b,d)>130 or (n==101 and min(a,c)<90) else .55
  for m,k,x,y,t,u,r in lines:
   if m==n or k not in (2,z):continue
   if min(a,c)>max(x,t)+1.4 or max(a,c)<min(x,t)-1.4 or min(b,d)>max(y,u)+1.4 or max(b,d)<min(y,u)-1.4:continue
   dist=min(distance(x,y,a,b,c,d),distance(t,u,a,b,c,d),distance(a,b,x,y,t,u),distance(c,d,x,y,t,u))
   limit=min(limit,2*(dist-.263)-(.9 if k==2 else r))
  for m,x,y,t,u,r,k,ref in pads:
   if m==n or k not in (2,z):continue
   if x<min(a,c)-t/2-1 or x>max(a,c)+t/2+1 or y<min(b,d)-u/2-1 or y>max(b,d)+u/2+1:continue
   if r==t/2==u/2:dist=distance(x,y,a,b,c,d)-r
   else:
    count=int(math.hypot(c-a,d-b)*20)+1
    dist=min(math.hypot(max(0,abs(x-a-(c-a)*j/count)-t/2+r),max(0,abs(y-b-(d-b)*j/count)-u/2+r))-r for j in range(count+1))
   limit=min(limit,2*(dist-.263))
  line[-1]=max([w]+[v for v in [.4,.45,.5,.6,.7] if v<=limit])
def dump(lines,dst):
 with open(dst,'w') as f:
  for l in lines: print(*l,file=f)
def optimize(src,dst,minimum=.36):
 lines=segments(src)
 widen(lines)
 dump(lines,dst)
 sizes={tuple(l[:-1]):l[-1] for l in lines}
 with open(dst+'.components','w') as f:subprocess.run(['.\\ground.exe',dst,str(minimum)],check=True,stdout=f)
 groups={int(a):int(b) for a,b in (r.split() for r in open(dst+'.components'))}
 print('conservative ground components',len(set(groups.values())))
 retain=set()
 for i,n,a,b,p in readpaths(src):
  if n!=100:continue
  if a not in groups or b not in groups:retain.add(i);continue
  if groups[a]!=groups[b]:
   retain.add(i)
   groups={j:groups[a] if u==groups[b] else u for j,u in groups.items()}
 print('kept ground connections',len(retain))
 lines=segments(src,retain)
 for l in lines:l[-1]=sizes.get(tuple(l[:-1]),l[-1])
 print('VCC',collections.Counter(l[-1] for l in lines if l[0]==101))
 dump(lines,dst);stats(dst)
if __name__=='__main__':
 src,dst=sys.argv[1:3]
 optimize(src,dst,*map(float,sys.argv[3:]))
 writeboard(dst,ground(gap=.265,minimum=.24))
 drc(dst)
