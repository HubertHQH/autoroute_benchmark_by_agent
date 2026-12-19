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
def zone(n,name,layer,pts,prio=2):
 poly=' '.join(f'(xy {x} {y})' for x,y in pts)
 res.append(f"""(zone (net {n}) (net_name "{name}") (layer "{layer}") (uuid "{uuid.uuid4()}")
 (hatch edge 0.5) (priority {prio}) (connect_pads yes (clearance 0.15)) (min_thickness 0.15)
 (fill yes (thermal_gap 0.25) (thermal_bridge_width 0.25))
 (polygon (pts {poly})))""")
zone(2,'VIN','In1.Cu',[(85.4,75.15),(174.93,75.15),(174.93,120.0),(164,120.0),(164,116.0),(170.6,116.0),(171.9,114.7),(171.9,79.3),(170.6,78),(88.2,78),(88.2,78.8),(85.4,78.8)])
zone(2,'VIN','B.Cu',[(85.65,77.6),(87.95,77.6),(87.95,79.56),(85.65,79.56)])
zone(2,'VIN','B.Cu',[(160.55,118.7),(163.0,116.25),(166,116.25),(168.8,118.3),(168.8,120.05),(160.55,120.05)])
zone(259,'/Supply/5V_SW','F.Cu',[(77,85.95),(82,85.95),(83.95,85.25),(85.7,85.25),(85.7,86.65),(82,88.25),(77,88.25)])
zone(250,'/Supply/5V_VIN','F.Cu',[(79.88,81.35),(86.8,81.35),(86.8,82.85),(79.88,83.06)])
zone(250,'/Supply/5V_VIN','B.Cu',[(83.65,81.2),(85.55,80.05),(87.9,80.05),(89.5,81.65),(89.5,82.85),(83.65,82.85)])
zone(258,'/Supply/3V3_SW','F.Cu',[(154.5,113.7),(155.5,113.7),(156.8,115.05),(158.9,115.05),(158.9,115.5),(156.8,115.5),(155.5,116.9),(154.5,116.9)])
zone(200,'VDD_MOD','F.Cu',[(94.7,76.8),(97.9,76.8),(97.9,86.8),(97.3,94.35),(95.4,96.7),(94.15,96.7),(94.15,95.2),(95.65,93.65),(95.65,87.35),(94.7,86.4)])


zone(3,'5V0_SYS','F.Cu',[(76.73,93.1),(88.9,93.1),(90.4,94.25),(93.1,94.25),(93.1,97.0),(91.3,97.0),(90,95.94),(76.73,95.94)])
zone(4,'3V3_SYS','F.Cu',[(150.55,111.25),(152.25,111.25),(152.25,112.5),(153.65,113.9),(153.65,116.7),(152.25,118.1),(152.25,119.4),(150.55,119.4)])
zone(482,'/Supply/3V3_VIN','F.Cu',[(158,110.75),(159.6,110.75),(159.6,119.8),(157.65,119.8),(157.65,118.2),(158.03,117.7),(158.03,116.23),(158.85,115.65),(158.85,114.94),(158.03,114.31)])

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
if sys.argv[1]!="local": p.rename('submit/'+sys.argv[1]+'.kicad_pcb')
print(len(res))
