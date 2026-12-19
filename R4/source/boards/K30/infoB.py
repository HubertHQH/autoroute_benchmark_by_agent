import wx
app=wx.App(False);quiet=wx.LogNull()
import pcbnew as p,glob, collections,sys,os,json
b=p.LoadBoard(glob.glob('input/*.kicad_pcb')[0])
mm=p.ToMM
print(b.GetBoardEdgesBoundingBox().Format() if False else b.GetBoardEdgesBoundingBox())
for d in b.GetDrawings():
 if d.GetLayer()==p.Edge_Cuts: print(d.GetClass(),mm(d.GetStart()),mm(d.GetEnd()))
for z in b.Zones(): print('zone',z.GetNetname(),z.GetLayerName(),z.GetIsRuleArea(),mm(z.GetBoundingBox().GetPosition()),mm(z.GetBoundingBox().GetSize()))
pads=[]
for f in b.GetFootprints():
 for a in f.Pads():
  pads.append([a.GetNetname(),*mm(a.GetPosition()),*mm(a.GetSize()),a.GetOrientationDegrees(),int(a.GetShape()),*mm(a.GetDrillSize()),sum(1<<i for i,l in enumerate([0,2,4,6]) if a.IsOnLayer(l)),f.GetReference(),a.GetNumber(),*mm(a.GetSize(2)),int(a.GetShape(2))])
print(len(pads),len(set(a[0] for a in pads)))
print(collections.Counter(a[0] for a in pads).most_common(65))
print(collections.Counter((a[6],a[9],a[5]) for a in pads).most_common(40))
print(collections.Counter(tuple(a[3:10]) for a in pads).most_common(30))
print(pads[:4])
json.dump(pads,open('padsB.json','w'))
sys.stdout.flush();os._exit(0)
