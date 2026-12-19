from board import *
def read(file):
 items=[]
 for row in open(file):
  n,x,y,X,Y,w,l=row.split()
  items.append((int(n),*map(float,[x,y,X,Y,w]),l))
 return items
if __name__=='__main__':save(read(sys.argv[1]),sys.argv[2])
