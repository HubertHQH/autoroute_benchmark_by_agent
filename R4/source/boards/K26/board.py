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
def poly(n,name,l,points):
 s=zone(n,name,l,0,0,0,0)
 return s[:s.index('(pts')]+'(pts '+ ' '.join(f'(xy {x} {y})' for x,y in points)+')))\n'
def planes():
 return (''.join(zone(9,'GND',l,107.3,46.3,259.58,135.7) for l in (1,10))
 +poly(77,'VDDQ',3,[(114,46.3),(250,46.3),(250,88),(183,88),(179,96.8),(168,96.8),(168,88),(114,88)])
 +poly(306,'1V2_SYS',3,[(143,88.5),(167.5,88.5),(167.5,97.3),(179.5,97.3),(183.5,88.5),(220,88.5),(220,108),(170,108),(170,128),(143,128)])
 +zone(143,'3V3_SYS',4,108,69,258,134)
 +zone(147,'1V0_SYS',8,143.5,75,199,104)
 +poly(307,'5V0_SYS',8,[(116,77),(143,77),(143,104.5),(222,104.5),(222,124),(116,124)])
 +zone(144,'1V8_SYS',6,127,75,198,102)
 +poly(103,'VIN',6,[(108,95),(126,95),(126,106),(231,106),(231,135.5),(108,135.5)]))
def make(src,dst):
 board=next(Path('input').glob('*pcb')).read_bytes().rstrip()[:-1]
 chunks=[]
 for line in open(src):
  n,l,x,y,X,Y,w=line.split()[:7]
  if int(l)<0:
   s=f'via blind (at {x} {y}) (size {w}) (drill 0.2) (layers "F.Cu" "In{abs(int(l))}.Cu")'
  elif int(l)==0:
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

