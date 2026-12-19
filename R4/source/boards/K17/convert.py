from pathlib import Path
import sys
S=1601*981
def convert(src,dest):
 with open(dest+'.snap','w') as out:
  for line in open(src+'.snap'):
   n,a,b,c,k,*q=map(int,line.split())
   print(n,a,b,c,k,*(i if i<4*S else i+S for i in q),file=out)
if __name__=='__main__':convert(*sys.argv[1:])
