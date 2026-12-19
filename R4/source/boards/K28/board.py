from pathlib import Path
import sys,os,shutil,json,subprocess,collections,time
root=Path('input/2000ATX.kicad_pcb')
def generate(routes='tracks.txt'):
 s=root.read_text(encoding='utf8').rstrip()[:-1]
 for n,name in [(1,'GND'),(2,'+5V')]:
  s+=f"""
  (zone (net {n}) (net_name "{name}") (layer In{n}.Cu) (hatch edge 0.508)
    (connect_pads yes (clearance 0.20))
    (min_thickness 0.16)
    (fill yes (thermal_gap 0.3) (thermal_bridge_width 0.4))
    (polygon (pts (xy 102.25 26.05) (xy 405.75 26.05) (xy 405.75 354.95) (xy 102.25 354.95))))
"""
 if routes:s+=Path(routes).read_text()
 Path('2000ATX.kicad_pcb').write_text(s+'\n)\n',encoding='utf8')
 shutil.copyfile('input/2000ATX.kicad_pro','2000ATX.kicad_pro')
def check(name='test'):
 t=time.time()
 with open(name+'.log','w') as f:
  subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--refill-zones','--format','json','-o',name+'.json','2000ATX.kicad_pcb'],stdout=f,stderr=f,check=True)
 d=json.load(open(name+'.json',encoding='utf8'))
 print(round(time.time()-t,2),len(d['unconnected_items']),collections.Counter((a['type'],a['severity']) for a in d['violations']))
 for a in [a for a in d['violations'] if a['severity']=='error'][:5]:print(a)
def submit(i):
 tmp=Path('new.tmp')
 shutil.copyfile('2000ATX.kicad_pcb',tmp)
 target=Path('submit')/(i+'.kicad_pcb')
 assert not target.exists()
 tmp.rename(target)
 print(target,Path('feedback/clock.json').read_text())
if __name__=='__main__':
 if sys.argv[1]=='submit':submit(sys.argv[2])
 else:
  generate(sys.argv[2] if len(sys.argv)>2 else None)
  check(sys.argv[1])

