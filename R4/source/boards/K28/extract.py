import wx
app=wx.App(False)
quiet=wx.LogNull()
import pcbnew as k,collections,os,sys
b=k.LoadBoard(os.path.abspath("input/2000ATX.kicad_pcb"))
cv=k.ToMM
stats=collections.Counter()
nets=collections.Counter()
with open("pads.txt","w") as f:
 for fp in b.GetFootprints():
  for p in fp.Pads():
   m=p.GetNetCode()
   mask=15 if p.IsOnLayer(k.In1_Cu) else 1 if p.IsOnLayer(k.F_Cu) else 2
   a=p.GetOrientationDegrees()%180
   w,h=map(cv,p.GetSize())
   if a==90:w,h=h,w
   shape=p.GetShape()
   r=min(w,h)/2 if shape in (k.PAD_SHAPE_CIRCLE,k.PAD_SHAPE_OVAL) else 0
   if shape==k.PAD_SHAPE_ROUNDRECT:r=cv(p.GetRoundRectCornerRadius())
   x,y=map(cv,p.GetPosition())
   d=cv(max(p.GetDrillSize()))
   stats[mask,shape,a%90]+=1
   nets[m,p.GetNetname(),mask]+=1
   print(m,x,y,w,h,r,d,mask,fp.GetReference(),p.GetNumber() or "none",p.GetNetname(),file=f)
print(stats,nets.most_common(20),b.GetAreaCount(),flush=True)
os._exit(0)
