from pathlib import Path
import subprocess,collections,sys,os,json,time,glob
s=Path(glob.glob('input/*pcb')[0]).read_text(encoding='utf8').rstrip()[:-1]
s=s.rstrip()+'\n'
ly=['F.Cu','Inner2.Cu','Inner1.Cu','B.Cu']
def zone(n,name,l,box=(15.32,13.8,153.8,99.87),priority=1,thick=.254):
 x,y,X,Y=box
 return f"""  (zone (net {n}) (net_name "{name}") (layer {ly[l]}) (hatch edge 0.508)
    (priority {priority})
    (connect_pads yes (clearance 0.21))
    (min_thickness {thick})
    (fill yes (arc_segments 32) (thermal_gap 0.3) (thermal_bridge_width 0.4))
    (polygon (pts (xy {x} {y}) (xy {X} {y}) (xy {X} {Y}) (xy {x} {Y}))))
"""
def readpaths(file):
 for ln in open(file):
  n,a,b,*vs=ln.split()
  yield int(n),int(a),int(b),[(float(x),float(y),int(z)) for x,y,z in zip(*[iter(vs)]*3)]
def render(paths):
 data=[s];vs=set()
 for n,a,b,pts in paths:
  for (x,y,l),(u,v,k) in zip(pts,pts[1:]):
   if l!=k:
    assert (x,y)==(u,v)
    if (n,x,y) in vs:continue
    vs.add((n,x,y))
    data.append(f'  (via (at {x} {y}) (size 0.635) (drill 0.254) (layers F.Cu B.Cu) (net {n}))\n')
   else:
    data.append(f'  (segment (start {x} {y}) (end {u} {v}) (width 0.254) (layer {ly[l]}) (net {n}))\n')
 data.extend([zone(191,'GND',1),zone(2,'+3.3V',2),')\n'])
 return ''.join(data)
def test(data,label):
 Path('test.kicad_pcb').write_text(data,encoding='utf8')
 with open(label+'.log','w') as f:
  subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--refill-zones','--format','json','-o',label+'.json','test.kicad_pcb'],stdout=f,stderr=f,check=True)
 d=json.load(open(label+'.json',encoding='utf8'))
 err=[v for v in d['violations'] if v['severity']=='error']
 print(label,len(d['unconnected_items']),collections.Counter(v['type'] for v in err),collections.Counter(v['type'] for v in d['violations'] if v['severity']!='error'))
 for v in err[:14]:print(v['description'],*(i['description']+'@'+str(tuple(i['pos'].values())) for i in v['items']))
 return d
def submit(data,num):
 dest=Path('submit')/(num+'.kicad_pcb')
 assert not dest.exists()
 Path('candidate.pcb').write_text(data,encoding='utf8')
 os.rename('candidate.pcb',dest)
 print(dest,time.ctime())
if __name__=='__main__':
 data=render(readpaths(sys.argv[1]))
 d=test(data,sys.argv[2])
 if len(sys.argv)>3 and sum(v['severity']=='error' for v in d['violations'])==4:submit(data,sys.argv[3])
