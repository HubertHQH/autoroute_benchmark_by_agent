from trim import *
def tidy(B):
 for n in (1,33,34,41,47):
  lines=[l for l in B.lines if l[0]==n and l[3]==0]
  if not lines:continue
  res=split(lines,{l[1:3] for l in B.lines if l[0]==n and l[3]==2})
  B.replace(lines,res)
 # Keep edge of via drill separated from solder mask openings.
 for l in list(B.lines):
  n,x,y,z,u,v,w,a,b=l
  if z!=2:continue
  ps,ts=B.near(l,1)
  def gap(x,y):return min((padDist(pads[i],x,y) for i in ps),default=1.)
  g=gap(x,y)
  if g>.345:continue
  near=[t for t in ts if t[3]!=2 and t[0]==n and point(x,y,*axis(t))<.01]
  if any((x,y) not in endpoints(t) for t in near):continue
  def positions():
   for r in [.05,.075,.1,.125,.15,.175,.20,.225,.25,.30,.35]:
    for dx,dy in [(1,0),(0,1),(-1,0),(0,-1),(1,1),(-1,1),(-1,-1),(1,-1),(.5,1),(-.5,1),(.5,-1),(-.5,-1),(1,.5),(-1,.5),(1,-.5),(-1,-.5)]:
     yield round(x+dx*r,5),round(y+dy*r,5)
  opts=[]
  for u,v in positions():
   g2=gap(u,v)
   if g2<max(.287,g+.018):continue
   via=(n,u,v,2,0,0,.56,a,b)
   if not B.allowed(via,(l,),mask=.287):continue
   cost=math.dist((u,v),(x,y))
   if opts and cost>min(p[0] for p in opts)+.001:continue
   new=[via]
   cost+=8*max(0,.35-g2)
   for t in near:
    alt=[]
    e=t[4:6] if t[1:3]==(x,y) else t[1:3]
    for pts in forms(u,v,*e):
     s=chain(n,t[7],t[8],t[6],pts,t[3])
     if not s or not all(B.allowed(r,margin=.0001) for r in s):continue
     bend=(len(s)-1)*(.35 if n in (52,53) else .55)
     alt.append((bend+ll(s)*.35,s))
    if not alt:break
    price,add=min(alt);new+=add
    cost+=price-length(t)*.35
   else:opts.append((cost,new))
  if not opts:continue
  val,new=min(opts)
  if val<8*(.355-g)+.03:B.replace([l]+near,new)
 # Where spacings support a larger annular ring, use a 0.60mm via.
 for l in list(B.lines):
  if l[3]!=2:continue
  v=(*l[:6],.60,*l[-2:])
  if B.allowed(v,(l,),mask=.30,margin=.006):B.replace([l],[v])
def summary(B):
 padsizes=collections.Counter()
 for l in B.lines:
  if l[3]!=2:continue
  ps,ts=B.near(l)
  gap=min(((padDist(pads[i],*l[1:3]),i) for i in ps),default=(2,None))
  if gap[0]<.285:print('tight',l[0],l[1:3],round(gap[0],4),pads[gap[1]][-1])
  padsizes[l[6]]+=1
 print(padsizes)
if __name__=='__main__':
 B=Board('011.txt');tidy(B);summary(B);B.save('tidy.txt')
