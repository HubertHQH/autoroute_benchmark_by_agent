import json,glob,sys,os,math
from collections import defaultdict
pads=json.load(open('pads.json'))
nets=['']+sorted(set(p[2] for p in pads)-{''})
classes=json.load(open(glob.glob('input/*.kicad_pro')[0]))['net_settings']['netclass_assignments']
def width(n):
 c=classes.get(n,[''])[0]
 if n in ('GND','+3V3','+5V','+12V','Net-(D14-C)') or '/Power/' in n or 'VBUS' in n or '_PWR' in n:return .25
 return {'100Ohm-diff':.155,'90Ohm-diff':.182,'85Ohm-diff':.203,'50Ohm-se':.18}.get(c,.125)
if __name__=='__main__':
 f=open('p.txt','w')
 for ref,pin,n,x,y,w,h,a,s,ll,dx,dy,r in pads:
  if not ll:continue
  if a%180:w,h=h,w
  if s in (0,2):r=min(w,h)/2
  elif s!=4:r=0
  if ref=='J5' and s==6:w=1.8;h=2.3
  if ref=='Q5' and s==6:w=.95
  print(nets.index(n),x,y,w,h,r,3 if len(ll)>1 else 2 if ll[0]==2 else 1, .501 if not n and len(ll)==1 else .126, width(n), int(n in ('GND','+3V3')),int('LTPI' in n),ref,pin or '_',file=f)
 f.close()
 if len(sys.argv)==1:exit()
 s=open(glob.glob('input/*.kicad_pcb')[0],encoding='utf8').read().rstrip()[:-1]
 f=open('new.tmp','w',encoding='utf8')
 f.write(s)
 for l,n in [('In1','GND'),('In4','GND'),('In3','+3V3')]:
  print(f'''(zone (net "{n}") (layer "{l}.Cu") (hatch edge 0.5)
 (connect_pads yes (clearance 0.15)) (min_thickness 0.15)
 (fill yes (thermal_gap 0.3) (thermal_bridge_width 0.3))
 (polygon (pts (xy 40.25 50.25) (xy 147.75 50.25) (xy 147.75 119.75) (xy 40.25 119.75))))''',file=f)
 for row in open('routes.txt'):
  i,l,x,y,u,v,w=row.split()
  n=nets[int(i)]
  if l=='-1': print(f'(via (at {x} {y}) (size 0.45) (drill 0.2) (layers "F.Cu" "B.Cu") (net "{n}"))',file=f)
  else:
   layer=['F','B','In2','In3','In4','In1'][int(l)]
   print(f'(segment (start {x} {y}) (end {u} {v}) (width {w}) (layer "{layer}.Cu") (net "{n}"))',file=f)
 print(')',file=f);f.close()
 os.rename('new.tmp','submit/'+sys.argv[1]+'.kicad_pcb')
