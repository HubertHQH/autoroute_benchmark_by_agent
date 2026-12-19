import re,sys,collections,math,time
from pathlib import Path
start=time.time()
board=sys.argv[1]
powers=set()
grid=collections.defaultdict(list)
def cells(x,y,u,v,r,l):
 for i in range(int((min(x,u)-r)/2),int((max(x,u)+r)/2)+1):
  for j in range(int((min(y,v)-r)/2),int((max(y,v)+r)/2)+1):
   yield i,j,l
def insert(x,y,u,v,r,l,n):
 ob=x,y,u,v,r,n
 for t in cells(x,y,u,v,r,l): grid[t].append(ob)
def rect(x,y,u,v,l,n):
 for a,b,c,d in ((x,y,x,v),(x,v,u,v),(u,v,u,y),(u,y,x,y)):
  insert(a,b,c,d,0,l,n)
def point(x,y,a,b,c,d):
 dx=c-a;dy=d-b
 if dx or dy:
  t=((x-a)*dx+(y-b)*dy)/(dx*dx+dy*dy)
  t=max(0,min(1,t))
  a+=dx*t;b+=dy*t
 return math.hypot(x-a,y-b)
def near(x,y,u,v,l,n,w):
 # all foreign copper segments are disjoint at the input width
 z=w/2+.204
 seen=set()
 for key in cells(x,y,u,v,z,l):
  for ob in grid[key]:
   if ob in seen or ob[-1]==n:continue
   seen.add(ob)
   a,b,c,d,r,_=ob
   if max(x,u)+z+r<min(a,c) or max(a,c)+z+r<min(x,u) or max(y,v)+z+r<min(b,d) or max(b,d)+z+r<min(y,v):continue
   z=min(z,min(point(x,y,a,b,c,d),point(u,v,a,b,c,d),point(a,b,x,y,u,v),point(c,d,x,y,u,v))-r)
   if z<.321:return .2
 return max(.2,2*(z-.203))
for row in open('pads'):
 n,x,y,w,h,s,smd,p,*_=row.split()
 x,y,w,h=map(float,(x,y,w,h));n=int(n)
 if int(p):powers.add(n)
 for l in range(2-int(smd)):
  if int(s):rect(x-w/2,y-h/2,x+w/2,y+h/2,l,n)
  else:
   r=min(w,h)/2
   insert(x-w/2+r,y-h/2+r,x+w/2-r,y+h/2-r,r,l,n)
rect(72.17,358.34,109.8,370.1,0,-1)
for l in range(2):
 rect(40,29.163,456.322,375,l,-1)
 rect(40,29.163,190.535,45.674,l,-1)
src=Path(board).read_text().splitlines()
tracks={}
vias={}
for j,line in enumerate(src):
 n=int(re.search(r'\(net (\d+)',line)[1])
 if '(via' in line:
  x,y,r=map(float,re.findall(r'[-\d.]+',line)[:3])
  for l in (0,1):insert(x,y,x,y,r/2,l,n)
  if n in powers:vias[j]=(x,y,n)
 else:
  x,y,u,v,w=map(float,re.findall(r'[-\d.]+',line)[:5]);l=int('B.Cu' in line)
  insert(x,y,u,v,w/2,l,n)
  if n in powers:tracks[j]=(x,y,u,v,l,n)
for j,(x,y,n) in vias.items():
 w=min(near(x,y,x,y,l,n,.8) for l in (0,1))
 w=max(v for v in (.55,.65,.8) if v<=max(w,.55))
 if w>.55:
  for l in (0,1):insert(x,y,x,y,w/2,l,n)
  src[j]=src[j].replace('size 0.55',f'size {w}')
amount=collections.defaultdict(collections.Counter)
def widen(j):
 x,y,u,v,l,n=tracks[j]
 mx=1 if n in (1,8) else 1.25
 L=math.hypot(u-x,v-y)
 count=max(1,round(L/.46))
 pts=[(x+(u-x)*i/count,y+(v-y)*i/count) for i in range(count+1)]
 sizes=(.2,.24,.30,.4,.55,.75,1.,1.25)
 costs={0:(0,[])}
 for i in range(count):
  cap=near(*pts[i],*pts[i+1],l,n,mx)
  new={}
  for w in sizes:
   if w>cap:break
   old=min(costs,key=lambda q:costs[q][0]+(1.9 if q and w!=q else 0))
   penalty=1.9 if old and old!=w else 0
   val,hist=costs[old]
   new[w]=(val+penalty+L/count*(1/w-.38*math.log(w)),hist+[w])
  costs=new
 widths=min(costs.values())[1]
 result=[]
 i=0
 while i<count:
  w=widths[i];k=i+1
  while k<count and w==widths[k]:k+=1
  a,b=pts[i];c,d=pts[k]
  if w>.2:insert(a,b,c,d,w/2,l,n)
  amount[n][w]+=L*(k-i)/count
  result.append(f' (segment (start {a:.6f} {b:.6f}) (end {c:.6f} {d:.6f}) (width {w:g}) (layer "{"BF"[1-l]}.Cu") (net {n}))')
  i=k
 src[j]='\n'.join(result)
for j in sorted(tracks,key=lambda j:0 if tracks[j][-1]==5 else 2 if tracks[j][-1]==1 else 1):widen(j)
for n in sorted(amount):
 sums=amount[n];total=sum(sums.values())
 print(n,round(total),round(sum(w*v for w,v in sums.items())/total,3),'mm', {w:round(x) for w,x in sorted(sums.items())})
print('seconds',round(time.time()-start,2))
Path(board+'w').write_text('\n'.join(src)+'\n')

