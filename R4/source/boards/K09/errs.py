from run import *
for i in json.load(open(sys.argv[1]+'.json',encoding='utf8'))['violations']:
 if i['severity']=='error' and i['type'] not in ('copper_edge_clearance','drill_out_of_range','solder_mask_bridge'):
  print(i['description'],[(q['description'],q['pos']) for q in i['items']])
