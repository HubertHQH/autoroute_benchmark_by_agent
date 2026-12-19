from audit import *
import subprocess,shutil
from contextlib import redirect_stdout
with open('audit.log','w') as logfile, redirect_stdout(logfile):run()
f=Path('submit/011.kicad_pcb')
work=Path('validation');work.mkdir(exist_ok=True)
pb=work/'hackrf-one.kicad_pcb'
shutil.copyfile(f,pb)
shutil.copyfile(next(Path('input').glob('*.kicad_pro')),work/'hackrf-one.kicad_pro')
with open(work/'cli.log','w') as logfile:
 subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--refill-zones','--format','json','--all-track-errors','-o',str(work/'drc.json'),str(pb)],stdout=logfile,stderr=logfile,check=True)
assert f.read_bytes()==pb.read_bytes()
d=read(work/'drc.json')
assert not d['unconnected_items']
assert issues(d)==issues(read('base.json'))
assert Counter((v['severity'],v['type']) for v in d['violations'])==Counter((v['severity'],v['type']) for v in read('feedback/011.drc.json')['violations'])
print('011 verified using a byte-identical copy')
