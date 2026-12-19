from length import *
from pathlib import Path
def merge(path):
 segments=defaultdict(list)
 vias=set()
 for l in open(path):
  n,i,j,z,*w=map(int,l.split())
  if z<0:vias.add((n,i,j,z,400));continue
  if i>j:i,j=j,i
  d=(j-i)//max(abs(j%1601-i%1601),j//1601-i//1601)
  assert d in (1,1600,1601,1602)
  segments[n,z,d,i%d].append((i,j))
 for v in sorted(vias):yield list(v)
 for (n,z,d,r),ints in sorted(segments.items()):
  x=y=None
  for i,j in sorted(ints):
   if y is not None and i<=y:
    y=max(y,j)
   else:
    if y is not None:yield [n,x,y,z,100]
    x,y=i,j
  yield [n,x,y,z,100]
class ZoneIndex:
 def __init__(self):self.data=defaultdict(list)
 def bins(self,x,y,u,v):
  for i in range(int(min(x,u)),int(max(x,u))+1):
   for j in range(int(min(y,v)),int(max(y,v))+1):yield i,j
 def add(self,n,l,x,y,u,v,r,rect=False):
  obj=n,l,x,y,u,v,r,rect
  m=(r[4]/2000 if type(r)==list else r)+.32
  for key in self.bins(min(x,u)-m,min(y,v)-m,max(x,u)+m,max(y,v)+m):self.data[key].append(obj)
 def nearby(self,n,z,x,y,u,v):
  seen=set()
  for key in self.bins(x,y,u,v):
   for ob in self.data[key]:
    if ob[0]==n or ob[1] not in (-1,z) or id(ob) in seen: continue
    seen.add(id(ob));yield ob
def ps(x,y,a,b,c,d):
 u,v=c-a,d-b
 t=max(0,min(1,((x-a)*u+(y-b)*v)/(u*u+v*v))) if u or v else 0
 return math.hypot(x-a-u*t,y-b-v*t)
def distance(x,y,u,v,a,b,c,d,rect):
 # No centerline intersections exist in the accepted source tracks.
 val=min(ps(a,b,x,y,u,v),ps(c,d,x,y,u,v))
 if rect:
  def pr(s,t):return math.hypot(max(a-s,s-c,0),max(b-t,t-d,0))
  return min(val,ps(c,b,x,y,u,v),ps(a,d,x,y,u,v),pr(x,y),pr(u,v))
 return min(val,ps(x,y,a,b,c,d),ps(u,v,a,b,c,d))
def index(items):
 out=ZoneIndex()
 def pad(n,z,x,y,w,h,r):
  w=max(0,w/2-r);h=max(0,h/2-r)
  out.add(n,z,x-w,y-h,x+w,y+h,r,True)
 for line in open('pads'):
  n,l,x,y,w,h,r,dx,dy,ref,pin,s=line.split()
  x,y,w,h,r=map(float,(x,y,w,h,r));n=int(n);l=int(l)
  if l==2:l=-1
  if ref in ['R68','C121']:r=0;w=h=.82
  if ref.startswith('JP'):w,h=(1,1.5) if w==1 else (1.5,1)
  if ref=='Q4' and s=='6':x+=.27;w+=.54
  pad(n,l,x,y,w,h,r)
 for line in open('gfx'):
  name,l,x,y,w,h=line.split();x,y,w,h=map(float,(x,y,w,h))
  pad(-2,int(l=='B.Cu'),x+w/2,y+h/2,w,h,0)
 for t in items:
  n,i,j,z,w=t
  out.add(n,z,*xy(i),*xy(j),t)
 return out
def maxwidth(obstacles,t,margin=.092):
 n,i,j,z,w=t
 x,y=xy(i);u,v=xy(j)
 gap=.25
 for _,_,a,b,c,d,r,rect in obstacles.nearby(n,z,x,y,u,v):
  if type(r)==list:r=r[4]/2000
  if min(x,u)-max(a,c)>.25+r or min(y,v)-max(b,d)>.25+r or min(a,c)-max(x,u)>.25+r or min(b,d)-max(y,v)>.25+r:continue
  gap=min(gap,distance(x,y,u,v,a,b,c,d,rect)-r)
  if gap<.06+margin:return 100
 return max(100,int((gap-margin)*2000+.00001))
goals={**dict.fromkeys([1,2,7,176,177,300,301,302,303,18,316,317,185],200),
 **dict.fromkeys([3,4,5,8,9,10,31,44,203,192,193,194,228,229,230,231,299],300),
 **dict.fromkeys([6,308,311,322],400)}
def wide(items):
 idx=index(items)
 for t in sorted(items,key=lambda e:(goals.get(e[0],0),dist(e[1],e[2])),reverse=True):
  n,i,j,z,w=t
  if z<0 or n not in goals:continue
  mx=min(goals[n],maxwidth(idx,t),120 if z==6 else 400)
  t[4]=max(v for v in [100,120,150,180,200,250,300,350,400] if v<=mx)
 return items
def write(items,dest):
 with open(dest,'w') as f:
  for t in items:print(*t,file=f)
 lengths=Counter()
 for n,i,j,z,w in items:
  if n in goals:lengths[w]+=dist(i,j)
 print('tracks',len(items),'vias',sum(t[3]<0 for t in items),'length',sum(dist(t[1],t[2]) for t in items),'power widths', {k:round(v,2) for k,v in lengths.items()})
if __name__=='__main__':write(wide(list(merge(sys.argv[1]))),sys.argv[2])
