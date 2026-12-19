from widen import *
from comp import *
# Split at T-junctions and at component land centres, so the rerouter keeps each branch attached.
def make(source):
 F=open('paths.txt','w');B=open('blocks.txt','w');keep=open('unchanged','w')
 split=collections.defaultdict(set);edges=collections.defaultdict(list)
 for n,x,y,z,*p in pads:split[n,z].add(xy(grid(x,y)))
 for s in open(source):
  n,z,x,y,a,b,w=map(float,(s+' 0').split()[:7])
  n=int(n);z=int(z)
  if z==3:
   for l in (0,1):split[n,l].add((x,y))
  if (n in (rf|power)-{269,270,271,272,273,274,277,278,295,296,297,298}) and z in (0,1):
   edges[n,z].append(((x,y),(a,b),w))
  else:
   keep.write(s)
   if z in (0,1,3):print(n,z,x,y,a,b,w,file=B)
 def weight(n):return 0 if n in (250,248,267,168,169,223,237,221) else 1 if n in rf else 2
 chains=[]
 for n,z in edges:
  pts=split[n,z]|split[n,3]
  for a,b,w in edges[n,z]:pts.update((a,b))
  E=collections.defaultdict(set);weights={}
  for a,b,w in edges[n,z]:
   vals=sorted(p for p in pts if dst(complex(*p),complex(*a),complex(*b))<.0001)
   for c,d in zip(vals,vals[1:]):
    E[c].add(d);E[d].add(c);weights[c,d]=weights[d,c]=w
  key={p for p in E if len(E[p])!=2}
  for pd in pads:
   if pd[0]==n and pd[3] in (3,z):
    p=xy(grid(pd[1],pd[2]))
    if p in E:key.add(p)
  done=set()
  for a in sorted(key)+sorted(E):
   for b in sorted(E[a]):
    if (a,b) in done:continue
    path=[a];u=a;v=b
    while (u,v) not in done:
     done.add((u,v));done.add((v,u));path.append(v)
     if v in key or v==a:break
     u,v=v,next(iter(E[v]-{u}))
    if a==v or sum(math.dist(u,v) for u,v in zip(path,path[1:]))<1.3:
     for u,v in zip(path,path[1:]):
      print(n,z,*u,*v,weights[u,v],file=keep);print(n,z,*u,*v,weights[u,v],file=B)
    else:chains.append((n,z,pref(n),path,[weights[u,v] for u,v in zip(path,path[1:])]))
 for n,z,w,ps,ws in sorted(chains,key=lambda t:(weight(t[0]),-math.dist(t[3][0],t[3][-1]))):
  print(n,z,w,len(ps),*(x for p in ps for x in p),*ws,file=F)
 print(len(chains))
if __name__=='__main__':make(sys.argv[1])
