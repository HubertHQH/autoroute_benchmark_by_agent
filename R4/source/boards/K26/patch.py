import math,heapq,sys
from pathlib import Path
def patch(lines,n,l,s,t):
 obs=[]
 for line in lines:
  a=line.split()
  if a[1]=='0' and int(a[0])!=n:
   x,y=map(float,a[2:4])
   if math.hypot(x-s[0],y-s[1])<8:obs.append((x,y,.225))
 for line in open('pads'):
  a=line.split()
  if a[11]=='3' and int(a[0])!=n:
   x,y=map(float,a[1:3])
   if math.hypot(x-s[0],y-s[1])<10:obs.append((x,y,max(float(a[5])-x,float(a[6])-y)*1.5))
 sx,sy=[round(20*u) for u in s]
 tx,ty=[round(20*u) for u in t]
 for w in (.19,.14,.09,.075):
  q=[(0,0,sx,sy,0,0)]
  seen={}
  while q:
   f,g,x,y,dx,dy=heapq.heappop(q)
   if (x,y) in seen:continue
   if abs(x-sx)+abs(y-sy)>160:continue
   if any((x*.05-i)**2+(y*.05-j)**2<(r+w*.5+.104)**2 for i,j,r in obs):continue
   seen[x,y]=dx,dy
   if (x,y)==(tx,ty):
    points=[]
    prev=None
    while (x,y)!=(sx,sy):
     d=seen[x,y]
     if d!=prev:points.append((x,y))
     prev=d
     x-=d[0];y-=d[1]
    points.append((x,y))
    for (x,y),(X,Y) in zip(points,points[1:]):lines.append(f'{n} {l} {x/20} {y/20} {X/20} {Y/20} {w}')
    print('linked',n,s,t,w)
    return
   for i,j in ((1,0),(0,1),(-1,0),(0,-1),(1,1),(1,-1),(-1,1),(-1,-1)):
    a,b=x+i,y+j
    G=g+(14 if i*j else 10)+(0 if (dx,dy)==(i,j) else 35)
    heapq.heappush(q,(G+10*math.hypot(a-tx,b-ty),G,a,b,i,j))
 print('failed',n,s,t)
def fix(src,dst):
 lines=Path(src).read_text().splitlines()
 for n,l,s,t in [
 (77,16,(180.536,84.961),(179.627,83.871)),
 (147,512,(191.535,100.16),(191.535,98.16)),
 (147,512,(191.535,100.16),(190.716,102)),
 (147,512,(142.786328,78.810008),(144.2,80.4)),
 (306,16,(193.635,101.06),(194.609,103.475)),
 (306,16,(193.635,101.06),(195.779,100.027))]:
  patch(lines,n,l,s,t)
 Path(dst).write_text('\n'.join(lines)+'\n')
if __name__=='__main__':fix(*sys.argv[1:3])
