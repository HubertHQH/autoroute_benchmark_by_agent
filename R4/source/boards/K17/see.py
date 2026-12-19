import json,collections,sys
j=json.load(open(sys.argv[1]+'.json',encoding='utf8'))
c=collections.Counter()
for e in j['unconnected_items']:
 a,b=e['items']
 n=a['description'].split('[')[-1].split(']')[0];c[n]+=1
 if len(sys.argv)>2 and (sys.argv[2]=='*' or sys.argv[2]==n):print(' '.join(str(r['pos'])+' '+r['description'] for r in [a,b]))
print(len(c),c.most_common(25))
