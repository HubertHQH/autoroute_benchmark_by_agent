from parse import *
from planes import zones
import sys,os
def zone(n,l,pts=None,prio=0):
 if not pts:pts=[(80.55,44.55),(179.45,44.55),(179.45,143.45),(80.55,143.45)]
 return f"""
  (zone (net {n}) (net_name "{nets[n]}") (layer {layers[l]}) (hatch edge 0.508)
    (priority {prio})
    (connect_pads yes (clearance 0.135))
    (min_thickness 0.127)
    (fill yes (arc_segments 32) (thermal_gap 0.25) (thermal_bridge_width 0.25))
    (polygon (pts {' '.join(f'(xy {x} {y})' for x,y in pts)}))
  )"""
def board(route):
 copper=[zone(423,1),zone(423,6),*[zone(n,l,p,n-360) for n,(l,p) in zones.items()]]
 count=Counter()
 for line in Path(route).read_text().splitlines():
  if not line.strip() or line.startswith('#'):continue
  n,x,y,l,X,Y,L,w=line.split()
  if L==l:
   copper.append(f'  (segment (start {x} {y}) (end {X} {Y}) (width {w}) (layer {layers[int(l)]}) (net {n}))')
   count['track']+=1
  else:
   copper.append(f'  (via (at {x} {y}) (size 0.44958) (drill 0.2032) (layers 1_top 8_bot) (net {n}))')
   count['via']+=1
 print(count)
 return src.rstrip()[:-1]+'\n'.join(copper)+'\n)\n'
if __name__=='__main__':
 name=sys.argv[2]
 out=Path('candidate.tmp')
 out.write_text(board(sys.argv[1]),encoding='utf8')
 if name.isdigit():
  dest=Path('submit')/(name+'.kicad_pcb')
  assert not dest.exists()
  out.rename(dest)
  print(name,Path('feedback/clock.json').read_text())
 else:out.replace(name+'.kicad_pcb')
