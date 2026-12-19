import wx
app=wx.App(False);q=wx.LogNull()
import pcbnew as k,glob,collections
b=k.LoadBoard(glob.glob('input/*pcb')[0])
print(b.GetBoardEdgesBoundingBox().Format() if hasattr(b.GetBoardEdgesBoundingBox(),'Format') else b.GetBoardEdgesBoundingBox().GetOrigin())
print(len(b.GetTracks()),len(b.GetPads()))
print(collections.Counter((p.GetShape(),p.GetOrientationDegrees()%90,p.GetAttribute()) for p in b.GetPads()))
for z in b.Zones():
 print('zone',z.GetNetCode(),z.GetNetname(),z.GetLayerSet().Seq(),z.GetIsRuleArea(),z.GetDoNotAllowTracks(),z.GetDoNotAllowVias(),z.GetBoundingBox().GetOrigin(),z.GetBoundingBox().GetSize())
for d in b.GetDrawings():
 if d.GetLayer()==k.Edge_Cuts:print(d.GetShape(),d.GetStart(),d.GetEnd())
with open('pads','w') as f:
 for p in b.GetPads():
  r=p.GetBoundingBox()
  print(p.GetNetCode(),int(p.IsOnLayer(k.B_Cu)),int(p.GetDrillSize().x>0),int(p.GetShape()==k.PAD_SHAPE_CIRCLE),*[v/1e6 for v in (r.GetCenter().x,r.GetCenter().y,r.GetWidth(),r.GetHeight(),max(p.GetDrillSize().x,p.GetDrillSize().y))],p.GetParentFootprint().GetReference(),p.GetNumber().replace(' ','_') or '-',p.GetNetname(),file=f)

with open('graphics','w') as f:
 for fp in b.GetFootprints():
  for o in fp.GraphicalItems():
   if o.GetLayer() in [0,2]:
    r=o.GetBoundingBox()
    print(0,int(o.GetLayer()==2),0,0,*[v/1e6 for v in (r.GetCenter().x,r.GetCenter().y,r.GetWidth(),r.GetHeight())],0,fp.GetReference(),'-',file=f)
with open('graphics','a') as f:
 for o in b.GetDrawings():
  if o.GetLayer() in [k.B_Mask,k.F_Mask,0,2]:
    r=o.GetBoundingBox()
    print(0,int(o.GetLayer() in [2,k.B_Mask]),0,0,*[v/1e6 for v in (r.GetCenter().x,r.GetCenter().y,r.GetWidth(),r.GetHeight())],0,'MASK','-',file=f)
