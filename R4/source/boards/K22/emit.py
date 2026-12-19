import json,glob,os,sys,uuid,shutil
from pathlib import Path
p=json.load(open('pads.json'))
nets={a[2]:a[3] for a in p}
planes={1:1,200:7,206:3,227:5}
def zone(n,l,pts=None,priority=0):
 if pts is None:pts=[(69.2,111.9),(206.55,111.9),(206.55,201.2),(147.7,201.2),(147.7,207.9),(114.4,207.9),(114.4,201.2),(69.2,201.2)]
 ps=' '.join(f'(xy {x} {y})' for x,y in pts)
 return f'(zone (net {n}) (net_name "{nets[n]}") (layer "In{l}.Cu") (uuid "{uuid.uuid4()}") (hatch edge 0.5) (priority {priority}) (connect_pads yes (clearance 0.12)) (min_thickness 0.12) (fill yes (thermal_gap 0.25) (thermal_bridge_width 0.25)) (polygon (pts {ps})))'
def emit(routes,zones,filename='ready.kicad_pcb'):
 path=next(Path('input').glob('*pcb'))
 a=path.read_bytes().rstrip()[:-1]
 s=[]
 for n,l,x,y,u,v,w in routes:
  if l<0:s.append(f'(via (at {x:.6f} {y:.6f}) (size 0.45) (drill 0.2) (layers "F.Cu" "B.Cu") (net {n}) (uuid "{uuid.uuid4()}"))')
  else:
   ly='F.Cu' if l==0 else 'B.Cu' if l==11 else f'In{l}.Cu'
   s.append(f'(segment (start {x:.6f} {y:.6f}) (end {u:.6f} {v:.6f}) (width {w:.6f}) (layer "{ly}") (net {n}) (uuid "{uuid.uuid4()}"))')
 print(len(s),'items')
 Path(filename).write_bytes(a+('\n'.join(s+zones)+'\n)\n').encode())
def submit(num,filename='ready.kicad_pcb'):
 os.rename(filename,f'submit/{num:03}.kicad_pcb')
def zones0():
 return [zone(1,1),zone(1,10),zone(200,7),zone(206,3,[(100,130),(204,130),(204,174),(100,174)]),zone(227,5,[(115,155),(181,155),(181,200),(115,200)])]
if __name__=='__main__':
 if sys.argv[1]=='local':
  for f in Path('input').glob('*'):
   if f.suffix!='.kicad_pcb':shutil.copy(f,'ready'+f.suffix)
 else:submit(int(sys.argv[1]))
