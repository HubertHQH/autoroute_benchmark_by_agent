import sys,os
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
from setup_rules import setup
from score import *
from legacy import legacy
def init(d):
 copy(d/'source',d/'input')
 q=board(d/'input');pro=q.with_suffix('.pro');cfg=q.with_suffix('.kicad_pro')
 # KiCad may lack the legacy netclass table. Convert explicit tables only if different.
 if not cfg.exists() and pro.exists() and b'[pcbnew/Netclasses/' in pro.read_bytes():
  dic=legacy(pro)
  if dic['net_settings']['classes']:
   probe=k.LoadBoard(str(q))
   ds=probe.GetDesignSettings()
   mmw=mm(ds.m_TrackMinWidth)
   modal=Counter(round(mm(p.GetOwnClearance(p.GetLayer())),6) for p in probe.GetPads() if p.GetNetname()).most_common(1)[0][0]
   if abs(mmw-dic['board']['design_settings']['rules']['min_track_width'])>1e-6 or modal not in [round(v['clearance'],6) for v in dic['net_settings']['classes']]:
    dump(cfg,dic)
    dump(d/'conversion.json',dict(width=mmw,clearance=modal,legacy=dic))
 setup(d)
 # Match the migrated project for all checks.
 base=board(d/'base')
 shutil.copyfile(base.with_suffix('.kicad_pro'),cfg)
 b=k.LoadBoard(str(q));layers=list(b.GetEnabledLayers().CuStack())
 bb=b.GetBoardEdgesBoundingBox();sz=bb.GetSize()
 lines=[]
 for x in list(b.GetDrawings())+[i for f in b.GetFootprints() for i in f.GraphicalItems()]:
  ly=x.GetLayer()
  if x.GetClass()!='PCB_SHAPE' or ly not in [*layers,k.B_Mask,k.F_Mask]:continue
  box=x.GetBoundingBox();v=box.GetSize();pos=box.GetCenter()
  if max(v.x,v.y)>10000000:continue
  idx=layers.index(ly) if ly in layers else (0 if ly==k.F_Mask else len(layers)-1)
  lines.append(f'P 0 {1<<idx} {mm(pos.x)} {mm(pos.y)} {mm(v.x)} {mm(v.y)} 0 0 0 0 0')
 (d/'obstacles.txt').write_text('\n'.join(lines)+'\n')
 hubs=[]
 for f in b.GetFootprints():
  pts=[(p.GetPosition().x,p.GetPosition().y) for p in f.Pads() if p.GetShape()==k.PAD_SHAPE_CIRCLE and not p.GetDrillSize().x]
  if len(pts)<36:continue
  xs=sorted(set(x for x,y in pts));ys=sorted(set(y for x,y in pts))
  if min(len(xs),len(ys))<5:continue
  pitch=Counter([b-a for l in (xs,ys) for a,b in zip(l,l[1:]) if .3<=mm(b-a)<=1.5])
  if pitch:hubs.append((len(pts),mm(pitch.most_common(1)[0][0]),mm(xs[0]),mm(ys[0])))
 dump(d/'shape.json',dict(size=[mm(sz.x),mm(sz.y)],array=max(hubs) if hubs else None))
 measure(d,'input')
def main():
 d=Path.cwd()
 if sys.argv[1]=='init':init(d)
 elif sys.argv[1]=='score':measure(d,'pcb')
 elif sys.argv[1]=='ground':
  p=board(d/'pcb');b=k.LoadBoard(str(p))
  ids=Counter(p.GetNetCode() for p in b.GetPads() if re.search(r'(^|/)(GND|DGND|GNDREF|0V)$',p.GetNetname(),re.I))
  if ids:
   outline=k.SHAPE_POLY_SET();assert b.GetBoardPolygonOutlines(outline,False)
   z=k.ZONE(b);z.SetLayer(k.B_Cu);z.SetNetCode(ids.most_common(1)[0][0])
   z.SetPadConnection(k.ZONE_CONNECTION_FULL)
   r=load(d.parent/'rules.json')['minima']
   z.SetLocalClearance(round(max(.15,r['c'])*1e6));z.SetMinThickness(round(max(.15,r['w'])*1e6))
   z.AddPolygon(outline.COutline(0));b.Add(z)
   assert k.SaveBoard(str(p),b,True)
main()
sys.stdout.flush();os._exit(0)
