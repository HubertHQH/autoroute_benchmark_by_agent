import sys,os
import wx
app=wx.App(False)
quiet=wx.LogNull()
import pcbnew as p
base=sys.argv[1]
b=p.LoadBoard(os.path.abspath(base+'.kicad_pcb'))
b.BuildConnectivity()
f=p.ZONE_FILLER(b)
f.Fill(b.Zones())
with open(base+'.poly','w') as file:
 for z in b.Zones():
  if z.GetIsRuleArea():continue
  layer=z.GetLayer()
  poly=z.GetFilledPolysList(layer)
  n=1 if z.GetNetname()=='GND' else 5
  print(n,z.GetNetname(),poly.OutlineCount())
  for i in range(poly.OutlineCount()):
   outline=poly.COutline(i)
   print(n,outline.PointCount(),file=file)
   for j in range(outline.PointCount()):
    t=outline.CPoint(j)
    print(t.x,t.y,file=file)
sys.stdout.flush()
os._exit(0)
