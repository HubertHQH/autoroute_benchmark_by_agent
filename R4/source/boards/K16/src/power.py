from extract import *
from math import dist
from collections import defaultdict
# In2 power distribution, broad trunks from the net ties to the analog and digital loads
vaa=[(61.5,124),(94,124),(94,105),(107,105),(107,122),(114.95,122),(114.95,154),(121,160),(121,169),(91.6,169),(91.6,161.5),(88,161.5),(88,174),(61.5,174)]
vcc=[(61.5,123.7),(93.7,123.7),(93.7,104.7),(107.3,104.7),(107.3,121.7),(115.25,121.7),(115.25,153.85),(121.3,159.85),(121.3,169.3),(91.3,169.3),(91.3,161.8),(88.3,161.8),(88.3,174),(178,174),(178,101),(61.5,101)]
def clusters(n):
 ids=[i for i,p in enumerate(pads) if p[0]==n]
 def d(i,j):return dist(pads[i][1:3],pads[j][1:3])
 groups={i:[i] for i in ids}
 for r,i,j in sorted((d(i,j),i,j) for i in ids for j in ids if i<j):
  if r>3.65:break
  if groups[i] is groups[j]:continue
  merged=groups[i]+groups[j]
  if max(d(u,v) for u in groups[i] for v in groups[j])>5 or len(merged)>5:continue
  if (pads[i][-1].startswith('U17.') and pads[j][-1].startswith('U17.')):continue
  for u in merged:groups[u]=merged
  yield n,i,j,r
 def cost(i):
  p=pads[i];x,y=p[1:3]
  return (p[3]!=3, p[-1][0]=='U', p[-1][0]!='C',sum(d(i,j) for j in groups[i]))
 for i in ids:
  if i==min(groups[i],key=cost) and pads[i][3]!=3:yield n,i,-1,2
if __name__=='__main__':
 with open('clusters','w') as f:
  for n in [218,219]:
   for t in clusters(n):print(*t,file=f)
 with open('planes','w') as f:
  for n,L in [(218,vaa),(219,vcc)]:
   print(n,len(L),*(a for p in L for a in p),file=f)
