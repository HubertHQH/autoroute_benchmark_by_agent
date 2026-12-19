import board,seed
def data():
 for n,a,b,p in board.readpaths('pu2.txt'):
  if b==-34:continue
  if n==275:
   p=p[:p.index((141.396,54.907,0))+1]+[(139.796,56.507,0),(102.596,56.507,0),(100.996,54.907,0),(100.796,54.907,0)]
  yield n,a,b,p
seed.save('u3in.txt',data())
