import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
from launch import *
from launch import read as load,put as dump, stamp as now
def board(d):
 p,=d.glob('*.kicad_pcb')
 return p
import wx,os,collections,math,re
app=wx.App(False)
quiet=wx.LogNull()
import pcbnew as k
def critical(n):
 return bool(re.search(r'CLK|CLOCK|XTAL|OSC|USB|HDMI|DDR|DRAM|PCIE|PCI_E|MIPI|LVDS|DSI|CSI|RGMII|RMII|ETH_|MDI[0-3]|TMDS|DQS|SDRAM|SCK|SCLK|CAN[_+-]?[HL]$|(?:RX|TX|DP|DM)\d*[_+-]?[PN+-]$|[_/](?:D[+-]|DP|DM)$',n,re.I))
def mm(x):return x/1e6

from collections import Counter,defaultdict
def fingerprint(seq):return hashlib.sha256(repr(sorted(seq)).encode()).hexdigest()
def measure(d,part):
 stamp=now();t=time.perf_counter()
 p=board(d/part);b=k.LoadBoard(str(p));t1=time.perf_counter()
 if part=='input':assert k.ZONE_FILLER(b).Fill(b.Zones())
 b.BuildConnectivity();t2=time.perf_counter()
 # Do not mutate measured boards.
 c=b.GetConnectivity();missing=c.GetUnconnectedCount(False)
 pins=Counter();groups=Counter();seen=set();layout=[];pinmap=[];pos=[]
 for f in b.GetFootprints():
  pt=f.GetPosition()
  pos.append((f.GetReference(),pt.x,pt.y,f.GetLayer(),round(f.GetOrientationDegrees()%360,4)))
 for pad in b.GetPads():
  pt=pad.GetPosition();n=pad.GetNetname()
  key=(pad.GetParentFootprint().GetReference(),pad.GetNumber(),pt.x,pt.y,pad.GetSize().x,pad.GetSize().y,pad.GetLayer())
  layout.append(key);pinmap.append((*key,n))
  if not n:continue
  pins[n]+=1
  uid=pad.m_Uuid.AsString()
  if uid in seen:continue
  groups[n]+=1;seen.add(uid)
  for item in c.GetConnectedItems(pad):
   if item.GetClass()=='PAD' and item.GetNetname()==n:seen.add(item.m_Uuid.AsString())
 t3=time.perf_counter()
 lengths=Counter();vias=Counter();junctions=defaultdict(list);arcs=Counter();bends=Counter();segments=Counter();bylayer=Counter()
 for track in b.GetTracks():
  n=track.GetNetname()
  if track.GetClass()=='PCB_VIA':
   vias[n]+=1;continue
  length=mm(track.GetLength());lengths[n]+=length;segments[n]+=1
  layer=track.GetLayer();bylayer[b.GetLayerName(layer)]+=length
  if track.GetClass()=='PCB_ARC':arcs[n]+=1;continue
  a=track.GetStart();z=track.GetEnd()
  dx=z.x-a.x;dy=z.y-a.y
  if dx or dy:
   junctions[n,layer,a.x,a.y].append((dx,dy))
   junctions[n,layer,z.x,z.y].append((-dx,-dy))
 for key,dirs in junctions.items():
  if len(dirs)!=2:continue
  (x,y),(u,v)=dirs
  if abs(x*v-y*u)>.0001*math.hypot(x,y)*math.hypot(u,v):bends[key[0]]+=1
 dump(d/(part+'.nets.json'),{n:dict(pads=pins[n],islands=groups[n],open=max(0,groups[n]-1),via=vias[n],length=round(lengths[n],6),bends=bends[n]+arcs[n],critical=critical(n),segments=segments[n]) for n in sorted(set(pins)|set(lengths)|set(vias))})
 box=b.GetBoardEdgesBoundingBox()
 res=dict(start=stamp,layers=b.GetCopperLayerCount(),nets=len([n for n in b.GetNetsByName() if str(n)]),pads=len(layout),parts=len(pos),placement=fingerprint(pos),layout=fingerprint(layout),pinmap=fingerprint(pinmap),eligible=sum(v>=2 for v in pins.values()),missing=missing,pad_open=sum(x-1 for x in groups.values()),incomplete=sum(x>1 for x in groups.values()),vias=sum(vias.values()),length=round(sum(lengths.values()),4),bends=sum(bends.values())+sum(arcs.values()),arcs=sum(arcs.values()),segments=sum(segments.values()),by_layer={k:round(v,3) for k,v in bylayer.items()},size=[round(mm(box.GetWidth()),2),round(mm(box.GetHeight()),2)],zones=sum(not z.GetIsRuleArea() for z in b.Zones()),read_s=t1-t,fill_s=t2-t1,connect_s=t3-t2,metrics_s=time.perf_counter()-t3,seconds=time.perf_counter()-t,board=sha(p))
 dump(d/(part+'.stats.json'),res)
 print(d.name,part,res['eligible'],missing,res['pad_open'],res['incomplete'],res['vias'],round(res['length']),flush=True)

if __name__=='__main__':
 d=Path.cwd()
 measure(d,'pcb')
 b=k.LoadBoard(str(board(d/'pcb')))
 tracks={x.m_Uuid.AsString() for x in b.GetTracks()}
 widths=Counter();holes=Counter();nondefault=False
 base=d.parent.parent/'base'
 names=read(base/'geometry.json')['names']
 classes={names[k]:v for k,v in read(base/'rules.json')['nets'].items()}
 for tr in b.GetTracks():
  c=classes.get(tr.GetNetname(),{})
  if tr.GetClass()=='PCB_VIA':
   if mm(tr.GetWidth(tr.GetLayer()))!=c.get('via') or mm(tr.GetDrillValue())!=c.get('drill'):nondefault=True
  elif mm(tr.GetWidth())!=c.get('w'):nondefault=True
  if tr.GetClass()=='PCB_VIA':holes[f'{mm(tr.GetWidth(tr.GetLayer())):g}/{mm(tr.GetDrillValue()):g}']+=1
  else:widths[f'{mm(tr.GetWidth()):g}']+=1
 errs=[v['type'] for v in read(d/'drc.json')['violations'] if v['severity']=='error' and any(i['uuid'] in tracks for i in v['items'])]
 dump(d/'audit.json',dict(nondefault=int(nondefault),track_errors=Counter(errs),widths=widths,vias=holes))
 sys.stdout.flush();os._exit(0)
