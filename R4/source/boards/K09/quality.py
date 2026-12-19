from iterateopt import *
def RFtrim(T):
 Q=[]
 for t in T:
  n,l,w,x,y,a,b=t
  if n in [24,26] and x in (69.1,170.9):
   if y==161.5:
    d=1 if n==24 else -1
    X=x+.42*d
    Q.extend([(n,l,w,x,y,X,y+.42),(n,l,w,X,y+.42,X,b+.42)])
   else:
    d=1 if n==24 else -1
    Q.append((n,l,w,x+.42*d,y+.42,a,b))
  else:Q.append(t)
 return Q
def fix5():
 return load('op2')+[(1,0,.254,154.15,132.33,154.15,134.05),(1,4,.6858,154.15,134.05,154.15,134.05)]
def trial(T,name):
 random.seed(17)
 args=[]
 for i in range(6):
  order=[27,29,31,33,34,36,37,40,42,44,45,56,57,58,59,60,61,62,63]
  random.shuffle(order)
  for n in order:
   args.append((n,random.randrange(-1,5),random.choice([112,115,125,132]),random.choice([1050,1350,1800]),.35,random.choice([0,1,2]),random.choice([34,52])))
 Q=optimize(T,name,args)
 v=check(Q,name)
 print(collections.Counter(i['type'] for i in v['violations']))
if __name__=='__main__':trial(RFtrim(fix5()),'op3')
