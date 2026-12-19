from run import *
def read(name):
 for l in open(name+'.state'):
  i,n,a,b,m,h,*ps=map(int,l.split())
  yield n,ps[:m],ps[m:]
def test(name):
 routes=list(read(name))
 for i,(n,ps,hs) in enumerate(routes):
  for x,y in zip(ps,ps[1:]):
   if abs(x-y) not in [1,W,W-1,W+1] and x%S!=y%S:print(i,xy(x),xy(y),'bad step')
  if len(ps)!=len(set(ps)):print(i,'dup')
  for h in hs:
   for j,(o,qs,_) in enumerate(routes):
    if n==o:continue
    for q in qs:
     if (h%W-q%W)**2+(h//W-q%S//W)**2<38:
      print(i,N[n],j,N[o],xy(h),xy(q));break
if __name__=='__main__':test(sys.argv[1])
