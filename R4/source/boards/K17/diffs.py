from length import *
pairs=[]
for i,s in names.items():
 if s.endswith('_P') and s[:-2]+'_N' in names.values():pairs.append((i,next(n for n in names if names[n]==s[:-2]+'_N')))
def report(path):
 c=Counter();l=Counter();length=via=0
 for s in open(path):
  n,i,j,z,*_=map(int,s.split());c[n]+=z<0;l[n]+=dist(i,j)
  length+=dist(i,j);via+=z<0
 data=[]
 for a,b in pairs:
  data.append(f'{l[a]:5.1f} {l[b]:5.1f} {c[a]} {c[b]}')
 print(path,'overall',round(length,2),via,'pair skew mean',round(sum(abs(l[a]-l[b]) for a,b in pairs)/len(pairs),3),'via symmetry',sum(c[a]==c[b] for a,b in pairs))
 return data
A=[report(p) for p in sys.argv[1:]]
for i,(a,b) in enumerate(pairs):
 print(names[a],*[k[i] for k in A])
