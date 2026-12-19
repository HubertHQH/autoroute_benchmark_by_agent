from emit import *
import json
from hashlib import sha256
def audit():
 inp=Path('input/Hades.kicad_pcb')
 print('Input',inp,sha256(inp.read_bytes()).hexdigest())
 best=None
 eligible=[]
 print('ID   elapsed_s accepted missing nets key loose vias length_mm bends unchanged_input_prefix local_sha256')
 for p in sorted(Path('submit').glob('*.kicad_pcb')):
  metadata=Path('feedback',p.stem+'.json')
  if not metadata.exists():continue
  d=json.loads(metadata.read_bytes())
  same=p.read_text(encoding='utf8').startswith(s.rstrip()[:-1])
  assert same
  local_digest=sha256(p.read_bytes()).hexdigest()
  print(p.stem,'%9.2f'%d['elapsed'],str(d['eligible']).rjust(8),str(d['missing']).rjust(7),str(d['done']).rjust(4),str(d['critical_done']).rjust(3),str(d['loose']).rjust(5),*d['rank'][5:],same,local_digest)
  if d['eligible']:eligible.append(d)
 if not eligible:return
 best=min(eligible,key=lambda d:d['rank'])
 print('Best',best['candidate'],'with errors',best['errors'],'new',best['new_errors'],'routed',best['track_errors'])
 for t in json.loads(Path('feedback/clock.json').read_bytes())['checkpoints']:
  subset=[d for d in eligible if d['elapsed']<=t]
  if subset and t<json.loads(Path('feedback/clock.json').read_bytes())['elapsed']:
   print('checkpoint',t,min(subset,key=lambda d:d['rank'])['candidate'])
 raw=Path('submit',best['candidate']+'.kicad_pcb').read_text(encoding='utf8')[len(s.rstrip()[:-1]):]
 lengths=collections.Counter()
 for j in re.findall(r'\(segment (.*)',raw):
  lengths[int(fld(j,'net'))]+=math.dist(xy(j,'start'),xy(j,'end'))
 print('Lengths from generated tracks excluding via barrels')
 for n,m,u,v in [(92,93,204,203),(173,174,207,206)]:
  print(nets[n],nets[m],'MCU-R',round(lengths[n],4),round(lengths[m],4),'R-USB',round(lengths[u],4),round(lengths[v],4))
 print('Cu layers',collections.Counter(re.findall(r'\(layer (\w+.Cu)\)',raw)))
 print('Via counts',collections.Counter(re.findall(r'\(via .*?\(size ([0-9.]+)\)',raw)))
 print('Trace widths',collections.Counter(re.findall(r'\(width ([0-9.]+)\)',raw)))
if __name__=='__main__':
 with open('audit.log','w',encoding='utf8') as out:
  sys.stdout=out
  audit()
