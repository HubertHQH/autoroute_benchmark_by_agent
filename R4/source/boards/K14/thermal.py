import board, seed
def data():
 for n,a,b,p in board.readpaths('f1.txt'):
  if n==191 and a==2:continue
  if n==191 and a==881:p=[(46.696,56.407,1),(46.696,56.407,3)]+p[2:]
  yield n,a,b,p
seed.save('thermal.txt',data())
