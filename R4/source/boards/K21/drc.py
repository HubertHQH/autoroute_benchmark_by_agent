import subprocess,sys
from pathlib import Path
name=sys.argv[1]
with open(name+'.log','wb') as f:
 subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--refill-zones','--format','json','-o',name+'.json','main_board.kicad_pcb'],stdout=f,stderr=f,check=True)
subprocess.run([sys.executable,'stats.py',name+'.json'])
