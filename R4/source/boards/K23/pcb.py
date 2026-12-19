import os,sys,glob,pathlib,shutil,subprocess,collections,json
from pathlib import Path
src=next(Path('input').glob('*.kicad_pcb'))
dest=Path(src.name)
def write(routes,planes=[(1,'GND',1),(1,'GND',6),(87,'+3V3',3),(99,'+5V',4)]):
 s=src.read_bytes().rstrip()[:-1]
 layers=['F.Cu']+[f'In{i}.Cu' for i in range(1,7)]+['B.Cu']
 t=[]
 for n,name,i in planes:
  t.append(f'(zone (net {n})(net_name "{name}")(layer "{layers[i]}")(hatch edge 0.5)(connect_pads yes (clearance 0.125))(min_thickness 0.125)(fill yes (thermal_gap 0.25)(thermal_bridge_width 0.25))(polygon (pts (xy 29.75 68.75)(xy 149.75 68.75)(xy 149.75 128.75)(xy 29.75 128.75))))')
 for row in routes:
  if not row.strip() or row.startswith('#'):continue
  n,l,x,y,u,v,w=row.split()[:7]
  if l=='8': t.append(f'(via(start {x} {y})(size 0.45)(drill 0.2)(layers "F.Cu" "B.Cu")(net {n}))'.replace('(start','(at'))
  else:t.append(f'(segment(start {x} {y})(end {u} {v})(width {w})(layer "{layers[int(l)]}")(net {n}))')
 dest.write_bytes(s+('\n'.join(t)+'\n)\n').encode())
 print(len(t),'objects')
def submit(i):
 out=Path('submit')/f'{int(i):03}.kicad_pcb'
 assert not out.exists()
 dest.rename(out)
 print(out)
def check(log):
 for suffix in ['.kicad_dru','.kicad_pro']:shutil.copyfile(src.with_suffix(suffix),dest.with_suffix(suffix))
 with open(log+'.log','w') as f:subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--refill-zones','--format','json','-o',log+'.json',str(dest)],stdout=f,stderr=f,check=True)
 d=json.load(open(log+'.json',encoding='utf8'))
 print(len(d['unconnected_items']),collections.Counter((i['type'],i['severity']) for i in d['violations']))
 for i in [i for i in d['violations'] if i['severity']=='error'][:4]:print(i)
if __name__=='__main__':
 write(open(sys.argv[1]))
 if sys.argv[2].isdigit():submit(sys.argv[2])
 else:check(sys.argv[2])

