from base import *
import math
def read(fn):
 return [[int(n),float(x),float(y),float(u),float(v),int(z),float(w)] for n,x,y,u,v,z,w in (t.split() for t in open(fn))]
def stats(tracks):
 total=0;nv=0;nt=0
 for n,i in sorted(nets.items(),key=lambda p:p[1]):
  a=[(x,y,u,v,l)for k,x,y,u,v,l,w in tracks if k==i]
  if not a:continue
  l=sum(math.hypot(x-u,y-v)for x,y,u,v,z in a)
  vias=sum(z<0 for x,y,u,v,z in a)
  print('%2d %26s %2dv %6.2fmm %2ds '%(i,n[-26:],vias,l,len(a)-vias),','.join(layers[k] for k in sorted(set(z for x,y,u,v,z in a if z>=0))))
  total+=l;nv+=vias;nt+=len(a)-vias
 print(total,nv,nt)
if __name__=='__main__':stats(read(sys.argv[1])+read('fixed'))

