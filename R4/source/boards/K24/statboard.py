import json,sys,re,collections
j=json.load(open(sys.argv[1]+'.json'));un=j['unconnected_items']
counts=collections.Counter()
refs=collections.Counter()
groups=collections.Counter()
for e in un:
 s=[i['description'] for i in e['items']]
 n=next((m[1] for z in s if(m:=re.search(r'\[(.*?)\]',z))),'?')
 counts[n]+=1
 groups[n.rsplit('/',1)[0] if '/' in n else n[:5]]+=1
 for z in s:
  f=re.search(r'\b([A-Z]+\d+) ',z)
  refs[f[1] if f else z[:3]]+=1
 if len(sys.argv)>2 and re.search(sys.argv[2],n):print(n,[(z['description'],list(z['pos'].values()))for z in e['items']])
print(counts.most_common(24),refs.most_common(25),groups.most_common(25))
