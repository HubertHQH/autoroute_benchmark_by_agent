from emit import *
def ground(net=100,layer='FB',gap=.285,minimum=.25):
 return ''.join(f"""
 (zone (net {net}) (net_name "{names[net]}") (layer "{l}.Cu") (uuid "{uuid.uuid4()}")
  (hatch edge 0.508)
  (connect_pads yes (clearance {gap}))
  (min_thickness {minimum})
  (fill yes (thermal_gap 0.4) (thermal_bridge_width 0.4) (island_removal_mode 0))
  (polygon (pts (xy 79.975 34.89) (xy 194.345 34.89) (xy 194.345 132.75) (xy 79.975 132.75)))
 )
""" for l in layer)
if __name__=='__main__':
 writeboard(sys.argv[1],ground())
 drc(sys.argv[2])
