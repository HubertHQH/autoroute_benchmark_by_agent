from pathlib import Path
from collections import Counter
import sys
pads=[s.split() for s in open('pads') if s.split()[11]!='0']
def getjobs(num):
 for raw in Path(f'paths{num}.txt').read_text().split('# ')[1:]:
  top,*lines=raw.splitlines()
  n,i,j,c=map(int,top.split())
  yield n,i,j,c,lines
def who(i):return pads[i][12]+'.'+pads[i][13]+' ('+','.join(pads[i][1:3])+')'
if __name__=='__main__':
 data=list(getjobs(sys.argv[1]))
 for n,i,j,c,lines in data:
  if not lines:print(n,pads[i][-1],who(i),who(j))
 print(Counter(c>0 for n,i,j,c,l in data))
