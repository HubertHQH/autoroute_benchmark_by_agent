import collections,math,sys
def prepare(src):
 global pads,ends,segs
 pads=collections.defaultdict(list)
 for line in open('pads.txt'):
  t=line.split();n=int(t[0]);z=int(t[11])//2
  x,y,w,h,theta=map(float,t[3:8])
  if int(theta)%180:w,h=h,w
  a,b=w/2,h/2
  if int(t[8]) in (0,2):rad=min(a,b)
  elif int(t[8])==4:rad=float(t[12])/1e6
  else:rad=0
  for l in (range(4) if float(t[9]) else [z]):pads[n,l].append((x,y,a,b,rad,t[1]))
 ends=collections.defaultdict(list);segs=[]
 for i,line in enumerate(open(src)):
  t=line.split();n,l=map(int,t[:2])
  if l<0:
   segs.append((line,None))
   continue
  x,y,u,v,w=map(float,t[2:]);a=(x,y);b=(u,v)
  segs.append((line,(n,l,a,b,w)))
  ends[n,l,a].append((b,i));ends[n,l,b].append((a,i))
def depth(p,pad):
 x,y,a,b,r,_=pad
 u=abs(x-p[0])-a+r;v=abs(y-p[1])-b+r
 return r-math.hypot(max(0,u),max(0,v))-min(max(u,v),0)
def findcorners():
 vias={tuple(map(float,line.split()[2:4])) for line,a in segs if a is None}
 for (n,l,p),nb in ends.items():
  if len(nb)!=2 or p in vias:continue
  (a,i),(b,j)=nb
  dot=(a[0]-p[0])*(b[0]-p[0])+(a[1]-p[1])*(b[1]-p[1])
  if dot<-1e-6:continue
  if any(depth(p,pad)>0 for pad in pads[n,l]):continue
  print(n,l,p,'to',a,b,'width',segs[i][1][-1],segs[j][1][-1])
if __name__=='__main__':
 prepare(sys.argv[1])
 findcorners()
