from audit import *
import math
depth=[0,1.511,.6897,.8213,1.3865]
def metric(ps):
 lengths=[0.]*5;v=0
 for a,b in zip(ps,ps[1:]):
  if a//S==b//S:lengths[a//S]+=math.hypot(a%W-b%W,a%S//W-b%S//W)*.05
  else:v+=abs(depth[a//S]-depth[b//S])
 return sum(lengths)+v,lengths,v
def pairs(A):
 R={n:(i,ps) for i,(n,ps,hs) in enumerate(A)}
 total=0
 for n in list(range(105,137,2))+[422]:
  a,x=R[n];b,y=R[n+1]
  l1=metric(x);l2=metric(y)
  pset=set(y)
  d=sum(any(p+i+j*W in pset for i in range(-9,10)for j in range(-9,10)) for p in x)/len(x)
  print(N[n].split('/')[-1],a,b,round(l1[0],2),round(l2[0],2),round(l1[0]-l2[0],2),'%.0f%%'%(d*100))
  total+=abs(l1[0]-l2[0])
 print(round(total,3))
if __name__=='__main__':pairs(list(read(sys.argv[1])))
