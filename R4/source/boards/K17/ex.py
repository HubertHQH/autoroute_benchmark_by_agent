import wx,os,sys
app=wx.App(False); quiet=wx.LogNull()
import pcbnew as k
b=k.LoadBoard('ButterStick.kicad_pcb')
print('zones',len(b.Zones()),len(b.GetTracks()))
for z in b.Zones():print(z.GetNetname(),z.GetLayerName(),z.GetIsRuleArea())
with open('pads','w') as f,open('nets','w') as nf:
 nets={}
 for fp in b.GetFootprints():
  for p in fp.Pads():
   n=p.GetNetCode()
   nets[n]=p.GetNetname()
   x,y=p.GetPosition(); w,h=p.GetSize(); dx,dy=p.GetDrillSize()
   a=p.GetOrientationDegrees()
   if abs(a)%180==90:w,h=h,w;dx,dy=dy,dx
   elif a%180: print('angled',a,fp.GetReference())
   l=2 if p.IsOnLayer(k.F_Cu) and p.IsOnLayer(k.B_Cu) else 0 if p.IsOnLayer(k.F_Cu) else 1
   s=p.GetShape()
   r=min(w,h)/2 if s in [k.PAD_SHAPE_CIRCLE,k.PAD_SHAPE_OVAL] else p.GetRoundRectCornerRadius() if s==k.PAD_SHAPE_ROUNDRECT else 0
   print(n,l,*(v/1e6 for v in [x,y,w,h,r,dx,dy]),fp.GetReference(),p.GetNumber() or '-',s,file=f)
 for n in sorted(nets):print(n,nets[n],file=nf)
sys.stdout.flush()
os._exit(0)
