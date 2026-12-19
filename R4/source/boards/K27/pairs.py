from convert import *
def pairs(fn):
 d={};matched=[]
 for i,n,a,b,p in read(fn):
  name=names[n]
  if b<0 or len(p)<2 or not (name.endswith(('_N','_P','+','-'))):continue
  key=(name[:-1],*sorted([pads[a][2][0],pads[b][2][0]]))
  if pads[a][10] not in ('100Ohm-diff','80Ohm-diff_DQS','85Ohm-diff_PCIe') and 'CLK' not in name:continue
  if name.endswith(('_N','-')):pol=-1
  else:pol=1
  d.setdefault(key,{}).setdefault(pol,[]).append((i,n,a,b,p))
 for key,po in d.items():
  if len(po)<2:continue
  for x,y in zip(po[1],po[-1]):matched.append((x,y))
 return matched
def stats(p):
 ll=Counter();via=0
 for (x,y,z),(X,Y,Z) in zip(p,p[1:]):
  if z!=Z:via+=1
  else:ll[z]+=math.hypot(x-X,y-Y)/20
 return sum(ll.values()),via,ll.most_common(1)[0][0] if ll else -1
def report(fn,verbose=True):
 r=pairs(fn);same=both=v=0;s=0;mx=0;t=0
 with open('pairs.dat','w') as f:
  for (i,n,a,b,p),(j,m,c,d,q) in r:
   print(i,j,file=f)
   L,V,Z=stats(p);l,w,z=stats(q)
   if max(l,L)<5:continue
   same+=int(Z==z);v+=int(V==w);both+=int(Z==z and V==w)
   skew=abs(L-l);mx=max(mx,skew);s+=skew;t+=1
   if verbose:print(i,j,names[n].split('/')[-1],round(L,1),round(l,1),V,w,Z,z)
 print(len(r),t,'same primary layer',same,'equal vias',v,'both',both,'mean length diff',s/t,'max',mx)
if __name__=='__main__':report(sys.argv[1],len(sys.argv)<3)

