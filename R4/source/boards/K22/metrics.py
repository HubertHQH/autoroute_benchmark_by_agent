from plan import *
def measure(d):
 z=[0,.1665,.2845,.4425,.5605,.7185,.8365,.9945,1.1125,1.2705,1.3885,1.555]
 def one(v):
  length=0;last=None;changes=0
  for n,l,x,y,u,w,r in v:
   if l==-1:changes+=1;continue
   if last!=None:length+=abs(z[l]-z[last])
   last=l;length+=hypot(x-u,y-w)
  return length,changes
 errors=[]
 for row in open('paired'):
  i,j=map(int,row.split())
  if i>j:continue
  a,b=d[i],d[j]
  if not a or not b:continue
  x,v=one(a);y,w=one(b)
  if min(x,y)<3:continue
  print(i,j,nets[a[0][0]],v,w,round(x,2),round(y,2),round(x-y,2))
  errors.append(abs(x-y))
 print('abs mean / max',sum(errors)/len(errors),max(errors))
if __name__=='__main__':measure(results(sys.argv[1]))
