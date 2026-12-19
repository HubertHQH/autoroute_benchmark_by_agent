from parse import *
import sys
name=sys.argv[1]
X,Y,R=map(float,sys.argv[2:5])
for p in pads:
 if abs(p[1]-X)<R and abs(p[2]-Y)<R:
  print(p[3],p[0],p[-1],round(p[1],2),round(p[2],2))
for line in Path(name+'.txt').read_text().splitlines():
 if line.startswith('#'):
  id=line.split()[1];continue
 n,x,y,l,u,v,z,w=map(float,line.split())
 if min(u,x)>X+R or max(u,x)<X-R or min(y,v)>Y+R or max(y,v)<Y-R:continue
 if l!=z or l in (0,7):
  print(id,int(n),int(l) if z==l else 'V',x,y,*([u,v] if l==z else []))
