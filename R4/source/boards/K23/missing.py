import sys,collections
ps=[row.split() for row in open("pads.txt")]
f=collections.Counter()
for l in open(sys.argv[1]):
 v=l.split()
 if len(v)==3:
  n,i,j=map(int,v)
  p=ps[i]
  if j>=0:q=ps[j]
  else:q=['-']*13
  print(n,p[-1],p[10],p[11],q[10],q[11])
  f[n]+=1
print(sum(f.values()))
