from skew import *
def clean(v):
 unique=[]
 for o in v:
  if o.k==-1:unique.append(o);continue
  if any(q.n==o.n and q.k==o.k and q.w>=o.w and pt(o.a,q.a,q.b)+pt(o.b,q.a,q.b)<1e-6 for q in unique):continue
  unique=[q for q in unique if not(q.n==o.n and q.k==o.k and q.w<=o.w and pt(q.a,o.a,o.b)+pt(q.b,o.a,o.b)<1e-6)]
  unique.append(o)
 return unique
if __name__=='__main__':
 v=clean(read('improve.txt'))
 a=save(v,'p3')
 summarize(v)
