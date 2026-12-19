import json,collections,math
pads=json.load(open('pads.json'))
nets=['','GND','+5V']+sorted(set(a[0] for a in pads)-{'','GND','+5V'})
with open('p.txt','w') as f:
 for n,x,y,w,h,a,s,d,_,l,r,k in pads:
  if a%180: w,h=h,w
  print(nets.index(n),x,y,w,h,s,d,l,file=f)
json.dump(nets,open('nets.json','w'))
print(collections.Counter((n,l,w==0.001) for n,x,y,w,h,a,s,d,_,l,r,k in pads if n in nets[1:3]))
print([(n, k) for n,k in collections.Counter(a[0] for a in pads).items() if 'CLK' in n])
