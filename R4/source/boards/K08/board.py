from pathlib import Path
import subprocess,sys,json,collections,os,time
base=Path('work/tinytapeout-demo.kicad_pcb')
P=json.load(open('pads.json'))
def prep():
 with open('in.txt','w') as f:
  for i,(n,name,ref,num,x,y,w,h,s,l,c,d,*_) in enumerate(P):
   if l:print(i,n,x,y,w,h,s,l,dict(pwr=.23,pwrhi=.25).get(c,.5 if not n else .2),ref,file=f)
def output(fn):
 a=next(Path('input').glob('*.kicad_pcb')).read_text(encoding='utf8').rstrip()[:-1]
 for n,name,layer in [(1,'GND','In1.Cu'),(10,'+3V3','In2.Cu')]:
  a+=f"""(zone (net {n}) (net_name "{name}") (layer "{layer}") (hatch edge 0.5)
  (connect_pads yes (clearance 0.23)) (min_thickness 0.2)
  (fill yes (thermal_gap 0.3) (thermal_bridge_width 0.4))
  (polygon (pts (xy 56.5 53.5)(xy 161 53.5)(xy 161 134.5)(xy 56.5 134.5))))\n"""
 b=[]
 if fn:
  for line in open(fn):
   n,l,x,y,u,v,w=line.split()[:7]
   if l=='v':b.append(f'(via (at {x} {y})(size {w})(drill 0.2)(layers "F.Cu" "B.Cu")(net {n}))')
   else:b.append(f'(segment (start {x} {y})(end {u} {v})(width {w})(layer "{l}.Cu")(net {n}))')
 base.write_text(a+'\n'.join(b)+'\n)\n',encoding='utf8')
def check(fn):
 with open('cli.log','a') as f:
  subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--refill-zones','--all-track-errors','--format','json','-o',fn,base],stdout=f,stderr=f,check=True)
 r=json.load(open(fn,encoding='utf8'))
 print(fn,'unconnected',len(r['unconnected_items']),collections.Counter((v['severity'],v['type']) for v in r['violations']))
 for v in [z for z in r['violations'] if z['severity']=='error' and z['type'] not in ['courtyards_overlap','footprint_type_mismatch'] and 'J15' not in str(z['items'])][:8]:print(v['description'],[(t['description'],t['pos']) for t in v['items']])
def submit(num):
 dest=Path('submit')/(num+'.kicad_pcb')
 assert not dest.exists()
 tmp=Path('ready.pcb')
 tmp.write_bytes(base.read_bytes())
 tmp.rename(dest)
 print(num,Path('feedback/clock.json').read_text())
if __name__=='__main__':
 prep()
 if sys.argv[1]=='submit':submit(sys.argv[2])
 elif sys.argv[1]=='base':check('baseline.json')
 else:
  output(sys.argv[1])
  check(sys.argv[2]+'.json')
