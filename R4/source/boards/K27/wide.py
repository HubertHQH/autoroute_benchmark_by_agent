from convert import *
from math import hypot,ceil
classes={a[1]:a[10] for a in pads}
C=defaultdict(list)
shapes=[]
def add(n,z,x,y,X,Y,r,clearance,box=False):
 idx=len(shapes)
 shapes.append([n,x,y,X,Y,r,clearance,box])
 for k in (range(8) if z<0 else [z]):
  for i in range(int(min(x,X)-r),int(max(x,X)+r)+1):
   for j in range(int(min(y,Y)-r),int(max(y,Y)+r)+1):
    C[k,i,j].append(idx)
 return idx
def obstacles():
 for name,n,ref,num,ls,(x,y),(u,v,a,b),dr,h,ang,cl,loc in pads:
  if not ls:continue
  z=-1 if len(ls)>1 else int(ls==[2])
  c=max((loc or 0)/1e6,.2 if cl=='12V' else .16 if not n else .1)
  if h==0:add(n,z,x,y,x,y,a/2,c)
  else:add(n,z,u,v,u+a,v+b,0,c,True)
 for line in open("copper.dat"):
  z,x,y,a,b=map(float,line.split())
  add(-1,int(z),x-a,y-b,x+a,y+b,0,.1,True)
 for x in [166.5,210.52]:
  for y in [130.5,174.48]:add(-1,-1,x,y,x,y,2.03,.012)
 for x,y in [(123.82,127.98),(123.83,102.64),(169.968,102.656),(123.83,120.654),(136.83,102.66)]:
  add(-1,1,x-1.03,y-.94,x+1.03,y+.94,0,.015,True)
 # Account for the motherboard outline, key slot and keepout
 for x,y,u,v in [(99,99,266,100),(99,99,100,203),(265,99,266,203),(99,188.99,145,202),(196.3,189.95,266,203),(156.2,194.25,158.1,203),(99,201.5,266,204)]:
  add(-1,-1,x,y,u,v,0,.22,True)
def ds(x,y,a,b,u,v):
 dx=u-a;dy=v-b
 if dx==dy==0:return hypot(x-a,y-b)
 t=((x-a)*dx+(y-b)*dy)/(dx*dx+dy*dy)
 if t<=0:return hypot(x-a,y-b)
 if t>=1:return hypot(x-u,y-v)
 return abs((x-a)*dy-(y-b)*dx)/hypot(dx,dy)
def limit(n,z,x,y,u,v,c,desired):
 q=set()
 for i in range(int(min(x,u))-1,int(max(x,u))+2):
  for j in range(int(min(y,v))-1,int(max(y,v))+2):q.update(C[z,i,j])
 for j in q:
  m,a,b,e,f,r,d,rect=shapes[j]
  if m==n:continue
  req=r+max(d,c)+.006
  margin=req+desired*.5
  if min(a,e)>max(x,u)+margin or min(x,u)>max(a,e)+margin or min(b,f)>max(y,v)+margin or min(y,v)>max(b,f)+margin:continue
  if rect:
   gap=min(hypot(max(0,a-x,x-e),max(0,b-y,y-f)),hypot(max(0,a-u,u-e),max(0,b-v,v-f)),
     ds(a,b,x,y,u,v),ds(a,f,x,y,u,v),ds(e,b,x,y,u,v),ds(e,f,x,y,u,v))
  elif a==e and b==f:gap=ds(a,b,x,y,u,v)
  else:gap=min(ds(a,b,x,y,u,v),ds(e,f,x,y,u,v),ds(x,y,a,b,e,f),ds(u,v,a,b,e,f))
  desired=min(desired,2*(gap-req))
  if desired<.116:return .1
 return desired
def target(n,z):
 name=names[n];cl=classes[n]
 if cl=='12V' or name=='+12V' or name.endswith('_local') or 'REG0' in name or 'REG1' in name or 'VIN_BULK' in name:return .55
 if n==553:return .32
 if n in (150,172,820,687,38) or name.startswith('+') or name.endswith('VBUS'):return .30
 if cl=='Supply' or n==6 or name.endswith(('_VDD','_VCORE','AVDDH','AVDDL','_5V','VDDSPD')):return .225
 if cl=='40Ohm-se_DQ':return .38 if z<2 else .148
 if cl=='80Ohm-diff_DQS':return .26 if z<2 else .13
 if cl=='50Ohm-se':return .256 if z<2 else .1
 if cl=='85Ohm-diff_PCIe':return .22 if z<2 else .1
 if cl=='100Ohm-diff':return .16 if z<2 else .1
 return .1
def emit(fn):
 C.clear();shapes.clear();obstacles()
 out=[];vv=set();ss=set();allseg=[]
 for i,n,a,b,p in read(fn):
  for (x,y,z),(u,v,k) in zip(p,p[1:]):
   if z!=k:
    if (n,x,y) in vv:continue
    vv.add((n,x,y))
    X,Y=pt(x,y)
    add(n,-1,X,Y,X,Y,.225,.2 if classes[n]=='12V' else .1)
    out.append(via(n,X,Y))
   else:
    if (x,y)==(u,v):continue
    key=n,z,*sorted([(x,y),(u,v)])
    if key in ss:continue
    ss.add(key)
    t=target(n,z)
    l=hypot(x-u,y-v)/20
    d=max(abs(x-u),abs(y-v))
    # allow neckdowns at constrained parts of long lines
    count=1 if t<=.1 or d<55 else max(1,d//22)
    for j in range(count):
     X,Y=pt(x+(u-x)*(d*j//count)/d,y+(v-y)*(d*j//count)/d)
     U,V=pt(x+(u-x)*(d*(j+1)//count)/d,y+(v-y)*(d*(j+1)//count)/d)
     c=.2 if classes[n]=='12V' else .1
     idx=add(n,z,X,Y,U,V,.05,c)
     allseg.append((idx,n,z,t,j))
 def order(s):
  idx,n,z,t,j=s
  return -(1 if classes[n] in ('Supply','12V') or t>=.3 and not classes[n].startswith('40') else 0)-t
 for idx,n,z,t,j in sorted(allseg,key=order):
  if t<=.1:continue
  _,x,y,u,v,_,c,_=shapes[idx]
  w=limit(n,z,x,y,u,v,c,t)
  options=[t,.4,.3,.25,.2,.16,.148,.13,.12,.1]
  if classes[n] in ('40Ohm-se_DQ','80Ohm-diff_DQS','50Ohm-se','100Ohm-diff','85Ohm-diff_PCIe'):
   options=[t,.148 if t>=.2 else .1,.1]
  width=max(q for q in options if q<=max(.1,w)+1e-7)
  shapes[idx][5]=width/2
 lens=defaultdict(Counter)
 lines=[]
 for idx,n,z,t,j in allseg:
  _,x,y,u,v,r,c,_=shapes[idx]
  w=r*2
  key=classes[n] if n not in zones else names[n]
  lens[key][w]+=hypot(x-u,y-v)
  if lines and j and w==lines[-1][-1]:lines[-1][4:6]=u,v
  else:lines.append([n,layers[z],x,y,u,v,w])
 for g,l in lens.items():print(g,round(sum(l.values()),1),{k:round(v,1) for k,v in sorted(l.items())})
 for l in lines:out.append(seg(*l))
 print('Vias',len(vv),'Tracks',len(lines))
 return out
if __name__=='__main__':write(emit(sys.argv[1]),sys.argv[2])

