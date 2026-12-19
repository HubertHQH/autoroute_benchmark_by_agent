from refine import *
def loop(T,name,seed=2,count=4):
 random.seed(seed)
 args=[]
 for k in range(count):
  order=list(range(27,64));random.shuffle(order)
  for n in order:
   idx=random.randrange(0,len(P[n])-1) if n not in (27,34) else 0
   if n in (28,30,31,32,35,37,38,39):idx=random.choice([1,2])
   args.append((n,idx,random.choice([109,115,120,127]),random.choice([750,950,1150]),.35,random.choice([0,1,3]),random.choice([27,34,45,55])))
 Q=optimize(T,name,args)
 v=check(Q,name)
 print(collections.Counter(i['type'] for i in v['violations']))
if __name__=='__main__':loop(load('op1'),'op2')
