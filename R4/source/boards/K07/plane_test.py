import wx,os,sys
app=wx.App(False);quiet=wx.LogNull()
import pcbnew as k
b=k.LoadBoard(os.path.abspath('work.kicad_pcb'))
zlist=b.Zones()
fill=k.ZONE_FILLER(b)
fill.Fill(zlist)
for z in zlist:
 if z.GetIsRuleArea():continue
 pol=z.GetFilledPolysList(z.GetLayer())
 print(z.GetNetname(),b.GetLayerName(z.GetLayer()),pol.OutlineCount())
 if b.GetLayerName(z.GetLayer()) in ['In2.Cu','In3.Cu']:
  vias=[t.GetPosition() for t in b.GetTracks() if isinstance(t,k.PCB_VIA) and t.GetNetname()==z.GetNetname()]
  for w in [.15,.25,.35,.5,.75,1.0,1.5]:
   p=k.SHAPE_POLY_SET(pol)
   p.InflateWithLinkedHoles(-int(w*5e5),0,3000)
   groups={}
   for pt in vias:
    ix=next((j for j in range(p.OutlineCount()) if p.Contains(pt,j,1000)), -1)
    groups.setdefault(ix,[]).append(tuple(round(r*1e-6,3) for r in pt))
   print(w,p.OutlineCount(),[(i,a) for i,a in groups.items() if len(a)>1 and i>=0],len(groups.get(-1,[])))
