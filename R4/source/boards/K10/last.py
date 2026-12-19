from post import *
def rf(items):
 a=[j for j in items if j[0]!=5 and j[0]!=250]
 # Match the centerline from U10 to connector
 a.extend([(250,38.6334,75.311,38.6334,73.6854,.28,'F.Cu'),(5,38.6334,76.281,38.6334,81.1022,.4,'F.Cu'),(5,38.6334,76.281,39.8,76.281,.4,'F.Cu'),(5,39.8,76.281,39.8,76.95,.32,'F.Cu'),(5,39.8,76.95,39.8,76.95,.5,'V'),(5,39.8,76.95,39.8,76.281,.32,'B.Cu')])
 return a
def acute(a):
 end=collections.defaultdict(list)
 for n,x,y,X,Y,w,l in a:
  if l=='V':continue
  end[n,x,y,l].append((X,Y))
  end[n,X,Y,l].append((x,y))
 for k,v in end.items():
  x,y=k[1:3]
  for i,(u,t) in enumerate(v):
   for X,Y in v[:i]:
    if (X-x)*(u-x)+(Y-y)*(t-y)>1e-5:print('acute',k,v)
if __name__=='__main__':
 src,name=sys.argv[1:]
 a=tidy(thicken(rf(read(src+'.txt'))))
 write(name,a)
 report(a)
 acute(a)
 print('Total',sum(math.dist(j[1:3],j[3:5]) for j in a),'Via',sum(j[6]=='V' for j in a))
 local(a,name)
