from stats import *
from widen import point
from functools import lru_cache
def cross(s,t):
 a,b,c,d=s
 x,y,u,v=t
 return ((x-a)*(d-b)-(y-b)*(c-a))*((u-a)*(d-b)-(v-b)*(c-a))
def sd(s,t):
 if max(s[0],s[2])>=min(t[0],t[2]) and min(s[0],s[2])<=max(t[0],t[2]) and max(s[1],s[3])>=min(t[1],t[3]) and min(s[1],s[3])<=max(t[1],t[3]):
  if cross(s,t)<=0 and cross(t,s)<=0:return 0
 return min(point(*s[:2],*t),point(*s[2:],*t),point(*t[:2],*s),point(*t[2:],*s))
def cells(s,margin):
 a,b,x,y=s
 for i in range(int((min(a,x)-margin)/2),int((max(a,x)+margin)/2)+1):
  for j in range(int((min(b,y)-margin)/2),int((max(b,y)+margin)/2)+1):
   yield (i,j)
def padDist(p,x,y):
 n,a,b,z,w,h,o,d,c,r=p
 rad=min(w,h)/2 if o else 0
 dx,dy=abs(x-a)-w/2+rad,abs(y-b)-h/2+rad;return math.hypot(max(0,dx),max(0,dy))+min(0,max(dx,dy))-rad
def axis(l):
 n,x,y,z,u,v,w,a,b=l
 if z==2:return x,y,x,y
 return x,y,u,v
def chain(n,a,b,w,pts,z=0):
 return [(n,round(x,6),round(y,6),z,round(u,6),round(v,6),w,a,b) for (x,y),(u,v) in zip(pts,pts[1:]) if math.hypot(x-u,y-v)>.0001]
def forms(x,y,u,v):
 dx=u-x;dy=v-y
 if min(abs(dx),abs(dy),abs(abs(dx)-abs(dy)))<.0001:
  yield [(x,y),(u,v)]
  return
 m=min(abs(dx),abs(dy))
 sx=math.copysign(m,dx);sy=math.copysign(m,dy)
 yield [(x,y),(x+sx,y+sy),(u,v)]
 yield [(x,y),(u-sx,v-sy),(u,v)]
def length(l):
 return math.dist(l[1:3],l[4:6]) if l[3]!=2 else 0.
def ll(ls):return sum(length(l) for l in ls)
class Board:
 def __init__(self,file):
  self.ps=collections.defaultdict(list)
  self.ts=collections.defaultdict(set)
  self.lines={}
  for i,p in enumerate(pads):
   n,x,y,z,w,h,ov,d,c,ref=p
   for key in cells((x-w/2,y-h/2,x+w/2,y+h/2),.6):self.ps[key].append(i)
  for l in tracks(file):self.add(l)
 def add(self,l):
  self.lines[l]=True
  for key in cells(axis(l),.8):self.ts[key].add(l)
 def remove(self,l):
  if l not in self.lines:return
  del self.lines[l]
  for key in cells(axis(l),.8):self.ts[key].discard(l)
 def near(self,l,margin=.15):
  ks=list(cells(axis(l),margin))
  return set(i for k in ks for i in self.ps[k]),set(t for k in ks for t in self.ts[k])
 def allowed(self,l,ignore=(),mask=0,margin=.004):
  n,x,y,z,u,v,w,a,b=l
  s=axis(l)
  if min(x,s[2])<60.85 or min(y,s[3])<100.85 or max(x,s[2])>179.15 or max(y,s[3])>174.15:return False
  ps,ts=self.near(l,.35)
  for t in ts:
   if t in ignore:continue
   if t[0]==n:
    if t[3]==z==2 and math.dist(t[1:3],(x,y))<.61:return False
    continue
   if z!=2 and t[3]!=2 and z!=t[3]:continue
   if sd(s,axis(t))<w/2+t[6]/2+.1524+margin:return False
  for i in ps:
   p=pads[i]
   nn,xx,yy,zz,sw,sh,ov,d,c,ref=p
   if zz!=2 and z!=2 and z!=zz:continue
   if n==nn:
    if z==2 and (padDist(p,x,y)<mask or d and math.hypot(xx-x,yy-y)<d/2+.43):return False
    continue
   gap=w/2+c+margin
   if d and point(xx,yy,*s)<d/2+.25+w/2+margin:return False
   if z==2:
    if padDist(p,x,y)<gap:return False
    continue
   if ov:
    r=min(sw,sh)/2
    if sd(s,(xx-sw/2+r,yy-sh/2+r,xx+sw/2-r,yy+sh/2-r))<gap+r:return False
   else:
    if padDist(p,x,y)<gap or padDist(p,u,v)<gap:return False
    a1,a2,b1,b2=xx-sw/2,xx+sw/2,yy-sh/2,yy+sh/2
    if any(sd(s,t)<gap for t in ((a1,b1,a1,b2),(a2,b1,a2,b2),(a1,b1,a2,b1),(a1,b2,a2,b2))):return False
  return True
 def replace(self,old,new):
  for l in old:self.remove(l)
  for l in new:self.add(l)
 def save(self,f):
  with open(f,'w') as o:
   for l in self.lines:print(*l,file=o)
  print(f,len(self.lines),sum(t[3]==2 for t in self.lines),round(ll(self.lines),3))
def supply(B):
 # pair nearby supply pins with the bypass-capacitor via
 for a in [786,798,87,88,91,97,959,567,570,581,579,577,874,1024,1020,1026,922,968,1022,939,297,317,1016,1018,315]:
  group=[l for l in B.lines if l[7]==a and l[8]==-1]
  vias=[l for l in group if l[3]==2]
  if not vias:continue
  n,x,y,*_=pads[a]
  via=vias[0]
  related=[l for l in B.lines if l[0]==n and l not in group and l[3]!=2 and point(*via[1:3],*axis(l))<.1]
  if related:continue
  options=[]
  for t in B.lines:
   if t[0]!=n or t[3]!=2 or t==via:continue
   if math.dist(t[1:3],(x,y))>3.8:continue
   if a in (786,798,87,88,91,97,922,939) and math.dist(t[1:3],(x,y))>2.8:continue
   goals={t[1:3]}
   for m in B.lines:
    if m[0]==n and m[3]==0 and point(*t[1:3],*axis(m))<.01:goals.update([m[1:3],m[4:6]])
   for goal in goals:
    for pts in forms(round(x*20)/20,round(y*20)/20,*goal):
     for w in (.32,.28,.25,.22,.2):
      new=chain(n,a,-1,w,pts)
      if ll(new)>3.6:continue
      if all(B.allowed(l) for l in new):
       options.append((ll(new)+len(new)*.35+(.32-w)*4+math.dist(t[1:3],goal)*.4,new));break
  if options:
   best,new=min(options)
   if best<4.6:
    print('supply',a,pads[a][-1],new);B.replace(group,new)
if __name__=='__main__':
 B=Board('007.txt');supply(B);B.save('share.txt')
