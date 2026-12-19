import re,glob,math,collections
from pathlib import Path
src=Path(glob.glob('input/*pcb')[0]).read_text('utf8')
def field(s,k,default=''):
 m=re.search(r'\('+k+r' ([^()]+)\)',s)
 return m[1] if m else default
pads=[]
for m in re.findall(r'\n  \(module .*?\n  \)',src,re.S):
 ref=re.search(r'\(fp_text reference (\S+)',m)[1]
 x,y,*r=map(float,field(m,'at').split())
 a=-math.radians(r[0] if r else 0)
 for p in re.findall(r'\n    \(pad .*?(?=\n    \(|\n  \))',m,re.S):
  _,n,t,sh=p.split()[:4]
  u,v,*rr=map(float,field(p,'at').split())
  X=x+math.cos(a)*u-math.sin(a)*v
  Y=y+math.sin(a)*u+math.cos(a)*v
  w,h=map(float,field(p,'size').split())
  b=rr[0] if rr else 0
  if b%180==90:w,h=h,w
  if b%90:print('rot',ref,b)
  rad=min(w,h)*(.5 if sh in ('circle','oval') else float(field(p,'roundrect_rratio','0')))
  net=int(re.search(r'\(net (\d+)',p)[1]) if '(net ' in p else 0
  layer=field(p,'layers').split()[0]
  pads.append((net,round(X,5),round(Y,5),w,h,rad,{'Top':0,'Bottom':1,'*.Cu':2}[layer],float(field(p,'clearance','0.2')),ref+'.'+n))
if __name__=='__main__':
 print(len(pads),src.count('(pad '),src.count('(module '))
 with open('pads','w') as f:
  for p in pads: print(*p,file=f)
 for i in range(104):
  print(i,' '.join(f'{n}@{x:g},{y:g}'+('B' if l==1 else 'T' if l==2 else '') for k,x,y,w,h,r,l,c,n in pads if k==i))
