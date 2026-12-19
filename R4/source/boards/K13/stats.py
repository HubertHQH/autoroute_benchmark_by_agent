from build import *
import collections
r=collections.defaultdict(list)
for row in open('routes'+sys.argv[1]+'.txt'):
 i,z,x,y,u,v,w=map(float,row.split());r[int(i)].append((int(z),math.hypot(u-x,v-y),w))
def summary(rows):
 L=sum(dd for _,dd,_ in rows)
 return round(L,1),sum(z==-1 for z,_,_ in rows),len(rows),tuple(round(sum(dd for l,dd,_ in rows if l==z),1) for z in range(4)),min(w for z,d,w in rows)
if __name__=='__main__':
 print(summary(sum(r.values(),[])))
 for n in sorted(r):
  a=summary(r[n])
  if (nets[n].endswith(('+','-')) or n<4 or n in [219,164,165,166,175,176,173,174,204,208,209] or a[0]>90 or a[1]>=6):print(n,nets[n].split('/')[-1],*a)
