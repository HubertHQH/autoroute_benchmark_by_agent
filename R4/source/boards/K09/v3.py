from manual import *
def trial():
 for i in range(12):
  order=first(std,51,52,28,32,30,31)
  if i%2:order.remove(40);order.insert(order.index(42),40)
  if i%4==2:order.remove(63);order.insert(order.index(61),63)
  if i%4==3:order.remove(32);order.insert(order.index(30)+1,32)
  par=[145+i%4*3,430+i//2*50,.35,3,28]
  v=once('e'+str(i),order,par,stage(i//6),force=False)
  if v and not v['unconnected_items']:break
if __name__=='__main__':trial()
