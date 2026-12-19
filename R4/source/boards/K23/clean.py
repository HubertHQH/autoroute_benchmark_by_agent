from raw import *
import pcb,math
L=[0,2,5,7,4,3,8]
def d(a,b):return math.dist(pt(a)[:2],pt(b)[:2])
def link(a,b):
 assert a//S==b//S
 res=[a]
 while a!=b:
  x,y,z=pt(a);u,v,_=pt(b)
  a+=((u>x)-(u<x))+W*((v>y)-(v<y))
  res.append(a)
 return res
def clean(v):
 while True:
  vias=[j for j,p in enumerate(v) if p>=6*S]
  hit=next(((i,j) for j in vias for i in vias if i<j and d(v[i],v[j])<.45*R),None)
  if not hit:return v
  i,j=hit
  print('merge',pt(v[i]),pt(v[j]))
  if j+1==len(v):v=v[:i+1];continue
  p=v[j+1];q=v[i]%S+p//S*S
  v=v[:i+(v[i-1]//S!=p//S)]+link(q,p)+v[j+2:]
def lines(paths):
 for n,i,j,v in paths:
  v=clean(v)
  a=0
  while a<len(v):
   p=v[a];x,y,z=pt(p)
   if z==6:
    yield f'{n} 8 {29+x/R:.6f} {68+y/R:.6f} 0 0 .45'
    a+=1;continue
   if a+1>=len(v) or v[a+1]//S==6:a+=1;continue
   delta=v[a+1]-p
   a+=1
   while a+1<len(v) and v[a+1]-v[a]==delta:a+=1
   u,w,k=pt(v[a])
   assert k==z
   if x!=u or y!=w:yield f'{n} {L[z]} {29+x/R:.6f} {68+y/R:.6f} {29+u/R:.6f} {68+w/R:.6f} .125'
if __name__=='__main__':
 f=list(lines(read(sys.argv[1])))
 open(sys.argv[2]+'.txt','w').write('\n'.join(f)+'\n')
 pcb.write(f)
 if sys.argv[2].isdigit():pcb.submit(sys.argv[2])
 else:pcb.check(sys.argv[2])
