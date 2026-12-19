from raw import *
src={(a,i,j):v for a,i,j,v in read('start1.raw')}
def patch(f,g):
 with open(g,'w') as file:
  for a,i,j,v in read(f):
   if i in (439,604):v=src[a,i,j]
   print(a,i,j,*v,file=file)
patch('se.raw','rep.raw')
