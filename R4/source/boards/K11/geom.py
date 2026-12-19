from trim import *
def ang(q,p,r):
 return ((p[0]-q[0])*(r[0]-q[0])+(p[1]-q[1])*(r[1]-q[1]))/(math.dist(q,p)*math.dist(q,r)+1e-12)
def geometry(ls,centers):
 c=collections.defaultdict(list)
 for l in ls:
  p,q=endpoints(l);c[p].append(q);c[q].append(p)
 cost=ll(ls)+len(ls)*.15
 for a,b in c.items():
  if a in centers:continue
  for p,q in combinations(b,2):
   d=ang(a,p,q)
   if d>.5:cost+=2.
   elif d>-.5:cost+=.02 if len(b)>2 else .35
 return cost
def adjust(B):
 c=collections.defaultdict(list)
 v=set()
 for l in B.lines:
  if l[3]==2:v.add(l[1:3]);continue
  for p in endpoints(l):c[l[0],l[3],p].append(l)
 for (n,z,p),ls in c.items():
  if len(ls)!=3 or p in v or n in (28,52,53) or any(l not in B.lines for l in ls):continue
  if any(padDist(t,*p)<=0 for t in pads if t[0]==n):continue
  rem=[q for l in ls for q in endpoints(l) if q!=p]
  if len(set(rem))<3:continue
  best=geometry(ls,set(rem))
  sol=None
  for a in sorted(set([p]+rem)):
   for b in sorted(set(rem)):
    for form in forms(*a,*b):
     for r in form:
      r=tuple(round(i,6) for i in r)
      paths=[[]]
      for l,q in zip(ls,rem):
       paths=[old+chain(n,l[7],l[8],l[6],f,z) for old in paths for f in forms(*r,*q)]
      for new in paths:
       cost=geometry(new,set(rem))
       if cost>=best-.01 or ll(new)>ll(ls)+.15:continue
       if any(len(set(intersection(t,k)))>1 for t,k in combinations(new,2)):continue
       if not all(B.allowed(l) for l in new):continue
       best=cost;sol=new
  if sol:
   print(n,p,round(ll(ls)-ll(sol),3))
   B.replace(ls,sol)
if __name__=='__main__':
 B=Board('slid.txt');adjust(B);B.save('geom.txt')
