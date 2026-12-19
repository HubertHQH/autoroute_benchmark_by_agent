import json,sys
d=json.load(open('feedback/%03d.drc.json'%int(sys.argv[1]) if sys.argv[1].isdigit() else sys.argv[1],encoding='utf8'))
for v in d['violations']+d['unconnected_items']:
 if v['type'] in ['track_dangling','via_dangling','unconnected_items','isolated_copper'] or (v['severity']=='error' and any(('\u8d70\u7ebf' in i['description'] or '\u8fc7\u5b54' in i['description'] or '\u586b\u5145' in i['description']) for i in v['items'])):
  print(v['type'],*(i['description']+str(tuple(i['pos'].values())) for i in v['items']))
