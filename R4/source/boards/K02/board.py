from pathlib import Path
import sys,uuid,json,time,shutil,subprocess,os
pcb=next(Path('input').glob('*pcb'))
txt=pcb.read_text(encoding='utf8')
pro=next(Path('input').glob('*pro'))
def uid():
 return str(uuid.uuid4())
def make(tracks='tracks.txt',conn='yes',gap=.36,extra=''):
 new=[]
 for line in Path(tracks).read_text().splitlines():
  n,w,l,a,b,c,d=line.split()
  layer=['F.Cu','B.Cu'][int(l)]
  new.append(f' (segment (start {a} {b}) (end {c} {d}) (width {w}) (layer "{layer}") (net {n}) (uuid "{uid()}"))')
 for layer in ('F.Cu','B.Cu'):
  new.append(f''' (zone (net 11) (net_name "GND") (layer "{layer}") (uuid "{uid()}") (hatch edge 0.5)
  (connect_pads {conn} (clearance {gap})) (min_thickness 0.25)
  (fill yes (thermal_gap 0.35) (thermal_bridge_width 0.45))
  (polygon (pts (xy 88.5 52.42) (xy 187.995 52.42) (xy 187.995 131.226) (xy 88.5 131.226))))''')
 return txt.rsplit('(embedded_fonts no)',1)[0]+('\n'.join(new)+'\n'+extra+'\n\t(embedded_fonts no)\n)\n')
def submit(board,num):
 tmp=Path('candidate.kicad_pcb')
 tmp.write_bytes(board.encode('utf8'))
 tmp.rename(Path('submit')/(num+'.kicad_pcb'))
 print('submitted',num,Path('feedback/clock.json').read_text())
def test(board,name):
 p=Path(name)
 p.mkdir(exist_ok=True)
 shutil.copyfile(pro,p/pro.name)
 b=p/pcb.name
 b.write_bytes(board.encode('utf8'))
 report=p/'drc.json'
 t=time.time()
 with (p/'test.log').open('w') as log:
  code=subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--refill-zones','--format','json','-o',str(report),str(b)],stdout=log,stderr=log).returncode
  print('returncode',code,'time',time.time()-t,file=log)
 assert code==0,(p/'test.log').read_text(errors='replace')[-700:]
 results=json.loads(report.read_text(encoding='utf8'))
 from collections import Counter
 print(Counter((v['severity'],v['type']) for v in results['violations']),len(results['unconnected_items']))
 for item in results['violations']+results['unconnected_items']:
  if item['severity']=='error':
   print(item['type'],item['description'],[i['description'] for i in item['items']])
 return results
if __name__=='__main__':
 board=make()
 if sys.argv[1].isdecimal():submit(board,sys.argv[1])
 else:test(board,sys.argv[1])
