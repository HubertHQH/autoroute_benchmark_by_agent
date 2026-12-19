import collections,math,re,sys,json
d=collections.defaultdict(float);v=collections.Counter();a=[list(map(int,l.split()))for l in open(sys.argv[1])];names={int(n):s for n,s in re.findall(r'^\s*\(net (\d+) "(.*?)"\)',open('input/video.kicad_pcb',encoding='utf8').read(),re.M)}
seg=collections.Counter()
ends=collections.defaultdict(list)
for n,z,x,y,u,w,*r in a:
 if z==2:v[n]+=1
 else:
  d[n]+=math.hypot(u-x,w-y)/10
  seg[n]+=1
  ends[n,z,x,y].append(math.atan2(w-y,u-x))
  ends[n,z,u,w].append(math.atan2(y-w,x-u))
angle=collections.Counter(round(abs(math.remainder(i-j,math.pi*2))*180/math.pi)for arr in ends.values() for k,i in enumerate(arr)for j in arr[k+1:])
print("angles",angle)
print('layers', [(i,round(sum(math.hypot(u-x,w-y)/10 for n,z,x,y,u,w,*r in a if z==i),2))for i in (0,1,3)])
print('vias',sum(v.values()),'length',sum(d.values()))
print("clocks",[(names[n],round(l,1),v[n],seg[n])for n,l in d.items() if 'CLK' in names[n] or n in (2,3,6,116)])
p=collections.defaultdict(list)
for l in open('pins'):
 n,x,y,*_=map(float,l.split());p[int(n)].append((x,y))
def mst(a):
 b=a[:1];a=set(a[1:]);s=0
 while a:
  l,x=min((math.dist(x,y),x)for x in a for y in b)
  b.append(x);a.remove(x);s+=l
 return s
print("detours",sorted(((round(d[n]-mst(p[n]),1),names[n],round(d[n]),v[n],seg[n]) for n in d if n not in (119,203)),reverse=True)[:15])
print("via count",[(names[n],v[n],round(d[n])) for n,_ in v.most_common(15)])
print("shortest segments",collections.Counter(round(math.dist((x,y),(u,w)),1) for n,z,x,y,u,w,*r in a if z!=2 and math.dist((x,y),(u,w))<4))

