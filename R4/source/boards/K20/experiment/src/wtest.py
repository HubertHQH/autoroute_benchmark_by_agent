from exact import *
from netstats import stats
def limitarea(src,out,pts,r):
 lines=[]
 for line in open(src+'.txt'):
  n,x,y,a,u,v,b,w=line.split()
  if n!='2' and a==b and a in ('1','4') and float(w)>.097 and any(min(float(x),float(u))-r<xx<max(float(x),float(u))+r and min(float(y),float(v))-r<yy<max(float(y),float(v))+r for xx,yy in pts):
   line=' '.join((n,x,y,a,u,v,b,'0.097'))+'\n'
  lines.append(line)
 Path(out+'.txt').write_text(''.join(lines))
if __name__=='__main__':
 limitarea('wideA','wideB',[(146.078,69.685)],1.22)
 validate('wideB',15)
