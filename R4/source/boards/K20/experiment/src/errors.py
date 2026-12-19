import json,collections,sys
v=json.load(open(sys.argv[1] if len(sys.argv)>1 else 'check.json',encoding='utf8'))['violations']
print(collections.Counter(i['type'] for i in v))
for i in v:
 if i['type']=='copper_edge_clearance' or i['type']=='hole_clearance' and '0.2475' in i['description']:continue
 print(i['description'],[(x['description'],x['pos']) for x in i['items']])
