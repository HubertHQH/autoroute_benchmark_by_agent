import wx
app=wx.App(False);q=wx.LogNull()
import pcbnew as k,glob,sys,shutil
shutil.copyfile('candidate.tmp','local.kicad_pcb')
shutil.copyfile(glob.glob('input/*pro')[0],'local.kicad_pro')
b=k.LoadBoard('local.kicad_pcb')
b.BuildConnectivity()
k.ZONE_FILLER(b).Fill(b.Zones())
b.BuildConnectivity()
for z in b.Zones():
 s=z.GetFilledPolysList(z.GetLayer())
 print(z.GetNetname(),z.GetLayer(),s.OutlineCount())
 for i in range(s.OutlineCount()):
  o=s.Outline(i)
  v=[(p.GetPosition().x/1e6,p.GetPosition().y/1e6) for p in b.GetTracks() if p.GetNetCode()==z.GetNetCode() and isinstance(p,k.PCB_VIA) and o.PointInside(p.GetPosition())]
  if i or len(v)<10:print(i,round(o.Area()/1e12,2),len(v),v if len(v)<10 else '')

  if i and z.GetNetCode()==4 and len(sys.argv)>2:
   import math
   avail=[]
   for line in open('stitch'):
    x,y,l,u,w=map(float,line.split())
    if (x,y) not in v:continue
    if all(s.Outline(0).PointInside(k.VECTOR2I(round((u+a)*1e6),round((w+c)*1e6))) for a,c in [(0,0),(.07,0),(-.07,0),(0,.07),(0,-.07)]):
     avail.append((math.hypot(x-u,y-w),x,y,int(l),u,w))
   print('bridges',sorted(avail)[:4])
   if avail:
    _,x,y,l,u,w=min(avail)
    with open(sys.argv[2],'a') as f:print(f'4 v {u} {w}\n4 {l} {x} {y} {u} {w}',file=f)
