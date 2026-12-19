import wx
app=wx.App(False);quiet=wx.LogNull()
import pcbnew as k,collections,json
b=k.LoadBoard('input/video.kicad_pcb')
print(b.GetBoardEdgesBoundingBox().Format() if False else b.GetBoardEdgesBoundingBox().GetPosition(), b.GetBoardEdgesBoundingBox().GetSize())
a=[]
for f in b.GetFootprints():
 for p in f.Pads():
  a.append([f.GetReference(),p.GetNumber(),p.GetNetname(),p.GetPosition().x/1e6,p.GetPosition().y/1e6,p.GetSize().x/1e6,p.GetSize().y/1e6,p.GetOrientationDegrees(),p.GetShape(),p.GetDrillSize().x/1e6,p.GetDrillSize().y/1e6,int(p.IsOnLayer(0))+2*int(p.IsOnLayer(2)),p.GetRoundRectCornerRadius()/1e6])
print(len(a),collections.Counter((x[8],x[11],x[7]%90) for x in a))
c=collections.Counter(x[2] for x in a);print(len(c),sum(n-1 for net,n in c.items() if net),c.most_common(40))
print([(s.GetStart().x/1e6,s.GetStart().y/1e6,s.GetEnd().x/1e6,s.GetEnd().y/1e6) for s in b.GetDrawings() if s.GetLayerName()=='Edge.Cuts'])
print(collections.Counter((x[5],x[6],x[8],x[9]) for x in a))
json.dump(a,open('pads.json','w'))
