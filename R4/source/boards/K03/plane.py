from pcb import *
def zone(layer,connection='',gap=.35,bridge=.45):
 return f"""
 (zone (net "GND") (layer "{layer}.Cu") (uuid "{uuid.uuid4()}")
  (hatch edge 0.5)
  (connect_pads {connection} (clearance 0.32))
  (min_thickness 0.25)
  (fill yes (thermal_gap {gap}) (thermal_bridge_width {bridge}))
  (polygon (pts (xy 74.3 41.3) (xy 233 41.3) (xy 233 139) (xy 74.3 139)))
 )
"""
if __name__=='__main__':
 emit(extra=''.join(zone(l) for l in sys.argv[2]))
 drc(sys.argv[1])
 j=json.load(open(sys.argv[1]+'.json',encoding='utf8'))
 for v in j['violations']+j['unconnected_items']:
  if v['type']!='lib_footprint_issues':print(v['description'],[o['description'] for o in v['items']])
