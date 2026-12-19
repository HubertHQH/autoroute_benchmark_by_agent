from pathlib import Path
import json,hashlib,collections,math,sys
from plane import build,cli
def sha(b):return hashlib.sha256(b).hexdigest()
base=Path('experiment')
log=base/'logs'
data=base/'data'
source=next(Path('input').glob('*.kicad_pcb'))
final=Path('submit/019.kicad_pcb')
result=final.read_bytes()
text=build(data/'merged.txt')
assert result==text.replace('\n','\r\n').encode('utf8')
print('Rebuilt board matches 019')
print('Input SHA-256',sha(source.read_bytes()))
for i in range(1,20):
 name=f'{i:03d}'
 fb=json.loads(Path('feedback',name+'.json').read_text(encoding='utf8'))
 candidate=Path('submit',name+'.kicad_pcb')
 assert fb['candidate']==name
 assert candidate.read_text(encoding='utf8').startswith(source.read_text(encoding='utf8').rstrip()[:-1])
 print('Local file SHA-256',sha(candidate.read_bytes()),'verdict sha field',fb['sha'])
 assert fb['eligible'] and not fb['track_errors'] and not fb['new_errors']
 print(name,fb['elapsed'],fb['rank'])
base_drc=json.loads((log/'base.json').read_text(encoding='utf8'))
final_drc=json.loads(Path('feedback/019.drc.json').read_text(encoding='utf8'))
def issues(x):
 return collections.Counter((v['type'],tuple(sorted((i['pos']['x'],i['pos']['y']) for i in v['items']))) for v in x['violations'] if v['severity']=='error')
assert issues(base_drc)==issues(final_drc)
assert not final_drc['unconnected_items'] and fb['done']==fb['targets']==414 and fb['critical_done']==fb['critical']==110
assert fb['loose']==0
print('Error types and affected coordinates unchanged for all',sum(issues(base_drc).values()),'baseline violations')
print('Final SHA-256',sha(result))
d=collections.Counter();v=collections.Counter();widths=collections.Counter();p=collections.Counter()
for l in (data/'merged.txt').read_text().splitlines():
 n,x,y,a,u,t,b,w=l.split();n=int(n)
 if a!=b:v[n]+=1;continue
 dist=math.hypot(float(x)-float(u),float(y)-float(t))
 d[n]+=dist;widths[float(w)]+=dist
 if n in (1,4,6,9,40,48,54,298,466):p[float(w)]+=dist
print('Track length by width (mm)',sorted(widths.items()))
print('Selected supply rails by width (mm)',sorted(p.items()))
print('Selected nets, planar sums and via counts per net')
for a,b in [(103,104),(105,106),(107,108),(109,110),(320,321),(322,323),(318,319),(129,130),(138,152),(176,177),(191,203),(198,212),(208,221),(238,246),(384,385),(392,393),(394,395),(396,397),(473,474)]:
 print(a,b,round(d[a],4),round(d[b],4),round(abs(d[a]-d[b]),4),v[a],v[b])
import subprocess,shutil
checkdir=base/'check'
checkdir.mkdir(exist_ok=True)
shutil.copyfile(final,checkdir/source.name)
shutil.copyfile(source.with_suffix('.kicad_pro'),checkdir/source.with_suffix('.kicad_pro').name)
assert result==(checkdir/source.name).read_bytes()
with (log/'verify_cli.log').open('w') as out:
 subprocess.run([cli,'pcb','drc','--refill-zones','--format','json','-o',str(log/'verify_cli.json'),str(checkdir/source.name)],stdout=out,stderr=out,check=True)
local=json.loads((log/'verify_cli.json').read_text(encoding='utf8'))
assert issues(local)==issues(base_drc)
assert not local['unconnected_items']
assert not [v for v in local['violations'] if v['type'] in ('track_dangling','via_dangling')]
print('Independent KiCad DRC on byte-identical board',len(issues(local)),len(local['unconnected_items']))
print('OK',len(v),'nets with vias',sum(v.values()),'vias',round(sum(d.values()),4),'mm')
assert sum(v.values())==fb['rank'][5] and abs(sum(d.values())-fb['rank'][6])<.0001
