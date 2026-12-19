from merge import *
def patch(source):
 lines=[]
 for s in Path(source).read_text().splitlines():
  n,z,x,y,a,b,*w=map(float,s.split())
  if n==32 and min(y,b)>=132.49:continue
  if n==192 and min(x,a)==102.55 and min(y,b)==143:continue
  if n==218 and min(y,b)>=142.98 and max(y,b)<145 and 101<min(x,a) and max(x,a)<106:continue
  lines.append(s)
 def append(n,z,*pts):
  if z==3:pts=pts*2
  for (x,y),(a,b) in zip(pts,pts[1:]):
   lines.append(f'{n} {z} {x} {y} {a} {b}')
 append(32,0,(95.15,132.5),(95.15,136.25),(101.8,142.9),(105.65,142.9))
 append(218,0,(103.55,143.5),(104.15,143.5),(104.35,143.3),(105.65,143.3))
 append(218,3,(104.15,143.5))
 append(192,0,(102.55,143.5),(101.95,143.5))
 append(192,3,(101.95,143.5))
 return lines
if __name__=='__main__':
 Path('rfpatch').write_text('\n'.join(patch(sys.argv[1]))+'\n')
 merge('rfpatch','merged');expand('merged','mrf');verify('mrf')
