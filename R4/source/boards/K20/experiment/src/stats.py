import sys,json,collections,math,re
j=json.load(open(sys.argv[1] if len(sys.argv)>1 else 'check.json',encoding='utf8'))
s=open('test.kicad_pcb',encoding='utf8').read()
names={int(n):name.strip('"') for n,name in re.findall(r'^  \(net (\d+) (.*)\)$',s,re.M)}
p=[a.split() for a in open('pad')]
c=collections.Counter();u=collections.Counter();v=collections.Counter()
for e in j['unconnected_items']:
 for i in e['items']:
  t=i['description'];c[t.split('[')[-1].split(']')[0]]+=1
  u[t.split(' \u7684')[0]]+=1
  if ' U1 ' in t:v[t.split('[')[-1].split(']')[0]]+=1
print(len(j['unconnected_items']),len(c),c.most_common(18),u.most_common(18),len(v))
for ref in ('U1','U2','U3','U5','U17','U14'):
 q=[a for a in p if a[-2]==ref]
 print(ref,len(q),q[0],sorted(set(float(a[1]) for a in q))[:4],sorted(set(float(a[2]) for a in q))[:4])
print([(n,names[n],k) for n,k in collections.Counter(int(a[0]) for a in p).most_common(30)])
