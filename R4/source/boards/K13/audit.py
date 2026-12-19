from pathlib import Path
import hashlib,json,re,math,collections,csv
key='019'
path=Path('submit',key+'.kicad_pcb')
verdict=json.loads(Path('feedback',key+'.json').read_text(encoding='utf8'))
report=json.loads(Path('feedback',key+'.drc.json').read_text(encoding='utf8'))
src=next(Path('input').glob('*.kicad_pcb')).read_text(encoding='utf8').rstrip()[:-1]
dst=path.read_text(encoding='utf8')
assert dst.startswith(src)
suffix=dst[len(src):]
sha=hashlib.sha256(path.read_bytes()).hexdigest()
print('Original board body intact after newline normalization',len(src))
print('Raw board SHA256',sha,'Feedback sha field',verdict['sha'])
print('Warnings',collections.Counter(x['type'] for x in report['violations']))
assert verdict['eligible'] and not verdict['errors'] and not verdict['missing'] and not verdict['loose']
assert not report['unconnected_items']
assert all(v['severity']=='warning' and v['type']=='lib_footprint_issues' for v in report['violations'])
print('Added',suffix.count('(segment '),'tracks',suffix.count('(via '),'vias',suffix.count('(zone '),'zones')
assert suffix.count('(segment ')+suffix.count('(via ')==len(Path('routes019.txt').read_text().splitlines())
lens=collections.Counter()
widths=collections.Counter()
for row in Path('routes019.txt').read_text().splitlines():
 n,z,x,y,a,b,w=map(float,row.split())
 if z<0:continue
 dx,dy=abs(x-a),abs(y-b)
 assert (min(dx,dy)<.0001 or abs(dx-dy)<.0001) and max(dx,dy)>0
 lens[('F','B','In2','In3')[int(z)]]+=math.hypot(dx,dy)
 widths[w]+=math.hypot(dx,dy)
print('Track mm by layer',dict(lens))
print('Track mm by width',dict(widths))
assert abs(sum(lens.values())-verdict['rank'][6])<0.01
vs=[json.loads(p.read_text(encoding='utf8')) for p in sorted(Path('feedback').glob('???.json'))]
with open('verdicts.csv','w',newline='',encoding='utf-8-sig') as f:
 w=csv.writer(f);w.writerow('id elapsed eligible missing done critical_done loose vias length_mm bends errors'.split())
 for v in vs:w.writerow([v[k] for k in 'candidate elapsed eligible missing done critical_done loose'.split()]+v['rank'][5:]+[str(v['errors'])])
for c in [300,900,1800,3600]:
 best=min((v for v in vs if v['eligible'] and v['elapsed']<=c),key=lambda d:d['rank'])
 print('Best among current submissions verified by',c,best['candidate'],best['rank'])
