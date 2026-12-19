from pathlib import Path
import board,sys,subprocess,time,shutil
src,dst=sys.argv[1:3]
work=Path('local')
work.mkdir(exist_ok=True)
for ext in ('pro','dru'):
 p=next(Path('input').glob('*'+ext))
 shutil.copyfile(p,work/p.name)
f=work/next(Path('input').glob('*pcb')).name
if f.exists():f.unlink()
board.make(src,f)
t=time.monotonic()
with open(dst+'.txt.log','wb') as log:
 r=subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--refill-zones','--format','json','-o',dst+'.json',str(f)],stdout=log,stderr=log,timeout=165)
 print(r.returncode,time.monotonic()-t)
subprocess.run([sys.executable,'check.py',dst])
