import pathlib,collections,math,sys
from pathlib import Path
def analyze(file):
 lengths=collections.Counter();widths=collections.Counter();vias=collections.Counter()
 for l in Path(file).read_text().splitlines():
  n,lay,x,y,u,v,w,*other=l.split()
  n=int(n)
  if lay=='v':
   vias[n]+=1
  else:
   d=math.hypot(float(u)-float(x),float(v)-float(y))
   lengths[n]+=d
   widths[w]+=d
 print('length',round(sum(lengths.values()),3),'via',sum(vias.values()),'distribution',sorted((w,round(d,2)) for w,d in widths.items()))
 for n in [1,2,10,12,14,19,20,21,22,79,82,83,84,100]:
  print(n,round(lengths[n],3),vias[n])
if __name__=='__main__':analyze(sys.argv[1])
