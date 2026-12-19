from prepare import *
import wx,os,collections,math,re
app=wx.App(False)
quiet=wx.LogNull()
import pcbnew as k
def critical(n):
 return bool(re.search(r'CLK|CLOCK|XTAL|OSC|USB|HDMI|DDR|DRAM|PCIE|PCI_E|MIPI|LVDS|DSI|CSI|RGMII|RMII|ETH_|MDI[0-3]|TMDS|DQS|SDRAM|SCK|SCLK|CAN[_+-]?[HL]$|(?:RX|TX|DP|DM)\d*[_+-]?[PN+-]$|[_/](?:D[+-]|DP|DM)$',n,re.I))
def mm(x):return x/1e6
def chains(poly):
 for i in range(poly.OutlineCount()):
  for c in [poly.COutline(i)]+[poly.CHole(i,j) for j in range(poly.HoleCount(i))]:
   yield [(mm(q.x),mm(q.y)) for q in (c.CPoint(j) for j in range(c.PointCount()))]
def groups(b):
 c=b.GetConnectivity()
 seen={}; sizes=collections.Counter()
 for pad in b.GetPads():
  n=pad.GetNetname()
  if not n:continue
  uid=pad.m_Uuid.AsString()
  if uid in seen:continue
  sizes[n]+=1
  seen[uid]=len(seen)+1
  for other in c.GetConnectedPads(pad):
   if other.GetNetname()==n:seen[other.m_Uuid.AsString()]=seen[uid]
 return sizes,seen
def prepare(d):
 stamp=now();t=time.perf_counter()
 p=board(d/'input');b=k.LoadBoard(str(p))
 s=b.GetDesignSettings();layers=list(b.GetEnabledLayers().CuStack())
 pads=list(b.GetPads());poly=k.SHAPE_POLY_SET()
 assert b.GetBoardPolygonOutlines(poly,False)
 assert not list(b.GetTracks())
 names={p.GetNetCode():p.GetNetname() for p in pads if p.GetNetname()}
 classes=collections.defaultdict(list)
 for pad in pads:
  if pad.GetNetname():classes[pad.GetNetCode()].append(round(mm(pad.GetOwnClearance(pad.GetLayer())),6))
 spacing=max(mm(s.m_MinClearance),.085,collections.Counter(round(mm(p.GetOwnClearance(p.GetLayer())),6) for p in pads if p.GetNetname()).most_common(1)[0][0])
 width=max(mm(s.m_TrackMinWidth),.1 if len(layers)>2 else .16)
 drill=max(mm(s.m_MinThroughDrill),.2)
 via=max(mm(s.m_ViasMinSize),drill+2*max(.075,mm(s.m_ViasMinAnnularWidth)))
 edge=max(.2,mm(s.m_CopperEdgeClearance));hole=mm(s.m_HoleClearance);hh=mm(s.m_HoleToHoleMin)
 box=b.GetBoardEdgesBoundingBox()
 grid=round(max(min(.2,(width+spacing)/3.2),math.sqrt(mm(box.GetWidth())*mm(box.GetHeight())*len(layers)/30000000)),4)
 if d.name in ('K28','K29','K30'):grid=.13335
 if d.name in ('K01','K02','K03','K04'):grid=.127
 if d.name=='K05':grid=.05
 k.ZONE_FILLER(b).Fill(b.Zones());b.BuildConnectivity()
 sizes,seen=groups(b)
 base=b.GetConnectivity().GetUnconnectedCount(False)
 plane=0
 if len(layers)>=4:
  choices=[(len(v),n) for n,v in classes.items() if re.search(r'(^|/)(GND|DGND|GNDREF|0V)$',names[n],re.I) and len(v)>24]
  if choices:plane=max(choices)[1]
 zones=list(b.Zones())+[z for fp in b.GetFootprints() for z in fp.Zones()]
 with (d/'geometry.txt').open('w') as f:
  def emit(*x):print(*x,file=f)
  emit(len(layers),grid,width,spacing,via,drill,edge,hole,hh,plane)
  for c in chains(poly):emit('B',len(c),*(x for pt in c for x in pt))
  for z in zones:
   if not z.GetIsRuleArea() or not (z.GetDoNotAllowTracks() or z.GetDoNotAllowVias()):continue
   mask=sum(1<<i for i,l in enumerate(layers) if z.IsOnLayer(l))
   if not mask:continue
   for c in chains(z.Outline()):emit('K',mask,int(z.GetDoNotAllowTracks()),int(z.GetDoNotAllowVias()),len(c),*(x for pt in c for x in pt))
  for n,v in classes.items():emit('N',n,max(spacing,collections.Counter(v).most_common(1)[0][0]),int(critical(names[n])))
  for pad in pads:
   mask=sum(1<<i for i,l in enumerate(layers) if pad.IsOnLayer(l))
   if not mask:continue
   ly=next(l for l in layers if pad.IsOnLayer(l))
   pos=pad.ShapePos(ly);size=pad.GetSize(ly);sh=pad.GetShape(ly)
   radius=min(size.x,size.y)/2 if sh in (k.PAD_SHAPE_CIRCLE,k.PAD_SHAPE_OVAL) else 0
   if sh==k.PAD_SHAPE_ROUNDRECT:radius=pad.GetRoundRectCornerRadius(ly)
   if sh==k.PAD_SHAPE_CUSTOM:
    bb=pad.GetBoundingBox();pos=bb.GetCenter();size=bb.GetSize()
   emit('P',max(0,pad.GetNetCode()),mask,mm(pos.x),mm(pos.y),mm(size.x),mm(size.y),mm(radius),pad.GetOrientationDegrees() if sh!=k.PAD_SHAPE_CUSTOM else 0,mm(max(pad.GetDrillSize().x,pad.GetDrillSize().y)),mm(pad.GetOwnClearance(ly)),seen.get(pad.m_Uuid.AsString(),0))
 if plane:
  z=k.ZONE(b);z.SetLayer(layers[1]);z.SetNetCode(plane)
  z.SetPadConnection(k.ZONE_CONNECTION_FULL);z.SetLocalClearance(round(spacing*1e6));z.SetMinThickness(round(max(width,0.15)*1e6))
  z.AddPolygon(poly.COutline(0));b.Add(z)
 basepath=d/'base';basepath.mkdir(exist_ok=True)
 assert k.SaveBoard(str(basepath/p.name),b)
 for ext in ['.kicad_pro','.kicad_dru']:
  src=p.with_suffix(ext)
  if src.exists():shutil.copyfile(src,basepath/src.name)
 if not (basepath/p.with_suffix(".kicad_pro").name).exists():shutil.copyfile(p.with_suffix(".pro"),basepath/p.with_suffix(".pro").name)
 data=dict(start=stamp,seconds=time.perf_counter()-t,names=names,layers=layers,grid=grid,width=width,spacing=spacing,via=via,drill=drill,plane=names.get(plane),input_missing=base,by_pad=sum(v-1 for v in sizes.values()),pads=len(pads))
 dump(d/'geometry.json',data);print(d.name,base,data['by_pad'],data['plane'],grid,flush=True)
if __name__=='__main__':
 for d in sorted(root.glob('K??')):
  if (d/'geometry.json').exists():continue
  prepare(d)
 os._exit(0)
