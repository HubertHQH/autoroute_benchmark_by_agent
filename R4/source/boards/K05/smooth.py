from refine import *
def routes(a,b):
 x,y=a;u,v=b
 m=min(abs(u-x),abs(v-y))
 if m<.001 or abs(abs(u-x)-abs(v-y))<.001:
  yield [a,b];return
 dx=math.copysign(m,u-x);dy=math.copysign(m,v-y)
 yield [a,(round(x+dx,5),round(y+dy,5)),b]
 yield [a,(round(u-dx,5),round(v-dy,5)),b]
def cost(ps):
 score=0
 for i,(a,b) in enumerate(zip(ps,ps[1:])):
  d=math.dist(a,b);score+=d+.22+max(0,.165-d)
  if i:
   c=ps[i-1]
   dot=(a[0]-c[0])*(b[0]-a[0])+(a[1]-c[1])*(b[1]-a[1])
   if dot<.00001:score+=.8 if dot>=-.00001 else 5.
 return score
def smooth(tracks):
 groups=[]
 for idx,(n,x,y,u,v,z,w) in enumerate(tracks):
  if n in [34,37] or z<0: continue
  if groups and groups[-1][-1]==idx-1 and tracks[idx-1][0]==n and tracks[idx-1][5]==z and tracks[idx-1][3:5]==[x,y] and not inpad(n,x,y,z):groups[-1].append(idx)
  else:groups.append([idx])
 for ids in reversed(groups):
  if len(ids)<2:continue
  n,x,y,_,_,z,w=tracks[ids[0]]
  ps=[(x,y)]+[tuple(tracks[i][3:5])for i in ids]
  def segments(path): return [[n,*a,*b,z,w]for a,b in zip(path,path[1:])]
  ext=[t for i,t in enumerate(tracks)if i not in ids and t[0]==n and t[5] in (z,-1)]
  def on(a,b,t):return any(pointline(*c,*a,*b)<1e-6 for c in (t[1:3],t[3:5])if tuple(c) not in [ps[0],ps[-1]])
  if any(on(a,b,t) for a,b in zip(ps,ps[1:])for t in ext):continue
  old=cost(ps)
  for rep in range(4):
   best=ps
   for i in range(len(ps)-2):
    for j in range(len(ps)-1,i+1,-1):
     for new in routes(ps[i],ps[j]):
      pp=ps[:i]+new+ps[j+1:]
      c=cost(pp)
      if c>=old-0.005 or any(a==b for a,b in zip(pp,pp[1:])):continue
      if any(min(p[0]for p in new)>171.15 and 99.22<p[1]<110.75 for p in new):continue
      if all(test(t,tracks)for t in segments(new)):
       best=pp;old=c
   if best==ps:break
   ps=best
  tracks[ids[0]:ids[-1]+1]=segments(ps)
 return tracks
if __name__=='__main__':
 t=read('fixed')+read(sys.argv[1])
 verify(widen(trim(smooth(t))),sys.argv[2])

