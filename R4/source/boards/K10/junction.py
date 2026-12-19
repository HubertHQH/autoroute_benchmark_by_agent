from last import *
def flat(a):
 b={}
 for j in split(a):
  n,x,y,X,Y,w,l=j
  k=n,l,tuple(sorted([(x,y),(X,Y)]))
  if k not in b or w>b[k][5]:b[k]=j
 return list(b.values())
def dot(a,b,c):
 return round((a[0]-b[0])*(c[0]-b[0])+(a[1]-b[1])*(c[1]-b[1]),8)
def safe(t,a):
 n,x,y,X,Y,w,l=t
 for p in P:
  if p[0]!=n and p[5] in (l,'*.Cu') and gap(x,y,X,Y,p)<w/2+.151:return False
 for m,u,v,U,V,d,k in a:
  if m==n or k not in (l,'V'):continue
  if max(x,X)<min(u,U)-2 or max(u,U)<min(x,X)-2 or max(y,Y)<min(v,V)-2 or max(v,V)<min(y,Y)-2:continue
  if segdist(x,y,X,Y,u,v,U,V)<(w+d)/2+.151:return False
 return True
def change(a):
 end=collections.defaultdict(list)
 for j in a:
  n,x,y,X,Y,w,l=j
  if l=='V':continue
  end[n,(x,y),l].append(((X,Y),j))
  end[n,(X,Y),l].append(((x,y),j))
 for (n,o,l),v in end.items():
  if len(v)!=3 or n in (7,11,13):continue
  for (b,r) in v:
   for c,q in v:
    if c==b or dot(b,o,c)<.0001:continue
    if not any(dot(c,o,d)<0 and abs(dot(c,o,d)+math.dist(c,o)*math.dist(d,o))<1e-6 for d,_ in v):continue
    f=dot(b,o,c)/dot(c,o,c)
    if f>1.000001:continue
    z=tuple(round(x+(y-x)*f,5) for x,y in zip(o,c))
    if any(dot(z,b,d)>0 for d,_ in end[n,b,l] if d!=o):continue
    if z==c and any(dot(b,z,d)>0 for d,_ in end[n,c,l]):continue
    t=(n,*b,*z,r[5],l)
    if not safe(t,a):continue
    print('moved T',n,o,z,b)
    a.remove(r);a.append(t)
    return True
 return False
def clean(a):
 a=flat(a)
 for i in range(60):
  if not change(a):break
  a=flat(a)
 return a
if __name__=='__main__':
 src,name=sys.argv[1:]
 a=clean(read(src+'.txt'))
 write(name,a)
 acute(a)
 print('Total',sum(math.dist(j[1:3],j[3:5]) for j in a),'Via',sum(j[6]=='V' for j in a))
 local(a,name)
