from extract import *
import shutil,subprocess,sys,json,uuid
def zone(n,layer,pts):
 poly=' '.join(f'(xy {a} {b})' for a,b in pts)
 return f'  (zone (net {n}) (net_name "{nets[n]}") (layer "{layer}") (tstamp {uuid.uuid4()}) (hatch edge 0.508) (connect_pads yes (clearance 0.16)) (min_thickness 0.15) (fill yes (thermal_gap 0.3) (thermal_bridge_width 0.3)) (polygon (pts {poly})))\n'
def board(fn):
 if fn=='base':return raw
 s=raw.rstrip()[:-1]+'\n'
 for line in Path(fn).read_text().splitlines():
  n,z,a,b,c,d,*w=line.split()
  z=int(z)
  if z==3:
   s+=f'  (via (at {a} {b}) (size 0.4572) (drill 0.254) (layers "F.Cu" "B.Cu") (net {n}) (tstamp {uuid.uuid4()}))\n'
  else:
   lay=['F.Cu','B.Cu','In2.Cu','via','In1.Cu'][z]
   s+=f'  (segment (start {a} {b}) (end {c} {d}) (width {w[0] if w else 0.127}) (layer "{lay}") (net {n}) (tstamp {uuid.uuid4()}))\n'
 s+=zone(192,'In1.Cu',[(61.35,101),(178.1,101),(178.1,174),(61.35,174)])
 if Path(fn+'.plane').exists():
  from power import vaa,vcc
  s+=zone(218,'In2.Cu',vaa)+zone(219,'In2.Cu',vcc)
 return s+')\n'
def run(fn):
 shutil.copyfile(next(Path('input').glob('*.kicad_pro')),'hackrf-one.kicad_pro')
 path=Path('hackrf-one.kicad_pcb')
 path.write_text(board(fn),encoding='utf8')
 with open('kicad.log','a') as f:
  subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--refill-zones','--format','json','--all-track-errors','-o',fn+'.json',str(path)],check=True,stderr=f)
 d=json.load(open(fn+'.json',encoding='utf8'))
 print(fn,len(d['unconnected_items']),collections.Counter((v['severity'],v['type']) for v in d['violations']))
 return d
def submit(num):
 t=Path('submit')/(num+'.kicad_pcb')
 assert not t.exists()
 Path('hackrf-one.kicad_pcb').rename(t)
if __name__=='__main__':
 d=run(sys.argv[1])
 if len(sys.argv)>2 and not any(v['severity']=='error' for v in d['violations']):submit(sys.argv[2])
