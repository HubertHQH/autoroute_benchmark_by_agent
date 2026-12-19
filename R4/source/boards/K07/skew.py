from finish import *
def replace(v,o,*pts):
 i=v.index(o)
 pts=(o.a,)+pts+(o.b,)
 v[i:i+1]=[Obj(o.n,o.k,a,b,o.w) for a,b in zip(pts,pts[1:]) if dist(a,b)>1e-6]
def tune(v):
 for n,x0,count,delta in [(152,109,1,.9699),(153,109,4,.9699),(151,109,1,.5432)]:
  o=next(o for o in v if o.n==n and o.k in (2,3) and dist(o.a,o.b)>20)
  h=delta/((2-sqrt(2))*count)
  pts=[]
  for j in range(count):
   x=x0-j*1.45;y=sum(o.a)-x;g=.46
   pts.extend([(x,y),(x-h,y),(x-h-g,y+g),(x-h-g,y+g+h)])
  replace(v,o,*pts)
 # move CEC escape toward the left
 v[:]=[o for o in v if o.n!=189 or (o.a!=(97.6,68.7) and o.b!=(97.6,68.7))]
 v.extend([Obj(189,0,(97.6,71.3),(97.6,69.27)),Obj(189,0,(97.6,69.27),(97.2,68.87)),Obj(189,-1,(97.2,68.87),(97.2,68.87),.45),Obj(189,1,(97.2,68.87),(97.43,68.87)),Obj(189,1,(97.43,68.87),(98.6,67.7))])
 for i,n in enumerate([179,180,184,187]):
  a=98.35+i*1.5
  v[:]=[o for o in v if not(o.n==n and o.k==0 and o.hi[1]>66.92)]
  left=a-.525
  h=.14
  z=(.8168+4*h*(2-sqrt(2))-2*.525)/sqrt(2)
  high=a+z
  pts=[(a,66.91),(a,68.28),(a-h,68.42),(left+h,68.42),(left,68.56),(left,68.86),(left+h,69),(high-h,69),(high,69.14),(high,69.55),(a-.26,69.81+z),(a-.26,71.34)]
  v.extend(Obj(n,0,t,b) for t,b in zip(pts,pts[1:]))
def summarize(v):
 d=collections.Counter()
 for t in v:d[t.n]+=dist(t.a,t.b)
 for a,b in [(153,146),(152,150),(151,154),(178,179),(183,180),(186,184),(182,187),(11,104),(12,101),(13,103),(14,102),(92,94),(137,138),(158,171),(166,177),(165,175),(167,172),(169,168)]:
  print(a,b,*(round(t,5) for t in (d[a],d[b],d[b]-d[a])))
if __name__=='__main__':
 v=read('p2.txt')
 tune(v)
 summarize(v)
 save(v,'tune1')
