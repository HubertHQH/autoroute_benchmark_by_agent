from convert import *
def stats(fn):
 via_jobs=defaultdict(set);length=Counter();pins=defaultdict(list);vv=Counter();vcount=Counter();up=Counter();viaany=Counter();clens=Counter();dists=Counter();bends=Counter()
 for i,n,a,b,p in read(fn):
  if not p:continue
  c=pads[a][10]
  for (x,y,z),(u,v,k) in zip(p,p[1:]):
   if k==z:
    d=math.hypot(x-u,y-v)/20
    length[i]+=d;clens[c]+=d
   else:
    via_jobs[n,x,y].add(i)
    vcount[i]+=1
  if b>=0:dists[i]=math.dist(pads[a][5],pads[b][5])
  bends[i]=len(p)-2-2*vcount[i]
  pins[i]=[names[n],pads[a][2],pads[b][2] if b>=0 else 'zone']
 for (n,x,y),r in via_jobs.items():
  vv[n]+=1
  up[len(r)]+=1
  if any(min([math.dist(pt(x,y),a[5]) for a in pads if a[1]==n]+[1])<.15 for i in list(r)[:1]):viaany[n]+=1
 print('via',sum(vv.values()),'shares',up,'nearcenter',sum(viaany.values()),vv.most_common(12))
 print('length',sum(length.values()),clens)
 print('bends',sum(bends.values()))
 for i in sorted(length,key=lambda i:length[i]-dists[i],reverse=True)[:12]:
  print(i,*pins[i],*(round(v,2)for v in [length[i],dists[i],vcount[i],bends[i]]))
if __name__=='__main__':stats(sys.argv[1])
