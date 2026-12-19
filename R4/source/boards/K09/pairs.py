from quality import *
def joint(T,name):
 random.seed(302)
 args=[]
 for i in range(4):
  for n,m in [(56,32),(57,56),(58,59),(58,60),(61,63),(34,45),(27,45),(45,44),(44,42),(44,43),(41,42),(36,40),(29,33),(31,30),(37,38),(59,55),(37,35)]:
   if i%2:n,m=m,n
   args.append((n+100*m,99 if i<2 else random.choice([11,12,21,22,19,29]),random.choice([112,116,121,130]),random.choice([850,1000,1250]),.35,random.choice([0,1,2]),random.choice([30,45])))
 Q=optimize(T,name,args)
 v=check(Q,name)
 print(collections.Counter(i['type'] for i in v['violations']))
if __name__=='__main__':joint(load('op3'),'op4')
