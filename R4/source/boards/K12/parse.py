from pathlib import Path
import math,re,collections
s=Path("input/ulx3s.kicad_pcb").read_text(encoding='utf8')
nets={int(i):n for i,n in re.findall(r'^  \(net (\d+) "([^"]*)"',s,re.M)}
pads=[]
def field(p,k,d=''):
 m=re.search(r'\('+k+r' ([^)]*)\)',p)
 return m[1] if m else d
def at(p):
 x,y,a,*_=map(float,(field(p,'at')+' 0').split())
 return x,y,a
for f in re.findall(r'^  \(footprint .*?^  \)',s,re.M|re.S):
 ref=re.search(r'fp_text reference "([^"]*)"',f)[1]
 X,Y,a=at(f)
 c=math.cos(math.radians(a)); t=math.sin(math.radians(a))
 for p in re.findall(r'^    \(pad .*?\(tstamp .*?\)\)',f,re.M|re.S):
  x,y,r=at(p); x,y=X+c*x+t*y,Y-t*x+c*y
  w,h=map(float,field(p,'size').split())
  if r%180==90:w,h=h,w
  if r%90:print('angle',r,ref)
  rad=min(w,h)*float(field(p,'roundrect_rratio',0.5 if p.split()[3] in ('oval','circle') else 0))
  n=int(field(p,'net','0').split()[0])
  layers=field(p,'layers')
  l=15 if '*.Cu' in layers else 1 if 'F.Cu' in layers else 8 if 'B.Cu' in layers else 0
  if l:pads.append((n,round(x,6),round(y,6),w,h,rad,l,float(field(p,'clearance',.127)),ref+'.'+p.split()[1].strip('"')))
if __name__=='__main__':
 print(len(pads),collections.Counter(i[0] for i in pads).most_common(30))
 print(*pads[8:12])
 with open('pads','w') as file:
  for p in pads:print(*p,file=file)
