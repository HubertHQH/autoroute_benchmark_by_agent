from build import *
def run(name,sub=False):
 T=pwr(initial())
 T=[(n,1 if n==2 and x==122.3 and y==125.2 else l,w,x,y,X,Y) for n,l,w,x,y,X,Y in T]
 for n in (28,30,31,32,35,37,38,39):
  x,y=P[n][0][:2]
  X=61.7 if x<65 else 178.3
  Y=round((y+P[n][1][1])/2,1)
  T.extend([(n,0,.16,x,Y,X,Y),(n,4,.6858,X,Y,X,Y)])
 for n in (29,33,36,40):
  for x,y,*a in P[n][:4]:
   X=65.2 if x<66 else 174.8
   T.extend([(n,0,.16,x,y,X,y),(n,4,.6858,X,y,X,y)])
 for x,X in [(62.463,61.8),(177.537,178.2)]:
  T.extend([(2,0,.2032,x,167.05,X,167.7),(2,4,.6858,X,167.7,X,167.7)])
 with open(name+'.in','w') as out:
  print(sum(map(len,P.values())),file=out)
  for n,A in P.items():
   for a in A:print(n,*a,file=out)
  print(len(T),file=out)
  for t in T:print(*t,file=out)
 st=time.time()
 with open(name+'.in') as inp,open(name+'.out','w') as out,open(name+'.route','w') as err:
  subprocess.run(['.\\route.exe'],stdin=inp,stdout=out,stderr=err,check=True)
 print(time.time()-st,Path(name+'.route').read_text()[:800])
 T=load(name)
 return check(T,name,sub)
def load(name):
 return [(int(n),int(l),*map(float,a)) for n,l,*a in (s.split() for s in Path(name+'.out').read_text().splitlines())]
if __name__=='__main__':run(sys.argv[1],len(sys.argv)>2)
