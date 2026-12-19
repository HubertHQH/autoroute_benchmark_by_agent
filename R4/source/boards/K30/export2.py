import sys,collections,math
W,H=1232,1752
S=W*H
def xy(p):return (p%W-W//2)/5,(p%S//W-H//2)/5
def grid(x,y,l=0):return round(x*5)+W//2+(round(y*5)+H//2)*W+l*S
def readpaths(name):
 for row in open(name+'.paths'):
  n,a,b,c,*p=map(int,row.split())
  yield n,a,b,p
def export(name,out):
 geo=[list(map(float,s.split())) for s in open('geo.txt')]
 used=set();vias={};steps=collections.defaultdict(set);m=0
 for n,a,b,p in readpaths(name):
  if not p:m+=1;continue
  for i,t in ((a,p[0]),(b,p[-1])):
   if i>=0 and i not in used and geo[i][11]==2:
    u,v=geo[i][14:16];x,y=xy(t)
    if i in (1216,2211):
     yy=round(y-abs(u-x),6)
     print(n,0,u,v,u,yy,file=out)
     print(n,0,u,yy,x,y,file=out)
    elif abs(u-x)+abs(v-y)>.000001:print(n,0,x,y,u,v,file=out)
   used.add(i)
  for r,s in zip(p,p[1:]):
   if s<0 or s//S!=r//S:
    assert s<0 or s%S==r%S
    assert vias.setdefault(r%S,n)==n
   else:
    d=abs(r-s)
    assert d in [1,W-1,W,W+1]
    steps[n,d].add(min(r,s))
 for p,n in vias.items():print(n,-1,*xy(p),*xy(p),file=out)
 for (n,d),ss in steps.items():
  for p in sorted(ss):
   if p-d in ss:continue
   q=p+d
   while q in ss:q+=d
   print(n,p//S,*xy(p),*xy(q),file=out)
 print('missing links',m,'vias',len(vias))
if __name__=='__main__':
 name=sys.argv[1]
 with open(name+'.txt','w') as f: export(name,f)
