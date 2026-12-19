import sys,collections,json,re
from pathlib import Path
s=sys.argv[1]
file=Path('feedback',s+'.drc.json')
if not file.exists():file=Path(s+'.json')
d=json.loads(file.read_bytes())
print(collections.Counter(x['type'] for x in d['violations']))
for x in [x for x in d['violations'] if x['type'] in ('via_dangling','track_dangling') or x['severity']=='error'][:10]:print(x)
missing=collections.Counter()
parts=collections.Counter()
with open(s+'.log','w',encoding='utf8') as f:
 for x in d['unconnected_items']:
  a,b=x['items']
  m=re.search(r'\[(.*)\]',a['description'])
  if m: missing[m[1]]+=1
  for y in (a,b):
   m=re.search(r' (\S+) ' '\u7684\u710a\u76d8',y['description'])
   if m:parts[m[1]]+=1
  print(*[str(tuple(y['pos'].values()))+y['description'] for y in (a,b)],file=f)
print(sum(missing.values()),len(missing),missing.most_common(20))
print(parts.most_common(20))
