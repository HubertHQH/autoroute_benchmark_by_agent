import sys,json
for i in json.load(open(sys.argv[1]+'.json',encoding='utf8'))['violations']:
 if i['severity']=='error' and i['type']!='copper_edge_clearance':print(i['type'],i['description'][-12:],*[j['description'].split(']')[0]+' '+str(list(j['pos'].values())) for j in i['items']])
