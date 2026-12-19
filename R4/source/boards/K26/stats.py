import collections
d=collections.defaultdict(list)
ns=collections.defaultdict(list)
for i,l in enumerate(open("pads")):
 a=l.split()
 if a[11]=='0':continue
 d[a[12]].append(a)
 ns[int(a[0])].append(a)
for k,v in sorted(d.items(),key=lambda kv:-len(kv[1]))[:32]:
 x,y=zip(*[(float(a[1]),float(a[2])) for a in v])
 print(k,len(v),v[0][11], round(min(x),2),round(max(x),2),round(min(y),2),round(max(y),2),collections.Counter((round(float(a[5])-float(a[3]),2),round(float(a[6])-float(a[4]),2)) for a in v).most_common(3))
print(collections.Counter(len(v) for v in ns.values()))
print(collections.Counter(tuple(sorted(a[12] for a in v)) for v in ns.values() if len(v)==2).most_common(25))
with open("nets.log","w") as f:
 for k,v in sorted(ns.items()):
  if len(v)>1:print(k,len(v),v[0][-1],' '.join(a[12]+'.'+a[13] for a in v[:10] if len(a)>13),file=f)
