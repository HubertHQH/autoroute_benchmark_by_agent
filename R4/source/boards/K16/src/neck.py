from verify import *
def dot(a,b):return (a*b.conjugate()).real
def dst(p,a,b):
 if a==b:return abs(p-a)
 v=b-a
 return abs(p-a-v*min(1,max(0,dot(p-a,v)/dot(v,v))))
def seg(a,b,c,d):
 return min(dst(a,c,d),dst(b,c,d),dst(c,a,b),dst(d,a,b))
class Elem:
 def __init__(self,n,z,a,b,r,c=.127):
  self.n=n;self.z=z;self.a=a;self.b=b;self.r=r;self.c=c
 def cells(self):
  x0,y0=self.a.real,self.a.imag;x1,y1=self.b.real,self.b.imag
  for x in range(math.floor((min(x0,x1)-1)/3),math.ceil((max(x0,x1)+1)/3)):
   for y in range(math.floor((min(y0,y1)-1)/3),math.ceil((max(y0,y1)+1)/3)):
    yield x,y
rf=set(range(39,42))|{206,216,314,168,169}|set(range(221,279))|set(range(295,299))
power={114,115,159,161,218,219,289,290,291,299,300,315,301,376,377,378}
def pref(n):
 if n in (299,300,114,115,159,161,289,290,291):return .508
 if n in rf:return .3429
 if n in power:return .3048
 if n==192:return .254
 if n in (157,158):return .254
 if n in (5,6,7,8,9,33,34,38,164,165,167,190,191,195,201,210):return .2032
 if 10<=n<=32:return .1524
 return .127
def expand(fn,out):
 bins=collections.defaultdict(list)
 def put(e):
  for cell in e.cells():bins[cell].append(e)
 for n,a,b,z,w,h,oval,drill,clr,ang,ref in pads+[(0,146.36,112.77,0,1.524,.254,0,0,.127,0,'NT1'),(0,159.06,112.77,0,1.524,.254,0,0,.127,0,'NT2'),(0,84.13,126.74,0,1.524,.254,0,0,.127,90,'NT3')]:
  p=complex(a,b);u=complex(math.cos(math.radians(ang)),-math.sin(math.radians(ang)))
  if drill:put(Elem(n,3,p,p,drill/2,.254))
  if oval:
   vec=(max(0,w-h)+1j*max(0,h-w))*.5*u
   put(Elem(n,z,p-vec,p+vec,min(w,h)/2,clr))
  else:
   v=[p+u*(x*w+1j*y*h)/2 for x,y in [(-1,-1),(1,-1),(1,1),(-1,1)]]
   for a,b in zip(v,v[1:]+v[:1]):put(Elem(n,z,a,b,0,clr))
 tracks=[]
 for s in Path(fn).read_text().splitlines():
  n,z,a,b,c,d,*wt=map(float,s.split())
  n=int(n);z=int(z)
  e=Elem(n,z,complex(a,b),complex(c,d),.2286 if z==3 else (wt or [.127])[0]/2)
  put(e);tracks.append((s,e))
  if z==3:put(Elem(n,z,e.a,e.a,.127,.254))

 opts=[.508,.4572,.4064,.3429,.3048,.254,.2286,.2032,.1778,.1524,.127]
 with open(out,'w')as f:
  for s,e in tracks:
   length=abs(e.b-e.a)
   width=pref(e.n)
   if e.z>1 or length<2.4 or e.r*2>=width-.02 or e.n not in rf|power:
    print(s,file=f)
    continue
   nearby={t for cell in e.cells() for t in bins[cell] if t.n!=e.n and t.z in (3,e.z) and seg(e.a,e.b,t.a,t.b)-t.r-t.c<=width/2+.005}
   steps=math.ceil(length/.23)
   ps=[e.a+(e.b-e.a)*i/steps for i in range(steps+1)]
   ws=[]
   for a,b in zip(ps,ps[1:]):
    limit=min([width]+[2*(seg(a,b,t.a,t.b)-t.r-t.c-.0015) for t in nearby])
    ws.append(max([e.r*2]+[w for w in opts if w<limit+.00001]))
   dp=[(0,[])]
   for i in range(1,steps+1):
    best=(-1e6,[])
    w=width
    for j in reversed(range(i)):
     w=min(w,ws[j])
     if i-j<3:continue
     v=dp[j][0]+(i-j)*length/steps*w/width-(.40 if j else 0)
     if v>best[0]:best=v,dp[j][1]+[(ps[j],ps[i],w)]
    dp.append(best)
   for a,b,w in dp[-1][1]:print(e.n,e.z,*[round(i,6) for i in (a.real,a.imag,b.real,b.imag,w)],file=f)
 Path(out+'.plane').touch()
if __name__=='__main__':expand(sys.argv[1],sys.argv[2]);verify(sys.argv[2])
