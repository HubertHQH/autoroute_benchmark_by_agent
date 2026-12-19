import glob,sys,os,uuid,re,shutil,subprocess,time
from pathlib import Path
pcb=Path(glob.glob('input/*pcb')[0])
def make(src,dest):
 d=pcb.read_bytes()
 nets={int(a):b for a,b in re.findall(rb'\n\t\(net (\d+) "([^"]*)"',d)}
 s=[]
 for line in open(src):
  t=line.split()
  if not t:continue
  n,l=map(int,t[:2])
  x,y=t[2:4]
  uid=uuid.uuid4()
  if l<0:s.append(f'(via (at {x} {y})(size {t[4]})(drill {t[5]})(layers "F.Cu" "B.Cu")(net {n})(uuid "{uid}"))')
  else:
   a,b,w=t[4:7]
   layer=['F','B','In2','In5','In4','In3'][l]
   s.append(f'(segment (start {x} {y})(end {a} {b})(width {w})(layer "{layer}.Cu")(net {n})(uuid "{uid}"))')
 for n,l in [(5,1),(459,6)]:
  s.append(f'''(zone (net {n})(net_name "{nets[n].decode()}")(layer "In{l}.Cu")(uuid "{uuid.uuid4()}")(hatch edge 0.508)
  (connect_pads yes (clearance 0.125))(min_thickness 0.1)(filled_areas_thickness no)
  (fill yes (thermal_gap 0.3)(thermal_bridge_width 0.3))
  (polygon (pts (xy 107.25 46.25)(xy 216.75 46.25)(xy 216.75 135.75)(xy 107.25 135.75))))''')
 for line in list(open('planes.txt'))+list(open('localplanes.txt')):
  if not line.strip() or line.startswith('#'):continue
  l,n,*pts=line.split()
  layer=l if l=='F' else 'In'+l
  xy=' '.join(f'(xy {a} {b})' for a,b in zip(pts[0::2],pts[1::2]))
  s.append(f"""(zone (net {n})(net_name "{nets[int(n)].decode()}")(layer "{layer}.Cu")(uuid "{uuid.uuid4()}")(hatch edge 0.508)
  (connect_pads yes (clearance 0.125))(min_thickness 0.12)(filled_areas_thickness no)
  (fill yes (thermal_gap 0.3)(thermal_bridge_width 0.3))
  (polygon (pts {xy})))""")
 i=d.rindex(b'(embedded_fonts')
 Path(dest).write_bytes(d[:i]+('\n'.join(s)+'\n').encode()+d[i:])
 print(len(s),dest,flush=True)
if __name__=='__main__':
 src=sys.argv[1]
 dest=pcb.name
 make(src,dest)
 if len(sys.argv)>2:os.rename(dest,'submit/'+sys.argv[2]+'.kicad_pcb')
