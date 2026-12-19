import sys
from pathlib import Path
def revise(src,dest):
 s=Path(src).read_text()
 for a,b in [('140.536328 121.397157','140.536328 121.497157'),('135.536328 126.397157','135.536328 126.497157')]:
  s=s.replace(a,b)
 s='\n'.join(x for x in s.splitlines() if int(x.split()[0]) not in (346,347,649))+'\n'
 def trace(n,*points):
  nonlocal s
  for (a,b),(c,d) in zip(points,points[1:]):
   assert a==c or b==d or abs(abs(c-a)-abs(d-b))<1e-4
   s+=f'{n} 0 '+ ' '.join(f'{r/10+q:.6f}' for r,q in zip((a,b,c,d),(.036328,-.002843)*2))+' 0.1\n'
 trace(649,(1624.5,788),(1624.5,846.5),(1630,852),(1630,856.5),(1630.5,857),(1630.5,860.5),(1635,865))
 trace(346,(1669.5,788),(1669.5,852.5),(1670,853),(1670,860),(1675,865))
 trace(347,(1680,788),(1680,802),(1675,807),(1675,845),(1680,850),(1680,870),(1685,875))
 Path(dest).write_text(s)
if __name__=='__main__':revise(*sys.argv[1:])
