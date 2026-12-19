"""Coalesce shared same-net runs and choose widths with direct geometry checks."""
from parse import *
from math import hypot, floor
import sys
def merge(name):
 intervals=defaultdict(list);vias=[]
 for line in Path(name+'.txt').read_text().splitlines():
  if not line or line.startswith('#'):continue
  n,x,y,z,X,Y,Z,w=map(float,line.split())
  n,z,Z=map(int,(n,z,Z))
  if z!=Z:
   vias.append((n,x,y,z,X,Y,Z));continue
  a,b,c,d=[round(v*10) for v in (x,y,X,Y)]
  if (a,b)>(c,d):a,b,c,d=c,d,a,b
  if a==c:intervals[n,z,2,a].append((b,d))
  else:
   m=(d-b)//(c-a)
   assert d-b==m*(c-a)
   intervals[n,z,m,b-m*a].append((a,c))
 tracks=[]
 for (n,z,m,q),runs in intervals.items():
  merged=[]
  for a,b in sorted(runs):
   if merged and a<=merged[-1][1]:merged[-1][1]=max(b,merged[-1][1])
   else:merged.append([a,b])
  for a,b in merged:
   if m==2:tracks.append((n,q/10,a/10,z,q/10,b/10,z))
   else:tracks.append((n,a/10,(q+a*m)/10,z,b/10,(q+b*m)/10,z))
 return tracks,vias
def dist(a,b,x,y,u,v):
 dx=u-x;dy=v-y
 if dx==dy==0:return hypot(a-x,b-y)
 f=min(1.,max(0.,((a-x)*dx+(b-y)*dy)/(dx*dx+dy*dy)))
 return hypot(x+f*dx-a,y+f*dy-b)
def segdist(x,y,u,v,a,b,c,d):
 return min(dist(x,y,a,b,c,d),dist(u,v,a,b,c,d),dist(a,b,x,y,u,v),dist(c,d,x,y,u,v))
def bins(x,y,u,v,pad):
 for i in range(floor(min(x,u)-pad),floor(max(x,u)+pad)+1):
  for j in range(floor(min(y,v)-pad),floor(max(y,v)+pad)+1):
   yield i,j
def widen(name,save):
 tracks,vias=merge(name)
 size=[.127 for t in tracks]
 space=defaultdict(set)
 for i,(n,x,y,z,u,v,_) in enumerate(tracks):
  for b in bins(x,y,u,v,0):space[z,b].add((0,i))
 for i,(n,x,y,z,u,v,_) in enumerate(vias):
  for l in [0,2,5,7]:space[l,(floor(x),floor(y))].add((1,i))
 for i,(n,x,y,z,w,h,r,d,c,ref) in enumerate(pads):
  for l in ([z] if z!=8 else [0,2,5,7]):
   for b in bins(x-w,y-h,x+w,y+h,r):space[l,b].add((2,i))
 def limit(i):
  n,x,y,z,u,v,_=tracks[i]
  rad=.46
  for a,b in [(x,y),(u,v)]:
   rad=min(rad,3.495-hypot(max(abs(a-130)-46,0),max(abs(b-94)-46,0)))
  cand=set()
  for b in bins(x,y,u,v,1):cand.update(space[z,b])
  for cat,j in cand:
   if cat==0:
    t,a,b,_,c,d,_=tracks[j]
    if n!=t:rad=min(rad,segdist(x,y,u,v,a,b,c,d)-size[j]/2-.1272)
   elif cat==1:
    t,a,b,*_=vias[j]
    if n!=t:rad=min(rad,dist(a,b,x,y,u,v)-.352)
   else:
    t,a,b,_,w,h,r,hole,cl,ref=pads[j]
    if n!=t:
     d=min([hypot(max(0,abs(A-a)-w),max(0,abs(B-b)-h)) for A,B in [(x,y),(u,v)]]+
           [dist(A,B,x,y,u,v) for A in [a+w,a-w] for B in [b+h,b-h]])
     rad=min(rad,d-r-cl-.00025)
     if hole:rad=min(rad,dist(a,b,x,y,u,v)-hole-.25025)
  return 2*rad
 switch={392,395,397}
 major={424,425,426,432,429,433,400,368,417,430,431}
 power={365,366,367,385,414,415,416,420,421,422,423,427,428,310}|major|switch
 groups=defaultdict(list)
 for i,(n,x,y,z,u,v,_) in enumerate(tracks):groups[n].append(i)
 # Keep both high-speed USB pairs at their class width. Use nominal widths
 # for complete signal runs where both escape regions have the headroom.
 for ns in [[4,6],[5,7],[151,153],[152,154]]:
  ids=[i for n in ns for i in groups[n]]
  if all(limit(i)>=.1651 for i in ids):
   for i in ids:size[i]=.1651
 for n in sorted(power,key=lambda n:(n not in switch,n not in major,n==423,n)):
  for i in groups[n]:
   _,x,y,z,u,v,_=tracks[i]
   cap=.6096 if n in switch else .4064 if n in major else .254
   if n in [424,425,426,432,423] and (x<113 and y<70 or y>109 and x>164):cap=.6096
   ok=min(cap,limit(i))
   size[i]=max([.127]+[w for w in [.1524,.1651,.2032,.254,.3048,.4064,.508,.6096] if w<=ok])
 for n in sorted(groups):
  if n not in power|{4,5,6,7,151,152,153,401,402,408,409,410,411,412,413,154}:
   if all(limit(i)>=.1651 for i in groups[n]):
    for i in groups[n]:size[i]=.1651
 with open(save+'.txt','w') as f:
  for p in vias:print(*p,.127,file=f)
  for p,w in zip(tracks,size):print(*p,w,file=f)
 print('copper',len(vias),len(tracks),Counter(size))
 for n in [392,395,397,423,424,425,426,429,432]:
  print(n,nets[n],Counter(size[i] for i in groups[n]))
if __name__=='__main__':widen(*sys.argv[1:3])
