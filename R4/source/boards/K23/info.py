import glob,wx,collections,os
app=wx.App(False); quiet=wx.LogNull()
import pcbnew as k
b=k.LoadBoard(os.path.abspath(glob.glob('input/*.kicad_pcb')[0]))
def box(i):
 a=i.GetBoundingBox()
 return [round(v/1e6,5) for v in (a.GetLeft(),a.GetTop(),a.GetRight(),a.GetBottom())]
print('board',b.GetBoardEdgesBoundingBox().Format() if hasattr(b.GetBoardEdgesBoundingBox(),'Format') else box(b),len(b.GetTracks()),len(b.Zones()))
print(collections.Counter((p.GetShape(),p.GetAttribute(),p.GetOrientationDegrees()) for p in b.GetPads()))
print(collections.Counter(p.GetNetname() for p in b.GetPads()).most_common(50))
for z in b.Zones():
 print(z.GetNetname(),z.GetIsRuleArea(),z.GetLayerSet().CuStack(),box(z),z.GetDoNotAllowTracks(),z.GetDoNotAllowVias())
for d in b.GetDrawings():
 if d.GetLayer()==k.Edge_Cuts:print(d.GetShape(),box(d))
