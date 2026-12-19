import subprocess,time,sys,os,json
from pathlib import Path
import write
def check(label,s,timeout):
 root=Path(label)
 root.mkdir(exist_ok=True)
 (root/'main_board.kicad_pcb').write_text(s,encoding='utf8')
 (root/'main_board.kicad_pro').write_bytes(Path('input/main_board.kicad_pro').read_bytes())
 t=time.time()
 try:
  with (root/'drc.log').open('wb') as f:
   r=subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--refill-zones','--format','json','-o','drc.json','main_board.kicad_pcb'],stdout=f,stderr=f,timeout=timeout,cwd=root)
  print(label,r.returncode,time.time()-t,flush=True)
  a=json.loads((root/'drc.json').read_bytes())
  from collections import Counter
  print(Counter((v['type'],v['severity']) for v in a['violations']),len(a['unconnected_items']),flush=True)
 except subprocess.TimeoutExpired:
  print(label,'timeout',time.time()-t,flush=True)
if __name__=='__main__':
 mode=sys.argv[2]
 if mode=='none':write.zone=lambda *a:''
 if mode=='two':write.zones={}
 if mode=='fast':
  fn=write.zone
  write.zone=lambda *a:fn(*a).replace('0.135','0.175').replace('0.127','0.17')
 if mode=='unique':
  fn=write.zone
  write.zone=lambda n,l,p=None:fn(n,l,p,n)
 check(sys.argv[1]+mode,write.board(sys.argv[1]+'.txt'),int(sys.argv[3]))
