from raw import *
a=[l.split() for l in open("pads.txt")]
X,Y,D=map(float,sys.argv[2:5])
for i,p in enumerate(a):
 if abs(float(p[7])-X)<D and abs(float(p[8])-Y)<D or p[0]=='761':
  print(i,p[0],p[10],p[11],p[1],p[3:7])
for n,i,j,v in read(sys.argv[1]):
 pts=[(round(x/R+29,2),round(y/R+68,2),z) for x,y,z in map(pt,v) if z in [6,0,3] and abs(x/R+29-X)<D and abs(y/R+68-Y)<D]
 if pts:print(n,i,j,pts[0],pts[-1],[p for p in pts if p[-1]==6])
