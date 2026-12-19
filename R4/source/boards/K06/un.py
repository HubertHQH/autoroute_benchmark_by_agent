import json,sys
d=json.load(open(sys.argv[1],encoding='utf8'))
for i in d['unconnected_items']:
 print(' | '.join(j['description']+' '+str(tuple(j['pos'].values())) for j in i['items']))
