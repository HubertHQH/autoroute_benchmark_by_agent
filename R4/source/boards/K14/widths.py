import board,sys,json,math,collections,glob
from collections import defaultdict,Counter
from pathlib import Path
# The route grid is translated to align the center lines on U16, U17 and U1.
def real(i):return (round(i[0]*.1-.004,3),round(i[1]*.1+.007,3),i[2])
def grid(pt):
 x,y,l=pt
 return (round((x+.004)*10),round((y-.007)*10),l)
def expand(a,b):
 x,y,l=a;u,v,k=b
 d=max(abs(u-x),abs(v-y))
 if d==0:return [a,b]
 dx=(u-x)//d;dy=(v-y)//d
 return [(x+t*dx,y+t*dy,l)for t in range(d+1)]
def consolidate(file):
 # Coalesce duplicate edges, split connections at via centers and T-junctions
 lines=defaultdict(lambda:defaultdict(set))
 vias=set()
 for n,a,b,path in board.readpaths(file):
  for i,j in zip(path,path[1:]):
   p=grid(i);q=grid(j)
   if p[2]!=q[2]:
    vias.add((p[0],p[1],n))
   else:
    s=expand(p,q)
    for v,w in zip(s,s[1:]):
     if v==w:continue
     lines[n][v].add(w);lines[n][w].add(v)
 segments=[]
 for n,g in lines.items():
  def pivot(i):
   if len(g[i])!=2 or (i[0],i[1],n) in vias:return True
   a,b=g[i]
   return a[0]+b[0]!=2*i[0] or a[1]+b[1]!=2*i[1]
  for p in g:
   if pivot(p):
    for q in sorted(g[p]):
     last=p
     while not pivot(q):
      last,q=q,next(v for v in g[q] if v!=last)
     if p<q:segments.append((n,p,q))
 return sorted(vias),segments
def cls():
 names=json.load(open('names.json',encoding='utf8'))
 classes=json.load(open(glob.glob('input/*pro')[0],encoding='utf8'))['net_settings']
 nc={p['pattern']:p['netclass'] for p in classes['netclass_patterns']}
 w={c['name']:c['track_width'] for c in classes['classes']}
 return {int(n):w[nc.get(v,'Default')]for n,v in names.items()}
widths=cls()
widths.update({191:.381,2:.381,3:.381,126:.508,163:.508,266:.381,271:.381,262:.254})
rs={158,159,212,214}
def render(file,mode=1,thick=.254):
 vias,segs=consolidate(file)
 data=[board.s];bins=defaultdict(list)
 def obstacle(n,l,x,y,u,v,rad,shape=0):
  o=(n,shape,x,y,u,v,rad,(.254 if n in rs else .2032))
  d=rad+1.
  for xx in range(int(min(x,u)-d),int(max(x,u)+d)+1):
   for yy in range(int(min(y,v)-d),int(max(y,v)+d)+1):
    bins[(xx,yy,l)].append(o)
 for line in open('pads'):
  n,mask,x,y,w,h,r,d,a,ref=line.split()
  n=int(n);mask=int(mask)
  x,y,w,h,r,d,a=map(float,[x,y,w,h,r,d,a])
  if a==160 and r==0:w=h=5.2
  for l in range(4):
   if mask>>l&1:obstacle(n,l,x-w/2+r,y-h/2+r,x+w/2-r,y+h/2-r,r,1)
 for i,j,n in vias:
  x,y,l=real((i,j,0))
  for l in range(4):obstacle(n,l,x,y,x,y,.3175,1)
  data.append(f'  (via (at {x} {y}) (size 0.635) (drill 0.254) (layers F.Cu B.Cu) (net {n}))\n')
 def addobs(n,p,q,w):
  x,y,l=real(p);u,v,_=real(q)
  # limit the spatial index overhead for long diagonals
  if abs(x-u)>3 and abs(y-v)>3:
   m=((p[0]+q[0])//2,(p[1]+q[1])//2,l)
   addobs(n,p,m,w);addobs(n,m,q,w)
  else:obstacle(n,l,x,y,u,v,w*.5)
 for n,p,q in segs:addobs(n,p,q,.254)
 def available(n,i):
  X,Y,l=real(i)
  a=min(.5,X-15.765,153.364-X,Y-14.237,99.433-Y)
  for z,shape,x,y,u,v,r,gap in bins[(int(X),int(Y),l)]:
   if z==n:continue
   if shape:
    ds=math.hypot(max(x-X,X-u,0),max(y-Y,Y-v,0))
   else:
    dx=u-x;dy=v-y
    t=max(0,min(1,((X-x)*dx+(Y-y)*dy)/(dx*dx+dy*dy)))
    ds=math.hypot(x+t*dx-X,y+t*dy-Y)
   a=min(a,ds-r-gap)
  return 2*(a-.012)
 stats=defaultdict(Counter);tracks=[]
 def put(n,p,q,w):
  x,y,l=real(p);u,v,k=real(q)
  if p==q:return
  stats[n][w]+=math.hypot(x-u,y-v)
  data.append(f'  (segment (start {x} {y}) (end {u} {v}) (width {w}) (layer {board.ly[l]}) (net {n}))\n')
  tracks.append((n,p,q,w))
  if w>.254:addobs(n,p,q,w)
 for n,p,q in sorted(segs,key=lambda t:(-widths[t[0]],t)):
  width=widths[n]
  if mode==0 or width==.254 or (p[2] in (1,2) and (mode==1 or n in (2,191))):
   put(n,p,q,.254);continue
  path=expand(p,q)
  ws=[available(n,i) for i in path]
  values=[.254]*len(ws)
  for w in [.3048,.381,.508,.635,.762]:
   if w>width:break
   i=0
   while i<len(ws):
    if ws[i]<w:i+=1;continue
    j=i
    while j+1<len(ws) and ws[j+1]>=w:j+=1
    # don't introduce tiny local width changes
    if j-i>=12 or (i==0 and j==len(ws)-1) or (j-i>=7 and (i==0 or j==len(ws)-1)):
     for t in range(i,j):values[t]=w
    i=j+1
  i=0
  while i+1<len(path):
   j=i+1
   while j+1<len(path) and values[j]==values[i]:j+=1
   put(n,path[i],path[j],values[i]);i=j
 print('vias',len(vias),'segments',len(tracks),'length',round(sum(sum(v.values())for v in stats.values()),2))
 for n in [1,2,4,191,192,130]:
  print(n,{k:round(v,1) for k,v in stats[n].items()})
 data.extend([board.zone(191,'GND',1,thick=thick),board.zone(2,'+3.3V',2,thick=thick),')\n'])
 return ''.join(data)
if __name__=='__main__':
 file,tag,mode=sys.argv[1:4]
 data=render(file,int(mode))
 d=board.test(data,tag)
 if not d['unconnected_items'] and sum(e['severity']=='error' for e in d['violations'])==4 and not any('dangling' in e['type'] for e in d['violations']) and len(sys.argv)>4:
  board.submit(data,sys.argv[4])
