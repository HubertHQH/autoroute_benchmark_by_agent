import write
from write import zone
from check import check
from pathlib import Path
import sys
def clip(pts,axis,value,gt):
 out=[]
 for a,b in zip(pts[-1:]+pts[:-1],pts):
  va=(a[axis]-value)*gt
  vb=(b[axis]-value)*gt
  if va*vb<0:
   w=va/(va-vb)
   out.append(tuple(round(x+(y-x)*w,5) for x,y in zip(a,b)))
  if vb>=0:out.append(b)
 return out
def split(n,l,pts=None,prio=0):
 if pts is None:pts=[(80.55,44.55),(179.45,44.55),(179.45,143.45),(80.55,143.45)]
 coord=[44,60,68,73,78,83,88,93,103,118,144]
 if n==426:coord=[44,70,75,80,144]
 if n not in (423,426):return zone(n,l,pts,prio)
 ret=''
 for a,b in zip(coord,coord[1:]):
  p=clip(clip(pts,1,a-.35,1),1,b+.35,-1)
  if len(p)>=3:ret+=zone(n,l,p,1+coord.index(a)%2)
 return ret
write.zone=split
if __name__=='__main__':
 name=sys.argv[1]
 if sys.argv[2]=='check':
  check(name+'tiles',write.board(name+'.txt'),240)
 else:
  out=Path('stage.tmp')
  out.write_text(write.board(name+'.txt'),encoding='utf8')
  dest=Path('submit')/(sys.argv[2]+'.kicad_pcb')
  assert not dest.exists()
  out.rename(dest)
  print(Path('feedback/clock.json').read_text())
