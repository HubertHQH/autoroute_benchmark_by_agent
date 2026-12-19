import wx
app=wx.App(False);quiet=wx.LogNull()
import pcbnew as p,glob,json
b=p.LoadBoard(glob.glob('input/*.kicad_pcb')[0])
print(b.GetBoardEdgesBoundingBox().GetSize(), b.GetTracks().size() if hasattr(b.GetTracks(),'size') else len(b.GetTracks()))
def xy(a):return [round(i/1e6,6) for i in (a.x,a.y)]
ps=[]
for f in b.GetFootprints():
 for a in f.Pads():
  s=xy(a.GetSize())
  if a.GetOrientationDegrees()%180==90:s=s[::-1]
  ps.append([a.GetNetname(),f.GetReference()+'.'+a.GetNumber(),*xy(a.GetPosition()),*s,a.GetShape(),int(a.IsOnLayer(0))+2*int(a.IsOnLayer(2)),*xy(a.GetDrillSize()),a.GetOrientationDegrees(),a.GetRoundRectCornerRadius()/1e6])
json.dump(ps,open('pads.json','w'))
print(len(ps))
for z in b.Zones():print(z.GetNetname(),list(z.GetLayerSet().Seq()),xy(z.GetBoundingBox().GetPosition()),z.GetIsRuleArea(),z.GetBoundingBox().GetSize())



