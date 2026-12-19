import re,math,collections
from pathlib import Path
s=Path('input/Hades.kicad_pcb').read_text(encoding='utf8')
nets={int(n):name.strip('"') for n,name in re.findall(r'^  \(net (\d+) (.*)\)',s,re.M)}
def fld(st,name,default=''):
 m=re.search(r'\('+name+r' ([^()]*)\)',st)
 return m[1] if m else default
def xy(st,name):
 return list(map(float,fld(st,name).split()))+[0.]
P=[]
for mod in s.split('\n  (module ')[1:]:
 x,y,a=xy(mod,'at')[:3]
 co=math.cos(math.radians(a));si=math.sin(math.radians(a))
 ref=re.search(r'\(fp_text reference ("[^"]*"|[^ ]+)',mod)[1]
 for pad in mod.split('\n    (pad ')[1:]:
  pad=pad.split('\n    (')[0].split('\n  )')[0]
  no,kind,shape=pad.split()[:3]
  u,v,b=xy(pad,'at')[:3];w,h,_=xy(pad,'size')
  if b%180==90:w,h=h,w
  net=int(fld(pad,'net',re.search(r'\(net (\d+)',pad)[1] if '(net ' in pad else '0').split()[0])
  layer=fld(pad,'layers').split()[0];dr=fld(pad,'drill','0')
  P.append((net,round(x+co*u+si*v,6),round(y+co*v-si*u,6),w,h,layer,shape,dr,ref+'.'+no,b%90,kind))
if __name__=='__main__':
 print(len(P))
 for i in [5,6,7,9,10,0]:print(collections.Counter(p[i] for p in P).most_common(20))
 print([p for p in P if p[9] or p[0]==0][:30])
 print([p for p in P if p[0] in [1,2]][:10])
