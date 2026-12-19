import sys,json,collections
d=json.load(open('feedback/'+sys.argv[1]+'.drc.json',encoding='utf8'))
print(d.keys())
for v in d['violations']:
 if v['severity']=='error' and any('Track' in a['description'] or 'Via' in a['description'] for a in v['items']): print(v)
print(collections.Counter(v['type'] for v in d['violations']))
print(d['unconnected_items'][:1])
