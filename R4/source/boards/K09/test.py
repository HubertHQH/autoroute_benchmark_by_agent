from opt import *
std=[0,28,30,31,32,35,37,38,39,51,52,49,50,48,54,53,55,57,56,59,58,60,61,62,63,46,47,42,44,41,43,45,40,36,29,33,27,34,1]
def once(name,order=std,extra=[135,520,.32,3,26],T=None,force=True):
 if T==None:T=base()
 with open(name+'.in','w') as out:
  print(sum(map(len,P.values())),file=out)
  for n,A in P.items():
   for a in A:print(n,*a,file=out)
  print(len(T),file=out)
  for t in T:print(*t,file=out)
  print(*extra,*order,file=out)
 st=time.time()
 with open(name+'.in') as inp,open(name+'.out','w') as out,open(name+'.route','w') as err:
  subprocess.run(['.\\route.exe'],stdin=inp,stdout=out,stderr=err,check=True)
 log=Path(name+'.route').read_text()
 T=load(name)
 print(name,round(time.time()-st,2),'vias',sum(t[1]==4 for t in T),'length',round(sum(math.dist(t[3:5],t[5:]) for t in T)),log[:400],flush=True)
 if force or 'fail' not in log:return check(T,name,False)
if __name__=='__main__':once(sys.argv[1])
