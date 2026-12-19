import math,collections,sys
lookup=collections.defaultdict(list)
items=[]
def add(n,l,x,y,u,v,r,rect=False):
 i=len(items);items.append([n,l,x,y,u,v,r,rect])
 for a in range(math.floor(min(x,u)-r),math.floor(max(x,u)+r)+1):
  for b in range(math.floor(min(y,v)-r),math.floor(max(y,v)+r)+1):lookup[a,b].append(i)
def dist(x,y,a,b,u,v):
 dx=u-a;dy=v-b;l2=dx*dx+dy*dy
 t=min(1,max(0,((x-a)*dx+(y-b)*dy)/l2)) if l2 else 0.
 return math.hypot(x-a-t*dx,y-b-t*dy)
for row in open("objects"):
 n,l,h,c,x,y,w,b,d,*_=row.split()
 x,y,w,b,d=map(float,[x,y,w,b,d]);n=int(n);z=-1 if int(h)else int(l)*3
 if int(c):add(n,z,x,y,x,y,max(w/2,d/2+.125 if d else 0))
 else:
  ext=.125 if d else 0
  add(n,z,x-w/2-ext,y-b/2-ext,x+w/2+ext,y+b/2+ext,0,True)
rows=open(sys.argv[1]).readlines()
todo=[]
targets={2:1.,3:.38,4:.32,5:.18,6:.25,1:.25,7:.25,8:.25,9:.3,11:.2,12:.2,13:.25,17:.25,20:.25,34:1.,40:.3,200:.65,250:.65,258:.65,259:.65,349:.25,482:.6}
for idx,row in enumerate(rows):
 n,l,x,y,*r=row.split();n=int(n);x=float(x);y=float(y)
 if l=='v':add(n,-1,x,y,x,y,.2);continue
 u,v=map(float,r[:2])
 if n in targets and len(r)==2:todo.append((-targets[n],idx,len(items)))
 add(n,int(l),x,y,u,v,float(r[2])/2 if len(r)>2 else .055)
def avail(idx):
 n,l,x,y,u,v,_,_=items[idx]
 nearest=2.
 candidates=set()
 for i in range(int(min(x,u)-1),int(max(x,u)+1)+1):
  for j in range(int(min(y,v)-1),int(max(y,v)+1)+1):
   candidates.update(lookup[i,j])
 for j in candidates:
  m,k,a,b,c,d,r,rect=items[j]
  if n==m or k>=0 and l!=k:continue
  if rect:
   g=min(dist(i,h,x,y,u,v) for i in [a,c] for h in [b,d])
   g=min(g,math.hypot(max(0,a-x,x-c),max(0,b-y,y-d)),math.hypot(max(0,a-u,u-c),max(0,b-v,v-d)))
  else:
   g=min(dist(a,b,x,y,u,v),dist(c,d,x,y,u,v),dist(x,y,a,b,c,d),dist(u,v,a,b,c,d))
  nearest=min(nearest,g-r)
 for t in range(math.ceil(math.hypot(u-x,v-y)*10)+1):
  q=t/max(1,math.ceil(math.hypot(u-x,v-y)*10))
  a=x+(u-x)*q;b=y+(v-y)*q
  nearest=min(nearest,a-74.97,175.17-a,b-74.92,129.89-b,max(132.28-a,a-141.03,122.62-b))
 return (nearest-.128)*2
counter=collections.Counter()
for neg,idx,num in sorted(todo):
 cap=min(-neg,avail(num))
 w=max([.11]+[x for x in [.125,.15,.18,.2,.22,.25,.28,.3,.32,.35,.38,.4,.45,.5,.6,.65,.7,.8,1.] if x<=cap])
 items[num][6]=w/2
 counter[w]+=1
 rows[idx]=rows[idx].strip()+' '+str(w)+'\n'
print(counter)
open(sys.argv[2],'w').writelines(rows)
