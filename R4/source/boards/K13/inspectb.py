import wx
app=wx.App(False);quiet=wx.LogNull()
import pcbnew as k,glob,collections,json,os,sys
sys.stdout=open("inspect.log","w");b=k.LoadBoard(os.path.abspath(glob.glob('input/*.kicad_pcb')[0]))
bb=b.GetBoardEdgesBoundingBox();print(bb.GetPosition(),bb.GetSize(),len(b.GetFootprints()),len(b.GetTracks()),len(b.Zones()))
pads=list(b.GetPads())
print(len(pads),collections.Counter(p.GetShape() for p in pads),collections.Counter(p.GetOrientationDegrees() for p in pads),collections.Counter(tuple(p.GetLayerSet().CuStack()) for p in pads))
for z in b.Zones():
 print(z.GetNetname(),z.GetIsRuleArea(),z.GetBoundingBox(),list(z.GetLayerSet().CuStack()),z.GetLocalClearance(),z.GetPadConnection(),z.GetAssignedPriority())
print(collections.Counter(p.GetNetname() for p in pads).most_common(30))
print([(f.GetReference(),len(f.Pads()),str(f.GetPosition())) for f in b.GetFootprints() if len(f.Pads())>=12])
print(k.PAD_SHAPE_CIRCLE,k.PAD_SHAPE_OVAL,k.PAD_SHAPE_RECT,k.PAD_SHAPE_ROUNDRECT)
data=[]
for p in pads:
 c=p.GetPosition()
 data.append([p.GetParentFootprint().GetReference(),p.GetNumber(),p.GetNetname(),c.x/1e6,c.y/1e6,p.GetSize().x/1e6,p.GetSize().y/1e6,p.GetOrientationDegrees(),p.GetShape(),list(p.GetLayerSet().CuStack()),p.GetDrillSize().x/1e6,p.GetDrillSize().y/1e6,p.GetRoundRectCornerRadius(p.GetLayer())/1e6])
json.dump(data,open('pads.json','w'))
sys.stdout.flush()
fo=open('graphics.txt','w')
for f in b.GetFootprints():
 for item in f.GraphicalItems():
  if item.GetLayer() in (0,2,4,6,8,10):
   bb=item.GetBoundingBox()
   print(f.GetReference(),item.GetLayer(),bb.GetX()/1e6,bb.GetY()/1e6,bb.GetWidth()/1e6,bb.GetHeight()/1e6,file=fo)
fo.close()
for item in b.GetDrawings():
 if item.GetLayer() in (k.F_Mask,k.B_Mask):
  bb=item.GetBoundingBox()
  print(item.GetLayer(),bb.GetX()/1e6,bb.GetY()/1e6,bb.GetWidth()/1e6,bb.GetHeight()/1e6,file=open('mask.txt','a'))
