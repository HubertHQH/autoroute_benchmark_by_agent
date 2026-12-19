from manual import *
from polish import strip
def stats(T):
 return sum(t[1]==4 for t in T),round(sum(math.dist(t[3:5],t[5:]) for t in T),2),len(T)
def optimize(T,name,args,template=None):
 st=time.time()
 if template==None:template=stage(0)
 with open(name+'.in','w') as out:
  print(sum(map(len,P.values())),file=out)
  for n,A in P.items():
   for a in A:print(n,*a,file=out)
  for Q in (T,template):
   print(len(Q),file=out)
   for t in Q:print(*t,file=out)
  for row in args:print(*row,file=out)
 with open(name+'.in') as inp,open(name+'.out','w') as out,open(name+'.route','w') as err:
  subprocess.run(['.\\improve.exe'],stdin=inp,stdout=out,stderr=err,check=True)
 print('routing',time.time()-st,Path(name+'.route').read_text()[:1000])
 out=load(name)
 print(stats(T),'to',stats(out))
 return out
if __name__=='__main__':
 Q=optimize(strip('f1'),'op1',[(n,-1,117,950,.35,2,38) for n in [34,27,41,42,43,44,45,36,40,29,33,56,57,58,59,60,61,62,63,55,47,46,31,37,28,30,32,35,38,39]])
 check(Q,'op1')
