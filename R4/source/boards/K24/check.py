import subprocess,time,json,sys,collections,os,shutil
from pathlib import Path
def check(tag):
 t=time.time()
 with open(tag+'.log','w') as log:
  result=subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--refill-zones','--format','json','-o',tag+'.json','ciaa_acc.kicad_pcb'],stdout=log,stderr=log)
 print(tag,result.returncode,time.time()-t)
 j=json.load(open(tag+'.json'));v=j['violations']
 print(collections.Counter((i['type'],i['severity']) for i in v),len(j['unconnected_items']))
 for i in [i for i in v if i['severity']=='error'][:4]: print(i)
 return j
def submit(i):
 dest=Path('submit/%03d.kicad_pcb'%i)
 assert not dest.exists()
 shutil.copy('ciaa_acc.kicad_pcb','ready.tmp')
 Path('ready.tmp').rename(dest)
 print(dest,Path('feedback/clock.json').read_text())
if __name__=='__main__':
 if sys.argv[1].isdigit():submit(int(sys.argv[1]))
 else: check(sys.argv[1])
