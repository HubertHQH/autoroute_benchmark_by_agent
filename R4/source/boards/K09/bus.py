from v3 import *
def bus():
 T=stage(0)
 def path(n,*pts):
  for a,b in zip(pts,pts[1:]):T.append((n,0,.1778,*a,*b))
 path(56,(128.7,110.2),(129.25,110.75),(129.25,113.35),(128.6,114),(128.6,114.3),(128.6,116.6),(128.5,116.7),(128.5,118.6))
 path(57,(128.7,109.56),(128.2,109.56),(127.9,109.86),(127.9,111.3),(128.6,112.0),(128.6,112.3))
 return T
for i in range(9):
 order=first(std,51,52,28,31,32,30)
 if i%2:order.remove(40);order.insert(order.index(42),40)
 if i%4==2:order.remove(63);order.insert(order.index(61),63)
 if i%3==2:order.remove(31);order.insert(order.index(30)+1,31)
 par=[139+i%4*4,450+i//2*50,.35,3,28]
 v=once('f'+str(i),order,par,bus(),force=False)
 if v and not v['unconnected_items']:break
