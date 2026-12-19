from width import *
def rail(infile,outfile):
 data=[]
 for row in open(infile):
  n,l,x,y,u,v,*ww=map(float,row.split())
  data.append([int(n),int(l),x,y,u,v,ww[0] if ww else (.5 if l<0 else .2)])
 index=collections.defaultdict(set)
 def add(j):
  n,l,x,y,u,v,w=data[j]
  for q in bins(x,y,u,v):index[q].add(j)
 for j in range(len(data)):add(j)
 for j,(n,x,y,w,h,s,d,l,b,c,t,*ext) in enumerate(geo):
  rx=max(w,b)/2;ry=max(h,c)/2
  for q in bins(x-rx,y-ry,x+rx,y+ry):index[q].add(-1-j)
 def maxsize(n,l,x,y,u,v,base):
  aim=.5 if nm[n] in ['+12V','+5V_USER','+12V_USER','-12V'] else .4
  if l>1:aim=.4
  r=min(aim/2,121.039-max(abs(x),abs(u)),172.347-max(abs(y),abs(v)))
  cand=set()
  clear=.201 if l<2 else .56
  for q in bins(min(x,u)-1.4,min(y,v)-1.4,max(x,u)+1.4,max(y,v)+1.4):cand.update(index[q])
  for i in cand:
   if i<0:
    N,a,b,W,H,s,d,mask,B,C,t=geo[-1-i][:11]
    if n==N or not (int(mask)>>l&1):continue
    if l==1:W,H,s=B,C,t
    dc=pseg(a,b,x,y,u,v)
    dd=box(x,y,u,v,a,b,W/2,H/2) if s else dc-W/2
    r=min(r,dd-clear)
    if d:r=min(r,dc-d/2-.251)
   else:
    N,L,a,b,c,d,W=data[i]
    if n==N or L>=0 and L!=l:continue
    dd=ss(x,y,u,v,a,b,c,d)
    r=min(r,dd-W/2-clear)
   if r<=base/2:break
  return max([base]+[w for w in (.25,.3,.4,.5) if w<=2*r])
 def segs(n,l,x,y,u,v,w):
  dx,dy=u-x,v-y;d=hypot(dx,dy)
  k=max(1,int(d/1.15))
  points=[(round(x+dx*i/k,6),round(y+dy*i/k,6)) for i in range(k+1)]
  ww=[maxsize(n,l,*a,*b,w)for a,b in zip(points,points[1:])]
  # suppress short width oscillations
  for i in range(1,len(ww)-1):
   ww[i]=min(ww[i],max(ww[i-1],ww[i+1]))
  for i in range(1,len(ww)):
   ww[i]=min(ww[i],round(ww[i-1]+.15,2))
  for i in range(len(ww)-2,-1,-1):
   ww[i]=min(ww[i],round(ww[i+1]+.15,2))
  i=0
  while i<k:
   j=i+1
   while j<k and ww[i]==ww[j]:j+=1
   yield [n,l,*points[i],*points[j],ww[i]]
   i=j
 out=[];st=collections.Counter();old=collections.Counter();new=collections.Counter()
 for j,row in enumerate(data[:]):
  n,l,x,y,u,v,w=row
  if l<0 or nm[n] not in primary or (nm[n] in ('GND','+5V') and hypot(x-u,y-v)<3):
   out.append(row);continue
  old[nm[n]]+=hypot(x-u,y-v)/w
  for line in segs(*row):
   length=math.dist(line[2:4],line[4:6])
   new[nm[n]]+=length/line[-1]
   st[nm[n],line[-1]]+=length
   out.append(line)
   data.append(line);add(len(data)-1)
 print('segments added',len(out)-j-1)
 print('power track L/W before and after',[(n,round(old[n]),round(new[n])) for n in old])
 with open(outfile,'w')as f:
  for row in out:print(*row,file=f)
if __name__=='__main__':rail(*sys.argv[1:])
