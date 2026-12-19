import sys,json,math,collections
from math import hypot
nm=json.load(open('nets.json'));geo=[list(map(float,row.split())) for row in open('geo.txt')]
primary={'GND','+5V','+12V','-12V','+12V_USER','+5V_USER','-12V_USER','-5V'}
power=primary|{'+AUD','+AV','-AV','+AVID','+5JOY'}
def pseg(x,y,p,q,u,v):
 dx=u-p;dy=v-q
 t=max(0,min(1,((x-p)*dx+(y-q)*dy)/(dx*dx+dy*dy+1e-24)))
 return hypot(x-p-dx*t,y-q-dy*t)
def ss(x,y,u,v,a,b,c,d):
 if ((u-x)*(b-y)-(v-y)*(a-x))*((u-x)*(d-y)-(v-y)*(c-x))<0 and ((c-a)*(y-b)-(d-b)*(x-a))*((c-a)*(v-b)-(d-b)*(u-a))<0:return 0
 return min(pseg(x,y,a,b,c,d),pseg(u,v,a,b,c,d),pseg(a,b,x,y,u,v),pseg(c,d,x,y,u,v))
def box(x,y,u,v,a,b,w,h):
 return min(hypot(max(abs(x-a)-w,0),max(abs(y-b)-h,0)),hypot(max(abs(u-a)-w,0),max(abs(v-b)-h,0)),*(pseg(i,j,x,y,u,v) for i in (a-w,a+w) for j in (b-h,b+h)))
def bins(x,y,u,v):
 for i in range(math.floor(min(x,u)/4),1+math.floor(max(x,u)/4)):
  for j in range(math.floor(min(y,v)/4),1+math.floor(max(y,v)/4)):yield (i,j)
def widen(infile,outfile):
 data=[]
 for row in open(infile):
  n,l,x,y,u,v,*ww=map(float,row.split())
  data.append([int(n),int(l),x,y,u,v,ww[0] if ww else (.5 if l<0 else .2)])
 index=collections.defaultdict(list)
 for j,(n,l,x,y,u,v,w) in enumerate(data):
  for q in bins(x,y,u,v):index[q].append(j)
 for j,(n,x,y,w,h,s,d,l,b,c,t,*ext) in enumerate(geo):
  rx=max(w,b)/2;ry=max(h,c)/2
  for q in bins(x-rx,y-ry,x+rx,y+ry):index[q].append(-1-j)
 stats=collections.Counter()
 for j,(n,l,x,y,u,v,w) in enumerate(data):
  if nm[n] not in power or l not in (0,1):continue
  aim=.4 if nm[n] in primary else .3
  if hypot(x-u,y-v)<.15:aim=.24
  r=min(aim/2,121.039-max(abs(x),abs(u)),172.347-max(abs(y),abs(v)))
  cand=set()
  for q in bins(min(x,u)-1,min(y,v)-1,max(x,u)+1,max(y,v)+1):cand.update(index[q])
  for i in cand:
   if i<0:
    N,a,b,W,H,s,d,mask,B,C,t=geo[-1-i][:11]
    if n==N or not (int(mask)>>l&1):continue
    if l==1:W,H,s=B,C,t
    dc=pseg(a,b,x,y,u,v)
    dd=box(x,y,u,v,a,b,W/2,H/2) if s else dc-W/2
    r=min(r,dd-.201)
    if d:r=min(r,dc-d/2-.251)
   else:
    N,L,a,b,c,d,W=data[i]
    if n==N or L>=0 and L!=l:continue
    dd=ss(x,y,u,v,a,b,c,d)
    r=min(r,dd-W/2-.201)
   if r<.12:break
  w=max(t for t in (.2,.25,.3,.35,.4) if t<=max(.2,2*r))
  data[j][6]=w
  stats[nm[n],w]+=round(hypot(u-x,v-y),3)
 with open(outfile,'w') as f:
  for row in data:print(*row,file=f)
 print('outer power width / length',[(a,w,round(d,1)) for (a,w),d in sorted(stats.items()) if a in ('GND','+5V','+12V','-12V')])
if __name__=='__main__':widen(sys.argv[1],sys.argv[2])
