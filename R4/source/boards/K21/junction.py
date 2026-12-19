from finish import *
def split(name,dest):
 lines=[list(map(float,line.split())) for line in Path(name+'.txt').read_text().splitlines()]
 nodes=set()
 for n,x,y,l,u,v,z,w in lines:
  if l==z:nodes.add((n,l,round(x*10),round(y*10)));nodes.add((n,l,round(u*10),round(v*10)))
  else:
   for t in [0,2,5,7]:nodes.add((n,t,round(x*10),round(y*10)))
 count=0
 with open(dest+'.txt','w') as f:
  for n,x,y,l,u,v,z,w in lines:
   n,l,z=map(int,[n,l,z])
   a,b,c,d=map(lambda t:round(t*10),(x,y,u,v))
   k=max(abs(c-a),abs(d-b))
   for i in range(1,k):
    X,Y=a+(c-a)*i//k,b+(d-b)*i//k
    if (n,l,X,Y) in nodes:
     print(n,x,y,l,X/10,Y/10,z,w,file=f)
     x,y=X/10,Y/10
     count+=1
   print(n,x,y,l,u,v,z,w,file=f)
 print('junctions',count)
if __name__=='__main__':split(*sys.argv[1:])
