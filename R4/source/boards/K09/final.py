from probe import *
def finish(T):
 result=[]
 for n,l,w,x,y,X,Y in T:
  if l!=4:
   def covered(a,b,u,v,s,j,d,f):
    if (j!=3 and not j&(1<<l)):return False
    if s!=1:return max(math.hypot(x-a,y-b),math.hypot(X-a,Y-b))+w/2<min(u,v)/2
    return max(abs(x-a),abs(X-a))+w/2<u/2 and max(abs(y-b),abs(Y-b))+w/2<v/2
   if any(covered(*p) for p in P[n]):continue
   if any(m==n and k==4 and max(math.hypot(x-a,y-b),math.hypot(X-a,Y-b))+w/2<.34 for m,k,z,a,b,c,d in T):continue
  if n==15:
   result.extend([(15,0,w,x,y,174,y),(15,0,w,174,y,174.4,149.125),(15,0,w,174.4,149.125,X,149.125)])
   continue
  def point(a,b):
   if n==2 and b==167.7:
    return (61.663 if a<120 else 178.337),167.85
   if a==61.67:return 61.62,b
   if a==178.33:return 178.38,b
   return a,b
  result.append((n,l,w,*point(x,y),*point(X,Y)))
 return result
def audit(T,name,sub=False):
 print('vias, length, items',stats(T))
 def gap(x,y,p):
  a,b,u,v,s,j,d,f=p
  if s==0:return math.hypot(x-a,y-b)-u/2
  return math.hypot(max(0,abs(x-a)-u/2),max(0,abs(y-b)-v/2))
 pads=sum(P.values(),[])
 minvia=min((gap(x,y,p)-w/2,x,y,p[-1]) for n,l,w,x,y,X,Y in T if l==4 for p in pads)
 print('Minimum annulus-pad copper gap',minvia)
 assert minvia[0]>0
 assert all(abs(X-x)<.00001 or abs(Y-y)<.00001 or abs(abs(X-x)-abs(Y-y))<.00001 for n,l,w,x,y,X,Y in T)
 print('RF vias',sum(n in range(3,27) and l==4 for n,l,*_ in T))
 v=check(T,name)
 u=json.load(open('base.json',encoding='utf8'))
 diff=collections.Counter((i['severity'],i['type']) for i in v['violations'])-collections.Counter((i['severity'],i['type']) for i in u['violations'])
 print('DRC diff',diff)
 if not diff and not v['unconnected_items'] and sub:check(T,name+'sub',True)
if __name__=='__main__':
 T=finish(load('op4'))
 audit(T,'final1',len(sys.argv)>1)
