import glob,sys,os,uuid
from pathlib import Path
s=Path(glob.glob("input/*pcb")[0]).read_bytes()
s=s[:s.rfind(b")")]
res=[]
for net,name,l in [(3,'5V0_SYS',1),(4,'3V3_SYS',5),(6,'GND',4),(6,'GND',6)]:
 res.append(f"""(zone (net {net}) (net_name "{name}") (layer "In{l}.Cu") (uuid "{uuid.uuid4()}")
 (hatch edge 0.5) (connect_pads yes (clearance 0.14)) (min_thickness 0.125)
 (fill yes (thermal_gap 0.25) (thermal_bridge_width 0.25))
 (polygon (pts (xy 75.12 75.07) (xy 175.02 75.07) (xy 175.02 129.74) (xy 141.17 129.74) (xy 141.17 122.48) (xy 132.13 122.48) (xy 132.13 129.74) (xy 75.12 129.74))))""")
for row in open(sys.argv[2] if len(sys.argv)>2 else 'routes'):
 n,l,x,y,*r=row.split()
 tail=f'(net {n})(uuid "{uuid.uuid4()}"))'
 if l=='v':res.append(f'(via (at {x} {y})(size 0.4)(drill 0.15)(layers "F.Cu" "B.Cu")'+tail)
 else:
  layer=['F.Cu','In2.Cu','In3.Cu','B.Cu','In5.Cu','In1.Cu'][int(l)]
  w=r[2] if len(r)>2 else '0.11'
  res.append(f'(segment (start {x} {y})(end {r[0]} {r[1]})(width {w})(layer "{layer}")'+tail)
p=Path("candidate.tmp")
p.write_bytes(s+b'\n'+'\n'.join(res).encode()+b'\n)\n')
p.rename('submit/'+sys.argv[1]+'.kicad_pcb')
print(len(res))
