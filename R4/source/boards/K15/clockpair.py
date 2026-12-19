import math,heapq,sys
data=open(sys.argv[1]).readlines()
vias=[(float(x),float(y)) for n,l,x,y,*_ in map(str.split,data) if l=='v' and n not in ['217','218']]
blocks=set()
for x,y in vias:
 for i in range(round(x*10)-7,round(x*10)+8):
  for j in range(round(y*10)-7,round(y*10)+8):
   if math.hypot(x-i/10,y-j/10)<.618:blocks.add((i,j))
for l in open("pads"):
 n,z,h,c,x,y,w,b,*_=l.split()
 if h=='1' and 120<float(x)<164 and 80<float(y)<103:
  for i in range(1190,1650):
   for j in range(810,1030):
    if abs(float(x)-i/10)<float(w)/2+.5 and abs(float(y)-j/10)<float(b)/2+.5:blocks.add((i,j))
D=[(0,-1),(1,-1),(1,0),(1,1),(0,1)]
def find():
 q=[(0,0,1215,880,2,5)];pre={};vis=set();dist={}
 while q:
  f,g,x,y,d,t=heapq.heappop(q)
  key=(x,y,d,t)
  if key in vis:continue
  vis.add(key)
  if (x,y,d)==(1614,943,2):
   a=[(x/10,y/10)]
   while key in pre:
    old=pre[key]
    if old[2]!=key[2]:a.append((old[0]/10,old[1]/10))
    key=old
   return a[::-1]
  for k in range(max(0,d-1),min(5,d+2)):
   if d!=k and t<5:continue
   dx,dy=D[k];i=x+dx;j=y+dy
   if (i,j)in blocks or i>1614 or j<810 or j>1030:continue
   u=(i,j,k,min(t+1,5) if k==d else 1)
   ng=g+10+4*(k%2)+95*(k!=d)
   if ng<dist.get(u,1e9):
    dist[u]=ng
    pre[u]=key
    h=10*max(1614-i,abs(943-j))+4*min(1614-i,abs(943-j))
    heapq.heappush(q,(ng+h,ng,*u))
p=[(121.5,88.)]+find()[:-1]+[(162.4,94.3)]
print(p)
def path(s):
 a=[]
 for i in range(1,len(p)-1):
  x,y=p[i]
  def normal(j):
   u,v=p[j];w,z=p[j+1];d=math.hypot(w-u,z-v);return ((v-z)/d,(w-u)/d)
  u,v=normal(i-1);w,z=normal(i)
  a.append((round(x+s*(u+w)/(1+u*w+v*z),6),round(y+s*(v+z)/(1+u*w+v*z),6)))
 return a
out=[l for l in data if int(l.split()[0])not in [217,218]]
for l in open('esc217'):
 if int(l.split()[0]) in [217,218]:out.append(l)
for n,points in [(217,[(120.3,87),(120.3,87.36),(120.78,87.84)]+path(-.16)+[(162.4,94.14),(162.85,94.59),(162.85,95.35)]),(218,[(119.85,87.3),(119.85,87.670000),(120.34,88.16)]+path(.16)+[(162.01,94.46),(162.4,94.85)])]:
 total=0
 for (x,y),(u,v) in zip(points,points[1:]):
  out.append(f'{n} 5 {x} {y} {u} {v} 0.185\n')
  d=math.hypot(u-x,v-y);total+=d
  for a,b in vias:
   t=min(1,max(0,((a-x)*(u-x)+(b-y)*(v-y))/d**2))
   if math.hypot(x+t*(u-x)-a,y+t*(v-y)-b)<.418:print('warn',a,b,x,y)
 print(n,total,points)
open(sys.argv[2],'w').writelines(out)
