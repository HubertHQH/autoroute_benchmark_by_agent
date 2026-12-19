import json,sys,collections,math
D=collections.defaultdict
lines=D(list)
for l in open(sys.argv[1]):
 n,z,x,y,a,b=map(int,l.split());lines[n].append((z,x,y,a,b))
o=open(sys.argv[2],'w')
pads=D(list)
for line in open('pins'):
 n,x,y,w,h,l,r,d=map(float,line.split())
 if n>0:pads[int(n)].append((int(x*10+.5),int(y*10+.5),int(l)))
def emit(n,edge):
 print(n,*edge,file=o)
for n,S in lines.items():
 if n in (119,203) or len(pads[n])<3:
  for e in S:emit(n,e)
  continue
 parent={}
 def root(k):
  while k in parent:
   if parent[k] in parent:parent[k]=parent[parent[k]]
   k=parent[k]
  return k
 def combine(a,b):
  a=root(a);b=root(b)
  if a==b:return False
  parent[b]=a;return True
 g=D(set)
 terms=set()
 vias=[]
 for x,y,l in pads[n]:
  for z in [0,1,3] if l==3 else [l-1]:
   terms.add((z,x,y))
   if l==3:combine((0,x,y),(z,x,y))
 for z,x,y,a,b in S:
  if z==2:vias.append((x,y));continue
  p=z,x,y
  dx=(a>x)-(a<x);dy=(b>y)-(b<y)
  for i in range(max(abs(a-x),abs(b-y))):
   x+=dx;y+=dy;t=z,x,y
   if combine(p,t):g[p].add(t);g[t].add(p)
   p=t
 for x,y in vias:
  points=[(z,x,y) for z in (0,1,3) if (z,x,y) in g]
  if len({root(p)for p in points})>1:
   emit(n,(2,x,y,0,0))
   terms.update(points)
   for t in points[1:]:combine(points[0],t)
 assert len({root(p)for p in terms})==1,n
 leaves=[p for p in g if len(g[p])==1 and p not in terms]
 for p in leaves:
  if len(g[p])==1:
   t=g[p].pop();g[t].remove(p)
   if t not in terms and len(g[t])==1:leaves.append(t)
 ends=set(terms)
 for p,ns in g.items():
  if len(ns)!=2:ends.add(p);continue
  s,t=ns
  if s[1]+t[1]!=2*p[1] or s[2]+t[2]!=2*p[2]:ends.add(p)
 for p in sorted(ends):
  for t in sorted(g[p]):
   u=p
   while t not in ends:
    u,t=t,next(v for v in g[t] if v!=u)
   if p<t:emit(n,(*p,*t[1:]))
o.close()
