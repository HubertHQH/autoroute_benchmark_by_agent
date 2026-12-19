from parse import *
import subprocess,shutil,json,sys,os
from collections import Counter
name=next(Path('input').glob('*.kicad_pcb')).name
cli=r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe'
def zone(net,layer,points,priority=1,clear=.21,thick=.25):
 netname=re.search(r'^  \(net '+str(net)+r' (.*)\)$',src,re.M)[1]
 return f"""
  (zone (net {net}) (net_name {netname}) (layer {['Top','Bottom'][layer]}) (hatch edge 0.508)
    (priority {priority})
    (connect_pads yes (clearance {clear}))
    (min_thickness {thick})
    (fill yes (arc_segments 32) (thermal_gap 0.35) (thermal_bridge_width 0.4))
    (polygon (pts {' '.join(f'(xy {x} {y})' for x,y in points)}))
  )
"""
outline=[(98.5,85.5),(106.5,85.5),(106.5,77.5),(153,77.5),(153,78),(158.5,78),(158.5,77.5),(205,77.5),(205,85.5),(213,85.5),(213,130),(205,130),(205,138),(106.5,138),(106.5,130),(98.5,130)]
def make(lines,more=''):
 s=src.rstrip()[:-1]
 for line in lines:
  n,x,y,u,v,l,w=line.split()
  if l=='2':s+=f'  (via (at {x} {y}) (size {w}) (drill 0.3) (layers Top Bottom) (net {n}))\n'
  else:s+=f'  (segment (start {x} {y}) (end {u} {v}) (width {w}) (layer {["Top","Bottom"][int(l)]}) (net {n}))\n'
 s+=more+zone(1,0,outline)+zone(1,1,outline)
 Path(name).write_text(s+')\n',encoding='utf8')
 shutil.copy(next(Path('input').glob('*.kicad_pro')),Path(name).with_suffix('.kicad_pro'))
def check(log):
 cmd=[cli,'pcb','drc','--refill-zones','--format','json','-o',log,name]
 with open(log+'.log','wb') as f:
  rc=subprocess.call(cmd,stdout=f,stderr=f)
 print(rc,Path(log+'.log').read_text(errors='replace')[-90:])
 if rc:return
 d=json.load(open(log,encoding='utf8'))
 print(Counter((i['type'],i['severity']) for i in d['violations']),len(d['unconnected_items']))
 for i in d['violations']:
  if i['severity']=='error' and i['type'] not in ('courtyards_overlap','copper_edge_clearance','pth_inside_courtyard'):print(i['description'],[(j['description'],j['pos']) for j in i['items']])
 return d
def submit(num):
 print('Submitting',num)
 os.rename(name,'submit/%03d.kicad_pcb'%num)
if __name__=='__main__':
 make(open('routes'))
 check('test1.json')
