# Exact segment distances; boxes for rectangular pads, capsules for ovals.
from board import *
import math,itertools
class Piece:
 def __init__(self,n,l,x,y,u,v,r,c,box=False):
  self.n=n;self.l=l;self.x=x;self.y=y;self.u=u;self.v=v;self.r=r;self.c=c;self.box=box
  self.bounds=min(x,u),min(y,v),max(x,u),max(y,v)
 def dist(self,x,y):
  dx=self.u-self.x;dy=self.v-self.y
  a=x-self.x;b=y-self.y
  t=max(0,min(1,(dx*a+dy*b)/(dx*dx+dy*dy+1e-30)))
  return math.hypot(a-dx*t,b-dy*t)
 def gap(self,o):
  if o.box:
   x,y,u,v=o.bounds
   return min(*(self.dist(i,j) for i in (x,u) for j in (y,v)),*(math.hypot(max(0,x-i,i-u),max(0,y-j,j-v)) for i,j in [(self.x,self.y),(self.u,self.v)]))
  return min(self.dist(o.x,o.y),self.dist(o.u,o.v),o.dist(self.x,self.y),o.dist(self.u,self.v))
 def cells(self,ext):
  x,y,u,v=self.bounds
  for i in range(int((x-ext)//3),1+int((u+ext)//3)):
   for j in range(int((y-ext)//3),1+int((v+ext)//3)):yield (i,j)
def widen(src,dest):
 parts=[];segments=[];idx=collections.defaultdict(list)
 def add(p):
  parts.append(p)
  for cell in p.cells(p.r):idx[cell].append(p)
 for line in open('in.txt'):
  i,n,x,y,w,h,s,l,c,ref=line.split()
  x,y,w,h=map(float,[x,y,w,h])
  r=min(w,h)/2 if int(s) in [0,2] else 0
  add(Piece(int(n),7 if l=='3' else int(l),x-w/2+r,y-h/2+r,x+w/2-r,y+h/2-r,r,float(c),not r))
 add(Piece(0,1,67.25,115.9,67.75,116.9,0,.2,True))
 layers=dict(F=1,B=2,In2=4,v=7)
 for line in open(src+'.txt'):
  n,l,x,y,u,v,w,*_=line.split();n=int(n)
  c=.25 if n in [2,14] else .23 if n in [1,10,12] else .2
  p=Piece(n,layers[l],*map(float,[x,y,u,v]),float(w)/2,c)
  p.row=line.split();p.length=math.dist((p.x,p.y),(p.u,p.v))
  add(p);segments.append(p)
 def room(p):
  x,y,u,v=p.bounds
  avail=min(.3,x-56.8,y-53.8,160.7-u,134.2-v)
  if x<90 and u>79.6 and y<61:avail=min(avail,.15)
  for o in set(itertools.chain.from_iterable(idx[c] for c in p.cells(1))):
   if o.n==p.n or not(o.l&p.l):continue
   ox,oy,ou,ov=o.bounds
   if max(ox-u,x-ou,oy-v,y-ov)>avail+o.r+max(p.c,o.c)+.015:continue
   avail=min(avail,p.gap(o)-o.r-max(p.c,o.c))
  return avail*2
 stats=collections.Counter()
 power=[1,10,12,14,2,21]
 clk=[9,22,23,79,82,69,19,100,20]
 for stage in [0,1]:
  for p in sorted(segments,key=lambda p:(p.n not in power,p.n not in clk,-p.length)):
   if p.n in [83,84] or p.l==7:continue
   if p.n in power:
    widths=[.4,.35,.3] if p.n in [2,14] else [.3,.25,.24,.2] if p.n==12 else [.25,.24,.2]
   elif p.n in clk:widths=[.245,.2]
   else:widths=[.2]
   if stage==0 and p.n not in power+clk:continue
   if widths[0]>2*p.r:
    maxw=room(p)
    for w in widths:
     if w>p.r*2 and w<=maxw+1e-7:
      p.r=w/2;p.row[6]=str(w);break
 for p in segments:stats[p.r*2]+=p.length
 print({w:round(d,1) for w,d in stats.items()})
 Path(dest+'.txt').write_text(''.join(' '.join(p.row)+'\n' for p in segments))
if __name__=='__main__':
 widen(sys.argv[1],sys.argv[2])
