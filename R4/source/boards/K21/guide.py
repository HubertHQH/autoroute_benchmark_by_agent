from pathlib import Path
import sys
A=1024*1024
def encode(x,y,l):
 return l*A+round((y-44)*10)*1024+round((x-80)*10)
def path(*pts):
 out=[];z=0
 for pt in pts:
  if type(pt)==int:
   z=pt
   out.append(out[-1]%A+z*A);continue
  x,y=[round(10*n) for n in pt]
  if out:
   dx,dy=x-u,y-v
   d=max(abs(dx),abs(dy))
   assert dx*dy==0 or abs(dx)==abs(dy),(x,y,u,v)
   for i in range(1,d):out.append(encode((u+dx*i/d)/10,(v+dy*i/d)/10,z))
  out.append(encode(x/10,y/10,z))
  u,v=x,y
 return out
def replace(name,save,patch):
 lines=[]
 for line in Path(name+'.paths').read_text().splitlines():
  i,a,b,n,*pts=map(int,line.split())
  lines.append(' '.join(map(str,[i,a,b,n,*patch.get(n,pts)])))
 Path(save+'.paths').write_text('\n'.join(lines)+'\n')
s=Path('polish5.paths').read_text().splitlines()
tail=list(map(int,next(l for l in s if l.split()[3]=='151').split()[4:]))
tail=tail[tail.index(encode(140,84.6,1)):]
p151=path((165.3,62.9),(164.8,63.4),1,(144.2,84),(141.2,84),(140.6,84.6)) + [encode(140+i/10,84.6,1) for i in range(5,0,-1)]+tail
p152=path((170.3,65.1),(166.8,68.6),(166.2,68.6),1,(150.6,84.2),(145.6,84.2),(143.9,85.9),0,(143.6,85.6))
replace('polish5','testpair',{151:p151,152:p152})
