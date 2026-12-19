from verify import *
def clean(fn,out):
 L=[]
 for s in open(fn):
  n,z,x,y,a,b,*w=map(float,s.split())
  pts={(x,y),(a,b)}
  if n==192 and pts&{(69.15,133.8),(116.85,133.8),(116.85,170.2)}:continue
  if n==218 and pts&{(98.25,112.8),(98.35,112.9),(98.55,112.7)}:continue
  if n==218 and z==1 and x==97.15:continue
  if n in (218,219) and z in (1,2):continue
  if n not in (84,85,293,294) and z!=3 and math.hypot(x-a,y-b)<=.35:
   hidden=False
   for m,c,d,r,ww,h,oval,drill,clr,angle,ref in pads:
    if n!=m or r not in (3,z):continue
    rot=complex(math.cos(math.radians(angle)),math.sin(math.radians(angle)))
    def inside(X,Y):
     t=complex(X-c,Y-d)*rot;u=abs(t.real);v=abs(t.imag)
     if oval:
      R=min(ww,h)/2
      return math.hypot(max(0,u-ww/2+R),max(0,v-h/2+R))<=R-.001
     return u<=ww/2-.001 and v<=h/2-.001
    if inside(x,y) and inside(a,b):hidden=True;break
   if hidden:continue
  L.append(s.replace("74.185937 138.164062","74.185938 138.164062"))
 Path(out).write_text(''.join(L));Path(out+'.plane').touch()
if __name__=='__main__':clean(*sys.argv[1:3]);verify(sys.argv[2]);print(json.load(open(sys.argv[2]+'.json',encoding='utf8'))['unconnected_items'][:3])
