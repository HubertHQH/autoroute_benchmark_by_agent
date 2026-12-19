from geometry import *
from collections import Counter,defaultdict
def fingerprint(seq):return hashlib.sha256(repr(sorted(seq)).encode()).hexdigest()
def measure(d,part):
 stamp=now();t=time.perf_counter()
 p=board(d/part);b=k.LoadBoard(str(p));t1=time.perf_counter()
 if not (part=='reference' and d.name in ['K11','K24']):assert k.ZONE_FILLER(b).Fill(b.Zones())
 b.BuildConnectivity();t2=time.perf_counter()
 if part in ('strict','result'):assert k.SaveBoard(str(p),b,True)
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
 for d in sorted(root.glob('K??')):
  for part in sys.argv[1:]:
   if (d/part).exists() and (part=='input' or not (d/(part+'.stats.json')).exists()):measure(d,part)
 os._exit(0)
