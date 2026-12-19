import wx,os,sys
app=wx.App(False);quiet=wx.LogNull()
import pcbnew as k
b=k.LoadBoard(os.path.abspath('test.kicad_pcb'))

k.ZONE_FILLER(b).Fill(b.Zones())
b.BuildConnectivity()
cc=b.GetConnectivity()
print("missing",cc.GetUnconnectedCount(False))
ts=list(b.GetTracks())
zs=[z for z in b.Zones() if z.GetNetname()=="GND"]
print("zones",[(z.GetLayer(),z.IsFilled()) for z in zs])
pads=[p for p in b.GetPads() if p.GetNetname()=="GND"]
vs=[t for t in ts if t.GetNetname()=="GND" and t.Type()==k.PCB_VIA_T]
print(len(pads),len(vs))
done=set()
with open('grouplist','w') as f:
 for i,p in enumerate(vs+pads):
  if p.m_Uuid.AsString() in done: continue
  items=cc.GetConnectedItems(p)
  print(i,len(items),p.GetPosition(),sum(x.Type()==k.PCB_VIA_T for x in items),sum(x.Type()==k.PCB_PAD_T for x in items))
  for x in items:
   if x.GetNetname()!="GND":continue
   done.add(x.m_Uuid.AsString())
   if x.Type() in [k.PCB_VIA_T,k.PCB_PAD_T]:
    px,py=x.GetPosition();print(i,px/1e6,py/1e6,3 if x.Type()==k.PCB_VIA_T or (x.IsOnLayer(k.F_Cu) and x.IsOnLayer(k.B_Cu)) else (1 if x.IsOnLayer(k.F_Cu) else 2),file=f)
sys.stdout.flush();os._exit(0)
