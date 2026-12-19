import sys,json,math,collections
from export2 import *
name=sys.argv[1]
ps=json.load(open('padsB.json'))
lines=open(name+'.txt').readlines()
covered=set();seg=collections.defaultdict(list)
def toseg(x,y,a,b,u,v):
 r,s=u-a,v-b
 t=max(0,min(1,((x-a)*r+(y-b)*s)/(r*r+s*s+1e-28)))
 return math.hypot(x-a-t*r,y-b-t*s)
def on(q):return abs(q*5-round(q*5))<1e-6
ends={}
for i in range(len(ps)):
 n,x,y,w,h,s,d,l,b,c,t,k,gx,gy,u,v=map(float,open('geo.txt').readlines()[i].split()) if False else (0,)*16
for i,line in enumerate(open('geo.txt')):
 n,x,y,w,h,s,d,l,b,c,t,k,gx,gy,u,v=map(float,line.split())
 if k==2 and i not in (1216,2211):ends[n,gx/5,gy/5,u,v]=(x,y)
test={}
for i,line in enumerate(lines):
 n,l,x,y,u,v,*extra=map(float,line.split())
 if l:continue
 if (n,x,y,u,v) in ends:test[i]=(n,*ends[n,x,y,u,v]);continue
 seg[n].append((x,y,u,v))
for i,(n,x,y) in test.items():
 if any(toseg(x,y,*s)<.098 for s in seg[n]):covered.add(i)
print('stubs',len(test),'removed',len(covered))
with open(name+'.trim','w') as f:
 for i,line in enumerate(lines):
  if i not in covered:f.write(line)
