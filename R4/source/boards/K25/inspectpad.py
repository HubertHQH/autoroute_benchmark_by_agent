exec(open('extract.py').read().split("pads=[]")[0])
for f in b.GetFootprints():
 if f.GetReference()=='U6':
  p=next(iter(f.Pads()))
  print(p.GetNumber(),[m for m in dir(p) if 'Poly' in m or 'Shape' in m])
  z=p.GetEffectivePolygon(2)
  print(z.OutlineCount(),[m for m in dir(z.Outline(0)) if 'Point' in m])
for f in b.GetFootprints():
 for g in f.GraphicalItems():
  if g.GetLayer() in (0,2):
   a=g.GetBoundingBox(); print(f.GetReference(),g.GetLayer(),a.GetX()/1e6,a.GetY()/1e6,a.GetWidth()/1e6,a.GetHeight()/1e6)
