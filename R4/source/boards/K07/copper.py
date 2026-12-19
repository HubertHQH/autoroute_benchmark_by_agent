from power import *
import subprocess
def fill(tag='powercheck'):
 r=subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\python.exe','plane_test.py'],capture_output=True)
 Path(tag+'.log').write_bytes(r.stdout+r.stderr)
 r.check_returncode()
 import ast
 for line in r.stdout.decode().splitlines():
  if 'In' in line: print(line,end=' ')
  elif line.startswith(('0.5 ','0.75 ','1.0 ','1.5 ')):
   w,j,g=line.split(' ',2);groups=ast.literal_eval(g.rsplit(' ',1)[0])
   print(w,[len(v) for i,v in groups],end=' ')
   if w=='1.5':print()
def widen_plane():
 zones[3]=(130,'M2_3V3','In2.Cu',95,24,132.85,75)
if __name__=='__main__':
 widen_plane()
 gen(open('p5.txt'),zones)
 fill()
