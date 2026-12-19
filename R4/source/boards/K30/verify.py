import json,sys,collections
d=json.load(open('feedback/'+sys.argv[1]+'.drc.json',encoding='utf8'))
p=json.load(open('padsB.json'));blocked,dup=json.load(open('skip.json'))
lookup={(p[i][1],p[i][2],p[i][0]):i for i in blocked};seen=set();extra=[]
for v in d['unconnected_items']:
 bad=[]
 for it in v['items']:
  x,y=it['pos'].values()
  n=it['description'].partition('[')[2].partition(']')[0]
  key=x,y,n
  if key in lookup:seen.add(lookup[key]);bad.append(lookup[key])
 if not bad:extra.append(v)
print('Missing',len(d['unconnected_items']),'blocked pads matched',len(seen),'absent',sorted(set(blocked)-seen),'unexplained',len(extra))
for v in extra[:10]:print(v)
print('dangling',collections.Counter(v['type'] for v in d['violations'] if 'dangling' in v['type']))
