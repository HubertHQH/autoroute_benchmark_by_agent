from board import *
from math import hypot,dist
pad={}
for row in Path('pads.txt').read_text().splitlines():
 n,name,x,y,w,h,r,a,b,d,*_=row.split()
 pad[name]=(float(a),float(b)),float(d)/2,(float(x),float(y))
def read(p,seed):
 tracks=iter((p/f'{seed}.txt').read_text().splitlines())
 paths={}
 for row in (p/f'{seed}.log').read_text().splitlines():
  if '->' not in row:continue
  k,n,a,b,_,_,length,m,l=row.split()
  v=[]
  for j in range(int(m)):
   nn,w,ll,x,y,u,z=next(tracks).split()
   assert n==nn and l==ll
   if not j:v.append((float(x),float(y)))
   v.append((float(u),float(z)))
  paths[int(k)]=(int(n),int(l),a,b,tuple(v))
 return paths
def entry(p,q,name):
 if name not in pad:return p
 c,r,mid=pad[name]
 # end under the plated hole, with at least 0.07 mm penetration
 dx,dy=q[0]-p[0],q[1]-p[1]
 d=hypot(dx,dy)
 dx/=d
 dy/=d
 ax,ay=c[0]-p[0],c[1]-p[1]
 t=ax*dx+ay*dy
 half=(r-.07)**2-(ax*dy-ay*dx)**2
 if half<0:return p
 s=min(t+half**.5,d-.30)
 return p[0]+dx*s,p[1]+dy*s
def output(paths,name):
 length=0
 with open(name,'w') as out:
  for k,(n,l,a,b,v) in sorted(paths.items()):
   w=.6 if n in (1,2,12,33,40) else .4
   v=[entry(v[0],v[1],a),*v[1:-1],entry(v[-1],v[-2],b)]
   for p,q in zip(v,v[1:]):
    length+=dist(p,q)
    print(n,w,l,*[f'{x:.6f}' for x in (*p,*q)],file=out)
 print('Length',length)
def generate(paths,name,gap=.45):
 out=name+'.txt'
 output(paths,out)
 b=make(out,conn='',gap=gap).replace('thermal_bridge_width 0.45','thermal_bridge_width 0.4')
 return test(b,name)
if __name__=='__main__':
 paths=read(Path('search4'),sys.argv[1])
 generate(paths,sys.argv[2])
