import sys,subprocess as sp
from pathlib import Path
name=sys.argv[1]
extra=[l for l in open('clk') if l.split()[1]=='5']
Path(name+'.merged').write_text(Path(name).read_text()+''.join(extra))
sp.run([sys.executable,'width.py',name+'.merged',name+'.wide'],check=True)
sp.run([sys.executable,'powerbuild.py',sys.argv[2],name+'.wide'],check=True)
if sys.argv[2]=='local':
 p=sp.run([r'C:\Program Files\KiCad\10.0dsh\bin\python.exe','localfill.py',name],capture_output=True,text=True,check=True)
 Path(name+'.fill.log').write_text(p.stdout)
 print(p.stdout.split('GND')[0])

