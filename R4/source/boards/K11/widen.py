from stats import *
def point(x,y,a,b,c,d):
 u,v=c-a,d-b
 t=max(0,min(1,((x-a)*u+(y-b)*v)/(u*u+v*v+1e-20)))
 return math.hypot(x-a-t*u,y-b-t*v)
def dist(l,r):
 return min(point(*l[:2],*r),point(*l[2:],*r),point(*r[:2],*l),point(*r[2:],*l))
def target(n):
 if n in (140,141,142,143,160,121,122,123,110):return .60
 if n in (102,95,116):return .40
 if n in (32,52,53,28,161,162,163,164,165):return .32
 if 55<=n<=113 or n in (22,23,24,25,45,50,124,125,126,127):return .25
 if n in (5,20,21,30,40,149):return .20
 return .1524
def widen(f,o):
 lines=[list(l) for l in tracks(f)]
 cells=collections.defaultdict(list)
 def cover(s,d):
  x,y,u,v=s
  for i in range(int((min(x,u)-d)/3),int((max(x,u)+d)/3)+1):
   for j in range(int((min(y,v)-d)/3),int((max(y,v)+d)/3)+1):
    yield i,j
 obstacles=[]
 def add(n,z,l,r,c,k=-1):
  idx=len(obstacles)
  obstacles.append((n,z,l,r,c,k))
  for key in cover(l,r+c+.36):cells[key].append(idx)
 for n,x,y,z,w,h,ov,d,c,ref in pads:
  a,b,u,v=x-w/2,y-h/2,x+w/2,y+h/2
  if ov:
   r=min(w,h)/2
   add(n,z,(a+r,b+r,u-r,v-r),r,c)
  else:
   for s in [(a,b,a,v),(a,b,u,b),(a,v,u,v),(u,b,u,v)]:add(n,z,s,0,c)
  if d:add(n,z,(x,y,x,y),d/2,.25)
 for i,(n,x,y,z,u,v,w,a,b) in enumerate(lines):
  if z==2:add(n,z,(x,y,x,y),w/2,.1524)
  else:add(n,z,(x,y,u,v),w/2,.1524,i)
 for i in sorted(range(len(lines)),key=lambda k:-target(lines[k][0])):
  n,x,y,z,u,v,w,a,b=lines[i]
  aim=target(n)
  if z==2 or aim<=w:continue
  if min(x,u)<61.0 or max(x,u)>179.0:continue
  if n==28 and a!=-1:continue
  s=(x,y,u,v)
  lim=aim
  obs=set(j for k in cover(s,0) for j in cells[k])
  for j in obs:
   nn,zz,t,r,c,k=obstacles[j]
   if n==nn or (z!=zz and zz!=2):continue
   if k>=0:r=lines[k][6]/2
   lim=min(lim,2*(dist(s,t)-r-c-.005))
   if lim<.17:break
  lines[i][6]=max(t for t in [w,.18,.20,.22,.25,.28,.32,.36,.4,.45,.5,.55,.6] if t<=max(w,lim))
 with open(o,'w') as h:
  for l in lines: print(*l,file=h)
 print(collections.Counter(t[6] for t in lines if t[3]!=2))
if __name__=='__main__':widen(sys.argv[1],sys.argv[2])
