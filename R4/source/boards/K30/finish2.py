from width import *
def dirs(a,b):
 return round(b[0]-a[0],6),round(b[1]-a[1],6)
def units(a,b):
 dx,dy=dirs(a,b);m=max(abs(dx),abs(dy))
 if m<1e-6:return 0,0
 return round(dx/m,6),round(dy/m,6)
def off(a,b):
 dx,dy=units(a,b)
 return abs(dx) not in (0,1) or abs(dy) not in (0,1)
def addp(a,b,t):
 return round(a[0]+t*b[0],6),round(a[1]+t*b[1],6)
def dot(v,w):return v[0]*w[0]+v[1]*w[1]
def rect(a,b,pad):
 N,u,v,w,h,s,d,mask,B,C,t=pad[:11]
 ds=pseg(u,v,*a,*b)
 return box(*a,*b,u,v,w/2,h/2) if s else ds-w/2
def cells(a,b,d=0):
 x,y=a;u,v=b
 return bins(min(x,u)-d,min(y,v)-d,max(x,u)+d,max(y,v)+d)
def clean(infile,outfile):
 lines=[];index=collections.defaultdict(set);ends=collections.defaultdict(set);via=set()
 def insert(n,l,a,b):
  j=len(lines);lines.append((n,l,a,b))
  if a==b and l>=0:raise ValueError((a,b))
  if l<0:via.add((n,a))
  else:
   ends[n,l,a].add(j);ends[n,l,b].add(j)
  for c in cells(a,b):index[c].add(j)
 def erase(j):
  n,l,a,b=lines[j]
  if l>=0:
   ends[n,l,a].remove(j);ends[n,l,b].remove(j)
  lines[j]=None
 def other(j,p):
  n,l,a,b=lines[j];assert a==p or b==p
  return b if a==p else a
 def clear(n,l,a,b):
  if a==b:return False
  cand=set()
  for c in cells(a,b,1):cand.update(index[c])
  for j in cand:
   if j<0:
    N,u,v,w,h,s,d,mask,B,C,t=geo[-j-1][:11]
    if n==N or not int(mask)>>l&1:continue
    if l==1:w,h,s=B,C,t
    if pseg(u,v,*a,*b)>max(w,h)+.31:continue
    if (box(*a,*b,u,v,w/2,h/2) if s else pseg(u,v,*a,*b)-w/2)<.300001:return False
    if d and pseg(u,v,*a,*b)-d/2<.350001:return False
   elif lines[j]:
    N,L,p,q=lines[j]
    if n==N or L>=0 and l!=L:continue
    if ss(*a,*b,*p,*q)<(.5499999 if L<0 else .3999999):return False
  return True
 terms={}
 for j,row in enumerate(geo):
  n,x,y,w,h,s,d,l,b,c,t,k,gx,gy,u,v=row
  rx=max(w,b)/2;ry=max(h,c)/2
  for q in bins(x-rx,y-ry,x+rx,y+ry):index[q].add(-j-1)
  if k==2:terms[int(n),(u,v)]=(x,y)
 for line in open(infile):
  n,l,x,y,u,v,*w=map(float,line.split());insert(int(n),int(l),(x,y),(u,v))
 count=collections.Counter()
 for j,line in enumerate(lines[:]):
  if not line:continue
  n,l,a,b=line
  if l!=0 or not off(a,b) or (n,b) not in terms:continue
  target=terms[n,b]
  def options():
   for h in (a,b,target):
    for d in ((1,0),(1,1),(1,-1),(0,1)):
     t=dot(d,dirs(a,h))/dot(d,d)
     p=addp(a,d,t)
     if math.dist(p,target)<.098:yield (math.dist(p,target),p)
  ed=ends[n,l,a]-{j}
  if len(ed)==1 and (n,a) not in via:
   k=next(iter(ed));anchor=other(k,a)
   d=units(anchor,a)
   t=dot(d,dirs(anchor,target))/dot(d,d)
   z=addp(anchor,d,t)
   if t>.05 and math.dist(z,target)<.095 and clear(n,l,anchor,z):
    erase(j);erase(k);insert(n,l,anchor,z);count['straight']+=1;continue
  if len(ed)>1 and any(pseg(*target,*a,*other(k,a))<.097 for k in ed):
   erase(j);count['redundant']+=1;continue
  opts=[]
  for err,p in options():
   if not clear(n,l,a,p):continue
   d=units(a,p)
   penalty=sum(1 for k in ed if dot(d,units(a,other(k,a)))>0)
   opts.append((penalty,err,p))
  if opts:
   penalty,err,z=min(opts)
   erase(j);insert(n,l,a,z);count['snap']+=1
 for key in list(ends):
  n,l,a=key;ed=sorted(ends[key])
  if len(ed)!=3 or (n,a) in via:continue
  vs=[units(a,other(k,a)) for k in ed]
  for j in range(3):
   i=(j+1)%3;k=(j+2)%3
   if vs[k]!=(-vs[i][0],-vs[i][1]):continue
   if dot(vs[i],vs[j])==0:continue
   if dot(vs[i],vs[j])<0:i,k=k,i
   b,c=other(ed[i],a),other(ed[j],a)
   if off(a,b) or off(a,c):continue
   step=.2 if dot(vs[i],vs[i])==1 else .4
   p=addp(a,vs[j],step)
   t=step*dot(vs[j],vs[i])/dot(vs[i],vs[i])
   q=addp(a,vs[i],t)
   if math.dist(a,b)<math.dist(a,q)-.001 or math.dist(a,c)<math.dist(a,p)-.001:
    step*=.5
    p=addp(a,vs[j],step)
    q=addp(a,vs[i],t*.5)
    if math.dist(a,b)<math.dist(a,q)-.001 or math.dist(a,c)<math.dist(a,p)-.001:continue
   if not clear(n,l,p,q):continue
   erase(ed[j]);erase(ed[i]);insert(n,l,a,q);insert(n,l,p,q)
   if p!=c:insert(n,l,p,c)
   if q!=b:insert(n,l,q,b)
   count['tee']+=1;break
 for key in list(ends):
  n,l,a=key;ed=sorted(ends[key])
  if len(ed)!=2 or (n,a) in via:continue
  i,j=ed
  b=other(i,a);c=other(j,a)
  if off(a,b) or off(a,c):continue
  d=units(a,b);e=units(a,c);ang=dot(d,e)
  if ang<0:continue
  if any(n==geo[-t-1][0] and math.dist(geo[-t-1][1:3],a)<.6 for u in cells(a,a,.7) for t in index[u] if t<0):continue
  for step in [.4,.2,.15]:
   if ang==0:
    p=addp(a,d,step);q=addp(a,e,step)
   else:
    if dot(d,d)<dot(e,e):p=addp(a,d,step);q=addp(a,e,step)
    else:q=addp(a,e,step);p=addp(a,d,step)
   if math.dist(a,b)<math.dist(a,p)+.09 or math.dist(a,c)<math.dist(a,q)+.09:continue
   if not clear(n,l,p,q):continue
   if math.dist(p,q)<.13:continue
   erase(i);erase(j);insert(n,l,b,p);insert(n,l,p,q);insert(n,l,q,c);count['chamfer']+=1;break
 for key in list(ends):
  n,l,a=key;ed=sorted(ends[key])
  if len(ed)!=2 or (n,a) in via:continue
  i,j=ed;b=other(i,a);c=other(j,a)
  if units(a,b)==units(c,a) and b!=c:
   erase(i);erase(j);insert(n,l,b,c);count['collinear']+=1
 # Optimize tiny SMD terminations using two 45-degree compatible segments
 for j,line in enumerate(lines[:]):
  if not line or not lines[j]:continue
  n,l,a,b=line
  if l or len(ends[n,l,b])!=1 or (n,b) in via or len(ends[n,l,a])!=2 or (n,a) in via:continue
  k=next(iter(ends[n,l,a]-{j}));z=other(k,a)
  if not off(a,b) and dot(units(a,b),units(a,z))<=0:continue
  targets=[v for (m,h),v in terms.items() if m==n and math.dist(v,b)<.101]
  if not targets:continue
  t=targets[0];opts=[]
  for rad in [0,.03,.065,.08,.09,.096,.0985]:
   for i in range(48 if rad else 1):
    r=addp(t,(math.cos(i*math.pi/24),math.sin(i*math.pi/24)),rad)
    dx,dy=dirs(z,r)
    h=min(abs(dx),abs(dy))
    v=math.copysign(h,dx),math.copysign(h,dy)
    for p in (addp(z,v,1),addp(r,v,-1)):
     d1,d2=math.dist(z,p),math.dist(p,r)
     if min(d1,d2)<.036:continue
     if (n,z) not in via and any(dot(units(z,p),units(z,other(m,z)))>0 for m in ends[n,l,z] if m!=k):continue
     if not clear(n,l,p,r) or not clear(n,l,z,p):continue
     opts.append((rad*3+d1+d2+max(0,.09-min(d1,d2))*3,p,r))
  if opts:
   _,p,r=min(opts)
   erase(j);erase(k);insert(n,l,z,p);insert(n,l,p,r);count['tip']+=1
 print(count)
 with open(outfile,'w') as f:
  for line in lines:
   if line:
    n,l,a,b=line
    print(n,l,*a,*b,file=f)
if __name__=='__main__':clean(sys.argv[1],sys.argv[2])
