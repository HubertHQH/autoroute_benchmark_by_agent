from preset import *
def split(a):
 keys=collections.defaultdict(set)
 for n,x,y,X,Y,w,l in a:
  for k in (['F.Cu','B.Cu'] if l=='V' else [l]):keys[n,k].update([(x,y),(X,Y)])
 for n,x,y,X,Y,w,l in a:
  if l=='V':
   yield n,x,y,X,Y,w,l
   continue
  pts=[(u,v) for u,v in keys[n,l] if min(x,X)<=u<=max(x,X) and min(y,Y)<=v<=max(y,Y) and abs((u-x)*(Y-y)-(v-y)*(X-x))<.00001]
  pts.sort(key=lambda p:math.dist(p,(x,y)))
  for (u,v),(U,V) in zip(pts,pts[1:]):yield (n,u,v,U,V,w,l)
def ptdist(x,y,u,v,U,V):
 dx,dy=U-u,V-v
 t=max(0,min(1,((x-u)*dx+(y-v)*dy)/(dx*dx+dy*dy or 1)))
 return math.hypot((x-u)-dx*t,(y-v)-dy*t)
def segdist(x,y,X,Y,u,v,U,V):
 return min(ptdist(x,y,u,v,U,V),ptdist(X,Y,u,v,U,V),ptdist(u,v,x,y,X,Y),ptdist(U,V,x,y,X,Y))
def gap(x,y,X,Y,p):
 u,v=p[1:3];a,b,r=dims(p)
 if max(x,X)<u-a-r-1 or min(x,X)>u+a+r+1 or max(y,Y)<v-b-r-1 or min(y,Y)>v+b+r+1:return 10
 d=min(math.hypot(max(0,abs(s-u)-a),max(0,abs(t-v)-b))for s,t in [(x,y),(X,Y)])
 d=min(d,min(ptdist(s,t,x,y,X,Y) for s in [u-a,u+a] for t in [v-b,v+b]))-r
 if p[7]!='0':d=min(d,ptdist(u,v,x,y,X,Y)-float(p[7])/2-.1)
 return d
def thicken(a):
 a=a.copy()
 for i,(n,x,y,X,Y,w,l) in enumerate(a):
  if l=='V' or w!=.18 or n not in [1,2,5,7,11,16,23,129,250,202,32,33,34,35,36,37,29,31]:continue
  cap=.32 if n in (1,2) else .38 if n in [7,11] else .28
  if n==5:cap=.4
  if n in [1,2] and x<48 and y<60:cap=.45
  d=min(min(x,X)-25.91,124.96-max(x,X),min(y,Y)-25.91,85.09-max(y,Y))
  for p in P:
   if p[0]!=n and p[5] in [l,'*.Cu']:d=min(d,gap(x,y,X,Y,p)-.151)
  for m,u,v,U,V,r,k in a:
   if m==n or k not in [l,'V']:continue
   if max(x,X)<min(u,U)-2 or max(u,U)<min(x,X)-2 or max(y,Y)<min(v,V)-2 or max(v,V)<min(y,Y)-2:continue
   d=min(d,segdist(x,y,X,Y,u,v,U,V)-.151-r/2)
  for ww in [.45,.4,.38,.32,.28,.25,.22,.2]:
   if cap>=ww and d*2>=ww:
    a[i]=(n,x,y,X,Y,ww,l)
    break
 return a
def tidy(a):
 def inside(p,x,y):
  if p[6]=='custom':return False
  b,c,r=dims(p)
  return math.hypot(max(0,abs(x-p[1])-b+.04),max(0,abs(y-p[2])-c+.04))<=r
 by=collections.defaultdict(list)
 for p in P:by[p[0]].append(p)
 a=[j for j in a if j[-1]=='V' or j[0] in (92,93,173,174) or not any(p[5] in (j[-1],'*.Cu') and inside(p,*j[1:3]) and inside(p,*j[3:5]) for p in by[j[0]])]
 return list(split(a))
def finish(src,dest):
 a=read(src+'.txt')
 if src=='cust':
  a=[j for j in a if j[0]!=127]
  a.extend([(127,48.7,73.7,48.2,73.7,.18,'F.Cu'),(127,48.2,73.7,47.5,74.4,.18,'F.Cu'),(127,47.5,74.4,47,74.4,.18,'F.Cu'),(127,47,74.4,46.3,73.7,.18,'F.Cu')])
 a=tidy(thicken(a))
 print(len(a),sum(i[-1]=='V' for i in a),sum(math.dist(i[1:3],i[3:5]) for i in a),collections.Counter(i[-2] for i in a))
 write(dest,a)
 local(a,dest)
if __name__=='__main__':finish(*sys.argv[1:])
