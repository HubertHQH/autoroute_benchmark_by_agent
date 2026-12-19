from inspectbin import *
import math
def metrics(net):
 m,paths=net
 l,v,b,r,o=0,0,0,0,0
 layers=collections.Counter()
 for path in paths:
  d=0
  for i,k in enumerate(path):
   if k>>20==6:v+=1
   if i and k>>20==path[i-1]>>20:
    e=k-path[i-1]
    step=.1 if abs(e) in (1,1024) else math.sqrt(2)*.1
    layers[k>>20]+=step
    l+=step
    if d and d!=e:
     b+=1
     ux,uy=(p-q for p,q in zip(point(k)[:2],point(path[i-1])[:2]))
     vx,vy=(p-q for p,q in zip(point(path[i-1])[:2],point(path[i-2])[:2]))
     dot=ux*vx+uy*vy
     if dot<.0001:r+=1
     if dot<-.0001:o+=1
    d=e
   else:d=0
 return l,v,b,r,o,layers
def review(fn,verbose=False):
 data=load(fn)
 q={n:metrics(net) for n,net in data.items()}
 inv={v:k for k,v in names.items()}
 pair=[]
 for n,x in q.items():
  s=names[n]
  if s.endswith('_P') and (m:=inv.get(s[:-1]+'N')) in q:
   y=q[m]
   pair.append((abs(x[0]-y[0]),n,m,x,y))
 def fmt(x):return (round(x[0],1),x[1],[(k,round(l)) for k,l in x[-1].most_common(2)])
 print(fn,tuple(round(sum(x[j] for x in q.values()),2) for j in range(5)),len(pair),round(sum(p[0] for p in pair),2),'skew via',sum(abs(p[3][1]-p[4][1]) for p in pair))
 if verbose:
  for d,n,m,x,y in sorted(pair,reverse=True)[:18]:print(names[n].split('/')[-1],round(d,1),fmt(x),fmt(y))
if __name__=='__main__':
 for f in sys.argv[1:]:review(f,len(sys.argv)==2)
