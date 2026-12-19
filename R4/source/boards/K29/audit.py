import math,sys,collections
from prep import p,names,power
for file in sys.argv[1:]:
 r=collections.defaultdict(lambda:[0,0,0,0])
 for l in open('start.dat'):
  a,b=map(int,l.split()[:2])
  r[p[a][0]][0]+=math.dist(p[a][1:3],p[b][1:3])
 for l in open(file):
  a,b,t,*path=map(int,l.split())
  n=p[a][0];v=r[n];prev=0
  for i,j in zip(path,path[1:]):
   d=j-i
   if abs(d)>2017:
    v[2]+=1;prev=0;continue
   v[1]+=(1 if abs(d) in (1,2016) else math.sqrt(2))*2.54/12
   if prev and prev!=d:v[3]+=1
   prev=d
 print(file,tuple(map(sum,zip(*r.values()))))
 for n in list(dict.fromkeys([n for n in r if names[n] in power or any(w in names[n].upper() for w in ('7M','28M','CLK','OSC','MHZ'))]+sorted(r,key=lambda n:r[n][0]-r[n][1])[:8])):
  a,b,v,t=r[n]
  print(n,names[n],round(a),round(b),v,t)

