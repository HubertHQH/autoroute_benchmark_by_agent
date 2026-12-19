import wx
app=wx.App(False); quiet=wx.LogNull()
import pcbnew as k
import json,collections
b=k.LoadBoard('input/glasgow.kicad_pcb')
pads=[]
for f in b.GetFootprints():
 for p in f.Pads():
  if not (p.IsOnLayer(0) or p.IsOnLayer(2)) and not p.GetDrillSize().x: continue
  a=p.GetBoundingBox()
  pads.append([p.GetNetname(),f.GetReference(),p.GetNumber(),int(p.IsOnLayer(2)),p.GetPosition().x/1e6,p.GetPosition().y/1e6,a.GetWidth()/1e6,a.GetHeight()/1e6,p.GetShape(),p.GetDrillSize().x/1e6,p.GetOrientationDegrees(),p.GetRoundRectCornerRadius()/1e6,p.GetSize().x/1e6,p.GetSize().y/1e6])
json.dump(pads,open("pads.json","w"))
print(b.GetBoardEdgesBoundingBox(),collections.Counter(p[0] for p in pads).most_common(40),collections.Counter(p[3] for p in pads))
