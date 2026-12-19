from junction import *
a=read('clean.txt')
def branch(n,x,y,X,Y,*path):
 global a
 j=next(j for j in a if j[:5]==(n,x,y,X,Y))
 seq=[*path,(X,Y)]
 news=[(n,*p,*q,j[5],j[6]) for p,q in zip(seq,seq[1:])]
 if not all(safe(t,a) for t in news):
  print("blocked",j)
  return
 a.remove(j)
 a+=news
branch(2,56.8,67.3,58.5,69,(58.2,67.3),(58.2,68.7))
branch(2,108.2,64.5,109.6,65.9,(109,64.5),(109,65.3))
branch(2,95.2,65.2,96,64.4,(95.3,65.2),(95.3,65.1))
branch(1,28.9,64.1,30.6,65.8,(29.1,64.1),(29.1,64.3))
branch(1,74.2,52.9,74.9,53.6,(74.7,52.9),(74.7,53.4))
branch(1,95.7,46.6,96,46.3,(95.7,46.3))
branch(1,76.2,47.8,75.5,48.5,(76.2,48),(76,48))
branch(1,76.2,56.5,76.2,58.1,(76.4,56.7),(76.2,56.9))
branch(111,98,49.5,98.7,50.2,(98,49.8),(98.3,49.8))
branch(22,61.4,71.9,66.7,77.2,(61.4,72.1),(61.6,72.1))
branch(185,57.2,57.1,52.2,62.1,(57.2,57.4),(56.9,57.4))
branch(9,38.4,45.6,40.4,43.6,(38.5,45.6),(38.5,45.5))
branch(13,36.6,54.5,35.1,54.5,(35.85,53.75))
branch(11,44.8,44.3,45.4,44.9,(44.8,44.9))
a=flat(a)
a=[(*j[:5],1.05,j[6]) if j[:5]==(11,44.8,44.3,44.8,44.9) else j for j in a]
def merge(a):
 while True:
  edges=collections.defaultdict(list)
  vias=set()
  for j in a:
   n,x,y,X,Y,w,l=j
   if l=='V':
    vias.add((n,(x,y)))
   else:
    edges[n,(x,y),l].append(((X,Y),j))
    edges[n,(X,Y),l].append(((x,y),j))
  for (n,p,l),b in edges.items():
   if len(b)!=2 or (n,p) in vias:continue
   (q,j),(r,k)=b
   if abs(dot(q,p,r)+math.dist(q,p)*math.dist(p,r))<1e-7 and j[5]==k[5]:
    a.remove(j);a.remove(k);a.append((n,*q,*r,j[5],l))
    break
  else:return
merge(a)
acute(a)
write('release',a)
print(sum(math.dist(j[1:3],j[3:5]) for j in a))
local(a,'release')
