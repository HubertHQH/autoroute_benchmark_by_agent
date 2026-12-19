from finish import *
def chamfer(src,dst):
 rows=[]
 for line in open(src):
  n,z,a,b,c,d,w=map(float,line.split())
  rows.append([int(n),int(z),a,b,c,d,w])
 todo=[]
 for via in list(rows):
  n,z,x,y,a,b,w=via
  if b!=135.15:continue
  for idx,t in enumerate(rows):
   if t==via or t[:2]!=via[:2] or t[3]!=y or t[5]!=y or x not in (t[2],t[4]):continue
   j=2 if t[2]==x else 4
   jump=min(abs(t[2]-t[4]),.889)
   dx=round(jump*(1 if t[6-j]>x else -1),4)
   t[j]=round(x+dx,4)
   via[3]=round(y+jump,4)
   todo.append([n,z,t[j],y,x,via[3],min(w,t[6])])
   break
 rows=[r for r in rows if r[1]==2 or r[2:4]!=r[4:6]]+todo
 dump(rows,dst)
def review(src):
 adj=collections.defaultdict(list)
 for row in open(src):
  n,z,a,b,c,d,w=map(float,row.split())
  if z==2:continue
  adj[n,z,a,b].append((c-a,d-b))
  adj[n,z,c,d].append((a-c,b-d))
 for key,k in adj.items():
  if len(k)<2:continue
  n,z,a,b=key
  if any(math.hypot(x-a,y-b)<.6 for m,x,y,*_ in pads if n==m):continue
  if len(k)==2 and abs(sum(u*v for u,v in zip(*k)))<1e-7:print('right',key)
  for i,(x,y) in enumerate(k):
   for u,v in k[:i]:
    if x*u+y*v>0.0001:print('acute',key)
if __name__=='__main__':
 src,dst=sys.argv[1:3]
 chamfer(src,dst)
 review(dst)
 stats(dst)
 writeboard(dst,ground(gap=.265,minimum=.24))
 drc(dst)
