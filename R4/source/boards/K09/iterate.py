from sweep import *
for i in range(14):
 order=std.copy()
 order.remove(55);order.insert(order.index(61),55)
 if i%3!=2:
  order.remove(60);order.insert(order.index(59),60)
 if i%3==0:
  order.remove(58);order.insert(order.index(59),58)
 if i%2:order=first(order,32,35,39,28)
 if i//3%2:
  order.remove(40);order.insert(order.index(42),40)
 if i//2%2:
  order.remove(54);order.insert(order.index(59),54)
 par=[135+i%4*6,480+(i%5)*40,.35,3,28]
 v=once('c'+str(i),order,par,force=False)
 if v and not v['unconnected_items']:break
