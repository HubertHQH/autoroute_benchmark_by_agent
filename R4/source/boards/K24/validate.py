import json,collections,sys
from check import submit
j=json.load(open(sys.argv[1]+'.json'))
v=j['violations']
err=[i for i in v if i['severity']=='error']
new=[i for i in err if any(('\u8d70\u7ebf' in z['description'] or '\u8fc7\u5b54' in z['description'] or '\u94dc\u533a' in z['description']) for z in i['items'])]
print(collections.Counter(z['type'] for z in v),len(j['unconnected_items']),len(new));print(new[:3])
if len(sys.argv)>2 and not new and not (collections.Counter(i['type'] for i in err)-collections.Counter(solder_mask_bridge=199,copper_edge_clearance=6,pth_inside_courtyard=2)):submit(int(sys.argv[2]))
