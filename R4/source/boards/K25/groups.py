exec(open('islands.py').read().split('for z in b.Zones()')[0].replace("str(Path('submit',sys.argv[1]+'.kicad_pcb'))","sys.argv[1]"))
b.BuildConnectivity()
c=b.GetConnectivity()
W=1960; S=W*1160
import json
N=json.load(open('nets.json'))
def point(v):
 return round((v.x/1e6-114)*20)+W*round((v.y/1e6-79)*20)
with open("groups","w") as f:
 for n in N[1:]:
  seen=set();groups=[]
  for t in b.GetPads():
   if t.GetNetname()!=n:continue
   key=t.m_Uuid.AsString()
   if key in seen:continue
   pts=set()
   for x in [t]+list(c.GetConnectedItems(t)):
    seen.add(x.m_Uuid.AsString())
    if x.GetNetname()!=n:continue
    if isinstance(x,k.PCB_VIA):
     for l in range(5):pts.add(point(x.GetPosition())+l*S)
    elif isinstance(x,k.PAD):
     if x.GetParentFootprint().GetReference()=='H5':continue
     for l,id in enumerate([0,2,6,8,10]):
      if x.IsOnLayer(id):pts.add(point(x.GetPosition())+l*S)
    elif isinstance(x,k.PCB_TRACK):
     l=[0,2,6,8,10].index(x.GetLayer())
     for y in (x.GetStart(),x.GetEnd()):pts.add(point(y)+l*S)
   if pts:groups.append(pts)
  if len(groups)>1:
   print(n,[len(g) for g in groups])
   print(N.index(n),len(groups),file=f)
   for g in groups:print(len(g),*sorted(g),file=f)
