import json,glob,os,sys,re,math
from collections import defaultdict
pads=json.load(open('pads.json'))
names={a[1]:a[0] for a in pads}
zones={1:[(1,100,100,265,194.25),(10,100,100,265,194.25)],151:[(3,100,100,265,194.25)],797:[(7,110,108,260,188)],553:[(5,172,143,235,181)],35:[(8,146,114,265,194.25)],6:[(5,110,135,155,184)]}
def write(items,fn):
 s=open(glob.glob('input/*pcb')[0],'rb').read().rstrip()[:-1]
 for n in zones:
  assert f'(net {n} "{names[n]}")'.encode() in s
  for l,x,y,X,Y in zones[n]:
   items.append(f'(zone (net {n}) (net_name "{names[n]}") (layer "In{l}.Cu") (hatch edge 0.5) (connect_pads yes (clearance 0.1)) (min_thickness 0.1) (fill yes (thermal_gap 0.25) (thermal_bridge_width 0.3)) (polygon (pts (xy {x} {y})(xy {X} {y})(xy {X} {Y})(xy {x} {Y}))))')
 with open('temp.pcb','wb') as f:f.write(s+b'\n'+('\n'.join(items)+'\n)\n').encode())
 os.rename('temp.pcb',fn)
def seg(n,l,x,y,X,Y,w):return f'(segment (start {x:.6f} {y:.6f})(end {X:.6f} {Y:.6f})(width {w})(layer "{l}.Cu")(net {n}))'
def via(n,x,y):return f'(via (at {x:.6f} {y:.6f})(size 0.45)(drill 0.2)(layers "F.Cu" "B.Cu")(net {n}))'
if __name__=='__main__':
 bins=defaultdict(list);res=[];by=defaultdict(list)
 def add(n,l,x,y,a,b,r,c,p):
  for i in range(int(x-a-r-1),int(x+a+r+1)+1):
   for j in range(int(y-b-r-1),int(y+b+r+1)+1):bins[i,j].append((n,l,x,y,a,b,r,c,p))
 def ok(n,l,x,y,r,c):
  if x<100.5 or x>264.5 or y<100.5 or y>189.4 and not (145.5<x<195.8 and (y<193.75 or l in (1,2) and (x<155.8 or x>158.5))) or y>188.6 and x<145.5 or l==63 and x<105.5:return False
  for N,L,X,Y,a,b,R,C,p in bins[int(x),int(y)]:
   if not l&L or N==n and (l!=63 or not p or vip and p==1):continue
   d=r+R+max(c,C)+.01
   if abs(x-X)>a+d or abs(y-Y)>b+d:continue
   if max(0,abs(x-X)-a)**2+max(0,abs(y-Y)-b)**2<d*d:return False
  return True
 for name,n,ref,num,ls,(x,y),(u,v,a,b),dr,h,ang,cl,loc in pads:
  if not ls:continue
  c=max((loc or 0)/1e6,.2 if cl=='12V' else .15 if not n else .1)
  l=63 if len(ls)>1 else 1 if ls[0]==0 else 2
  r=a/2 if h==0 else 0
  add(n,l,u+a/2,v+b/2,a/2-r,b/2-r,r,c,1)
  if n and l!=63:by[n].append((l,x,y,c,ref))
 def link(n,l,x,y,X,Y,w,c,v=False,test=False):
  if v and not ok(n,63,X,Y,.225,c):return False
  k=math.ceil(math.dist((x,y),(X,Y))/.085)
  if k==0:return False
  pts=[(x+(X-x)*i/k,y+(Y-y)*i/k) for i in range(k+1)]
  if not all(ok(n,l,u,t,w/2,c) for u,t in pts):return False
  if test:return True
  for u,t in pts:add(n,l,u,t,0,0,w/2,c,0)
  res.append(seg(n,{1:'F',2:'B',4:'In2',8:'In4',16:'In6',32:'In9'}[l],x,y,X,Y,w))
  if v:
   res.append(via(n,X,Y));add(n,63,X,Y,0,0,.225,c,2)
  return True
 vip=False
 for x,y in [(166.5,130.5),(166.5,174.48),(210.52,174.48),(210.52,130.48)]:add(-1,63,x,y,0,0,2,0,1)
 for x,y in [(123.82,127.98),(123.83,102.64),(169.968,102.656),(123.83,120.654),(136.83,102.66)]:add(-1,2,x,y,1.03,.94,0,0,1)
 for n in zones:
  count=0
  done=[]
  left=[]
  for l,x,y,c,ref in by[n]:
   if ref=='J10':
    if not link(n,l,x,197.3,x,193.55,.18,c,True):link(n,l,x,197.3,x,193.55,.18,c)
    continue
   if False:continue
   for i in range(5,20):
    d=i*.1
    if any(link(n,l,x,y,x+u*d,y+t*d,.18,c,True) for u,t in [(1,1),(-1,-1),(-1,1),(1,-1),(1,0),(-1,0),(0,1),(0,-1)]):count+=1;done.append((l,x,y));break
   else:left.append((l,x,y,c,ref))
  vip=True
  for l,x,y,c,ref in left:
   if any(d<3 and link(n,l,x,y,X,Y,.16,c) for d,X,Y in sorted((math.hypot(X-x,Y-y),X,Y) for L,X,Y in done if l==L)):done.append((l,x,y));count+=1;continue
   if ok(n,63,x,y,.225,c):
    res.append(via(n,x,y));add(n,63,x,y,0,0,.225,c,2);count+=1;done.extend([(1,x,y),(2,x,y)])
  vip=False
  print(n,count)
 for n,q in by.items():
  if n in zones:continue
  groups=list(range(len(q)))
  for d,i,j in sorted((math.dist(a[1:3],b[1:3]),i,j) for i,a in enumerate(q) for j,b in enumerate(q[:i]) if a[0]==b[0]):
   if d>9 or groups[i]==groups[j]:continue
   l,x,y,c,_=q[i];_,X,Y,_,_=q[j]
   if link(n,l,x,y,X,Y,.1,c):groups=[groups[i] if a==groups[j] else a for a in groups]
  for d,i,j in sorted((math.dist(a[1:3],b[1:3]),i,j) for i,a in enumerate(q) for j,b in enumerate(q[:i])):
   if groups[i]==groups[j] or d>90:continue
   l,x,y,c,_=q[i];L,X,Y,_,_=q[j]
   if l==L and d<15:
    if any(link(n,l,x,y,u,t,.1,c,False,True) and link(n,l,X,Y,u,t,.1,c,False,True) and link(n,l,x,y,u,t,.1,c) and link(n,l,X,Y,u,t,.1,c) for u,t in [(x,Y),(X,y),((x+X)/2,y),((x+X)/2,Y),(x,(y+Y)/2),(X,(y+Y)/2)]):
     groups=[groups[i] if a==groups[j] else a for a in groups];continue
   if len(q)>3:continue
   def find(l,x,y):
    for i in range(5,14,2):
     for a,b in [(1,1),(-1,-1),(-1,1),(1,-1),(1,0),(0,1),(-1,0),(0,-1)]:
      u,t=x+a*i/10,y+b*i/10
      if link(n,l,x,y,u,t,.1,c,True,True):return (u,t)
   a=find(l,x,y);b=find(L,X,Y)
   if a and b and math.dist(a,b)>.7:
    for z in (4,8,16,32):
     if link(n,z,*a,*b,.1,c):
      link(n,l,x,y,*a,.1,c,True);link(n,L,X,Y,*b,.1,c,True)
      groups=[groups[i] if k==groups[j] else k for k in groups];break
 print(len(res))
 write(res,sys.argv[1])

