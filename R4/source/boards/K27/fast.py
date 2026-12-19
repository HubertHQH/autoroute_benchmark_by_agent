s=open('early.py').read().replace("if not l&L or","if not l&L or").replace("l!=3","l!=63").replace("add(n,3,X","add(n,63,X").replace("ok(n,3,X","ok(n,63,X").replace("add(n,3,x","add(n,63,x").replace("ok(n,3,x","ok(n,63,x").replace("add(-1,3","add(-1,63").replace("l=3 if","l=63 if").replace("l==3","l==63")
s=s.replace("y>189.4 and not (145.5<x<195.8 and y<193.75)","y>189.4 and not (145.5<x<195.8 and (y<193.75 or l in (1,2) and (x<155.8 or x>158.5)))")
s=s.replace("  for l,x,y,c,ref in by[n]:","""  for l,x,y,c,ref in by[n]:
   if ref=='J10':
    if not link(n,l,x,197.3,x,193.55,.18,c,True):link(n,l,x,197.3,x,193.55,.18,c)
    continue""")
s=s.replace(" def link(n,l,x,y,X,Y,w,c,v=False):"," def link(n,l,x,y,X,Y,w,c,v=False,test=False):").replace("  for u,t in pts:add","  if test:return True\n  for u,t in pts:add").replace("'F' if l==1 else 'B'","{1:'F',2:'B',4:'In2',8:'In4',16:'In6',32:'In9'}[l]")
s=s.replace(" print(len(res))","""  for d,i,j in sorted((math.dist(a[1:3],b[1:3]),i,j) for i,a in enumerate(q) for j,b in enumerate(q[:i])):
   if groups[i]==groups[j] or d>90:continue
   l,x,y,c,_=q[i];L,X,Y,_,_=q[j]
   if l==L and d<15:
    if any(link(n,l,x,y,u,t,.1,c,False,True) and link(n,l,X,Y,u,t,.1,c,False,True) and link(n,l,x,y,u,t,.1,c) and link(n,l,X,Y,u,t,.1,c) for u,t in [(x,Y),(X,y),((x+X)/2,y),((x+X)/2,Y),(x,(y+Y)/2),(X,(y+Y)/2)]):
     groups=[groups[i] if a==groups[j] else a for a in groups];continue
   if len(q)>3:continue
   def find(l,x,y):
    for i in range(5,14,2):
     for a,b in [(1,1),(-1,-1),(-1,1),(1,-1),(1,0),(0,1),(-1,0),(0,-1)]:
      u,t=x+a*i/10,y+b*i/10
      if link(n,l,x,y,u,t,.1,c,True,True):return (u,t)
   a=find(l,x,y);b=find(L,X,Y)
   if a and b and math.dist(a,b)>.7:
    for z in (4,8,16,32):
     if link(n,z,*a,*b,.1,c):
      link(n,l,x,y,*a,.1,c,True);link(n,L,X,Y,*b,.1,c,True)
      groups=[groups[i] if k==groups[j] else k for k in groups];break
 print(len(res))""")
open('early2.py','w').write(s)
