from raw import *
import math
pd=[l.split() for l in open('pads.txt')]
depth=[0,.39,1.19,1.58,.915,.665]
def cm(v):
 if not v:return 0
 return length(v)+sum(abs(depth[v[i+1]//S]-depth[v[i-1]//S]) for i,p in enumerate(v) if p>=S*6 and i+1<len(v) and v[i-1]<6*S and v[i+1]<6*S)
def stats(file):
 d=collections.defaultdict(float);vs=collections.Counter();cl={}
 for n,i,j,v in read(file):
  p=pd[i][-1]
  if pd[i][9] in ['PoE','Default']:continue
  d[p]+=cm(v);vs[p]+=sum(p0>=6*S for p0 in v);cl[p]=pd[i][9]
 r=[]
 for n in d:
  m=n[:-1]+'P'
  if not n.endswith('_N') or m not in d:continue
  r.append((abs(d[n]-d[m]),n,d[n],d[m],vs[n],vs[m]))
 print(file,len(r),'pairs',round(sum(a[0] for a in r),3),'total skew proxy, vias',sum(vs.values()))
 for s,n,l1,l2,v1,v2 in sorted(r,reverse=True)[:12]:print('%6.2f'%s,n,round(l1,2),round(l2,2),v1,v2)
if __name__=='__main__':
 for file in sys.argv[1:]:stats(file)
