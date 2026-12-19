from run import *
v=json.load(open(sys.argv[1]+'.json',encoding='utf8'))
for u in v['unconnected_items']+[i for i in v['violations'] if 'dangling' in i['type']]:
 print(' | '.join(i['description']+'@'+str(tuple(i['pos'].values())) for i in u['items']))
