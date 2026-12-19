import json,sys
for fn in sys.argv[1:]:
 d=json.load(open(fn+'.json',encoding='utf8'))
 print(fn,len(d['unconnected_items']))
 for e in d['unconnected_items'][:25]:
  print(*(v['description']+str(tuple(v['pos'].values())) for v in e['items']))
