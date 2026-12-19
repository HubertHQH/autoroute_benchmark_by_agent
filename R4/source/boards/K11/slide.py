from tidy import *
B=Board('tidy.txt')
def slide(x,y,u,v):
 via=next(t for t in B.lines if t[3]==2 and t[1:3]==(x,y))
 n=via[0]
 nv=(n,u,v,*via[3:])
 if not B.allowed(nv,[via],margin=.001):print('via rejected',n,x,y);return
 old=[l for l in B.lines if l[0]==n and l[3]!=2 and (x,y) in endpoints(l)]
 new=[]
 for l in old:
  q,r=endpoints(l);q=q if r==(x,y) else r
  sols=[]
  for form in forms(u,v,*q):
   lines=chain(n,l[7],l[8],l[6],form,l[3])
   if all(B.allowed(t,margin=.001) for t in lines):
    sols.append((length(lines[0]) if len(lines)>1 else 0,lines))
  if not sols:print('lead rejected',n,l);return
  new+=min(sols)[1]
 print('moved',x,y,u,v)
 B.replace([via]+old,[nv]+new)
slide(92.35,153.4,92.35,153.44)
slide(113.75,144.15,113.55,144.09)
slide(144.75,158.55,144.38,158.58)
slide(142.55,157.45,142.95,157.4)
slide(109.9,135.25,109.9,135.23)
slide(79,150.4,79,150.55)
slide(70.9,158,70.94,158.08)
slide(105.25,144.5,105.20,144.55)
slide(100.55,150.75,100.55,150.74)
slide(89,156.6,88.90,156.6)
slide(108.6,155.65,108.56,155.61)
slide(91.85,161.4,91.85,161.47)
summary(B);B.save('slid.txt')
