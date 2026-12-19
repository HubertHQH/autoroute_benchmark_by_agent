from emit import *
from math import hypot,ceil,copysign
from collections import defaultdict,Counter
bins=defaultdict(list)
def add(x,y,a,b,r,n,l,g,t):
 for i in range(int(x-a-r-1),int(x+a+r+1)+1):
  for j in range(int(y-b-r-1),int(y+b+r+1)+1):
   bins[i,j].append((x,y,a,b,r,n,l,g,t))
for q in p:
 ref,num,n,name,cl,x,y,_,__,ang,s,rr,h,k,ly,bb,id=q
 if not ly:continue
 X,Y,U,V=bb
 a,b=(U-X)/2,(V-Y)/2
 r=min(a,b) if s in (0,2) else rr if s==4 else 0
 add((X+U)/2,(Y+V)/2,a-r,b-r,r,n,-1 if h else (0 if ly[0]==0 else 11),.51 if not num and not h else .21 if cl=='12V' or h or s>=5 else .1,1)
def clear(x,y,n,l,r,g):
 if not(74.4<x<206.3 and 112.2<y<200.1) or (x<83 and y<125.3):return False
 for X,Y,a,b,R,N,L,G,t in bins[int(x),int(y)]:
  if l!=-1 and L!=-1 and L!=l:continue
  if n==N:
   if l!=-1 or not t:continue
   d=R+r+(.035 if L!=-1 else .1)
  else:d=R+r+max(g,G)+.006
  dx=abs(X-x)-a
  if dx>=d:continue
  dy=abs(Y-y)-b
  if dy<d and (dx<0 or dy<0 or dx*dx+dy*dy<d*d):return False
 return True
def sample(x,y,u,v):
 k=max(1,ceil(hypot(u-x,v-y)/.045))
 return [(x+(u-x)*i/k,y+(v-y)*i/k) for i in range(k+1)]
routes=[]
par=list(range(len(p)))
def root(i):
 while i!=par[i]:i=par[i]
 return i
def draw(n,l,pts,w,g=.1):
 pieces=[(x,y,u,v,sample(x,y,u,v)) for (x,y),(u,v) in zip(pts,pts[1:]) if hypot(u-x,v-y)>.0005]
 if not all(clear(a,b,n,l,w/2,g) for *_,path in pieces for a,b in path):return False
 for x,y,u,v,path in pieces:
  routes.append((n,l,x,y,u,v,w))
  for a,b in path:add(a,b,0,0,w/2,n,l,g,0)
 return True
pairs=[]
groups=defaultdict(list)
for i,q in enumerate(p):
 if not q[2] or not q[14] or q[10]>=5:continue
 for j in groups[q[2]]:
  d=hypot(q[5]-p[j][5],q[6]-p[j][6])
  if d<=(1.35 if q[2] in planes else 10) and set(q[14])&set(p[j][14]):pairs.append((d,i,j))
 groups[q[2]].append(i)
for d,i,j in sorted(pairs):
 if d<.2 or root(i)==root(j):continue
 n,name,c,x,y=p[i][2:7];u,v=p[j][5:7]
 l=0 if 0 in set(p[i][14])&set(p[j][14]) else 11
 t=min(abs(u-x),abs(v-y))
 a,b=copysign(t,u-x),copysign(t,v-y)
 for mid in ((x+a,y+b),(u-a,v-b)):
  if draw(n,l,[(x,y),mid,(u,v)],.2 if c in ('Supply','12V') else .12,.2 if c=='12V' else .1):
   par[root(i)]=root(j);break
done=set()
for n in planes:
 for i in groups[n]:
  if p[i][12]:done.add(root(i))
for i,q in sorted(enumerate(p),key=lambda a:a[1][0]!='U4'):
 n,name,c,x,y=q[2:7]
 if n not in planes or root(i) in done or q[10]>=5 or not q[14]:continue
 if n==206 and not(101<x<203 and 131<y<170) or n==227 and not(116<x<180 and 156<y<199):continue
 l=0 if 0 in q[14] else 11
 for dx,dy in ([(.5,.5),(-.5,.5),(.5,-.5),(-.5,-.5)] if q[0]=='U4' else [(a*d,b*d) for d in [.5,.61,.7,.85,1,1.15,1.3,1.5,1.8,2] for a,b in [(1,0),(-1,0),(0,1),(0,-1),(1,1),(-1,1),(1,-1),(-1,-1)]]):
  u,v=x+dx,y+dy
  if clear(u,v,n,-1,.225,.1) and draw(n,l,[(x,y),(u,v)],.2):
   routes.append((n,-1,u,v,u,v,.45));add(u,v,0,0,.225,n,-1,.1,1);done.add(root(i));break
print('planes',len(done))
json.dump(routes,open('early.json','w'))
emit(routes,zones0())

