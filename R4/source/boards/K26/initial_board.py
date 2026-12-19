from pathlib import Path
import sys,uuid
layers=['F.Cu','B.Cu']+[f'In{i}.Cu' for i in range(1,11)]
def zone(n,name,l,x,y,X,Y):
 return f"""  (zone (net {n}) (net_name "{name}") (layer "In{l}.Cu") (tstamp {uuid.uuid4()}) (hatch edge 0.5)
    (connect_pads yes (clearance 0.12))
    (min_thickness 0.1) (filled_areas_thickness no)
    (fill yes (thermal_gap 0.3) (thermal_bridge_width 0.3))
    (polygon (pts (xy {x} {y}) (xy {X} {y}) (xy {X} {Y}) (xy {x} {Y})))
  )
"""
def planes():
 return ''.join(zone(9,'GND',l,107.3,46.3,259.58,135.7) for l in (1,10))+zone(77,'VDDQ',3,114,46.3,250,98)+zone(143,'3V3_SYS',4,108,69,258,134)
def make(src,dst):
 board=next(Path('input').glob('*pcb')).read_bytes().rstrip()[:-1]
 chunks=[]
 for line in open(src):
  n,l,x,y,X,Y,w=line.split()[:7]
  if int(l)==0:
   s=f'via (at {x} {y}) (size {w}) (drill 0.2) (layers "F.Cu" "B.Cu")'
  else:
   s=f'segment (start {x} {y}) (end {X} {Y}) (width {w}) (layer "{layers[int(l).bit_length()-1]}")'
  chunks.append(f'  ({s} (net {n}) (tstamp {uuid.uuid4()}))\n')
 tmp=Path('stage.pcb')
 with tmp.open('wb') as f:
  f.write(board)
  f.write((''.join(chunks)+planes()+')\n').encode())
 tmp.rename(dst)
 print(dst,len(chunks))
if __name__=='__main__':make(sys.argv[1],f'submit/{sys.argv[2]}.kicad_pcb')
