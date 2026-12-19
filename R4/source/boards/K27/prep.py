from make import *
import collections
with open('pads.dat','w') as out:
 for i,(name,n,ref,num,ls,(x,y),(u,v,a,b),(dx,dy),h,ang,cl,loc) in enumerate(pads):
  if not ls:continue
  layer=-1 if len(ls)>1 else int(ls==[2])
  if ref=='J10':y=197.2
  print(i,n,ref,layer,x,y,u+a/2,v+b/2,a,b,int(h==0),int(n in zones),int(cl=='12V'),int(cl not in ('Default','Supply','12V')),max((loc or 0)/1e6,.2 if cl=='12V' else .15 if not n else .1),file=out)
print(collections.Counter(x[10] for x in pads))

