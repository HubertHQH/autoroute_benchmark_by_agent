# Run python source/evidence.py from the extracted publication.
from pathlib import Path
import hashlib,json
R=Path(__file__).resolve().parent.parent
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def read(p):return json.loads(p.read_text(encoding='utf8'))
for line in (R/'SHA256SUMS.txt').read_text(encoding='utf8').splitlines():
 h,s=line.split('  ',1);p=(R/s).resolve()
 assert p.is_relative_to(R) and sha(p)==h,s
a=read(R/'results.json');c=read(R/'CLOSED.json')
assert len(c['seals'])==len(a['data'])==30 and sha(R/'CLOSED.json')==a['closed']
items=read(R/'source'/'index.json');m={v['board']:v for v in a['data']}
assert len(items)==len(m)==30
e=read(R/'environment.json')
for k,h in e['files'].items():
 if not k.endswith('.exe'):assert sha(R/'source'/k)==h
n=0;replayed=0
for v in items:
 p=R/'evidence'/v['case'];d=m[v['id']];f=p/'sealed.json';s=read(f)
 assert sha(f)==c['seals'][v['case']]==d['seal']
 stream=p/'events.jsonl'
 if stream.exists():
  assert sha(stream)==s['transcript']
 else:stream=p/'events.redacted.jsonl'
 events=[json.loads(l) for l in stream.read_text(encoding='utf8').splitlines()]
 assert events[0]['source']==v['hashes']
 for k in ['5','15','30','60']:
  row=d['m'][k];u=s['checkpoints'][k]
  assert row['trial']==u['trial'] and row['missing']==u['missing'] and row['done']==u['done'] and row['commit_s']<=int(k)*60
  if row['trial']!='input':assert row['sha256']==u['sha']
  n+=1
  if stream.exists():
   valid=[x for x in events if x['type']=='verified' and x['elapsed']<=int(k)*60 and x['rank'][0]<d['initial']]
   pick=min(valid,key=lambda x:x['rank']) if valid else None
   assert row['trial']==(pick['trial'] if pick else 'input')
   if pick:assert row['commit_s']==pick['elapsed'] and row['sha256']==pick['sha']
   replayed+=1
for k in ['5','15','30','60','human']:
 rows=[v['m'][k] for v in m.values()]
 q=a['summary'][k];assert sum(r['full'] for r in rows)==q['full']
 assert sum(r['clean'] for r in rows)==q['clean']
 assert round(100*(1-sum(r['missing'] for r in rows)/sum(v['initial'] for v in m.values())),5)==q['cc']
 assert round(100*sum(r['done'] for r in rows)/sum(r['targets'] for r in rows),5)==q['nc']
print('valid checkpoints',n,'event replays',replayed)
