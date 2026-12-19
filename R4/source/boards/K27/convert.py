from make import *
from collections import Counter
def read(fn):
 for line in open(fn):
  i,n,a,b,*pts=map(int,line.split())
  yield i,n,a,b,list(zip(*[iter(pts)]*3))
layers=['F','B','In2','In4','In6','In9','In8','In5']
def pt(x,y):return (99+x/20,99+y/20)
def convert(fn):
 out=[];vv=set();ss=set();miss=Counter();cnt=Counter();nvia=Counter()
 for i,n,a,b,pts in read(fn):
  if not pts:
   miss[n]+=1
   continue
  cnt[n]+=1
  for (x,y,z),(u,v,k) in zip(pts,pts[1:]):
   if z==k:
    if (x,y)==(u,v):continue
    key=(n,z,*sorted([(x,y),(u,v)]))
    if key in ss:continue
    ss.add(key)
    out.append(seg(n,layers[z],*pt(x,y),*pt(u,v),.1))
   else:
    assert (x,y)==(u,v)
    if (n,x,y) in vv:continue
    vv.add((n,x,y));nvia[n]+=1
    out.append(via(n,*pt(x,y)))
 print('miss',sum(miss.values()),[(names[n],k) for n,k in miss.most_common(20)], 'via',len(vv),'seg',len(ss))
 return out
if __name__=='__main__':write(convert(sys.argv[1]),sys.argv[2])

