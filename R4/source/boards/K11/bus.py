from trim import *
B=Board('slid.txt')
from geom import adjust
adjust(B)
for n in (29,48):
 lines=[l for l in B.lines if l[0]==n and l[3]==0]
 B.replace(lines,split(lines,{t[1:3] for t in B.lines if t[0]==n and t[3]==2}))
B.replace([l for l in B.lines if (l[0]==37 and max(l[1],l[4])>118) or (l[0]==38 and l[3]==1 and l[1]>119) or (l[0]==35 and l[1]>119 and l[7]==59 and l[8]==508)],[])
def wire(n,z,*pts):
 a,b={37:(60,507),38:(785,61),35:(59,508)}[n]
 for l in chain(n,a,b,.1524,pts,z):
  if not B.allowed(l):print('check',l)
  B.add(l)
B.add((35,120.40,150.95,2,0,0,.56,59,508))
wire(35,0,(120.40,150.95),(120.40,151.55),(122.25,153.4))
wire(35,1,(119.95,150.65),(120.10,150.65),(120.40,150.95))
wire(38,1,(119.55,151.0),(120.25,151.7),(121.4,151.7),(122.25,150.85))
wire(37,1,(96.45,152.55),(119.55,152.55),(120.05,152.05),(122.55,152.05),(123.75,150.85),(124.75,150.85))
B.save('bus.txt')
