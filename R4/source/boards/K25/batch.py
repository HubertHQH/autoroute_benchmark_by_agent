from pairs import *
import subprocess
f='match3'
for j,(i,m) in enumerate([(1735,1746),(1753,1740),(1644,1650),(1697,1714),(1729,1726),(1772,1760),(1763,1773)]):
 t='adj'+str(j)
 with open(t+'.log','w') as log:subprocess.run(['.\\pair.exe',f,t,str(i),str(m),'16'],stderr=log,check=True)
 if not Path(t+'.state').exists():continue
 def qual(a):
  u,v=metric(a[i][1])[0],metric(a[m][1])[0]
  err=abs(u-v)
  h=sum(len(hs) for _,_,hs in a)
  size=sum(len(ps)for _,ps,_ in a)
  print(i,round(u,2),round(v,2),h,size,flush=True)
  return 2*err+size*.02+h*3
 if qual(list(read(t)))<qual(list(read(f))):
  f=t;print('accepted',t,flush=True)
print(f)
Path('chosen').write_text(f)
