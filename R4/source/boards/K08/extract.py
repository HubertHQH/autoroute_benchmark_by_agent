import wx
app=wx.App(False)
quiet=wx.LogNull()
import pcbnew as k, json,collections
b=k.LoadBoard('work/tinytapeout-demo.kicad_pcb')
print('tracks',len(b.GetTracks()),'zones',len(b.Zones()))
for d in b.GetDrawings():
 if d.GetLayer()==k.Edge_Cuts: print(d.GetShape(),k.ToMM(d.GetStart()),k.ToMM(d.GetEnd()))
pads=[]
for f in b.GetFootprints():
 for p in f.Pads():
  a=p.GetBoundingBox()
  pads.append([p.GetNetCode(),p.GetNetname(),f.GetReference(),p.GetNumber(),*k.ToMM(a.GetCenter()),a.GetWidth()/1e6,a.GetHeight()/1e6,int(p.GetShape()),int(p.IsOnLayer(0))+2*int(p.IsOnLayer(2)),p.GetNetClassName(),p.GetDrillSize().x/1e6,*k.ToMM(p.GetPosition())])
json.dump(pads,open('pads.json','w'))
print(collections.Counter(p[8] for p in pads))
print(collections.Counter(p[1] for p in pads).most_common(80))
print(pads[:5])
