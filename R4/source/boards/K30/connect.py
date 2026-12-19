import wx
app=wx.App(False);quiet=wx.LogNull()
import pcbnew as p,glob, collections,sys,os,json,time,shutil
from pathlib import Path
src=sys.argv[1]
pr=next(Path('input').glob('*.kicad_pro'))
shutil.copyfile(pr,src+'.kicad_pro')
b=p.LoadBoard(src+'.kicad_pcb')
t=time.time()
print(b.GetDesignSettings().GetSmallestClearanceValue() if hasattr(b.GetDesignSettings(),'GetSmallestClearanceValue') else 'board',flush=True)
b.BuildConnectivity()
f=p.ZONE_FILLER(b);print('filled',f.Fill(b.Zones()),time.time()-t,flush=True)
b.BuildConnectivity()
c=b.GetConnectivity()
print('unconnected',c.GetUnconnectedCount(False),time.time()-t,flush=True)
ps=[a for f in b.GetFootprints() for a in f.Pads()]
def uid(a):return a.m_Uuid.AsString()
pids={uid(a):i for i,a in enumerate(ps)}
done=set();groups=collections.defaultdict(list)
for i,a in enumerate(ps):
 if i in done or not a.GetNetname():continue
 group={i}
 vv=[]
 for obj in c.GetConnectedItems(a):
  k=uid(obj)
  if k in pids:group.add(pids[k])
  if obj.GetClass()=='PCB_VIA':vv.append(p.ToMM(obj.GetPosition()))
 done.update(group)
 groups[a.GetNetname()].append((list(group),vv))
print('groups',sum(len(v)-1 for v in groups.values()),len(groups),time.time()-t)
for key in ['GND','+5V']:
 print(key,len(groups[key]),collections.Counter((len(g),len(v)) for g,v in groups[key]).most_common(15))
json.dump(groups,open(src+'.groups','w'))
json.dump([[a.GetNetname(),*p.ToMM(a.GetPosition()),a.GetParentFootprint().GetReference(),a.GetNumber()] for a in ps],open(src+'.pads','w'))
sys.stdout.flush();os._exit(0)
