import sys,collections
R=12
W=R*122;H=R*62;S=W*H
def pt(p):
 x=p%W;y=p%S//W;z=p//S
 return x,y,z
def length(v):
 return sum(0 if p//S!=q//S else 1.414 if abs(p-q) in (W-1,W+1) else 1 for p,q in zip(v,v[1:]))/R
def read(f):
 for l in open(f):
  a,b,c,*v=map(int,l.split())
  yield a,b,c,v
if __name__=='__main__':
 paths=list(read(sys.argv[1]))
 print('layer usage',collections.Counter(p//S for _,_,_,v in paths for p in v))
 print('duplicates',sum(len(v)-len(set(v)) for _,_,_,v in paths))
 vv=collections.defaultdict(list)
 for n,i,j,v in paths:
   for p in v:
    if p>=6*S:
      x,y,z=pt(p)
      if any((a-x)**2+(b-y)**2<(.45*R)**2 for a,b in vv[n]):print('close via',n,i,j,x/R+29,y/R+68)
      vv[n].append((x,y))
 print('length',sum(length(v) for _,_,_,v in paths))
 print(sorted([(round(length(v),2),n,i,j) for n,i,j,v in paths],reverse=True)[:12])
