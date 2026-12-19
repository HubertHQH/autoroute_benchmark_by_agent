import json,collections,math
from geo2 import pads,dist,nets,ps
blocked,dup=json.load(open('skip.json'))
allbad=[];again=[]
for i in blocked:
 a=pads[i];n,x,y=a[:3];other=[]
 same=[]
 for j,b in enumerate(pads):
  if i==j or abs(x-b[1])>6 or abs(y-b[2])>6:continue
  d=dist(x,y,b)
  if n==b[0]:
   if d<=.001:same.append(j)
  else:other.append((d,j))
 if same:again.append((i,same))
 d,j=min(other)
 allbad.append((d,i,j))
print('bad',len(blocked),'same',again,'overlap',len([v for v in allbad if v[0]<.0005]))
print('max',sorted(allbad)[-10:])
nn=collections.Counter(ps[i][0] for i in blocked)
nn2=collections.Counter(ps[i][0] for i in range(len(ps)))
print('blocked nets',len(nn),'all components blocked',[(n,k) for n,k in nn.items() if k==nn2[n]])
with open('blocked.csv','w',encoding='utf8') as f:
 print('ref,pin,net,x_mm,y_mm,obstruction,pin,other_net,distance_from_center_mm',file=f)
 for d,i,j in sorted(allbad):
  a=ps[i];b=ps[j]
  print(a[10],a[11],a[0],a[1],a[2],b[10],b[11],b[0],round(max(d,0),7),sep=',',file=f)
