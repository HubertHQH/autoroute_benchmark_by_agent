from math import hypot
import sys,collections
def vs(path):
 lines=[]
 for s in open(path):
  n,l,x,y,*t=s.split()
  x,y=float(x),float(y)
  if int(l)>=0:u,v,w=map(float,t)
  else:u,v,w=x,y,.45
  lines.append((int(n),int(l),x,y,u,v,w/2))
 def points(x,y,u,v):
  m=max(1,round(hypot(x-u,y-v)*25))
  for i in range(m+1):yield x+(u-x)*i/m,y+(v-y)*i/m
 for i,(n,l,x,y,u,v,r) in enumerate(lines):
  lo,hi=min(x,u)-2,max(x,u)+2
  top,bot=min(y,v)-2,max(y,v)+2
  def issue(what,d,aim,at):
   if d<aim-1e-6: print('!',n,l,what,round(d,4),round(at[0],3),round(at[1],3))
  for m,k,a,b,c,d,t in lines[:i]:
   if m==n or k!=l and min(k,l)>=0 or min(a,c)>hi or max(a,c)<lo or min(b,d)>bot or max(b,d)<top:continue
   g,h=c-a,d-b
   def pt(z):
    q,w=z[0]-a,z[1]-b
    j=max(0,min(1,(q*g+w*h)/(g*g+h*h+1e-20)))
    return hypot(q-j*g,w-j*h)
   at=min(points(x,y,u,v),key=pt);dist=pt(at)-r-t
   issue(str(m),dist,.125,at)
  for p in pads:
   m,ref,num,a,b,w,h,ang,k,dr,d2,layer,rr=p[:13]
   if int(m)==n or not float(dr) and l>=0 and int(layer)//2!=l:continue
   a,b,w,h,rr=map(float,(a,b,w,h,rr))
   if a+w<lo or a-w>hi or b+h<top or b-h>bot:continue
   rad=min(w,h)/2 if k in ('0','2') else rr/1e6 if k=='4' else 0
   if int(float(ang))%180:w,h=h,w
   def pt(z):return hypot(max(0,abs(z[0]-a)-w/2+rad),max(0,abs(z[1]-b)-h/2+rad))
   at=min(points(x,y,u,v),key=pt);dist=pt(at)-rad-r
   issue(ref+'-'+num,dist,.125,at)
pads=[s.split() for s in open('pads.txt')]
if __name__=='__main__':vs(sys.argv[1])
