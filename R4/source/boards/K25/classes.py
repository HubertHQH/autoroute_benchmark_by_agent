from audit import *
with open('classes','w') as f:
 for n,r,k,l,x,y,w,h,s,d,*_ in json.load(open('pads.json')):
  if n!='GND' or d:continue
  p=round(20*(x-114))+W*round(20*(y-79))+S*l
  print(p,(1 if r.startswith(('C','U')) else 2 if r.startswith(('J','H','Y')) else 3),file=f)
