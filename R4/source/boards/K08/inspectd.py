import json,sys,collections
r=json.load(open(sys.argv[1]+'.json',encoding='utf8'))
def pr(v):print(v['type'],v['description'],*(f"{i['description']} {i['pos']['x']},{i['pos']['y']}" for i in v['items']))
for v in r['violations']:
 if v['type'] in ('track_dangling','via_dangling','copper_edge_clearance') or v['severity']=='error' and v['type'] not in ['courtyards_overlap','footprint_type_mismatch']:pr(v)
if len(sys.argv)>2:
 for v in r['unconnected_items']:pr(v)
