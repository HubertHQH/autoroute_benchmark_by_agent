from geometry import *
def setup(d):
 if (d/'rules.json').exists():return
 t=time.perf_counter();prepare(d)
 p=board(d/'base')
 proj=load(p.with_suffix('.kicad_pro'))
 b=k.LoadBoard(str(board(d/'input')))
 s=b.GetDesignSettings()
 cfg={c['name']:c for c in proj['net_settings']['classes']}
 g=load(d/'geometry.json')
 mins=dict(w=mm(s.m_TrackMinWidth),c=mm(s.m_MinClearance),via=mm(s.m_ViasMinSize),drill=mm(s.m_MinThroughDrill),ann=mm(s.m_ViasMinAnnularWidth),edge=mm(s.m_CopperEdgeClearance),hole=mm(s.m_HoleClearance),hh=mm(s.m_HoleToHoleMin))
 netcls={}
 for pad in b.GetPads():
  if pad.GetNetname():netcls[pad.GetNetCode()]=str(pad.GetNetClassName())
 rules={}
 for n,cls in netcls.items():
  cc=cfg['Default'].copy()
  for key in reversed(cls.split(',')):
   if key!='Default':
    assert key in cfg,(key,list(cfg))
    cc.update({k:v for k,v in cfg[key].items() if v!=None})
  w=max(mins['w'],cc.get('track_width',0))
  c=max(mins['c'],cc.get('clearance',0))
  dr=max(mins['drill'],cc.get('via_drill',0))
  vd=max(mins['via'],cc.get('via_diameter',0),dr+2*mins['ann'])
  assert w and vd and dr and c,(d,n,cc)
  rules[n]=dict(group=cls,w=round(w,6),c=round(c,6),via=round(vd,6),drill=round(dr,6))
 print(d.name,str(mins),collections.Counter((x['w'],x['c'],x['via'],x['drill']) for x in rules.values()).most_common(5),flush=True)
 dump(d/'rules.json',dict(minima=mins,classes=cfg,nets=rules,seconds=time.perf_counter()-t,project=sha(p.with_suffix('.kicad_pro'))))
if __name__=='__main__':
 for d in sorted(root.glob('K??')):setup(d)
 os._exit(0)
