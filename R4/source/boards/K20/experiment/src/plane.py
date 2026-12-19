from pathlib import Path
import subprocess,json,collections,sys,os,time
layers=['F.Cu','In1.Cu','In2.Cu','In3.Cu','In4.Cu','B.Cu']
cli=r"C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe"
src=next(Path('input').glob('*pcb')).read_text(encoding='utf8')
def build(file='res'):
 items=[]
 for line in open(file):
  n,x,y,l,a,b,z,*w=line.split()
  if l==z:items.append(f'  (segment (start {x} {y}) (end {a} {b}) (width {w[0] if w else "0.097"}) (layer {layers[int(l)]}) (net {n}))')
  else:items.append(f'  (via (at {x} {y}) (size 0.4) (drill 0.2) (layers F.Cu B.Cu) (net {n}))')
 zone="""  (zone (net 2) (net_name GND) (layer In1.Cu) (tstamp 75100123) (hatch edge 0.508)
    (connect_pads yes (clearance 0.16))
    (min_thickness 0.127)
    (fill yes (arc_segments 16) (thermal_gap 0.3) (thermal_bridge_width 0.3))
    (polygon (pts (xy 90 11) (xy 207 11) (xy 207 100) (xy 90 100)))
  )
"""
 zone=zone.replace('0.16)','0.13)').replace('(min_thickness 0.127)','(min_thickness 0.1)')
 zone+=zone.replace('In1.Cu','In4.Cu').replace('75100123','75100124')
 return src.rstrip()[:-1]+'\n'.join(items)+'\n'+zone+')\n'
def check(s,tag='check'):
 Path('test.kicad_pcb').write_text(s,encoding='utf8')
 with open(tag+'.log','w') as f:
  subprocess.run([cli,'pcb','drc','--refill-zones','--severity-error','--format','json','-o',tag+'.json','test.kicad_pcb'],stdout=f,stderr=f,check=True)
 j=json.load(open(tag+'.json',encoding='utf8'))
 v=j['violations'];print(tag,len(j['unconnected_items']),collections.Counter(i['type'] for i in v))
 return v
def submit(s,num):
 a=Path('tmpboard');a.write_text(s,encoding='utf8');a.rename(f'submit/{num:03}.kicad_pcb')
if __name__=='__main__':
 s=build(sys.argv[1] if len(sys.argv)>1 else 'res')
 v=check(s)
 for i in [i for i in v if i['type']!='copper_edge_clearance'][:10]:print(i['description'],[(x['description'],x['pos']) for x in i['items']])
 if len(v)<=43 and len(sys.argv)>2:submit(s,int(sys.argv[2]))
