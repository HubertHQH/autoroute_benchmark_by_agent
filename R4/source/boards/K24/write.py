from pathlib import Path
import sys
layers=['TOP_L1.Sig','BOT_L12.Sig','L3.Sig','L5.Sig','L8.Sig','L10.Sig','L2.GND','L4.GND','L6.GND','L7.GND','L9.GND','L11.GND']
names=dict(line.strip().split(maxsplit=1) for line in open('nets') if len(line.strip().split())>1)
def zone(n,l,x1=30.1,y1=30.1,x2=125.8,y2=120.1,poly=None):
 if poly==None:poly=[(x1,y1),(x2,y1),(x2,y2),(x1,y2)]
 points=' '.join(f'(xy {x} {y})' for x,y in poly)
 return f'''  (zone (net {n}) (net_name "{names[str(n)]}") (layer {layers[l]}) (hatch edge 0.508)
    (connect_pads yes (clearance 0.105))
    (min_thickness 0.12)
    (fill yes (arc_segments 16) (thermal_gap 0.3) (thermal_bridge_width 0.3))
    (polygon (pts {points}))
  )'''
def write(fn,zones=None):
 text=Path('input/ciaa_acc.kicad_pcb').read_text('utf8')
 items=[]
 for row in open(fn):
  n,m,x,y,u,v,w=row.split()[:7]
  if int(m)==4095:items.append(f'  (via (at {x} {y}) (size {w}) (drill 0.2032) (layers TOP_L1.Sig BOT_L12.Sig) (net {n}))')
  else:items.append(f'  (segment (start {x} {y}) (end {u} {v}) (width {w}) (layer {layers[int(m).bit_length()-1]}) (net {n}))')
 if zones==None:zones=[zone(n,i) for i,n in enumerate([1,8,13,3,16,1],6)]
 idx=text.index('  (zone ')
 Path('ciaa_acc.kicad_pcb').write_text(text[:idx]+'\n'.join(items+zones)+'\n'+text[idx:],'utf8')
if __name__=='__main__':write(sys.argv[1])
