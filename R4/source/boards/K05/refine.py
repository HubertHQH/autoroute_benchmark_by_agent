from stats import *
def pointline(x,y,x1,y1,x2,y2):
 a,b=x2-x1,y2-y1
 if not a and not b:return math.hypot(x-x1,y-y1)
 t=max(0,min(1,((x-x1)*a+(y-y1)*b)/(a*a+b*b)))
 return math.hypot(x-x1-t*a,y-y1-t*b)
def distance(x,y,u,v,a,b,c,d):
 if ((u-x)*(b-y)-(v-y)*(a-x))*((u-x)*(d-y)-(v-y)*(c-x))<0 and ((c-a)*(y-b)-(d-b)*(x-a))*((c-a)*(v-b)-(d-b)*(u-a))<0:return 0
 return min(pointline(x,y,a,b,c,d),pointline(u,v,a,b,c,d),pointline(a,b,x,y,u,v),pointline(c,d,x,y,u,v))
def boxdist(x,y,u,v,a,b,w,h,r):
 w=w/2-r;h=h/2-r
 if abs(x-a)<w and abs(y-b)<h or abs(u-a)<w and abs(v-b)<h:return -r
 if abs(w)+abs(h)<1e-6:return pointline(a,b,x,y,u,v)-r
 return min(distance(x,y,u,v,a-w,b-h,a+w,b-h),distance(x,y,u,v,a+w,b-h,a+w,b+h),distance(x,y,u,v,a+w,b+h,a-w,b+h),distance(x,y,u,v,a-w,b+h,a-w,b-h))-r
obs=[list(map(float,row.split()))for row in open('data')]
def test(t,tracks):
 n,x,y,u,v,z,W=t
 for k,a,b,c,d,l,w in tracks:
  if n==k or z!=l and l!=-1 and z!=-1:continue
  r=.204 if k in [34,37] else .151
  if min(x,u)>max(a,c)+1 or min(a,c)>max(x,u)+1 or min(y,v)>max(b,d)+1 or min(b,d)>max(y,v)+1:continue
  if distance(x,y,u,v,a,b,c,d)<r+W/2+w/2:return False
 for k,a,b,w,h,r,l,diff in obs:
  if k==n or not l or (l!=3 and z>=0 and l!=z+1):continue
  if min(x,u)>a+w/2+1 or max(x,u)<a-w/2-1 or min(y,v)>b+h/2+1 or max(y,v)<b-h/2-1:continue
  if boxdist(x,y,u,v,a,b,w,h,r)<(.205 if diff else .152)+W/2:return False
 return True
def inpad(n,x,y,z,margin=.07):
 for k,a,b,w,h,r,l,diff in obs:
  if n!=k or l not in [3,z+1]:continue
  if abs(x-a)<w/2-margin and abs(y-b)<h/2-margin:
   if math.hypot(max(0,abs(x-a)-w/2+r),max(0,abs(y-b)-h/2+r))<=max(0,r-margin):return True
 return False
def trim(tracks):
 # Replace extremely short segments wholly inside the pad
 res=[]
 for i,t in enumerate(tracks):
  n,x,y,u,v,z,w=t
  if z>=0 and n not in (34,37) and math.hypot(x-u,y-v)<.265:
   if inpad(n,x,y,z,w*.52) and inpad(n,u,v,z,w*.52):continue
  res.append(t)
 return res
def widen(tracks):
 for group,limits in [([4,15,29,35,36,82],[.32,.275,.25]),([28,5,1],[.2]),([52,54,55,62],[.18])]:
  for i,t in enumerate(tracks):
   n,x,y,u,v,z,w=t
   if z<0 or n not in group:continue
   for target in limits:
    if target<=w:break
    if test(t[:-1]+[target],tracks):t[-1]=target;break
 return tracks
def zones():
 return plane('GND','In1')+plane('GND','In6')+plane('VDD','In3')+plane('/Debugger/nRF52_VDD','In4',124,156,97,113.7)
def verify(tracks,tag):
 print(len(tracks),sum(t[-2]==-1 for t in tracks),round(sum(math.hypot(x-u,y-v)for _,x,y,u,v,*_ in tracks),3))
 with open('out'+tag,'w')as f:
  for t in tracks:print(*t,file=f)
 check(build(tracks,zones()),tag)
if __name__=='__main__':
 tracks=read('fixed')+read(sys.argv[1])
 for f in sys.argv[3:]: tracks=globals()[f](tracks)
 verify(tracks,sys.argv[2])

