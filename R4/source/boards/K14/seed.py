import board
def save(fn,paths):
 with open(fn,'w') as f:
  for n,a,b,p in paths:
   print(n,a,b,*[k for z in p for k in z],file=f)
def data():
 for n,a,b,p in board.readpaths('optb.txt'):
  if n==118:
   p=[(139.096,39.307,3),(139.096,38.707,3),(131.796,31.407,3),(111.796,31.407,3),(106.896,36.307,3),(98.596,36.307,3),(96.096,38.807,3),(89.296,38.807,3),(86.396,41.707,3),(80.396,41.707,3)]+p[p.index((79.896,42.207,3)):]
  yield n,a,b,p
if __name__=='__main__':save('optpair.txt',data())
