import sys,math,collections
def stats(src):
 z=collections.defaultdict(lambda:[0,0,0,0,0,0,0,0])
 names={x[0]:x[10] for x in [l.split() for l in open("pads.txt")]}
 for l in open(src):
  n,k,x,y,X,Y,*_=l.split()
  v=z[n]
  if k=='-1':v[0]+=1
  else:
   v[1+int(k)]+=math.dist((float(x),float(y)),(float(X),float(Y)))
   v[-1]+=1
 for n,v in sorted(z.items(),key=lambda i:-sum(i[1][1:-1])):
  if sum(v[1:-1])>6:print(n,names[n],v[0],*(round(x,1) for x in v[1:4]),v[-1])
 print(len(z),[round(sum(a),2) for a in zip(*z.values())])
if __name__=='__main__':stats(sys.argv[1])
