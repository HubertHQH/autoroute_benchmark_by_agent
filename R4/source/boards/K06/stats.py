import sys,math,collections
s=collections.defaultdict(lambda:[0,0,0])
for line in open(sys.argv[1]):
 n,x,y,u,v,l,w=map(float,line.split())
 r=s[int(n)]
 r[0]+=l==2
 r[1]+=math.hypot(x-u,y-v)
 r[2]+=l!=2
for k in sorted(s,key=lambda k:-s[k][1]):print(k, '%d %.1f %d'%tuple(s[k]))
print('total',*map(sum,zip(*s.values())))
