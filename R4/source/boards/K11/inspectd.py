import sys,json
d=json.load(open(sys.argv[1]+'.json',encoding='utf8'))
def desc(t):
 return ' | '.join(str(tuple(i['pos'].values()))+' '+i['description'] for i in t['items'])
for t in d['violations']:
 if t['type'] in ['copper_edge_clearance','silk_overlap','silk_edge_clearance','silk_over_copper','text_height','text_thickness','lib_footprint_issues']:continue
 print(t['type'],t['description'],desc(t))
print('unconnected',len(d['unconnected_items']))
for t in d['unconnected_items']:print(desc(t))
