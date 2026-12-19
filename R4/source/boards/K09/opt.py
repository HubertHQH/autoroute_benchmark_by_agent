from fan import *
from run import load
def run(name,sub=False):
 T=base()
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
