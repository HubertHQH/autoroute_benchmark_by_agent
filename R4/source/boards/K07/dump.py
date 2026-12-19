import wx
app=wx.App(False); quiet=wx.LogNull()
import pcbnew as k,os
b=k.LoadBoard(os.path.abspath("work.kicad_pcb"))
for d in []:
 if d.GetLayerName()=="Edge.Cuts":print(d.GetShapeStr(),d.GetStart(),d.GetEnd())
with open("pads.txt","w") as out:
 for f in b.GetFootprints():
  for p in f.Pads():
   x,y=p.GetPosition(); w,h=p.GetSize();a=p.GetOrientationDegrees()
   if a%180:w,h=h,w
   r=p.GetRoundRectCornerRadius() if p.GetShape()==k.PAD_SHAPE_ROUNDRECT else min(w,h)/2 if p.GetShape() in [k.PAD_SHAPE_CIRCLE,k.PAD_SHAPE_OVAL] else 0
   dr=max(p.GetDrillSize())
   print(p.GetNetCode(),*[round(z/1e6,6) for z in (x,y,w,h,r,dr)],2 if dr else int(p.IsOnLayer(k.B_Cu)),(.2 if any(z in p.GetNetname().upper() for z in ["USB","PCIE","DPHY","ETH_PI","HDMI"]) else .13),f.GetReference()+'.'+p.GetNumber(),p.GetNetname() or '-',a,file=out)
