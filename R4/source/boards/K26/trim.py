from pathlib import Path
import sys,math
def trim(src,dst):
 out=[]
 for l in Path(src).read_text().splitlines():
  n,layer,x,y,X,Y,w=l.split()
  if out and int(layer)>0:
   m,k,x0,y0,x1,y1,z=out[-1].split()
   if (m,k,x1,y1,z)==(n,layer,x,y,w):
    a,b=float(x)-float(x0),float(y)-float(y0)
    c,d=float(X)-float(x),float(Y)-float(y)
    if abs(a*d-b*c)<1e-8:
     out.pop()
     if (x0,y0)==(X,Y):continue
     l=' '.join((n,layer,x0,y0,X,Y,w))
  out.append(l)
 Path(dst).write_text('\n'.join(out)+'\n')
if __name__=='__main__':trim(*sys.argv[1:3])
