from post2 import *
from math import ceil,copysign
a=json.load(open('treecheckrt.json'))
makegeo(a)
bins=defaultdict(list)
for row in open('geom'):
 n,l,x,y,u,v,r,g,pad=map(float,row.split())
 if pad==1:X,Y,U,V=x-u,y-v,x+u,y+v
 else:X,Y,U,V=min(x,u),min(y,v),max(x,u),max(y,v)
 for i in range(int(X-r-1),int(U+r+1)+1):
  for j in range(int(Y-r-1),int(V+r+1)+1):
   bins[i,j].append((n,l,x,y,u,v,r,g,pad))
def safe(n,l,x,y,r):
 for m,z,u,v,U,V,R,g,pad in bins[int(x),int(y)]:
  if l>=0 and z>=0 and z!=l:continue
  if n==m and (l>=0 or not pad):continue
  G=.2 if n==38 else .1
  if pad==1:
   d=hypot(max(0,abs(x-u)-U),max(0,abs(y-v)-V))
  elif pad==2:d=hypot(x-u,y-v)
  else:
   dx,dy=U-u,V-v
   f=min(1,max(0,((x-u)*dx+(y-v)*dy)/(dx*dx+dy*dy+1e-15)))
   d=hypot(x-u-f*dx,y-v-f*dy)
  if d<R+r+(max(G,g) if m!=n else .07)+.004:return False
 return True
def link(n,l,x,y,u,v,w):
 d=min(abs(x-u),abs(y-v))
 dx,dy=copysign(d,u-x),copysign(d,v-y)
 for mx,my in [(x+dx,y+dy),(u-dx,v-dy)]:
  t=[]
  for X,Y,U,V in [(x,y,mx,my),(mx,my,u,v)]:
   dist=hypot(U-X,V-Y)
   if dist<.00001:continue
   steps=ceil(dist/.05)
   if not all(safe(n,l,X+(U-X)*k/steps,Y+(V-Y)*k/steps,w/2) for k in range(steps+1)):break
   t.append([n,l,X,Y,U,V,w])
  else:return t
def feed(x,y):
 for w in [.45,.38,.32]:
  for D in [.85,.9,.95,1.,1.1,1.2,.8]:
   for i,j in [(0,-1),(0,1),(1,0),(-1,0),(.707,-.707),(-.707,-.707),(.707,.707),(-.707,.707)]:
    u,v=x+i*D,y+j*D
    if not safe(38,-1,u,v,.225) or v>=201.0:continue
    p=link(38,0,x,y,u,v,w)
    if p:
     print('feed',x,y,u,v,w)
     a.extend(p+[[38,-1,u,v,u,v,.45]])
     return
 print('no feed',x,y)
def merge():
 done=set();count=0
 vv=[t for t in a if t[1]<0 and t[0] in (1,200)]
 for r in vv:
  n,_,x,y,*_=r
  if (x,y) in done or y>200 or (104<x<175 and 136<y<150) or (124<x<153 and 161<y<189):continue
  end=[t for t in a if t[0]==n and t[1]>=0 and (t[2:4]==[x,y] or t[4:6]==[x,y])]
  if len(end)!=1:continue
  t=end[0];_,l,X,Y,U,V,w=t
  if X==x and Y==y:X,Y=U,V
  if not any(q[2]==n and q[14] and q[14][0]==(0 if l==0 else 2) and hypot(q[5]-X,q[6]-Y)<.02 for q in p):continue
  nearby=sorted((hypot(X-u,Y-v),u,v) for N,_,u,v,*_ in vv if N==n and (u,v)!=(x,y) and (u,v) not in done and hypot(u-x,v-y)<1.55)
  for d,u,v in nearby:
   if d>1.3 or d>hypot(x-X,y-Y)+.27:break
   b=link(n,l,X,Y,u,v,min(w,.24))
   if b and (len(b)==1 or d<=hypot(x-X,y-Y)+.02):
    count+=1;done.update([(x,y),(u,v)])
    a.remove(r);a.remove(t);a.extend(b)
    break
 print('shared',count)
if __name__=='__main__':
 merge()
 for x,y in [(118.375,201),(119.675,201),(203.331,165.872),(203.3955,183.4105)]:feed(x,y)
 writeboard('finaltest',a,range(len(a)),power())

