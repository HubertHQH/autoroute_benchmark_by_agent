import json,re,glob,shutil,subprocess,collections,sys,time,os
from pathlib import Path
src=next(Path('input').glob('*.kicad_pcb'))
s=src.read_text(encoding='utf8')
nets={n:int(i) for i,n in re.findall(r'^\s*\(net (\d+) "([^"]*)"\)',s,re.M)}
pads=json.load(open('pads.json'))
def prep():
 with open('data','w') as f:
  for i,(n,r,x,y,w,h,t,l,d,e,a,b) in enumerate(pads):
   if t==6:w,h=(1.5,1) if r.startswith("JP1") else (w+.04,h+.04)
   rad=min(w,h)/2 if t in (0,2) else b if t==4 else 0
   print(nets[n] or -1,x,y,w,h,rad,l,int(n in ['/Debugger/D+','/Debugger/D-']),file=f)
 print({n:k for n,k in nets.items() if n in ('VDD','GND','/Debugger/nRF52_VDD','+BATT','VSYS','VBUS','/Debugger/USB.VBUS')})
layers=['F','B','In2','In5','In4','In3','In1','In6']
def plane(n,z,x=119.1,X=171.3,y=93.55,Y=116.41):
 return f'(zone (net {nets[n]}) (net_name "{n}") (layer "{z}.Cu") (hatch edge 0.5) (connect_pads yes (clearance 0.16)) (min_thickness 0.1) (fill yes (thermal_gap 0.3) (thermal_bridge_width 0.3)) (polygon (pts (xy {x} {y})(xy {X} {y})(xy {X} {Y})(xy {x} {Y}))))\n'
def build(tracks,zones):
 a=s.rstrip()[:-1]+'\n'+zones
 for n,x,y,u,v,l,w in tracks:
  if l==-1:a+=f'(via (at {x} {y})(size {w})(drill 0.2)(layers "F.Cu" "B.Cu")(net {n}))\n'
  else:a+=f'(segment (start {x} {y})(end {u} {v})(width {w})(layer "{layers[int(l)]}.Cu")(net {n}))\n'
 return a+')\n'
def check(a,tag='test',submit=False):
 b=Path('work.kicad_pcb')
 b.write_text(a,encoding='utf8')
 shutil.copy(src.with_suffix('.kicad_pro'),'work.kicad_pro')
 with open(tag+'.log','w') as f:
  subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--refill-zones','--format','json','-o',tag+'.json',str(b)],stdout=f,stderr=f,check=True)
 d=json.load(open(tag+'.json',encoding='utf8'))
 err=[i for i in d['violations'] if i['severity']=='error']
 print(tag,len(d['unconnected_items']),collections.Counter(i['type'] for i in err),collections.Counter(i['type'] for i in d['violations']))
 if tag!='initial':err=[e for e in err if any('\u8d70\u7ebf' in i['description'] or '\u8fc7\u5b54' in i['description'] or '\u6cea\u6ef4' in i['description'] for i in e['items'])]
 for e in err[:15]:print(e['description'],[(i['description'],i['pos']) for i in e['items']])
 if submit and not err: b.rename('submit/'+tag+'.kicad_pcb')
 return err
if __name__=='__main__':
 prep()
 if len(sys.argv)==1:check(s,'initial')
 else:
  tracks=[list(map(float,t.split())) for t in list(open('fixed'))+list(open('out'))]
  for t in tracks:t[0]=int(t[0])
  check(build(tracks,plane('GND','In1')+plane('GND','In6')+plane('VDD','In3')+plane('/Debugger/nRF52_VDD','In4',124,156,97,113.7)),sys.argv[1],len(sys.argv)>2)
