import json,math
P=json.load(open('pads.json'))
N=['','GND','+3V3']+sorted(set(p[0] for p in P)-{'','GND','+3V3'})
json.dump(N,open('nets.json','w'))
with open('data','w') as f:
 for n,ref,num,l,x,y,w,h,s,d,a,r,sw,sh in P:
  if ref=='H5' and s==6:x=186.3;s=0
  if s==6: w+=.12;h+=.12
  if s==4:w=sw;h=sh
  else:a=0
  print(N.index(n) or 9999,l,x,y,w,h,s,d,r if s==4 else min(w,h)/2 if s==0 else 0,a,file=f)
