from prepare import *
for d in sorted(root.glob('K??')):
 p=d/'selection.json'
 if not p.exists() or not (d/'result.time.json').exists():continue
 a=load(p);n=a['result']
 if a['strict']==n:continue
 rr=load(d/'rules.json')['nets'];tb=load(d/n/'profile.json')['table']
 if all([v['w'],v['c'],v['via'],v['drill']]==tb[k] for k,v in rr.items()):
  assert not load(d/'result.stats.json')['nondefault']
  print(d.name,n)
  a['standard_search']=a['strict']
  for ext in ['.json','.log','.time.json','.stats.json','.nets.json']:
   shutil.copyfile(d/('strict'+ext),d/('standard_search'+ext))
   shutil.copyfile(d/('result'+ext),d/('strict'+ext))
  copy(d/'strict',d/'standard_search')
  copy(d/'result',d/'strict')
  a['strict']=n
  dump(p,a)
