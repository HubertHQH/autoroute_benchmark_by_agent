from trim import *
from tidy import summary
B=Board('tidy.txt')
for l in list(B.lines):
 n,x,y,z,u,v,w,a,b=l
 if z!=2:continue
 ps,ts=B.near(l,1.)
 def gap(x,y):return min((padDist(pads[i],x,y) for i in ps),default=1.)
 if gap(x,y)>=.29:continue
 opts=[]
 for i in range(-60,61):
  for j in range(-60,61):
   if math.hypot(i,j)>60:continue
   q=(n,round(x+i*.01,4),round(y+j*.01,4),2,0,0,w,a,b)
   g=gap(*q[1:3])
   if g>gap(x,y)+.001 and B.allowed(q,(l,),margin=.001):opts.append((g,math.hypot(i,j),q[1:3]))
 if opts:
  print(n,x,y,round(max(opts)[0],3),max(opts)[-1],min((v,k) for g,v,k in opts if g>=min(.315,max(opts)[0])))
 else:print(n,x,y,'no')
