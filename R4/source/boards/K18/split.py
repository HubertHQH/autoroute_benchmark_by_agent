from collections import defaultdict
import sys,math
def split(path,dest):
 lines=[s.split() for s in open(path)]
 pts=defaultdict(set)
 def xy(s):
  return tuple(round(float(x)*1e6) for x in s)
 for n,l,x,y,*t in lines:
  if l=='-1':
   for a in range(6):pts[n,str(a)].add(xy((x,y)))
  else:pts[n,l].update((xy((x,y)),xy(t[:2])))
 with open(dest,'w') as f:
  for n,l,x,y,*t in lines:
   if l=='-1':
    print(n,l,x,y,file=f)
    continue
   a,b=xy((x,y));c,d=xy(t[:2]); i,j=c-a,d-b
   p=sorted(((u-a)*i+(v-b)*j,u,v) for u,v in pts[n,l] if (u-a)*j==(v-b)*i and 0<=(u-a)*i+(v-b)*j<=i*i+j*j)
   for (_,u,v),(_,r,s) in zip(p,p[1:]):
    print(n,l,*(f'{z/1e6:.6f}' for z in (u,v,r,s)),t[2],file=f)
if __name__=='__main__':split(*sys.argv[1:])
