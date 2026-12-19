from raw import *
for n,i,j,v in read(sys.argv[1]):
 if i in map(int,sys.argv[2:]):
  print(n,i,j,len(v),[(round(x/R+29,3),round(y/R+68,3),z) for h,(x,y,z) in enumerate(map(pt,v)) if h==0 or h==len(v)-1 or v[h+1]-v[h]!=v[h]-v[h-1]])
