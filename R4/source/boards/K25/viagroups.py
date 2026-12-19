from audit import *
r=list(read(sys.argv[1]))
with open('groups0') as f,open('groups','w') as o:
 for l in f:
  n,g=map(int,l.split());print(n,g,file=o)
  vias={h for k,ps,hs in r if n==k for h in hs}
  for i in range(g):
   pts=set(map(int,next(f).split()[1:]))
   for p in list(pts):
    if p%S in vias: pts.update([p%S+j*S for j in range(5)])
   print(len(pts),*sorted(pts),file=o)
