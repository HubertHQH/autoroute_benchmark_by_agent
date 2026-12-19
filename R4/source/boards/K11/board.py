import re,math,collections,sys,os
from pathlib import Path
s=Path('input/neapolitan.kicad_pcb').read_text()
def get(st,k,d=''):
 m=re.search(r'\('+k+r' ([^()]+)\)',st)
 return m[1] if m else d
def nums(st,k):
 return list(map(float,get(st,k).split()))+[0]
nets={int(i):name for i,name in re.findall(r'^  \(net (\d+) (.*)\)$',s,re.M)}
pads=[]
for m in s.split('  (module ')[1:]:
 x,y,a=nums(m,'at')[:3]
 c=math.cos(math.radians(a));t=math.sin(math.radians(a))
 ref=m.split('(fp_text reference ')[1].split()[0]
 for p in m.split('(pad ')[1:]:
  p=p.split('\n    (')[0]
  num,typ,sh=p.split()[:3]
  u,v,b=nums(p,'at')[:3]
  w,h=nums(p,'size')[:2]
  if b%180==90:w,h=h,w
  if b%90:w=h=math.hypot(w,h)
  layer=get(p,'layers').split()[0]
  z={'C1F':0,'C4B':1,'*.Cu':2}[layer]
  n=int((re.findall(r'\(net (\d+) ',p) or ['0'])[0])
  cl=max(.1524,float(get(p,'clearance','0')))
  pads.append((n,round(x+u*c+v*t,6),round(y-u*t+v*c,6),z,w,h,int(sh!='rect'),nums(p,'drill')[0],cl,ref+'.'+num))
if __name__=='__main__':
 with open('pads.txt','w') as f:
  for pad in pads:print(*pad,file=f)
 print(len(pads))
 for i in nets:
  ps=[p for p in pads if p[0]==i]
  if len(ps)>=2 and i not in (0,32):print(i,nets[i],' '.join('%s(%g,%g)'%(p[-1],p[1],p[2]) for p in ps))
