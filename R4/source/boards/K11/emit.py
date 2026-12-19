import subprocess,json,collections,sys,os
from pathlib import Path
s=Path("input/neapolitan.kicad_pcb").read_text()
def zone(n,l,pts):
 name={32:'GND',52:'VAA',53:'VCC'}[n]
 p=' '.join('(xy %g %g)'%a for a in pts)
 return f"""  (zone (net {n}) (net_name {name}) (layer {l}) (hatch edge 0.508)
  (connect_pads yes (clearance 0.19))
  (min_thickness 0.16)
  (fill yes (arc_segments 32) (thermal_gap 0.3) (thermal_bridge_width 0.3))
  (polygon (pts {p})))
"""
def planes():
 rect=[(60.6,100.6),(179.4,100.6),(179.4,174.4),(60.6,174.4)]
 border=[(60.6,122),(112,122),(116,126),(116,150),(120,154),(120,162),(121,163),(121,174.4)]
 return zone(32,'C2',rect)+zone(32,'C1F',rect)+zone(52,'C3',border+[(60.6,174.4)])+zone(53,'C3',[(x+.3,y-.3) for x,y in border]+[(179.4,174.1),(179.4,100.6),(60.9,100.6)])
def emit(path):
 a=s[:s.rindex(')')]+planes()
 for line in Path(path).read_text().splitlines():
  n,x,y,z,u,v,w=line.split()[:7]
  if z=='2':a+=f'  (via (at {x} {y}) (size {w}) (drill 0.3302) (layers C1F C4B) (net {n}))\n'
  else:a+=f'  (segment (start {x} {y}) (end {u} {v}) (width {w}) (layer {["C1F","C4B","", "C3"][int(z)]}) (net {n}))\n'
 return a+')\n'
def test(a,name):
 Path('neapolitan.kicad_pcb').write_text(a,encoding='utf8')
 Path('neapolitan.kicad_pro').write_bytes(Path('input/neapolitan.kicad_pro').read_bytes())
 with open(name+'.log','w') as f:
  ret=subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--refill-zones','--format','json','-o',name+'.json','neapolitan.kicad_pcb'],stdout=f,stderr=f)
 if ret.returncode: print(ret.returncode,Path(name+'.log').read_text(errors='replace')[-500:]);sys.exit(1)
 d=json.load(open(name+'.json',encoding='utf8'))
 print(name,len(d['unconnected_items']),collections.Counter((x['type'],x['severity']) for x in d['violations']))
if __name__=='__main__':
 if sys.argv[1]=='sub':
  Path('tmp.pcb').write_bytes(Path('neapolitan.kicad_pcb').read_bytes())
  os.rename('tmp.pcb','submit/'+sys.argv[2]+'.kicad_pcb')
 else:test(s if sys.argv[1]=='base' else emit(sys.argv[1]),sys.argv[-1])
