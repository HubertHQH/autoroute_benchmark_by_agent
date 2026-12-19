from plan import *
def combine(maxd=1.55):
 taps=[];other=[]
 for row in open('neg5.jobs'):
  i,n,x,y,l,u,v,o,w,g=row.split()
  t=(int(i),int(n),float(x),float(y),int(l),float(u),float(v),int(o))
  if int(i)>=2000:taps.append(t)
  else:other.append(t)
 edges=[]
 for i,n,x,y,l,*_ in taps:
  for j,m,u,v,o,*_ in taps:
   if n==m and l==0 and o==11:
    d=hypot(x-u,y-v)
    if d<=maxd:edges.append((d,i,j,(i,n,x,y,l,u,v,o)))
 taken=set()
 for d,i,j,t in sorted(edges):
  if i not in taken and j not in taken:
   taken.update([i,j]);other.append(t)
 other+=[t for t in taps if t[0] not in taken]
 print('shared',len(taken)//2)
 order(other)
if __name__=='__main__':combine()
