from board import *
grid=collections.defaultdict(list)
def place(n,x,y,l,a,b,r,kind):
 for i in range(int(x-a-r-1),int(x+a+r+1)+1):
  for j in range(int(y-b-r-1),int(y+b+r+1)+1):
   grid[i,j].append((n,x,y,l,a,b,r,kind))
for p in P:
 place(*p[:3],p[5],*dims(p),1)
 if float(p[7]):place(p[0],p[1],p[2],'*.Cu',0,0,float(p[7])/2+.1,1)
def check(n,x,y,l,r):
 if not(26.2<x<124.7 and 26.2<y<84.8):return False
 for m,u,v,k,a,b,c,t in grid[int(x),int(y)]:
  if l!='V' and k not in (l,'*.Cu','V'):continue
  if n==m:
   if l!='V' or t==0:continue
   gap=.065
  else:gap=.155
  if max(abs(x-u)-a,0)**2+max(abs(y-v)-b,0)**2<(r+c+gap)**2:return False
 return True
items=[]
def tryline(n,x,y,X,Y,l,w):
 dx=X-x;dy=Y-y
 d=min(abs(dx),abs(dy))
 for a,b in [(x+math.copysign(d,dx),y+math.copysign(d,dy)),(X-math.copysign(d,dx),Y-math.copysign(d,dy))]:
  samples=[];lines=[]
  for u,v,U,V in [(x,y,a,b),(a,b,X,Y)]:
   if math.hypot(U-u,V-v)<.00001:continue
   lines.append((n,u,v,U,V,w,l))
   count=math.ceil(math.hypot(U-u,V-v)/.0625)
   samples.extend((u+(U-u)*i/count,v+(V-v)*i/count) for i in range(count+1))
  if all(check(n,u,v,l,w/2) for u,v in samples):
   for u,v in samples:place(n,u,v,l,0,0,w/2,0)
   items.extend(lines)
   return True
 return False
parent=list(range(len(P)+3))
def root(i):
 while parent[i]!=i:i=parent[i]
 return i
edges=[]
for i,p in enumerate(P):
 n,x,y,w,h,l=p[:6]
 if not n:continue
 if n<=2 and l=='*.Cu':parent[i]=len(P)+n
 for j,q in enumerate(P[:i]):
  if q[0]!=n:continue
  if q[5]!=l and '*.Cu' not in (q[5],l):continue
  d=math.dist(p[1:3],q[1:3])
  if d<(1.7 if n<=2 else 16):edges.append((d,i,j))
def connect(edge):
 d,i,j=edge
 if root(i)==root(j):return
 n,x,y,w,h,l=P[i][:6];_,X,Y,_,_,k=P[j][:6]
 if l=='*.Cu':l='F.Cu' if k=='*.Cu' else k
 for width in ([.35,.25,.18] if n in (1,2,6,7,11,13) else [.2,.18]):
  if tryline(n,x,y,X,Y,l,width):
   parent[root(i)]=root(j)
   break
for e in sorted(edges):
 if e[0]<3:connect(e)
for i,p in sorted(enumerate(P),key=lambda t:min(t[1][3:5])):
 n,x,y,w,h,l=p[:6]
 if n not in (1,2) or root(i)==len(P)+n:continue
 for _,X,Y in sorted((math.hypot(u,v)+(.08 if u*v else 0),x+u,y+v) for a in range(-10,11) for b in range(-10,11) if a*b==0 or abs(a)==abs(b) for u,v in [(a*.2,b*.2)]):
  if not check(n,X,Y,'V',.25):continue
  if n==2 and (56.5<X<67 and 62<Y<70.3 or 85<X<94 and 51<Y<59.5):continue
  if any(tryline(n,x,y,X,Y,l,width) for width in (.25,.18)):
   place(n,X,Y,'V',0,0,.25,2)
   items.append((n,X,Y,X,Y,.5,'V'))
   parent[root(i)]=len(P)+n;break
for e in sorted(edges):connect(e)
print(len(items),sum(l[-1]=='V' for l in items))
save(items,sys.argv[1])
