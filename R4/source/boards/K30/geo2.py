import json,math,collections
ps=json.load(open('padsB.json'))
nets=json.load(open('nets.json'))
blocked,dup=json.load(open('skip.json'))
pads=[]
for n,x,y,w,h,a,s,d,_,l,r,k,b,c,t in ps:
 if a%180:w,h,b,c=h,w,c,b
 pads.append((nets.index(n),x,y,w,h,s,d,l,b,c,t))
def dist(x,y,P):
 n,u,v,w,h,s=P[:6]
 return math.hypot(max(0,abs(x-u)-w/2),max(0,abs(y-v)-h/2)) if s else math.hypot(x-u,y-v)-w/2
def stub(i,p):
 n,x,y,w,h,s,d,l,b,c,t=p
 gx,gy=round(x*5),round(y*5)
 if not n or i in blocked or i in dup:return 0,gx,gy,x,y
 if w>.01:return 1,gx,gy,x,y
 if i==1216:return 2,-528,84,-105.65,15.494
 if i==2211:return 2,-509,28,-101.86,3.81
 near=[a for a in pads if a[0]!=n and abs(a[1]-x)<5 and abs(a[2]-y)<5]
 def ok(X,Y):return all(dist(X,Y,a)>=.30001 for a in near)
 def endok(X,Y):return all(dist(X,Y,a)>=.334 for a in near)
 seeds=[(x,y)]
 if not ok(x,y):
  seeds=[(x+r*math.cos(j*math.pi/16),y+r*math.sin(j*math.pi/16)) for r in [.06,.08,.095,.099] for j in range(32)]
  seeds=[(u,v) for u,v in seeds if ok(u,v)]
 vs=[]
 for X in range(gx-3,gx+4):
  for Y in range(gy-3,gy+4):
   if not endok(X/5,Y/5):continue
   for u,v in seeds:
    d=math.hypot(X/5-u,Y/5-v)
    if d<.7 and all(ok(u+(X/5-u)*j/20,v+(Y/5-v)*j/20) for j in range(1,20)):
     vs.append((d+math.hypot(x-u,y-v),X,Y,u,v))
 if not vs:
  print('cannot',i,ps[i])
  return 0,gx,gy,x,y
 _,X,Y,u,v=min(vs)
 return 2,X,Y,round(u,6),round(v,6)
with open('geo.txt','w') as f:
 for i,p in enumerate(pads):
  print(*p,*stub(i,p),file=f)
with open('names.txt','w') as f:
 for n in nets:print(n,file=f)
print('pads',len(pads))
