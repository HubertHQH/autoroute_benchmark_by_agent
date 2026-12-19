import sys,math,collections
pads=collections.defaultdict(list)
for l in open('pins'):
 n,x,y,w,h,z,r,u=map(float,l.split())
 if n>0:pads[int(n)].append((x,y,w,h,int(z),r))
def inside(p,x,y):
 a,b,w,h,z,r=p
 dx,dy=abs(x/10-a)-w/2+r,abs(y/10-b)-h/2+r
 return math.hypot(max(0,dx),max(0,dy))+min(0,max(dx,dy))<r-.065
removed=0;seen=set()
with open(sys.argv[2],'w')as out:
 for line in open(sys.argv[1]):
  n,z,x,y,a,b=map(int,line.split())
  if z!=2:
   if any((p[4]==3 or p[4]&(1<<z))and inside(p,x,y)and inside(p,a,b)for p in pads[n]):
    removed+=1;continue
   k=(n,z,*sorted([(x,y),(a,b)]))
   if k in seen:removed+=1;continue
   seen.add(k)
  out.write(line)
print(removed,'internal/duplicated')

