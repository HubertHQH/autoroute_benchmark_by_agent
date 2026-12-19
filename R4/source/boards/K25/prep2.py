from run import *
import math
P=json.load(open('pads.json'))
with open('d2','w') as f:
 for n,ref,num,l,x,y,w,h,s,d,a,r,sw,sh in P:
  k=N.index(n) or 9999
  if ref=='H5' and n:
   if s==6:x=186.3;s=0;k=-1
   elif y>108.3 or x>186.4: continue
  if s==6:w=h=.1;a=0
  if s in (4,1):w=sw;h=sh
  else:a=0
  print(k,l,x,y,w,h,s,d,r if s==4 else min(w,h)/2 if s==0 else 0,a,file=f)
 print(9998,0,165.5,96.65,.57,.501,1,0,0,315,file=f)
 for n,num,p in json.load(open('poly.json')):
  for u,v in zip(p,p[1:]+p[:1]):
   dx=v[0]-u[0];dy=v[1]-u[1]
   print(-N.index(n),1,(v[0]+u[0])/2,(v[1]+u[1])/2,math.hypot(dx,dy)+.006,.006,1,0,0,-math.degrees(math.atan2(dy,dx)),file=f)
