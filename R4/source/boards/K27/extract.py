import wx
app=wx.App(False);quiet=wx.LogNull()
import pcbnew as k,glob,json,collections
b=k.LoadBoard(glob.glob("input/*pcb")[0])
def xy(v):return [v.x/1e6,v.y/1e6]
def box(p):
 r=p.GetBoundingBox()
 return xy(r.GetOrigin())+xy(r.GetSize())
print(box(b),len(b.GetTracks()),len(b.GetFootprints()),len(b.Zones()))
P=[]
for f in b.GetFootprints():
 for p in f.Pads():
  P.append([p.GetNetname(),p.GetNetCode(),f.GetReference(),p.GetNumber(),p.GetLayerSet().CuStack().Seq() if False else list(p.GetLayerSet().CuStack()),xy(p.GetPosition()),box(p),xy(p.GetDrillSize()),int(p.GetShape()),p.GetOrientationDegrees(),str(p.GetNetClassName()),p.GetLocalClearance()])
json.dump(P,open('pads.json','w'))
print(len(P),collections.Counter(p[0] for p in P).most_common(40),collections.Counter(p[8] for p in P),collections.Counter(p[-1] for p in P))
for z in b.Zones():
 print(z.GetNetname(),list(z.GetLayerSet().CuStack()),box(z),z.GetIsRuleArea(),z.GetDoNotAllowTracks(),z.GetDoNotAllowVias(),z.GetPadConnection())
for d in b.GetDrawings():
 if d.GetLayer()==k.Edge_Cuts:print(d.GetClass(),box(d))

