import wx
app=wx.App(False)
quiet=wx.LogNull()
import pcbnew as p
from pathlib import Path
b=p.LoadBoard(str(next(Path("input").glob("*pcb")).absolute()))
with open("pads.txt","w") as out:
 for f in b.GetFootprints():
  for a in f.Pads():
   c=a.ShapePos(p.F_Cu)
   h=a.GetPosition()
   s=a.GetSize(p.F_Cu)
   w,d=s.x,s.y
   angle=a.GetOrientationDegrees()
   assert angle%90==0
   if angle%180: w,d=d,w
   shape=a.GetShape(p.F_Cu)
   r=a.GetRoundRectCornerRadius(p.F_Cu) if shape==p.PAD_SHAPE_ROUNDRECT else 0 if shape==p.PAD_SHAPE_RECT else min(w,d)/2
   print(a.GetNetCode(),f.GetReference()+'.'+a.GetNumber(),*(round(v/1e6,6) for v in (c.x,c.y,w,d,r,h.x,h.y,a.GetDrillSize().x)),a.GetNetname(),file=out)
