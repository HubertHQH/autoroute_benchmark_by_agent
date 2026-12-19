from build import *
import collections
R=collections.defaultdict(list)
for line in open('routes'+sys.argv[1]+'.txt'):
 n,z,x,y,u,v,w=map(float,line.split())
 R[int(n)].append((z,x,y,u,v,w))
def check(n,other):
 length=0;vias=0;par=0;match=0
 for z,x,y,u,v,w in R[n]:
  if z==-1:vias+=1;continue
  size=math.hypot(u-x,v-y)
  length+=size
  if abs(w-(.182 if n>=189 else width(nets[n])))<.002:match+=size
  d=(u-x)/size;e=(v-y)/size
  spans=[]
  for l,a,b,c,f,g in R[other]:
   if z!=l or abs((c-a)*e-(f-b)*d)>.001:continue
   t=abs((a-x)*e-(b-y)*d)
   if t>.6:continue
   lo,hi=sorted(((a-x)*d+(b-y)*e,(c-x)*d+(f-y)*e))
   if hi>0 and lo<size:spans.append((max(0,lo),min(size,hi)))
  end=0
  for a,b in sorted(spans):par+=max(0,b-max(end,a));end=max(end,b)
 return length,vias,par,match
summary=[0]*4;skew=0
for n in sorted(R):
 if not nets[n].endswith('+'):continue
 m=nets.index(nets[n][:-1]+'-')
 a=check(n,m);b=check(m,n)
 skew+=abs(a[0]-b[0])
 summary=[x+y+z for x,y,z in zip(summary,a,b)]
 print('%3d %s %.2f %.2f  %d %d  par %.0f%% w %.0f%%'%(n,nets[n].split('/')[-1],a[0],b[0],a[1],b[1],100*(a[2]+b[2])/(a[0]+b[0]),100*(a[3]+b[3])/(a[0]+b[0])))
print('Total length %.2f vias %d parallel %.2f width %.2f sum_abs_skew %.2f'%tuple(summary+[skew]))
