from pathlib import Path
import math,re,collections
raw=next(Path('input').glob('*.kicad_pcb')).read_text(encoding='utf8')
nets={int(i):n for i,n in re.findall(r'^  \(net (\d+) "([^"]*)"',raw,re.M)}
def nums(s,k,d=[]):
 m=re.search(r'\('+k+r' ([^\)"]+)',s)
 return list(map(float,m[1].split())) if m else d
pads=[]
for f in raw.split('\n  (footprint ')[1:]:
 f=f.split('\n  )')[0]
 head=f.split('(pad "')[0]
 x,y,a=(nums(head,'at')+[0])[:3]
 ref=re.search(r'fp_text reference "([^"]*)"',head)[1]
 for p in f.split('(pad "')[1:]:
  i,kind,shape=p.split()[:3]
  dx,dy,b=(nums(p,'at')+[0])[:3]
  pos=complex(x,y)+complex(dx,dy)*complex(math.cos(math.radians(a)),-math.sin(math.radians(a)))
  w,h=nums(p,'size')
  
  
  layer=3 if kind=='thru_hole' else int('layers "B.Cu"' in p)
  net=int(m[1]) if (m:=re.search(r'\(net (\d+)',p)) else 0
  clr=max(.127,nums(p,'clearance',nums(head,'clearance',[0]))[0])
  pads.append((net,round(pos.real,6),round(pos.imag,6),layer,w,h,int(shape!='rect'),nums(p,'drill',[0])[0],clr,b,ref+'.'+i[:-1]))
if __name__=='__main__':
 with open('pads','w') as out:
  for t in pads:print(*t,file=out)
 print(len(pads),collections.Counter(t[3] for t in pads),collections.Counter(t[8] for t in pads))
 for n,c in collections.Counter(t[0] for t in pads).most_common():
  if c>5:print(n,nets[n],c)
