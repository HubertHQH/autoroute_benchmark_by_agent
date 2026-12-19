from pathlib import Path
p=Path('polish.py')
s=p.read_text()
s=s[:s.index(' zones=[')]+''' def poly(n,name,points):
  shape=rect(n,name,0,0,0,0).split('(polygon')[0]
  return shape+'(polygon (pts '+''.join(f'(xy {x} {y})' for x,y in points)+')))'
 zones=[
 poly(438,'/SoM/SoM_VIN',[(59.04,71.05),(61.85,71.05),(61.85,84.35),(61.65,84.55),(61.65,89.58),(57.6,89.58),(57.6,85.69),(59.04,84.25)]),
 rect(763,'/Supply/5V_SW',58.38,96.37,61.03,98.14),
 rect(643,'/Supply/3V3_SW',74.62,91.12,77.88,94.56),
 poly(641,'/Supply/3V3_OUT',[(68.05,91.77),(74.41,91.77),(74.41,93.52),(73.3,93.52),(72.87,93.95),(72.87,96.2),(70.63,96.2),(70.63,93.95),(70.2,93.52),(68.05,93.52)]),
 poly(761,'/Supply/5V_OUT',[(54.11,93.88),(54.52,93.47),(59.93,93.47),(59.93,94.47),(56.03,94.47),(55.65,94.85),(55.65,99.5),(54.11,99.5)]),
 ]
''' + s[s.index(' pcb.dest.write_bytes'):]
p.write_text(s)
