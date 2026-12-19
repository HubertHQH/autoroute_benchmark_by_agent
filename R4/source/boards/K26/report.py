from collections import defaultdict,Counter
from pathlib import Path
import sys,math
names={int(a[0]):a[2] for a in map(str.split,open('nets.log'))}
def stat(file):
 data=defaultdict(lambda:[0,0,0,0])
 lengths=Counter()
 via=Counter()
 for l in Path(file).read_text().splitlines():
  n,ly,x,y,X,Y,w=map(float,l.split())
  if ly<=0:
   data[int(n)][0]+=1;via[ly]+=1
  else:
   d=math.hypot(x-X,y-Y)
   data[int(n)][1]+=d; data[int(n)][2]+=1
   if w<.10:data[int(n)][3]+=d
   lengths[w]+=d
 print('widths',[(w,round(v)) for w,v in lengths.most_common(14)],via)
 for n,(v,length,c,narrow) in sorted(data.items(),key=lambda p:-p[1][0])[:29]:
  print(n,names.get(n),v,round(length,1),c,round(narrow,1))
 if __name__=='__main__':
  with open(file+'.stats','w') as f:
   for n,(v,length,c,narrow) in sorted(data.items()):print(n,names.get(n),v,round(length,2),c,round(narrow,2),file=f)
 return data
if __name__=='__main__':stat(sys.argv[1])
