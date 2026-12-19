from wide import *
from pairs import stats
from functools import cache
def init(fn):
 obstacles()
 for i,n,a,b,p in read(fn):
  for (x,y,z),(u,v,k) in zip(p,p[1:]):
   if z!=k:
    add(n,-1,*pt(x,y),*pt(x,y),.225,.2 if classes[n]=='12V' else .1)
   else:add(n,z,*pt(x,y),*pt(u,v),.05,.2 if classes[n]=='12V' else .1)
@cache
def free(x,y):
 return limit(403,2,*pt(x,y),*pt(x,y),.1,.15)>.116
def allowed(t):
 for (x,y,z),(u,v,k) in zip(t,t[1:]):
  length=max(abs(u-x),abs(v-y))
  if length<3:return False
  assert (x==u or y==v or abs(x-u)==abs(y-v))
  for j in range(length+1):
   if not free(x+(u-x)*j//length,y+(v-y)*j//length):return False
 return True
def adjust(p):
 best=.899;result=p
 for a in range(3,12):
  for b in range(4,20):
   for c in range(3,12):
    for d in range(4,12):
     for h in range(5,10):
      f=a+b+c+d+h-22
      eg=22+b-d-f-h
      if eg<6 or f<4 or f>20:continue
      for e in range(3,eg-2):
       t=[p[8]]
       for dx,dy in [(a,0),(b,b),(c,0),(d,-d),(0,-e),(-f,-f),(0,e-eg),(h,-h)]:
        x,y,_=t[-1]
        t.append((x+dx,y+dy,2))
       assert t[-1]==p[16]
       s=abs(stats(t)[0]-stats(p[8:17])[0]-.898528137)
       if s<best and allowed(t):
        best=s;result=p[:8]+t+p[17:]
 print('clock trace residual',best,result)
 return result
if __name__=='__main__':
 init('finish.txt')
 with open('last.txt','w') as f:
  for i,n,a,b,p in read('finish.txt'):
   if i==1849:p=adjust(p)
   print(i,n,a,b,*(v for t in p for v in t),file=f)

