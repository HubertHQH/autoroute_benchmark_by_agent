from pathlib import Path
from parse import pads
def grid(x,y):
 return round((x-138.48)*7.5)+57*6+732*(round((y-87.8)*7.5)+35*6)
def shape(*p):
 route=[grid(*p[0])]
 for dest in p[1:]:
  t=grid(*dest);x=route[-1]
  dx=t%732-x%732;dy=t//732-x//732
  k=max(abs(dx),abs(dy));assert k and (t-x)%k==0
  route.extend(x+(t-x)//k*j for j in range(1,k+1))
 return route
def write(src,dest):
 out=[]
 for l in Path(src+'.state').read_text().splitlines():
  u,v,_,*path=map(int,l.split())
  n=pads[u][0]
  if n==237:path=shape((142.88,81),(143.28,80.6),(143.28,79.1333),(145.8133,76.6))
  if n==245:path=shape((142.88,80.2),(142.88,79.1333),(144.3467,77.6667),(144.3467,76.6))
  if n==243:path=shape((141.28,80.2),(141.28,76.86667),(141.54667,76.6))
  out.append(' '.join(map(str,[u,v,len(path),*path])))
 Path(dest+'.state').write_text('\n'.join(out)+'\n')
 Path(dest+'.links').write_text(Path(src+'.links').read_text())
write('p6','p9')
s=Path('extend.cpp').read_text().replace('if(!e.bad)continue;','if(!e.bad||(e.n>=232&&e.n<=247)||e.n==98||e.n==99||e.n==128||e.n==147)continue;')
Path('gpdi.cpp').write_text(s)
