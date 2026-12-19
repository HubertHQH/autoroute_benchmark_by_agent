from convert import *
from pairs import pairs,stats
import hashlib
from pathlib import Path
def audit():
 hashes=open('sha256.log','w')
 s=Path(glob.glob('input/*pcb')[0]).read_bytes().rstrip()[:-1]
 print("ID  verified_s  DRC_s   valid   missing   nets   critical   errors   loose   vias   length_mm   bends")
 for path in sorted(Path('submit').glob('*.kicad_pcb')):
  data=path.read_bytes()
  assert data.startswith(s)
  fn=Path('feedback',path.stem+'.json')
  if not fn.exists():
   print(path.stem,'pending')
   continue
  d=json.loads(fn.read_bytes())
  print('local SHA256', path.stem,hashlib.sha256(data).hexdigest(),file=hashes)
  print(path.stem,round(d['elapsed'],1),round(d['drc_s'],1),d['eligible'],d['missing'],d['done'],d['critical_done'],sum(d['errors'].values()),d['loose'],d['rank'][5],round(d['rank'][6],3),d['rank'][7],d['errors'])
 print('All submitted files preserve the entire original PCB prefix. Local hashes in sha256.log.')
def measure(fn):
 print(fn)
 layersZ=(0,1.555,.2845,.5605,.8365,1.2705,1.1125,.7185)
 def physical(p):
  return stats(p)[0]+sum(abs(layersZ[z]-layersZ[k]) for (x,y,z),(u,v,k) in zip(p,p[1:]) if z!=k)
 diff=[];eq=0;eqv=0;tops=[]
 for (i,n,a,b,p),(j,m,c,d,q) in pairs(fn):
  l,v,z=stats(p);r,w,k=stats(q)
  if max(l,r)<5:continue
  e=abs(physical(p)-physical(q));diff.append(e);tops.append((round(e,4),names[n],i,j))
  eq+=z==k;eqv+=v==w
 print('long pairs',len(diff),'same main layer',eq,'same via count',eqv,'mean abs delta incl via spans',round(sum(diff)/len(diff),5),'max',max(diff))
 print('worst five',sorted(tops,reverse=True)[:5])
 vias=set();vip=set();within=set()
 for i,n,a,b,p in read(fn):
  for (x,y,z),(u,v,k) in zip(p,p[1:]):
   if z!=k:vias.add((n,*pt(x,y)))
 bynet=defaultdict(list)
 for t in pads:
  if len(t[4])==1:bynet[t[1]].append(t)
 for n,x,y in vias:
  for _,_,ref,idx,ls,cen,(u,v,w,h),dr,sh,*rest in bynet[n]:
   if sh==0:gap=math.dist(cen,(x,y))-w/2
   else:gap=math.hypot(max(0,u-x,x-u-w),max(0,v-y,y-v-h))
   if gap<.1-1e-6:vip.add((n,x,y))
   if math.dist(cen,(x,y))<.05:within.add((n,x,y))
 print('vias',len(vias),'drill overlaps SMD bbox or circular pad (estimate)',len(vip),'via near pad center',len(within))
if __name__=='__main__':
 audit()
 for fn in sys.argv[1:]:measure(fn)


