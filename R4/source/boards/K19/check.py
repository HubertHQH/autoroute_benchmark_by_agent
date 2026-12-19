import json,sys,collections
d=json.load(open(sys.argv[1] if len(sys.argv)>1 else 'check.json',encoding='utf8'))
print(len(d['unconnected_items']),collections.Counter((x['type'],x['severity']) for x in d['violations']))
for x in [v for v in d['violations'] if v['severity']=='error'][:12]:print(x['description'],[(i['description'],i['pos']) for i in x['items']])

