from pathlib import Path
import subprocess,sys,json,collections,os,uuid
N=json.load(open('nets.json'))
W=1960; S=W*1160
layers=['F.Cu','B.Cu','In2.Cu','In3.Cu','In4.Cu','In1.Cu']
def xy(p):return f'{114+p%W*.05:.5f} {79+p%S//W*.05:.5f}'
def board(file='routes'):
 s=Path('input/glasgow.kicad_pcb').read_bytes()
 items=[]
 for n,l in [(1,5),(2,4)]:
  items.append(f'(zone (net "{N[n]}") (layer "{layers[l]}") (hatch edge 0.5) (connect_pads yes (clearance 0.13)) (min_thickness 0.12) (fill yes (thermal_gap 0.3) (thermal_bridge_width 0.3)) (polygon (pts (xy 115.3 80.7) (xy 210.3 80.7) (xy 210.3 135.7) (xy 115.3 135.7))))')
 for line in open(file):
  n,a,b,*r=line.split();n=int(n);a=int(a);b=int(b);w=r[0] if r else '0.09'
  net=json.dumps(N[n],ensure_ascii=False)
  if b<0:t=f'(via (at {xy(a)}) (size {r[0] if r else 0.3}) (drill 0.2) (layers "F.Cu" "B.Cu") (net {net})'
  else:t=f'(segment (start {xy(a)}) (end {xy(b)}) (width {w}) (layer "{layers[a//S]}") (net {net})'
  items.append(t+f' (uuid "{uuid.uuid5(uuid.NAMESPACE_OID,t)}"))')
 i=s.rfind(b'(embedded_fonts')
 Path('glasgow.kicad_pcb').write_bytes(s[:i]+('\n'.join(items)+'\n').encode()+s[i:])
def check(name):
 with open(name+'.log','w') as f:
  subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--refill-zones','--format','json','-o',name+'.json','glasgow.kicad_pcb'],stdout=f,stderr=f,check=True)
 d=json.load(open(name+'.json',encoding='utf8'))
 print(len(d['unconnected_items']),collections.Counter((v['severity'],v['type']) for v in d['violations']))
 err=[v for v in d['violations'] if v['severity']=='error']
 for v in err[:4]:print(v)
 return len([v for v in err if v['type']!='hole_clearance' or 'H5' not in v['items'][0]['description']])
def submit(n):
 p=Path('submit')/(n+'.kicad_pcb')
 assert not p.exists()
 os.rename('glasgow.kicad_pcb',p)
 print('submitted',n)
if __name__=='__main__':
 board(sys.argv[1])
 if check(sys.argv[2])==0 and len(sys.argv)>3:submit(sys.argv[3])
