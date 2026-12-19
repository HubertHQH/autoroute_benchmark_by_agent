from run import *
import math
wlen=collections.defaultdict(collections.Counter)
holes=collections.Counter()
layersum=collections.Counter()
for line in open(sys.argv[1]):
 n,a,b,w=line.split()
 n,a,b=map(int,(n,a,b))
 if b==-1:holes[w]+=1;continue
 l=math.hypot(a%W-b%W,a%S//W-b%S//W)*.05
 wlen[n][float(w)]+=l;layersum[layers[a//S]]+=l
print(holes,layersum)
for n in [1,2,3,4,5,6,7,8,9,104,206,238,270,302,420,421,432]:
 v=wlen[n]
 if v:print(N[n],round(sum(v.values()),1),round(sum(k*l for k,l in v.items())/sum(v.values()),3),'mm',round(sum(l for k,l in v.items() if k<=.1),2),'thin mm')
