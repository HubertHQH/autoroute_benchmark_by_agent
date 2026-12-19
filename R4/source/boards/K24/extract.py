import wx
app=wx.App(False); quiet=wx.LogNull()
import pcbnew as k, collections as c
b=k.LoadBoard('ciaa_acc.kicad_pcb')
cnt=c.Counter(); shapes=c.Counter(); nets={}; fp=c.Counter()
print([(i,b.GetLayerName(i)) for i in b.GetEnabledLayers().CuStack()],flush=True)
with open('pads','w') as out:
 for f in b.GetFootprints():
  for p in f.Pads():
   n=p.GetNetCode(); nets[n]=p.GetNetname()
   cnt[n]+=1; fp[f.GetReference()]+=1
   x,y=p.GetPosition(); w,h=p.GetSize(); a=p.GetOrientationDegrees()%180; d=p.GetDrillSize().x
   sh=p.GetShapeName() if hasattr(p,'GetShapeName') else str(p.GetShape())
   l=2 if d else int(p.IsOnLayer(k.B_Cu))
   shapes[sh,a,l]+=1
   if a==90:w,h=h,w
   print(n,x/1e6,y/1e6,w/1e6,h/1e6,d/1e6,l,sh,a,f.GetReference(),p.GetNumber(),file=out)
print(cnt.total(),shapes,fp.most_common(25),[(n,nets[n],i) for n,i in cnt.most_common(45)],flush=True)
with open('nets','w') as o:
 for n in sorted(nets):print(n,nets[n],file=o)
print(k.PAD_SHAPE_CIRCLE,k.PAD_SHAPE_RECT,k.PAD_SHAPE_OVAL,flush=True)
