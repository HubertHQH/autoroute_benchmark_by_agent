from fine import *
from itertools import combinations
def endpoints(l):return (l[1:3],l[4:6])
def on(p,l):return point(*p,*axis(l))<.00001
def intersection(l,t):
 if sd(axis(l),axis(t))>.00001:return []
 a,b,c,d=axis(l);x,y,u,v=axis(t)
 m=(d-b)*(u-x)-(c-a)*(v-y)
 if abs(m)<1e-7:return [p for p in endpoints(l)+endpoints(t) if on(p,l) and on(p,t)]
 h=((y-b)*(u-x)-(x-a)*(v-y))/m
 return [(round(a+(c-a)*h,6),round(b+(d-b)*h,6))]
def split(lines,stops):
 pts={l:set(endpoints(l))|{p for p in stops if on(p,l)} for l in lines}
 for l,t in combinations(lines,2):
  for p in intersection(l,t):pts[l].add(p);pts[t].add(p)
 edges={}
 for l,pl in pts.items():
  n,x,y,z,u,v,w,a,b=l
  for e in chain(n,a,b,w,sorted(pl),z):
   key=endpoints(e)
   if key not in edges or e[6]>edges[key][6]:edges[key]=e
 return list(edges.values())
def forest(lines,stops):
 parent={}
 def root(u):
  if u not in parent:parent[u]=u
  if u!=parent[u]:parent[u]=root(parent[u])
  return parent[u]
 adj=collections.defaultdict(set)
 for l in sorted(lines,key=length):
  a,b=endpoints(l);i=root(a);j=root(b)
  if i==j:continue
  parent[i]=j
  adj[a].add(l);adj[b].add(l)
 def delete(l):
  for p in endpoints(l):adj[p].remove(l)
 while True:
  dels=[next(iter(s)) for p,s in adj.items() if len(s)==1 and p not in stops]
  if not dels:break
  for l in set(dels):delete(l)
 stops=stops|{k for k,v in adj.items() if len(v)!=2};chains=[]
 for p0,ls in list(adj.items()):
  if p0 not in stops and len(ls)==2:continue
  while ls:
   p=p0;res=[];ps=[p]
   while adj[p]:
    l=min(adj[p])
    q,r=endpoints(l)
    p=r if p==q else q
    ps.append(p);res.append(l)
    branching=len(adj[p])!=2 or p in stops
    delete(l)
    if branching:break
   chains.append((ps,res))
 return chains
def opts(B,ps,ls,strict=False):
 n,x,y,z,u,v,w,a,b=ls[0]
 # Dynamic programming on runs between branch points.
 val=[(0,[])]
 for i in range(1,len(ps)):
  l=ls[i-1]
  paths=[(val[-1][0]+length(l)+.42,val[-1][1]+[l])]
  for j in range(i-2,max(-1,i-10),-1):
   widths={ls[k][6] for k in range(j,i)}
   if len(widths)!=1:continue
   for form in forms(*ps[j],*ps[i]):
    new=chain(n,a,b,l[6],form,z)
    cost=val[j][0]+ll(new)+.42*len(new)
    if cost>=min(c for c,p in paths)-.0001:continue
    if all(B.allowed(t) for t in new):paths.append((cost,val[j][1]+new))
  val.append(min(paths))
 p=val[-1][1]
 return p
def reduce(B):
 groups=collections.defaultdict(list)
 for l in B.lines:
  if l[0] in range(6,18) or l[0] in (28,32,52,53,140,141,142,143,160) or l[3]==2:continue
  groups[l[0],l[3]].append(l)
 for (n,z),lines in groups.items():
  vias={t[1:3] for t in B.lines if t[0]==n and t[3]==2}
  new=split(lines,vias)
  terminals=set(vias)
  ps=[p for p in pads if p[0]==n and p[3] in (z,2)]
  for l in new:
   for q in endpoints(l):
    if any(padDist(p,*q)<-.02 for p in ps):terminals.add(q)
  result=[]
  for path,ls in forest(new,terminals):
   result+=opts(B,path,ls)
  B.replace(lines,result)
def padtrim(B):
 for l in list(B.lines):
  n,x,y,z,u,v,w,a,b=l
  if n in range(6,18) or n in (32,28) or z==2:continue
  if length(l)>.47:continue
  if any(p[0]==n and p[3] in (z,2) and max(padDist(p,x,y),padDist(p,u,v))<-.052 for p in pads):
   B.remove(l)
if __name__=='__main__':
 B=Board('009.txt');reduce(B);padtrim(B);B.save('trim.txt')
