import collections,sys,math
d=collections.defaultdict(lambda:[0,0,0,0])
names={}
for l in open('pads'):
 p=l.split();names[int(p[0])]=' '.join(p[11:])
for line in open(sys.argv[1]):
 n,l,x,y,*z=line.split()
 r=d[int(n)]
 if l=='v':r[0]+=1;continue
 r[1]+=math.hypot(float(x)-float(z[0]),float(y)-float(z[1]))
 r[2]+=1
 if len(z)>2:r[3]+=1
print('total',list(map(sum,zip(*d.values()))))
print('vias',collections.Counter(v[0] for v in d.values()))
for n,(v,w,b,k) in sorted(d.items(),key=lambda i:-i[1][1])[:30]:
 print(n,names[n],v,round(w,2),b)
pairs=[]
byname={names[n]:n for n in d}
for name,n in byname.items():
 if name.endswith('_P') and name[:-1]+'N' in byname:
  m=byname[name[:-1]+'N'];p=d[n];q=d[m]
  pairs.append((round(abs(p[1]-q[1]),1),name,n,m,p[0],q[0],round(p[1],1),round(q[1],1)))
print('pairs',len(pairs),sum(i[0]for i in pairs))
print(*sorted(pairs,reverse=True)[:20],sep='\n')

