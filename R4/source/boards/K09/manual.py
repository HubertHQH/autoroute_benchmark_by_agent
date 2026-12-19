from sweep import *
def stage(index):
 T=base()
 def drop(n,f,x,y):
  a,b=next(p[:2] for p in P[n] if p[-1]==f)
  if abs(a-x)<.08:a=x
  if abs(b-y)<.08:b=y
  T.extend([(n,0,.16,a,b,x,y),(n,4,.6858,x,y,x,y)])
 drop(56,'U4.13',135.7,132.3)
 drop(60,'U5.14',143.3,121)
 if index&1:drop(59,'U5.15',141,121.7)
 if index&2:drop(57,'U4.12',136.6,133.2)
 return T
def search():
 random.seed(7)
 for i in range(16):
  order=first(std,32,35,39,28)
  if i%3==0:order=std.copy()
  if i%2:
   order.remove(40);order.insert(order.index(42),40)
  if i%4 in [1,2]:
   order.remove(63);order.insert(order.index(61),63)
  if i%3==1:
   order.remove(60);order.insert(order.index(59),60)
  par=[random.choice([137,145,151]),random.choice([470,510,570,660]),.35,3,28]
  v=once('d'+str(i),order,par,stage(i//4),force=False)
  if v and not v['unconnected_items']:break
if __name__=='__main__':search()
