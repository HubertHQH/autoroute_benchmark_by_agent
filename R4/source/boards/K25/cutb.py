from pairs import *
import subprocess
f=sys.argv[1]
A=list(read(f))
c=collections.Counter(n for n,_,_ in A)
for i,(n,ps,hs) in enumerate(A):
 if c[n]!=1 or len(hs)!=3 or 105<=n<=136:continue
 t='cutb'+str(i)
 with open(t+'.log','w') as log:subprocess.run(['.\\cut.exe',f,t,str(i),str(i),'3'],stderr=log,check=True)
 if not Path(t+'.state').exists():continue
 r=list(read(t))
 h=sum(len(hs)for n,ps,hs in r)
 k=sum(len(ps)for n,ps,hs in r)
 print(t,N[n],len(hs),len(r[i][2]),len(ps),len(r[i][1]),h,k,flush=True)
 if k-sum(len(ps)for n,ps,hs in A)<115:
  f=t;A=r;Path('chosen3').write_text(f)
print(f)
