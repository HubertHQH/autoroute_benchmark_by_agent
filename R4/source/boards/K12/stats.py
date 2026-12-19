from parse import *
import sys
def stats(tr):
 vias=collections.Counter();length=collections.Counter();tracks=collections.Counter();layer=collections.Counter()
 for line in Path(tr+'.tr').read_text().splitlines():
  n,l,x,y,u,v,*w=line.split()
  n=int(n);l=int(l)
  if l==-1:vias[n]+=1;continue
  d=math.hypot(float(x)-float(u),float(y)-float(v));length[n]+=d;tracks[n]+=1;layer[l]+=d
 print(tr,sum(vias.values()),round(sum(length.values()),2),sum(tracks.values()),[round(layer[i],1) for i in range(4)],vias.most_common(6))
 print(' '.join(f"{n} {length[n]:.1f}/{vias[n]}" for n in [98,99,128,147,232,240,233,241,235,243,237,245,239,247,47,125,165]))
if __name__=='__main__':
 for k in sys.argv[1:]:stats(k)
