import sys,json,collections,math
data=json.load(open('feedback/'+sys.argv[1]+'.drc.json',encoding='utf8'))
pads=json.load(open('padsB.json'))
p={(round(a[1],4),round(a[2],4),a[0]):a for a in pads}
bad=set(); cnt=collections.Counter()
for v in data['violations']:
 if v['severity']=='error' and any(a['description'].startswith(('\u8d70\u7ebf','\u8fc7\u5b54')) for a in v['items']): print(v)
 if v['type']=='clearance':
  for it in v['items']:
   x,y=it['pos'].values()
   n=it['description'].partition('[')[2].partition(']')[0]
   a=p.get((x,y,n))
   if a:
    cnt[a[3],a[9]]+=1
    if a[3]<.01:bad.add((x,y,n))
print(cnt,len(bad))
nn=collections.Counter()
rs=collections.Counter()
for v in data['unconnected_items']:
 t=0
 for it in v['items']:
  x,y=it['pos'].values()
  n=it['description'].partition('[')[2].partition(']')[0]
  a=p.get((x,y,n))
  if (x,y,n) in bad:t=3
  elif a and a[3]<.01:t=max(t,1)
  if 'Zone' in it['description'] or '\u6577' in it['description']:t=max(t,2)
 nn[t]+=1
 if t!=3:rs[n]+=1
print(nn,rs.most_common(35))
print(collections.Counter(v['type'] for v in data['violations']))
