import subprocess,sys
from pathlib import Path
import wx
app=wx.App(False);quiet=wx.LogNull()
import pcbnew as k
b=k.LoadBoard(str(Path('submit',sys.argv[1]+'.kicad_pcb')))
k.ZONE_FILLER(b).Fill(b.Zones())
for z in b.Zones():
 if z.GetNetname()!='+3V3':continue
 poly=z.GetFilledPolysList(10)
 print(poly.OutlineCount())
 for i in range(poly.OutlineCount()):
  a=poly.Outline(i)
  pts=[]
  for t in b.GetTracks():
   if t.GetNetname()=='+3V3' and isinstance(t,k.PCB_VIA) and a.PointInside(t.GetPosition()):
    v=t.GetPosition();pts.append((v.x/1e6,v.y/1e6))
  if pts:print(i,len(pts),pts if len(pts)<18 else pts[:3])
b.BuildConnectivity()
c=b.GetConnectivity()
print(c.GetConnectedItems.__doc__)
for t in b.GetTracks():
 if t.GetNetname()=='+3V3' and isinstance(t,k.PCB_VIA):
  print(len(c.GetConnectedItems(t,k.CONNECTED_ITEMS_ALL)));break
