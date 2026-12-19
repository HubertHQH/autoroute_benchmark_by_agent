from pathlib import Path
import sys
from jobs import *
import patch
def prepare(src,dst):
 lines=Path(src).read_text().splitlines()
 for line in ['832 1 123.1355 89.0605 123.2 89.125 0.075','843 1 111.6355 108.9605 111.521 108.9605 0.075','571 1 121.0355 97.8605 121.0355 98.03 0.12']:
  a=line.split()
  if any(b.startswith(a[0]+' ') and ' '.join(a[2:4]) in b for b in lines):lines.append(line)
 Path('pre.txt').write_text('\n'.join(lines)+'\n')
 patch.fix('pre.txt',dst)
def todo(file):
 lines=[]
 for job in Path(file).read_text().split('# ')[1:]:
  a,*tracks=job.splitlines()
  if not tracks:lines.append(' '.join(a.split()[:3]))
 Path('todo.txt').write_text('\n'.join(lines)+'\n')
if __name__=='__main__':prepare(sys.argv[1],'prepared.txt');todo(sys.argv[2])
