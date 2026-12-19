from test import *
import random
def first(A,*ns):
 return [A[0]]+list(ns)+[n for n in A[1:] if n not in ns]
def iterate():
 random.seed(5)
 for i in range(16):
  par=[random.choice([135,145,155,150]),random.choice([400,500,570,650]),random.choice([.29,.34,.38]),random.choice([2,3,4]),random.choice([24,28,32])]
  order=std.copy()
  def shuffle(start,end):
   a,b=order.index(start),order.index(end)
   sub=order[a:b+1];random.shuffle(sub)
   order[a:b+1]=sub
  if i%2:shuffle(57,60)
  if i%3!=1:shuffle(40,33)
  if i%4:order=first(order,32,35,39,28)
  if i%2:order.insert(order.index(54),order.pop(order.index(60)))
  name='b'+str(i)
  v=once(name,order,par,force=False)
  if v:
   print('missing',len(v['unconnected_items']))
   if not v['unconnected_items'] and errors(v)==errors(json.load(open('base.json',encoding='utf8'))):break
if __name__=='__main__':iterate()
