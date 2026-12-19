import sys,json
for v in json.load(open(sys.argv[1],encoding='utf8'))['violations']:
 if v['severity']=='error':print(v['type'],v['description'][-42:],*(str(i['pos'])+i['description'] for i in v['items']))
