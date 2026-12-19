import wx
app=wx.App(False);quiet=wx.LogNull()
import pcbnew as k, collections,os,sys
b=k.LoadBoard(os.path.abspath('test.kicad_pcb'))
print(b.GetCopperLayerCount(),len(b.GetPads()),b.GetConnectivity().GetUnconnectedCount(False))
import re
s=open('test.kicad_pcb',encoding='utf8').read()
nets={name.strip('"'):int(n) for n,name in re.findall(r'^  \(net (\d+) (.*)\)$',s,re.M)}
with open('pad','w') as o:
 for p in b.GetPads():
  x,y=p.GetPosition();w,h=p.GetSize()
  if p.GetOrientationDegrees()%180:w,h=h,w
  a=p.GetLocalClearance() or p.GetParentFootprint().GetLocalClearance() or 0
  print(nets.get(p.GetNetname(),p.GetNetCode()),x/1e6,y/1e6,w/2e6,h/2e6,int(p.GetShape()==k.PAD_SHAPE_CIRCLE),int(p.IsOnLayer(k.F_Cu))+2*int(p.IsOnLayer(k.B_Cu)),max(.127,a/1e6),max(p.GetDrillSize())/2e6,p.GetParentFootprint().GetReference() or '_',p.GetNumber() or '_',file=o)
with open('edge','w') as o:
 for m in re.findall(r'\(gr_line \(start (.*?)\) \(end (.*?)\).*?\(layer Edge.Cuts',s): print(*m,file=o)
sys.stdout.flush()
os._exit(0)

