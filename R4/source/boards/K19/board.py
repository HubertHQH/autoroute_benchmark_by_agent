import json,re,sys,math,os
from pathlib import Path
s=Path('input/video.kicad_pcb').read_text('utf8')
nets={n:int(i) for i,n in re.findall(r'^\t\(net (\d+) "(.*)"\)',s,re.M)}
a=json.load(open('pads.json'))
with open('pins','w') as o:
 for f,p,n,x,y,w,h,r,t,u,v,l,cr in a:
  if r%180:w,h=h,w
  print(nets.get(n,-1),x,y,w,h,l,cr if t==4 else 0 if t==1 else min(w,h)/2,u,file=o)
print('nets',len(nets),set(x[2] for x in a)-nets.keys())
if len(sys.argv)<2:quit()
out=[]
for i,net,layer in [(119,'GND','In1.Cu'),(203,'+5V','In2.Cu')]:
 out.append(f'''(zone (net {i}) (net_name "{net}") (layer "{layer}") (hatch edge 0.5)
 (connect_pads yes (clearance 0.2)) (min_thickness 0.2)
 (fill yes (thermal_gap 0.3) (thermal_bridge_width 0.3))
 (polygon (pts (xy 54 57)(xy 365.2 57)(xy 365.2 133.9)(xy 204.4 133.9)(xy 204.4 145)(xy 194.5 145)(xy 185.1 154.4)(xy 54 154.4))))''')
seen=set()
for line in open(sys.argv[1]):
 n,z,x,y,a,b,*width=map(int,line.split())
 if z==2:v=f'(via (at {x/10} {y/10}) (size 0.8) (drill 0.4) (layers "F.Cu" "B.Cu") (net {n}))'
 else:v=f'(segment (start {x/10} {y/10}) (end {a/10} {b/10}) (width {(width or [200])[0]/1000}) (layer "{["F","B","","In2"][z]}.Cu") (net {n}))'
 if v not in seen:out.append(v);seen.add(v)
path=Path('video.kicad_pcb')
path.write_text(s.rstrip()[:-1]+'\n'.join(out)+'\n)','utf8')
if len(sys.argv)>2:path.rename(f'submit/{sys.argv[2]}.kicad_pcb')
print(len(out))



