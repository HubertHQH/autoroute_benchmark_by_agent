import json,sys,os,pathlib,uuid
P=pathlib.Path
nets=json.load(open('nets.json'))
src=next(P('input').glob('*.kicad_pcb')).read_text(encoding='utf8').rstrip()[:-1]
layers=['F.Cu','B.Cu','In1.Cu','In2.Cu']
out=[]
for n,z in [(1,2),(2,3)]:
 out.append(f'''(zone (net "{nets[n]}") (layer "{layers[z]}") (uuid "{uuid.uuid4()}")
 (hatch edge 0.5) (connect_pads yes (clearance 0.2)) (min_thickness 0.15)
 (fill yes (thermal_gap 0.3) (thermal_bridge_width 0.3))
 (polygon (pts (xy -120.95 -172.25) (xy 120.95 -172.25) (xy 120.95 172.25) (xy -120.95 172.25))))''')
for line in open(sys.argv[1]):
 n,l,x,y,u,v,*ww=line.split()
 n=json.dumps(nets[int(n)]);l=int(l)
 w=ww[0] if ww else '0.2'
 if l<0: out.append(f'(via (at {x} {y}) (size 0.5) (drill 0.3) (layers "F.Cu" "B.Cu") (net {n}) (uuid "{uuid.uuid4()}"))')
 else: out.append(f'(segment (start {x} {y}) (end {u} {v}) (width {w}) (layer "{layers[l]}") (net {n}) (uuid "{uuid.uuid4()}"))')
tmp=P('gen.kicad_pcb')
tmp.write_text(src+'\n'.join(out)+'\n)\n',encoding='utf8')
print(len(out),tmp.stat().st_size)
if len(sys.argv)>2: tmp.rename('submit/'+sys.argv[2]+'.kicad_pcb')
