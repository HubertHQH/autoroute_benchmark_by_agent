import wx
app=wx.App(False); quiet=wx.LogNull()
import pcbnew as p,glob,collections,os,sys
sys.stdout=open('extract.log','w',encoding='utf8'); b=p.LoadBoard(glob.glob('input/*pcb')[0])
def xy(t):return (t.x/1e6,t.y/1e6)
r=b.GetBoardEdgesBoundingBox()
print(xy(r.GetOrigin()),xy(r.GetSize()),len(b.GetTracks()),len(b.GetFootprints()),len(b.Zones()))
pads=[]
for f in b.GetFootprints():
 for t in f.Pads():
  if not (t.IsOnLayer(0) or t.IsOnLayer(2)):continue
  if t.GetShape()==6:
   r=t.GetBoundingBox()
   pads.append((t.GetNetCode(),f.GetReference(),t.GetNumber(),*xy(r.GetCenter()),*xy(r.GetSize()),0,1,0,0,f.GetLayer(),0,t.GetNetname()))
   continue
  pads.append((t.GetNetCode(),f.GetReference(),t.GetNumber() or "-",*xy(t.GetPosition()),*xy(t.GetSize()),t.GetOrientationDegrees(),t.GetShape(),*xy(t.GetDrillSize()),f.GetLayer(),int(t.GetRoundRectCornerRadius()),t.GetNetname()))
print(collections.Counter(x[8] for x in pads),len(pads))
print(collections.Counter(x[13] for x in pads).most_common(50))
print(collections.Counter(x[1] for x in pads).most_common(35))
open('pads.txt','w',encoding='utf8').writelines(' '.join(map(str,x))+'\n' for x in sorted(pads))
for z in b.Zones():
 r=z.GetBoundingBox()
 print(z.GetNetname(),z.GetLayerSet().Seq(),xy(r.GetOrigin()),xy(r.GetSize()),z.GetIsRuleArea(),z.GetPadConnection())
for d in b.GetDrawings():
 if d.GetLayer()==p.Edge_Cuts:print('edge',d.GetShape(),xy(d.GetStart()),xy(d.GetEnd()))
sys.stdout.flush();os._exit(0)
