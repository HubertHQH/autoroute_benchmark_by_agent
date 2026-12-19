from pathlib import Path
import sys
def zones():
 s=''
 for n,name,l in [(1,'GND','B'),(5,'+5V','F')]:
  s+=f'''  (zone (net {n}) (net_name "{name}") (layer "{l}.Cu") (hatch edge 0.508)
    (connect_pads yes (clearance 0.25))
    (min_thickness 0.3) (filled_areas_thickness no)
    (fill yes (thermal_gap 0.4) (thermal_bridge_width 0.4) (island_removal_mode 0))
    (polygon (pts
      (xy 40.7 46.4) (xy 191.25 46.4) (xy 191.25 29.9)
      (xy 455.6 29.9) (xy 455.6 374.3) (xy 40.7 374.3)
    ))
  )
'''
 return s
if __name__=='__main__':
 b=sys.argv[1]
 Path(b+'z').write_text(Path(b).read_text()+zones())

