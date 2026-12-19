import sys;sys.stdout=open('extract.log','w',buffering=1)
import wx
app=wx.App(False); quiet=wx.LogNull()
import pcbnew as p, glob, collections
b=p.LoadBoard(glob.glob('input/*pcb')[0])
print('bbox',b.GetBoardEdgesBoundingBox(),len(b.GetTracks()),len(b.GetFootprints()),b.GetAreaCount())
def box(i):
 a=i.GetBoundingBox()
 return [v/1e6 for v in [a.GetX(),a.GetY(),a.GetRight(),a.GetBottom()]]
nets=collections.Counter()
with open('pads','w') as f:
 for fp in b.GetFootprints():
  for i in fp.Pads():
   n=i.GetNetCode()
   nets[n]+=1
   print(n,i.GetCenter().x/1e6,i.GetCenter().y/1e6,*box(i),int(i.GetShape()),i.GetOrientationDegrees(),i.GetDrillSize().x/1e6,i.GetDrillSize().y/1e6,int(i.IsOnLayer(0))+2*int(i.IsOnLayer(2)),fp.GetReference(),i.GetNumber(),i.GetNetname(),file=f)
print('nets',len(nets),sum(nets.values()),[(k,v,b.FindNet(k).GetNetname()) for k,v in nets.most_common(40)])
for i in b.Zones():
 print(i.GetNetCode(),i.GetNetname(),list(i.GetLayerSet().Seq()),i.GetIsRuleArea(),*box(i))
print(collections.Counter((int(i.GetShape()),i.GetOrientationDegrees()%90) for i in b.GetPads()))
for i in b.GetDrawings():
 if i.GetLayer()==p.Edge_Cuts:print('e',*box(i))

for i in b.GetDrawings():
 if i.GetLayer() in (p.F_Mask,p.B_Mask):print('mask',i.GetLayer(),*box(i))
for fp in b.GetFootprints():
 for i in fp.GraphicalItems():
  if i.GetLayer() in (p.F_Mask,p.B_Mask):print('mask',i.GetLayer(),*box(i),fp.GetReference())
