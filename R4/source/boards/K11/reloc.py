from fine import *
def relocate(B):
 allvias=[l for l in B.lines if l[3]==2]
 count=collections.Counter()
 for l in allvias:
  n,x,y,z,_,_,w,a,b=l
  ps,ts=B.near(l,.8)
  def gap(x,y):return min((padDist(pads[i],x,y) for i in ps),default=1.)
  g=gap(x,y)
  if g>=.345:continue
  connected=[t for t in ts if n==t[0] and t[3]!=2 and point(x,y,*axis(t))<.001]
  if not connected:continue
  options=[]
  for dx,dy in [(1,0),(0,1),(1,1),(1,-1)]:
   for d in (-.05,.05,-.10,.10,-.15,.15,-.2,.2,-.25,.25,-.30,.30,-.35,.35):
    u,v=round(x+dx*d,6),round(y+dy*d,6)
    gg=gap(u,v)
    if gg<g+.02 or abs(d)>.2 and gg<.34:continue
    vnew=(n,u,v,2,0,0,w,a,b)
    sols=[]
    for t in connected:
     if t[1:3]==(x,y):X,Y=t[4:6]
     elif t[4:6]==(x,y):X,Y=t[1:3]
     else:break
     if min(abs(X-u),abs(Y-v),abs(abs(X-u)-abs(Y-v)))>.00001:break
     if (u-X)*(x-X)+(v-Y)*(y-Y)<=.00001:break
     sols.append((n,u,v,t[3],X,Y,t[6],*t[-2:]))
    if len(sols)!=len(connected):continue
    if not B.allowed(vnew,ignore=(l,),mask=.275,margin=.002):continue
    if not all(B.allowed(t,margin=.001) for t in sols):continue
    score=min(.36,gg)-.14*abs(d)-.20*(ll(sols)-ll(connected))
    options.append((score,sols+[vnew],gg))
  if options:
   score,ls,gg=max(options)
   B.replace(connected+[l],ls)
   count['moved']+=1
   if gg>=.34:continue
  count[n]+=1
 print(count)
def patch(B):
 def repl(a,n,w,pts):
  old=[l for l in B.lines if l[7]==a and l[0]==n and l[3]==0]
  new=chain(n,a,-1,w,pts)
  if all(B.allowed(l) for l in new):B.replace(old,new)
  else:print('rejected',a)
 repl(87,53,.28,[(129.65,161.92),(130.88,161.92),(131.65,161.15)])
 repl(786,52,.22,[(106.45,144.90),(106.45,145.50),(106,145.95)])
 repl(798,52,.22,[(111.65,144.15),(113.75,144.15)])
 repl(922,53,.28,[(144.20,155.05),(144.20,156.05)])
 repl(926,53,.28,[(146.3,155.05),(146.3,157.35)])
if __name__=='__main__':
 B=Board('share.txt');patch(B);relocate(B);B.save('reloc.txt')
