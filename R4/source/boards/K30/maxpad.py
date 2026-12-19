import json
nets=json.load(open('nets.json'))
with open('p.txt','w') as f:
 for n,x,y,w,h,a,s,d,_,l,r,k,b,c,t in json.load(open('padsB.json')):
  if l==15:w,h,s=max(w,b),max(h,c),max(s,t)
  if a%180:w,h=h,w
  print(nets.index(n),x,y,w,h,s,d,l,file=f)
