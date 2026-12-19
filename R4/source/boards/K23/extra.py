exec(open('info.py').read().split("print('board'")[0])
for f in b.GetFootprints():
 for g in f.GraphicalItems():
  if g.GetLayer() in (0,2,k.F_Mask,k.B_Mask):print(f.GetReference(),g.GetLayer(),box(g))
for g in b.GetDrawings():
 if g.GetLayer() in (0,2,k.F_Mask,k.B_Mask):print('drawing',g.GetLayer(),box(g))
for p in b.GetPads():
 if p.GetAttribute()==3:print(p.GetParentFootprint().GetReference(),[p.IsOnLayer(l) for l in (0,4,2)],box(p))
