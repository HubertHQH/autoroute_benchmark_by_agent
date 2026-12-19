from pathlib import Path
import hashlib, json,collections,re
base=json.loads(Path('baseline.json').read_text(encoding='utf-8'))
def summary(data):
 return collections.Counter(z['type'] for z in data['violations'] if z['severity']=='error')
records=[]
for file in sorted(Path('submit').glob('*.kicad_pcb')):
 num=file.stem
 v=json.loads(Path('feedback/'+num+'.json').read_text())
 print(num,'local sha256',hashlib.sha256(file.read_bytes()).hexdigest())
 assert v['eligible'] and not v['new_errors'] and not v['track_errors']
 assert not (collections.Counter(v['errors'])-summary(base))
 records.append(v)
print('baseline',len(base['unconnected_items']),summary(base))
for v in records:print(v['candidate'],v['elapsed'],v['rank'])
best=min(records,key=lambda v:v['rank'])
f=Path('submit')/(best['candidate']+'.kicad_pcb')
src=next(Path('input').glob('*.kicad_pcb')).read_text(encoding='utf8').rstrip()[:-1]
raw=f.read_text(encoding='utf8')
assert raw.startswith(src)
print('best',f)
print('added',collections.Counter(re.findall(r'\((segment|via|zone) ',raw[len(src):])))
print('layer counts',collections.Counter(re.findall(r'\(layer "([^"]+)"\)',raw[len(src):])))
for t in [300,900,1800,3600]:
 if t>float(json.loads(Path('feedback/clock.json').read_text())['elapsed']):break
 past=[v for v in records if v['elapsed']<=t]
 if past: print(t,min(past,key=lambda v:v['rank'])['candidate'])
