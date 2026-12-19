from prep import names,power
import collections,re,sys,math
s=open(sys.argv[1]).read()
l=collections.Counter()
v=collections.Counter()
for i in s.splitlines():
 n=int(re.search(r'\(net (\d+)',i)[1])
 if '(via' in i:v[n]+=1
 else:
  x,y,u,w=map(float,re.findall(r'[-\d.]+',i)[:4])
  l[n]+=math.hypot(x-u,y-w)
print('total',sum(l.values()),sum(v.values()))
for k in list(dict.fromkeys([x for x in l if names[x] in power]+[n for n,_ in v.most_common(12)])):
 print(k,names[k],int(l[k]),v[k])
