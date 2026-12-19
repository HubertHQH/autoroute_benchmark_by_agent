import wx
app=wx.App(False); quiet=wx.LogNull()
import pcbnew as p, json, os, sys
b=p.LoadBoard(os.path.abspath('operacake.kicad_pcb'))
pads=[]
for f in b.GetFootprints():
 for a in f.Pads():
  s=a.GetSize()
  pos=a.GetPosition()
  pads.append([f.GetReference(),a.GetNumber(),a.GetNetname(),pos.x/1e6,pos.y/1e6,s.x/1e6,s.y/1e6,a.GetOrientationDegrees(),a.GetShape(),int(a.IsOnLayer(p.F_Cu))+2*int(a.IsOnLayer(p.B_Cu)),a.GetDrillSize().x/1e6])
json.dump(pads,open('pads.json','w'))
print(len(pads),p.PAD_SHAPE_CIRCLE,p.PAD_SHAPE_RECT,p.PAD_SHAPE_OVAL,flush=True)
os._exit(0)
