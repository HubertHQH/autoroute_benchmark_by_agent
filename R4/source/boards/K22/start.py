from plan import *
def launch():
 a=json.load(open('base5.json'))
 fixed=[];taps=set()
 for i,q in enumerate(a):
  n,l,x,y,u,v,w=q
  if l==-1 and x>124.8 and x<153 and y>160.9 and y<189:
   t=fixed.pop()
   assert t[4:6]==[x,y]
   taps.add(tuple(t[:4]))
  else:fixed.append(q)
 jobs=[]
 for row in open('jobs5'):
  i,n,x,y,l,u,v,o,w,g=row.split()
  i,n,x,y,l,u,v,o=int(i),int(n),float(x),float(y),int(l),float(u),float(v),int(o)
  if n in (11,38,595,596) or i>10000:continue
  if 25<=i<=40 and n==1 and 125<x<153 or 330<=i<=333 or 360<=i<=362:
   for X,Y,L in [(x,y,l),(u,v,o)]:
    if any(q[2]==n and q[14] and q[14][0]==(0 if L==0 else 2) and hypot(q[5]-X,q[6]-Y)<.01 for q in p):taps.add((n,L,X,Y))
   continue
  if i==228:u=124.45
  jobs.append((i,n,x,y,l,u,v,o))
 for i,(n,l,x,y) in enumerate(sorted(taps)):
  jobs.append((2000+i,n,x,y,l,0,0,-1))
 for i,v in results('result4').items():
  if v[0][0] in (11,38,595,596) or i>=10000:fixed+=v
 makegeo(fixed)
 order(jobs)
 json.dump(fixed,open('base.json','w'))
if __name__=='__main__':launch()
