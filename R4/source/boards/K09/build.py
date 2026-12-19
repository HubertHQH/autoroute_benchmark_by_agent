from model import *
import os,subprocess,sys,time
L=['C1F','C4B','C3','C2']
def zone(i,l,cl):
 return f"""  (zone (net {i}) (net_name {['','GND','VCC'][i]}) (layer {L[l]}) (hatch edge 0.508)
    (connect_pads yes (clearance {cl}))
    (min_thickness 0.16)
    (fill yes (arc_segments 32) (thermal_gap 0.3) (thermal_bridge_width 0.4))
    (polygon (pts (xy 60 100) (xy 180 100) (xy 180 175) (xy 60 175)))
  )
"""
def trace(n,l,w,x,y,X,Y):
 if l==4:return f'  (via (at {x:.6f} {y:.6f}) (size 0.6858) (drill 0.3302) (layers C1F C4B) (net {n}))\n'
 return f'  (segment (start {x:.6f} {y:.6f}) (end {X:.6f} {Y:.6f}) (width {w}) (layer {L[l]}) (net {n}))\n'
def board(T):
 return src.rstrip()[:-1]+''.join(trace(*a) for a in T)+zone(1,3,.2)+zone(2,2,.2)+zone(1,0,.254)+zone(1,1,.2)+')\n'
def errors(v):
 return collections.Counter(i['type'] for i in v['violations'] if i['severity']=='error')
def check(T,name,submit=False):
 f=Path('operacake.kicad_pcb')
 f.write_text(board(T))
 with open(name+'.log','w') as log:
  p=subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--refill-zones','--format','json','-o',name+'.json',str(f)],stdout=log,stderr=subprocess.STDOUT)
 if p.returncode:print(Path(name+'.log').read_bytes()[-500:]);sys.exit(1)
 v=json.load(open(name+'.json',encoding='utf8'))
 diff=errors(v)-errors(json.load(open('base.json',encoding='utf8')))
 print(name,len(T),'items',len(v['unconnected_items']),'open', errors(v),'new',diff)
 for i in [i for i in v['violations'] if i['type'] in diff][:6]:print(i['description'],[(q['description'],q['pos']) for q in i['items']])
 if submit and not diff:
  k=1+max([int(a.stem) for a in Path('submit').glob('*.kicad_pcb')]+[0])
  dest=Path(f'submit/{k:03d}.kicad_pcb')
  f.rename(dest)
  print(dest)
  with open('progress.log','a') as out:print(json.load(open('feedback/clock.json'))['elapsed'],name,dest,len(T),len(v['unconnected_items']),errors(v),file=out)
 return v
def initial():
 T=[]
 for n in [3,5,7,9,11,13,15,17,23,25]:
  (x,y,*_),(X,Y,*_)=P[n]
  T.append((n,0,.381 if n==7 else .4572,x,y,X,y))
  (x,y,*_),(X,Y,*_),_=P[n+1]
  T.append((n+1,0,.381,x,y,X,y))
 for n in (28,30,31,32,35,37,38,39):
  (x,y,*_),(X,Y,*_)=P[n][:2]
  T.append((n,0,.2032,x,y,X,Y))
 for n in [48,49,50,51,52,53]:
  (x,y,*_),(X,Y,*_)=P[n][:2]
  if n<51:X=x
  else:Y=y
  T.append((n,0,.2032,x,y,X,Y))
 return T
def pwr(T):
 for x,y,w,h,s,l,d,f in P[2]:
  if d:continue
  def free(X,Y):
   if not 61.95<X<178.05:return False
   for i,A in P.items():
    for a,b,u,v,t,j,e,m in A:
     if abs(X-a)>4 or abs(Y-b)>4:continue
     if math.hypot(max(0,abs(X-a)-u/2),max(0,abs(Y-b)-v/2))<(.40 if i==2 else .53):return False
     if i!=2 and j&1:
      for k in range(1,8):
       if math.hypot(max(0,abs(x+(X-x)*k/8-a)-u/2),max(0,abs(y+(Y-y)*k/8-b)-v/2))<.335:return False
   for i,j,r,a,b,c,e in T:
    if j==4 and math.hypot(X-a,Y-b)<.88:return False
    if i!=2 and min(a,c)-.95<X<max(a,c)+.95 and min(b,e)-.95<Y<max(b,e)+.95:return False
   return True
  for r in [.7,.8,.9,1,1.15,1.3]:
   for k in (0,2,4,6,1,3,5,7):
    X=round(x+r*math.cos(k*math.pi/4),6);Y=round(y+r*math.sin(k*math.pi/4),6)
    if free(X,Y):
     T.extend([(2,0,.254,x,y,X,Y),(2,4,.6858,X,Y,X,Y)])
     break
   else:continue
   break
 return T
if __name__=='__main__':check(pwr(initial()),'early',True)

