from audit import *
from math import gcd
from collections import defaultdict
def canonical(file):
 graph=defaultdict(lambda:defaultdict(set));V=defaultdict(set)
 for line in open(file):
  n,a,b=map(int,line.split()[:3])
  if b==-1:V[n].add(a);continue
  steps=gcd(abs(a%W-b%W),abs(a%S//W-b%S//W))
  inc=(b-a)//steps
  while a!=b:
   q=a+inc
   graph[n][a].add(q)
   graph[n][q].add(a)
   a=q
 for n in sorted(set(graph)|set(V)):
  for h in sorted(V[n]): yield n,h,-1
  g=graph[n]
  def joint(a):return len(g[a])!=2 or sum(g[a])!=a*2 or a%S in V[n]
  for a in sorted(g):
   if not joint(a):continue
   for b in sorted(g[a]):
    if a>=b:continue
    inc=b-a
    while not joint(b):b+=inc
    yield n,a,b
if __name__=='__main__':
 with open(sys.argv[2],'w') as f:
  for line in canonical(sys.argv[1]):print(*line,file=f)
