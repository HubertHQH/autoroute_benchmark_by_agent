import collections,json,re,math
from pathlib import Path
src=Path('input/operacake.kicad_pcb').read_text()
nets={s.strip('"'):int(i) for i,s in re.findall(r'^  \(net (\d+) (.*)\)$',src,re.M)}
P=collections.defaultdict(list)
for f,k,n,x,y,w,h,t,s,l,d in json.load(open('pads.json')):
 if t%180:w,h=h,w
 P[nets[n]].append((x,y,w,h,s,l,d,f+'.'+k))
if __name__=='__main__':
 for i in range(1,64):
  print(i, ' '.join(f'{f}@{x},{y}' for x,y,w,h,s,l,d,f in P[i] if i!=1 or not d and w<3))
