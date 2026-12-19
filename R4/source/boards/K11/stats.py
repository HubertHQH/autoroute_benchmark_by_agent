import sys,math,collections
from board import nets,pads
def tracks(name):
 for line in open(name):
  n,x,y,z,u,v,w,a,b=line.split()
  yield int(n),float(x),float(y),int(z),float(u),float(v),float(w),int(a),int(b)
def stats(name):
 stats=collections.defaultdict(lambda:[0,0.,0.,0])
 for n,x,y,z,u,v,w,a,b in tracks(name):
  key=(n,min(a,b),max(a,b))
  if z==2: stats[key][0]+=1
  else:
   stats[key][1+z]+=math.hypot(x-u,y-v)
   stats[key][3]+=1
 total=collections.defaultdict(lambda:[0,0.,0.,0])
 for (n,a,b),(vc,fl,bl,sc) in sorted(stats.items()):
  agg=total[n if n in (32,52,53) else 0]
  agg[0]+=vc;agg[1]+=fl;agg[2]+=bl;agg[3]+=sc
  if a<0:continue
  pa,pb=pads[a],pads[b]
  d=math.hypot(pa[1]-pb[1],pa[2]-pb[2])
  if vc or fl+bl>8 or sc>6 or n in range(6,18):
   print(f'{n:3} {nets[n]:24} {a:4} {b:4} {pa[-1]:9} {pb[-1]:9} {d:5.1f} {vc} {fl:5.1f} {bl:5.1f} {sc:2}')
 print(dict(total))
if __name__=='__main__':stats(sys.argv[1])
