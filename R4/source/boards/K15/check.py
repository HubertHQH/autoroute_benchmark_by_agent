import sys,json,collections
d=json.load(open("feedback/"+sys.argv[1]+".drc.json",encoding='utf8'))
v=d['violations']
print(collections.Counter(i['type'] for i in v))
for j in set(i['type'] for i in v if i['severity']=='error'):
 for i in [i for i in v if i['type']==j and any(('\u8d70\u7ebf' in p['description'] or '\u8fc7\u5b54' in p['description']) for p in i['items'])][:int(sys.argv[2])]:
  print(i['description'],[(p['description'],tuple(p['pos'].values()))for p in i['items']])

