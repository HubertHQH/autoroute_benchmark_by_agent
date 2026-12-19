from pathlib import Path
import sys
def patch(name,fix,dest):
 with open(dest,'w') as f:
  f.write(Path(name).read_text())
  for l in open(fix):
   n,i,j,k=map(int,l.split())
   print(n,i,j,[0,1,2,3,6,4][k],120 if k==4 else 100,file=f)
if __name__=='__main__':patch(*sys.argv[1:])
