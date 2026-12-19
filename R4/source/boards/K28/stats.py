from collections import Counter
import sys,math
def stats(s):
 v=Counter();ns=Counter()
 lst=[]; lengths=Counter();lens=0
 for i,l in enumerate(open(s+'.dat')):
  a,b,n,w,count,*p=map(int,l.split())
  if not p:continue
  B=3001*3251
  layers=[q//B for q in p];via=int(b<0)
  length=0
  for k,j in zip(p,p[1:]):
   if j//B!=k//B: via+=1
   else:
    dist=.1016*(math.sqrt(2) if abs(j-k) not in (3001,1) else 1)
    lengths[j//B]+=dist
    length+=dist
  v[via]+=1;ns[n]+=via
  u,t=p[0]%B,p[-1]%B
  ds=.1016*math.hypot(u%3001-t%3001,u//3001-t//3001);lens+=ds
  lst.append((via,round(length,1),round(ds,1),i,n))
 print(s,v,ns.most_common(12));print(lengths,lens,sum(lengths.values()),sum(ns.values()));print(sorted(lst,reverse=True)[:10])
if __name__=='__main__':stats(sys.argv[1])
