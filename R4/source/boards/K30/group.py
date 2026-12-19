import json,sys,collections
from export import *
def groups(src):
 data=json.load(open(src+'.groups'))
 ps=json.load(open(src+'.pads'));p=json.load(open('padsB.json'))
 m={(a[0],a[1],a[2],a[10],a[11]):i for i,a in enumerate(p)}
 skip=set(sum(json.load(open('skip.json')),[]))
 live=set()
 for s in open('geo.txt'):
  if int(s.split()[11]): live.add(len(live))
 gaps=[]
 with open(src+'.g','w') as f:
  for n,net in enumerate(['','GND','+5V']):
   if not n: continue
   gg=[]
   for g,v in data[net]:
    ids=[m[tuple(ps[i])] for i in g if m[tuple(ps[i])] not in skip]
    if ids or v:
     gg.append((ids,v))
   print(net,len(gg),sorted([(len(a),len(b)) for a,b in gg],reverse=True)[:10])
   print(n,len(gg),file=f)
   for ids,v in gg: print(len(ids),len(v),*ids,*(grid(x,y) for x,y in v),file=f)
 for net,l in data.items():
  if net not in ['GND','+5V'] and len(l)>1:
   idxs=[[m[tuple(ps[i])] for i in a if m[tuple(ps[i])] not in skip] for a,b in l]
   if sum(bool(t) for t in idxs)>1:gaps.append((net,idxs))
 print('unexplained',len(gaps),gaps[:20])
if __name__=='__main__':groups(sys.argv[1])
