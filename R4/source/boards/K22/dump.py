import sys;sys.stdout=open("dump.log","w");import glob,json,collections
import wx
app=wx.App(False)
quiet=wx.LogNull()
import pcbnew as k
b=k.LoadBoard(glob.glob('input/*pcb')[0])
print(b.GetBoardEdgesBoundingBox(),len(b.GetTracks()),len(b.GetFootprints()),len(b.Zones()),flush=True)
def box(o):
 r=o.GetBoundingBox()
 return [v/1e6 for v in [r.GetX(),r.GetY(),r.GetRight(),r.GetBottom()]]
pads=[]
for f in b.GetFootprints():
 for p in f.Pads():
  pads.append([f.GetReference(),p.GetNumber(),p.GetNetCode(),p.GetNetname(),p.GetNetClassName(),p.GetPosition().x/1e6,p.GetPosition().y/1e6,p.GetSizeX()/1e6,p.GetSizeY()/1e6,p.GetOrientationDegrees(),int(p.GetShape()),p.GetRoundRectCornerRadius()/1e6,p.GetDrillSizeX()/1e6,p.GetDrillSizeY()/1e6,list(p.GetLayerSet().CuStack()),box(p),p.m_Uuid.AsString()])
json.dump(pads,open('pads.json','w'))
print(len(pads),collections.Counter(p[10] for p in pads),collections.Counter(p[3] for p in pads).most_common(40))
for z in b.Zones(): print('ZONE',z.GetNetname(),z.GetIsRuleArea(),list(z.GetLayerSet().CuStack()),box(z),z.GetPadConnection(),z.GetLocalClearance(),z.GetMinThickness())
for d in b.GetDrawings():
 if d.GetLayer()==k.Edge_Cuts:print('edge',d.GetShape(),box(d))

