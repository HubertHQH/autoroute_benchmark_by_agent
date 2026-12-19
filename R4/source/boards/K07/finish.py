from math import *
from planes import *
class Obj:
 def __init__(self,n,k,a,b,w=.13,r=0,pad=False,cl=0):
  self.n=n;self.k=k;self.a=a;self.b=b;self.w=w;self.pad=pad;self.r=r
  self.cl=cl or cls.get(n,.2)
  self.lo=(min(a[0],b[0]),min(a[1],b[1]))
  self.hi=(max(a[0],b[0]),max(a[1],b[1]))
 def text(self):
  return f"{self.n} {self.k} "+' '.join(f"{v:.6f}" for v in (*self.a,*self.b,self.w))
def pt(p,a,b):
 u,v=b[0]-a[0],b[1]-a[1];x,y=p[0]-a[0],p[1]-a[1]
 t=max(0,min(1,(x*u+y*v)/(u*u+v*v))) if u or v else 0
 return hypot(x-t*u,y-t*v)
def ds(a,b,c,d):
 x,y=b[0]-a[0],b[1]-a[1];u,v=d[0]-c[0],d[1]-c[1]
 dx,dy=c[0]-a[0],c[1]-a[1]
 cross=x*v-y*u
 if cross and 0<=(dx*v-dy*u)/cross<=1 and 0<=(dx*y-dy*x)/cross<=1:return 0
 return min(pt(a,c,d),pt(b,c,d),pt(c,a,b),pt(d,a,b))
def gap(line,t):
 a,b=line.a,line.b;c,d=t.a,t.b
 if not t.pad:return ds(a,b,c,d)-t.w*.5
 z=[c,(c[0],d[1]),d,(d[0],c[1])]
 if any(c[0]<=x<=d[0] and c[1]<=y<=d[1] for x,y in (a,b)):return -t.r
 return min(ds(a,b,z[i-1],z[i]) for i in range(4))-t.r
def limit(o,obs,maxw=.85):
 (ax,ay),(bx,by)=o.lo,o.hi
 for t in obs:
  if t.n==o.n or t.k!=-1 and t.k!=o.k:continue
  r=maxw*.5+max(t.cl,o.cl)+max(t.r,t.w*.5)
  if t.lo[0]>bx+r or t.lo[1]>by+r or t.hi[0]<ax-r or t.hi[1]<ay-r:continue
  maxw=min(maxw,2*(gap(o,t)-max(t.cl,o.cl)-.002))
  if maxw<.128:return 0
 return maxw
cls={}
pads=[]
for l in open('pads.txt'):
 n,x,y,w,h,r,d,k,c,id,name,a=l.split()
 n=int(n);x,y,w,h,r,d,c=map(float,(x,y,w,h,r,d,c))
 if n==0 and id=='U702.':continue
 if d and not n:c=1.7 if id.startswith('Module') else .2
 cls[n]=c
 pads.append(Obj(n,-1 if d else int(k),(x-w/2+r,y-h/2+r),(x+w/2-r,y+h/2-r),0,r,True,c))
pads.extend([Obj(-1,-1,a,b,0,0,True,c) for a,b,c in [((109.65,74.75),(124.1,80.6),.01),((75,28.24),(89.49,44.04),.38),((75,20),(136,23.94),.38),((132.9,20),(136,85),.38),((75,81.06),(136,85),.38),((75,20),(78.37,85),.38)]])
def read(src):
 v=[]
 for l in open(src):
  n,k,x,y,u,h,*r=l.split()
  v.append(Obj(int(n),int(k),(float(x),float(y)),(float(u),float(h)),.45 if k=='-1' else float(r[0]) if r else .13))
 return v
def widen(v):
 obs=pads+v
 for n,w in [(215,.75),(97,.45),(130,.5),(54,.26),(6,.25),(99,.23),(1,.28),(220,.2)]:
  for o in v:
   if o.n!=n or o.k<0 or w<=o.w:continue
   mx=limit(o,obs,w)
   o.w=max(o.w,max(t for t in [0,.15,.17,.18,.2,.22,.24,.25,.26,.28,.3,.32,.35,.4,.45,.5,.6,.7,.75] if t<=mx))
def prune(v):
 ix=len(open('fixed.txt').readlines())
 groups=[]
 for i in range(ix,len(v)):
  o=v[i]
  if o.n not in (1,97,130) or o.k!=-1:continue
  j=i+1
  while j<len(v) and v[j].n==o.n and v[j].k!=-1:j+=1
  groups.append(v[i:j])
 used=set()
 groups.sort(key=lambda g:-sum(dist(o.a,o.b) for o in g))
 for g in groups:
  if len(g)<2 or g[0] in used:continue
  n=g[0].n;k=g[-1].k;b=g[-1].b
  prev=sum(dist(o.a,o.b) for o in g)
  choices=[]
  for o in v:
   if o.n!=n or o.k!=-1 or o in g:continue
   d=dist(o.a,b)
   if d>min(2.6 if n==1 else 1.5,prev+(.75 if n==1 else .45)):continue
   x,y=o.a;dx=b[0]-x;dy=b[1]-y;h=min(abs(dx),abs(dy));u=copysign(h,dx);w=copysign(h,dy)
   for mid in [(x+u,y+w),(b[0]-u,b[1]-w)]:
    lines=[Obj(n,k,a,c) for a,c in [(o.a,mid),(mid,b)] if dist(a,c)>.0001]
    choices.append((sum(dist(t.a,t.b) for t in lines)+len(lines)*.18,o,lines))
  for val,o,lines in sorted(choices,key=lambda a:a[0]):
   if o in used and val>prev:continue
   if any(limit(t,pads+v,.2)<(.155 if n==1 else .195) for t in lines):continue
   for t in g:v.remove(t)
   used.add(o);v.extend(lines)
   break
 print('vias merged',len(used))
def save(v,tag):
 Path(tag+'.txt').write_text(''.join(o.text()+'\n' for o in v))
 gen(open(tag+'.txt'))
 a=check(tag)
 print('vias',sum(o.k==-1 for o in v),'length',sum(dist(o.a,o.b) for o in v))
 if not valid(a):print(a['unconnected_items'][:1])
 return a
if __name__=='__main__':
 v=read(sys.argv[1]+'.txt')
 prune(v)
 widen(v)
 a=save(v,sys.argv[2])
