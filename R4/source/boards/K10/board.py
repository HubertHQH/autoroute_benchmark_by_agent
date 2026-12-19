from pads import *
import sys,os
def copper(items):
 out=[]
 for n,x,y,X,Y,w,l in items:
  if l=='V':out.append(f'  (via (at {x:.6f} {y:.6f}) (size {w}) (drill 0.3) (layers F.Cu B.Cu) (net {n}))')
  else:out.append(f'  (segment (start {x:.6f} {y:.6f}) (end {X:.6f} {Y:.6f}) (width {w}) (layer {l}) (net {n}))')
 return '\n'.join(out)
def plane(n,l,clear=.18):
 return f'''  (zone (net {n}) (net_name "{nets[n]}") (layer {l}) (tstamp 0) (hatch edge 0.508)
    (connect_pads yes (clearance {clear}))
    (min_thickness 0.18)
    (fill yes (arc_segments 32) (thermal_gap 0.3) (thermal_bridge_width 0.35))
    (polygon (pts (xy 25.75 29.2) (xy 29.2 25.75) (xy 121.65 25.75) (xy 125.1 29.2)
      (xy 125.1 81.8) (xy 121.65 85.25) (xy 29.2 85.25) (xy 25.75 81.8)))
  )'''
def save(items,dest,zones=None):
 if zones==None:zones=plane(2,'In1.Cu')+'\n'+plane(1,'In2.Cu')
 raw=s.rstrip()[:-1]+copper(items)+'\n'+zones+'\n)\n'
 path=Path('work.pcb')
 path.write_text(raw,encoding='utf8')
 if str(dest).isdigit():
  dest=f'submit/{int(dest):03}.kicad_pcb'
  assert not Path(dest).exists()
  path.rename(dest)
 else:path.replace(dest)
def dims(p):
 n,x,y,w,h,l,sh,d,*_=p
 if sh=='custom':
  if w==1:h=1.5
  else:w=1.5;h=1.1
 r=min(w,h)/2 if sh in ('circle','oval') else 0
 return w/2-r,h/2-r,r
def export():
 with open('pads.txt','w') as f:
  for p in P:
   print(*p[:3],*dims(p),{'F.Cu':0,'B.Cu':1,'*.Cu':-1}[p[5]],p[7],p[8],file=f)
if __name__=='__main__':export()
