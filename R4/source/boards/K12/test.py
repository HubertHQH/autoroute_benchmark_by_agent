from parse import *
import subprocess,sys,json,shutil,time
cli=r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe'
layers=['F.Cu','In1.Cu','In2.Cu','B.Cu']
def make(tr='tr'):
 parts=[s.rstrip()[:-1]]
 for n,l in [(1,1),(5,2)]:
  parts.append(f'''  (zone (net {n}) (net_name "{nets[n]}") (layer "{layers[l]}") (hatch edge 0.508)
 (connect_pads yes (clearance 0.14)) (min_thickness 0.127) (filled_areas_thickness no)
 (fill yes (thermal_gap 0.3) (thermal_bridge_width 0.3))
 (polygon (pts (xy 94.1 61.42) (xy 188.08 61.42) (xy 188.08 112.22) (xy 94.1 112.22))))''')
 for line in dict.fromkeys(Path(tr).read_text().splitlines()):
  n,l,x,y,u,v,*w=line.split()
  if l=='-1':
   parts.append(f'  (via (at {x} {y}) (size 0.419) (drill 0.2) (layers "F.Cu" "B.Cu") (net {n}))')
  else:
   parts.append(f'  (segment (start {x} {y}) (end {u} {v}) (width {w[0] if w else "0.127"}) (layer "{layers[int(l)]}") (net {n}))')
 return '\n'.join(parts+[')\n'])
def drc(tr,key):
 base=Path(key+'.kicad_pcb')
 shutil.copy('input/ulx3s.kicad_pro',key+'.kicad_pro')
 base.write_text(make(tr) if tr!='base' else s,encoding='utf8')
 with open(key+'.log','w') as file:
  p=subprocess.run([cli,'pcb','drc','--refill-zones','--format','json','-o',key+'.json',str(base)],stdout=file,stderr=file)
 if p.returncode:print(p.returncode,Path(key+'.log').read_text(errors='ignore')[-600:])
 show(key)
def show(key):
 j=json.loads(Path(key+'.json').read_text(encoding='utf8'))
 print(key,len(j['unconnected_items']),collections.Counter((x['severity'],x['type']) for x in j['violations']))
 print(collections.Counter(x['items'][0]['description'].partition('[')[2].partition(']')[0] for x in j['unconnected_items']).most_common(8))
 for x in [x for x in j['violations'] if x['severity']=='error'][:0]:print(x['description'],*(str(i['pos'])+i['description'] for i in x['items']))
def submit(key,idx):
 dest=Path('submit')/(idx+'.kicad_pcb')
 assert not dest.exists()
 shutil.copy(key+'.kicad_pcb','send.tmp')
 Path('send.tmp').rename(dest)
 print(json.loads(Path('feedback/clock.json').read_text())['elapsed'],idx)
if __name__=='__main__':
 if sys.argv[1]=='send':submit(*sys.argv[2:])
 else:drc(*sys.argv[1:])

